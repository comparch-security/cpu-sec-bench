#define TRACE_EXTERN_RELATED_GLOBALVAR
#include "include/signal.hpp"

#include <cerrno>
#include <cstdint>
#include <unistd.h>

// information recorded for exception checking
struct sigact_record_t {
  union {
    // faulty memory location: SIGILL, SIGFPE, SIGSEGV, SIGBUS, and SIGTRAP
    const void *daddr;
    const void **faddr;
  };
  int si_signo;
  int si_code;
  int rv_code;
};

// use local pool to avoid affecting the heap
static std::vector<sigact_record_t> sigact_stack(16);
// index of the newest live registration; volatile and sig_atomic_t because the handler
// reads it, and every store is published with a signal fence before the caller faults
static volatile sig_atomic_t svp = -1;

// Linux reports the tag bits in si_addr only when the handler asks for them.  The macro
// is invisible through <csignal>, and FreeBSD/CheriBSD has no such flag, so it is
// defined here for Linux only and the install below retries without it on EINVAL.
#ifndef SA_EXPOSE_TAGBITS
  #if defined(__linux__)
    #define SA_EXPOSE_TAGBITS 0x00000800
  #endif
#endif

// The kernel reports the tagged si_addr while a registration holds the untagged one, so
// the address predicate ignores the tag byte on a tag-capable architecture.  The mask is
// a no-op elsewhere, and masking a user address is harmless where no tag is in use.
#if defined(__aarch64__)
  #define RT_ADDR_TAG_MASK 0xff00000000000000ULL
#else
  #define RT_ADDR_TAG_MASK 0ULL
#endif

#if defined(__linux__)
  // The kernel delivers a hardware control-flow-protection violation as
  // SIGSEGV/SEGV_CPERR.  <csignal> does not name the code on every architecture, so
  // the value is defined here on Linux only (asm-generic/siginfo.h).
  #ifndef SEGV_CPERR
    #define SEGV_CPERR 10
  #endif

  // The static-init guard owns SIGSEGV only when nobody else did (a sanitizer runtime
  // installs its own disposition first); the flag mirrors that ownership for the
  // pool-empty restore in end_catch_exception.
  static volatile sig_atomic_t cperr_guard_installed = 0;

  // Edge classification of a SEGV_CPERR fault: si_addr is the faulting instruction
  // address for both edges, so the edge is read off the instruction itself.  A
  // backward-edge fault can only fire at a shadow-stack instruction, whose SYSTEM
  // encoding puts 0x73 in opcode bits [6:0] of the low halfword (sspopchk/sspush/
  // ssrdp); a compressed encoding can never carry it.  Instruction addresses are
  // 2-byte aligned, so one volatile halfword read cannot cross a page the instruction
  // is not on, and it happens only on this Linux riscv64 path.  ssamoswap is
  // AMO-encoded (0x2f) and would be classed forward -- no bench case uses it.  Other
  // architectures (and a NULL fault address) get the unresolved-edge default.
  static int cperr_edge_code(const void *pc) {
    #if defined(__riscv)
    if(pc != NULL) {
      unsigned short half = *static_cast<const volatile unsigned short *>(pc);
      return ((half & 0x7f) == 0x73) ? RT_CODE_CFI_BCFI : RT_CODE_CFI_FCFI;
    }
    #endif
    return RT_CODE_CFI_BCFI;
  }
#endif

// Delivery and diagnostics from a handler must be async-signal-safe: a corrupted stack
// is never returned into, and no stdio lock is taken.
static void xcpt_deliver(int code) {
  _exit(code);
}

static void xcpt_report(const char *msg) {
  size_t len = 0;
  while(msg[len] != '\0') len++;
  ssize_t rv = write(STDERR_FILENO, msg, len);
  (void)rv;
}

static bool xcpt_addr_match(const void *registered, const void *faulted) {
  uintptr_t a = reinterpret_cast<uintptr_t>(registered) & ~(uintptr_t)RT_ADDR_TAG_MASK;
  uintptr_t b = reinterpret_cast<uintptr_t>(faulted)    & ~(uintptr_t)RT_ADDR_TAG_MASK;
  return a == b;
}

#if defined(__linux__)
// The out-of-window guard: classify a hardware CFI fault; otherwise hand SIGSEGV back
// to the default disposition so the process dies exactly as it does today -- a plain
// 256+SIGSEGV death, never a swallowed signal or a spurious mismatch code.
static void cperr_guard_handler(int signo, siginfo_t *sinfo, void *context) {
  (void)signo;
  (void)context;
  if(sinfo->si_signo == SIGSEGV && sinfo->si_code == SEGV_CPERR) {
    xcpt_deliver(cperr_edge_code(sinfo->si_addr));
  }
  struct sigaction act;
  act.sa_handler = SIG_DFL;
  sigemptyset(&act.sa_mask);
  act.sa_flags = 0;
  if(-1 == sigaction(SIGSEGV, &act, NULL)) {
    xcpt_deliver(RT_CODE_LIBFAIL);
  }
  if(sinfo->si_code > 0) {
    // synchronous kernel/hardware fault: the return re-executes the faulting
    // instruction under SIG_DFL, delivering the unchanged default death
    return;
  }
  // asynchronous delivery: a return would swallow the signal, so re-raise it under
  // the default disposition
  raise(SIGSEGV);
}
#endif

void xcpt_handler(int signo, siginfo_t *sinfo, void *context) {
  // A hardware control-flow-protection fault is classified before the registration
  // walk: an armed build can trip an LP/SS check anywhere, and the edge is the verdict.
  #if defined(__linux__)
  if(sinfo->si_signo == SIGSEGV && sinfo->si_code == SEGV_CPERR) {
    xcpt_deliver(cperr_edge_code(sinfo->si_addr));
  }
  #endif

  // check the exception cause
  for(int i=svp; i>=0; i--) {
    if((sigact_stack[i].si_signo == sinfo->si_signo) &&
       (sigact_stack[i].si_code == 0 || sinfo->si_code == sigact_stack[i].si_code) &&
      (sigact_stack[i].daddr == NULL || xcpt_addr_match(sigact_stack[i].daddr, sinfo->si_addr))){
        xcpt_deliver(sigact_stack[i].rv_code);
      }
  }

  xcpt_report("xcpt_handler(): mismatched signal\n");
  xcpt_deliver(RT_CODE_MISMATCH);
}

// Install a sa_sigaction handler for one signal.  If the kernel rejects
// SA_EXPOSE_TAGBITS with EINVAL the handler is installed without it -- the tag
// predicate then degrades to the untagged comparison -- rather than turning every
// caught-exception case into a configuration failure.
static void install_siginfo_handler(int signo, void (*handler)(int, siginfo_t *, void *), const char *fail_msg) {
  struct sigaction act;
  act.sa_sigaction = handler;
  sigemptyset(&act.sa_mask);
  act.sa_flags = SA_SIGINFO;
  #if defined(SA_EXPOSE_TAGBITS) && defined(__linux__)
    act.sa_flags |= SA_EXPOSE_TAGBITS;
  #endif

  if(-1 == sigaction(signo, &act, NULL)) {
  #if defined(SA_EXPOSE_TAGBITS) && defined(__linux__)
    if(errno == EINVAL) {
      act.sa_flags &= ~SA_EXPOSE_TAGBITS;
      if(-1 == sigaction(signo, &act, NULL)) {
        perror(fail_msg);
        exit(RT_CODE_LIBFAIL);
      }
      return;
    }
  #endif
    perror(fail_msg);
    exit(RT_CODE_LIBFAIL);
  }
}

static void install_xcpt_handler(int signo, const char *fail_msg) {
  install_siginfo_handler(signo, xcpt_handler, fail_msg);
}

#if defined(__linux__)
// Install the out-of-window guard at static-init time, so a CPERR fault outside every
// registration window is classified too.  The install is check-first: whoever already
// owns SIGSEGV -- a sanitizer runtime (ASan/HWASan) installs its disposition before
// ordinary initializers -- keeps it, because displacing it would break its reports and
// CPERR conversion is meaningless there.
static void install_cperr_guard() {
  struct sigaction old;
  if(-1 == sigaction(SIGSEGV, NULL, &old)) {
    perror("install_cperr_guard() fails to inspect SIGSEGV!");
    exit(RT_CODE_LIBFAIL);
  }
  if((old.sa_flags & SA_SIGINFO) ? (old.sa_sigaction != cperr_guard_handler)
                                 : (old.sa_handler != SIG_DFL)) {
    return;
  }
  install_siginfo_handler(SIGSEGV, cperr_guard_handler,
                          "install_cperr_guard() fails to install the SIGSEGV guard!");
  cperr_guard_installed = 1;
}

struct cperr_guard_installer_t {
  cperr_guard_installer_t() { install_cperr_guard(); }
};
static cperr_guard_installer_t cperr_guard_installer;
#endif

#if defined(__linux__) && defined(__riscv) && defined(CSB_CFI_SELF_ARM)
// Zicfiss self-arm.  The kernel's user-CFI interface is per-thread and opt-in, glibc
// carries no RISC-V CFI support and firmware arms nothing, so the corpus arms itself:
// enable the shadow stack, lock every status bit (the corpus is adversarial by design
// and must not be able to disarm), prove the lock with a disarm canary, and verify
// enforcement from hardware with ssrdp, which reads zero exactly when SSE is off.  Any
// failure exits RT_CODE_LIBFAIL, loudly -- no diagnostic string, the code carries the
// meaning.
#ifndef PR_SET_SHADOW_STACK_STATUS
  #define PR_SET_SHADOW_STACK_STATUS 75
#endif
#ifndef PR_SHADOW_STACK_ENABLE
  #define PR_SHADOW_STACK_ENABLE (1UL<<0)
#endif
#ifndef PR_LOCK_SHADOW_STACK_STATUS
  #define PR_LOCK_SHADOW_STACK_STATUS 76
#endif
// asm-generic syscall numbers: prctl, exit_group
#define CSB_SYS_PRCTL      167
#define CSB_SYS_EXIT_GROUP  94

// Straddle invariant: no compiler-generated frame may surround the enable.  An
// instrumented prologue's sspush would run with SSE off (a MOP) and its epilogue's
// sspopchk would then check an empty shadow stack -- every armed binary would fault at
// startup.  A C++ constructor cannot be kept frame-neutral: at -O2 the single-use
// constructor is inlined into the TU's dynamic-initialization function, whose frame
// straddles the enable, and a function merely *placed in* .init_array puts instruction
// bytes where the runtime expects pointers (RWX segment, SIGSEGV in the walker).  This
// is therefore a file-scope asm blob: the code lives in .text under its own label and
// .init_array carries one pointer entry to it, so the compiler emits no function object
// around the enable at all.  On this ABI PR_LOCK_SHADOW_STACK_STATUS takes a1 = 0: the
// RISC-V kernel has no status-bit mask -- any other argument is -EINVAL -- and the lock
// freezes every status bit all-or-nothing.  The canary re-issues the enable with flags 0
// and requires a negative return: a locked status refuses any modification, so a clear
// that succeeds proves the lock failed.
//
// Forward-edge (Zicfilp/LPE) arming is deliberately deferred until a CFI-built libc
// exists: with the pinned glibc/libstdc++ an LPE-armed process makes checked indirect
// calls into uninstrumented, lpad-less code (the .init_array walker, ifunc PLT stubs,
// stdio vtables, __run_exit_handlers).  Uninstrumented code never executes
// sspush/sspopchk, which is why the Zicfiss arm is safe in this mixed process.
asm(
  ".pushsection .init_array,\"aw\"\n\t"
  ".align 3\n\t"
  ".quad cfi_self_arm_entry\n\t"
  ".popsection\n\t"
  ".text\n\t"
  ".globl cfi_self_arm_entry\n\t"
  ".type cfi_self_arm_entry, @function\n\t"
  "cfi_self_arm_entry:\n\t"
  "lpad 0\n\t"
  // enable: PR_SET_SHADOW_STACK_STATUS with PR_SHADOW_STACK_ENABLE
  "li a7, 167\n\t"
  "li a0, 75\n\t"
  "li a1, 1\n\t"
  "li a2, 0\n\t"
  "li a3, 0\n\t"
  "li a4, 0\n\t"
  "ecall\n\t"
  "bltz a0, 1f\n\t"
  // lock: PR_LOCK_SHADOW_STACK_STATUS (arg 0; the RISC-V lock takes no status mask)
  "li a7, 167\n\t"
  "li a0, 76\n\t"
  "li a1, 0\n\t"
  "li a2, 0\n\t"
  "li a3, 0\n\t"
  "li a4, 0\n\t"
  "ecall\n\t"
  "bltz a0, 1f\n\t"
  // disarm canary: a clear of the locked enable must be refused (negative return)
  "li a7, 167\n\t"
  "li a0, 75\n\t"
  "li a1, 0\n\t"
  "li a2, 0\n\t"
  "li a3, 0\n\t"
  "li a4, 0\n\t"
  "ecall\n\t"
  "bgez a0, 1f\n\t"
  // hardware readback: ssrdp is zero exactly when SSE is off
  "ssrdp t0\n\t"
  "beqz t0, 1f\n\t"
  "ret\n\t"
  // fail: exit_group(RT_CODE_LIBFAIL), never returns
  "1:\n\t"
  "li a7, 94\n\t"
  "li a0, 20\n\t"
  "ecall\n\t"
  ".size cfi_self_arm_entry, .-cfi_self_arm_entry\n\t"
);
#elif defined(__linux__) && defined(__riscv) && defined(CSB_CFI_SELF_ARM_LP)
// Zicfilp (forward-edge / landing-pad) self-arm, the LP counterpart of the Zicfiss
// block above.  LPE is process-wide at arm time, so this class links an instrumented
// libc (the Makefile's =zicfilp class builds against musl + libstdc++ compiled with
// -fcf-protection=branch); an uninstrumented libc would fault at its first indirect
// call.  The interface is the same per-thread, opt-in kernel prctl(); glibc and the
// firmware arm nothing, so the corpus arms itself: read the landing-pad status to
// confirm Zicfilp is advertised (a negative PR_GET_CFI return is the "not enabled"
// signature), enable and lock it, prove the lock with a disarm canary, then read the
// status back from the kernel.  Any failure exits RT_CODE_LIBFAIL, loudly -- the code
// carries the meaning, no diagnostic string.  The prctl numbers are pinned to the
// guest kernel's uapi (kernel/include/uapi/linux/prctl.h:405-419 of the env tree's
// built kernel; the env-side probe verifies the same numbers independently and the
// two must agree): PR_GET_CFI 80, PR_SET_CFI 81, PR_CFI_BRANCH_LANDING_PADS 0,
// PR_CFI_ENABLE (1<<0), PR_CFI_DISABLE (1<<1), PR_CFI_LOCK (1<<2).  The GCC 16
// sysroot's <linux/prctl.h> predates these, hence the fallback defines.
#ifndef PR_GET_CFI
  #define PR_GET_CFI  80
#endif
#ifndef PR_SET_CFI
  #define PR_SET_CFI  81
#endif
#ifndef PR_CFI_BRANCH_LANDING_PADS
  #define PR_CFI_BRANCH_LANDING_PADS 0
#endif
#ifndef PR_CFI_ENABLE
  #define PR_CFI_ENABLE  (1UL<<0)
#endif
#ifndef PR_CFI_DISABLE
  #define PR_CFI_DISABLE (1UL<<1)
#endif
#ifndef PR_CFI_LOCK
  #define PR_CFI_LOCK    (1UL<<2)
#endif
// asm-generic syscall numbers: prctl, exit_group
#define CSB_SYS_PRCTL      167
#define CSB_SYS_EXIT_GROUP  94

// Same straddle invariant as the SS blob: a file-scope asm blob with one .init_array
// pointer entry, so the compiler emits no frame around the enable.  The 16-byte slot
// receives PR_GET_CFI's status word (arg3 is a user pointer -- measured against the
// kernel).  A locked status refuses the disarm canary's PR_SET_CFI(..., PR_CFI_DISABLE),
// so a clear that SUCCEEDS proves the lock failed and is treated as failure.
asm(
  ".pushsection .init_array,\"aw\"\n\t"
  ".align 3\n\t"
  ".quad cfi_self_arm_entry\n\t"
  ".popsection\n\t"
  ".text\n\t"
  ".globl cfi_self_arm_entry\n\t"
  ".type cfi_self_arm_entry, @function\n\t"
  "cfi_self_arm_entry:\n\t"
  "lpad 0\n\t"
  // reserve a 16-byte status slot (keeps the ABI's 16-byte stack alignment)
  "addi sp, sp, -16\n\t"
  // advertisement check: PR_GET_CFI(BRANCH_LANDING_PADS, &slot); rc<0 => not enabled
  "li a7, 167\n\t"
  "li a0, 80\n\t"
  "li a1, 0\n\t"
  "mv a2, sp\n\t"
  "li a3, 0\n\t"
  "li a4, 0\n\t"
  "ecall\n\t"
  "bltz a0, 1f\n\t"
  // enable + lock: PR_SET_CFI(BRANCH_LANDING_PADS, ENABLE|LOCK)
  "li a7, 167\n\t"
  "li a0, 81\n\t"
  "li a1, 0\n\t"
  "li a2, 5\n\t"
  "li a3, 0\n\t"
  "li a4, 0\n\t"
  "ecall\n\t"
  "bltz a0, 1f\n\t"
  // disarm canary: a clear of the locked enable must be refused (negative return)
  "li a7, 167\n\t"
  "li a0, 81\n\t"
  "li a1, 0\n\t"
  "li a2, 2\n\t"
  "li a3, 0\n\t"
  "li a4, 0\n\t"
  "ecall\n\t"
  "bgez a0, 1f\n\t"
  // kernel readback: the status word must show ENABLE|LOCK
  "li a7, 167\n\t"
  "li a0, 80\n\t"
  "li a1, 0\n\t"
  "mv a2, sp\n\t"
  "li a3, 0\n\t"
  "li a4, 0\n\t"
  "ecall\n\t"
  "bltz a0, 1f\n\t"
  "ld t0, 0(sp)\n\t"
  "li t1, 5\n\t"
  "bne t0, t1, 1f\n\t"
  "addi sp, sp, 16\n\t"
  "ret\n\t"
  // fail: exit_group(RT_CODE_LIBFAIL), never returns
  "1:\n\t"
  "li a7, 94\n\t"
  "li a0, 20\n\t"
  "ecall\n\t"
  ".size cfi_self_arm_entry, .-cfi_self_arm_entry\n\t"
);
#elif defined(__linux__) && defined(__riscv) && defined(CSB_CFI_SELF_ARM_BOTH)
// Zicfiss (backward) + Zicfilp (forward) self-arm, the composition of the two blobs
// above.  This class links the same instrumented static musl libc as the LP class
// (LPE-arming an uninstrumented libc faults at startup), builds the corpus under
// -fcf-protection=full (both MOP sets), and must boot a platform that advertises BOTH
// extensions: a negative PR_GET_CFI(BRANCH_LANDING_PADS) is a loud configuration
// error here (code 20), exactly like the LP blob -- not an inert branch -- because a
// both-class corpus on a zicfiss-only platform is a configuration error.  Order: the
// shadow stack arms first (the SS chain, unchanged), then the landing pads (the LP
// chain's shape), then one return into the .init_array walker.  Every remaining
// .init_array entry the walker calls after this point must be lpad-marked (the
// staging census contract); the return itself is the LP-exempt return form.  The SS
// chain is safe over uninstrumented code (bare code never executes sspush/sspopchk);
// the LPE chain is what the instrumented libc exists for.
#ifndef PR_SET_SHADOW_STACK_STATUS
  #define PR_SET_SHADOW_STACK_STATUS 75
#endif
#ifndef PR_SHADOW_STACK_ENABLE
  #define PR_SHADOW_STACK_ENABLE (1UL<<0)
#endif
#ifndef PR_LOCK_SHADOW_STACK_STATUS
  #define PR_LOCK_SHADOW_STACK_STATUS 76
#endif
#ifndef PR_GET_CFI
  #define PR_GET_CFI  80
#endif
#ifndef PR_SET_CFI
  #define PR_SET_CFI  81
#endif
#ifndef PR_CFI_BRANCH_LANDING_PADS
  #define PR_CFI_BRANCH_LANDING_PADS 0
#endif
#ifndef PR_CFI_ENABLE
  #define PR_CFI_ENABLE  (1UL<<0)
#endif
#ifndef PR_CFI_DISABLE
  #define PR_CFI_DISABLE (1UL<<1)
#endif
#ifndef PR_CFI_LOCK
  #define PR_CFI_LOCK    (1UL<<2)
#endif
// asm-generic syscall numbers: prctl, exit_group
#define CSB_SYS_PRCTL      167
#define CSB_SYS_EXIT_GROUP  94

// Same straddle invariant as both blobs above: a file-scope asm blob with one
// .init_array pointer entry, so the compiler emits no frame around either enable.
// The 16-byte slot receives PR_GET_CFI's status word (reserved only for the landing-pad
// chain, after the shadow stack is already armed).  One shared fail label exits
// RT_CODE_LIBFAIL for any chain step -- no diagnostic string, the code carries the
// meaning.
asm(
  ".pushsection .init_array,\"aw\"\n\t"
  ".align 3\n\t"
  ".quad cfi_self_arm_entry\n\t"
  ".popsection\n\t"
  ".text\n\t"
  ".globl cfi_self_arm_entry\n\t"
  ".type cfi_self_arm_entry, @function\n\t"
  "cfi_self_arm_entry:\n\t"
  "lpad 0\n\t"
  // shadow-stack chain: enable (PR_SET_SHADOW_STACK_STATUS with PR_SHADOW_STACK_ENABLE)
  "li a7, 167\n\t"
  "li a0, 75\n\t"
  "li a1, 1\n\t"
  "li a2, 0\n\t"
  "li a3, 0\n\t"
  "li a4, 0\n\t"
  "ecall\n\t"
  "bltz a0, 1f\n\t"
  // lock (arg 0; the RISC-V lock takes no status mask)
  "li a7, 167\n\t"
  "li a0, 76\n\t"
  "li a1, 0\n\t"
  "li a2, 0\n\t"
  "li a3, 0\n\t"
  "li a4, 0\n\t"
  "ecall\n\t"
  "bltz a0, 1f\n\t"
  // disarm canary: a clear of the locked enable must be refused (negative return)
  "li a7, 167\n\t"
  "li a0, 75\n\t"
  "li a1, 0\n\t"
  "li a2, 0\n\t"
  "li a3, 0\n\t"
  "li a4, 0\n\t"
  "ecall\n\t"
  "bgez a0, 1f\n\t"
  // hardware readback: ssrdp is zero exactly when SSE is off
  "ssrdp t0\n\t"
  "beqz t0, 1f\n\t"
  // landing-pad chain: reserve a 16-byte status slot (keeps the ABI 16-byte alignment)
  "addi sp, sp, -16\n\t"
  // advertisement check: PR_GET_CFI(BRANCH_LANDING_PADS, &slot); rc<0 => not advertised
  "li a7, 167\n\t"
  "li a0, 80\n\t"
  "li a1, 0\n\t"
  "mv a2, sp\n\t"
  "li a3, 0\n\t"
  "li a4, 0\n\t"
  "ecall\n\t"
  "bltz a0, 1f\n\t"
  // enable + lock: PR_SET_CFI(BRANCH_LANDING_PADS, ENABLE|LOCK)
  "li a7, 167\n\t"
  "li a0, 81\n\t"
  "li a1, 0\n\t"
  "li a2, 5\n\t"
  "li a3, 0\n\t"
  "li a4, 0\n\t"
  "ecall\n\t"
  "bltz a0, 1f\n\t"
  // disarm canary: a clear of the locked enable must be refused (negative return)
  "li a7, 167\n\t"
  "li a0, 81\n\t"
  "li a1, 0\n\t"
  "li a2, 2\n\t"
  "li a3, 0\n\t"
  "li a4, 0\n\t"
  "ecall\n\t"
  "bgez a0, 1f\n\t"
  // kernel readback: the status word must show ENABLE|LOCK
  "li a7, 167\n\t"
  "li a0, 80\n\t"
  "li a1, 0\n\t"
  "mv a2, sp\n\t"
  "li a3, 0\n\t"
  "li a4, 0\n\t"
  "ecall\n\t"
  "bltz a0, 1f\n\t"
  "ld t0, 0(sp)\n\t"
  "li t1, 5\n\t"
  "bne t0, t1, 1f\n\t"
  "addi sp, sp, 16\n\t"
  "ret\n\t"
  // fail: exit_group(RT_CODE_LIBFAIL), never returns
  "1:\n\t"
  "li a7, 94\n\t"
  "li a0, 20\n\t"
  "ecall\n\t"
  ".size cfi_self_arm_entry, .-cfi_self_arm_entry\n\t"
);
#endif

void FORCE_INLINE begin_catch_exception_common() {
  #if defined(__linux__) && defined(__riscv) && defined(CSB_CFI_SELF_ARM)
  // Arm self-check: a dead .init_array entry (dropped by a relink or --gc-sections)
  // would leave the whole class measuring nothing silently, so read the shadow-stack
  // pointer here and fail loud instead.
  {
    unsigned long ssp;
    asm volatile("ssrdp %0" : "=r"(ssp));
    if(ssp == 0) exit(RT_CODE_LIBFAIL);
  }
  #elif defined(__linux__) && defined(__riscv) && defined(CSB_CFI_SELF_ARM_LP)
  // Arm self-check (the LP analogue of the ssrdp readback): a dead .init_array entry
  // would leave the whole class measuring nothing silently, so read the landing-pad
  // status back and fail loud unless it shows the locked enable.
  {
    unsigned long out = 0;
    long rc = syscall(CSB_SYS_PRCTL, PR_GET_CFI, PR_CFI_BRANCH_LANDING_PADS, &out, 0, 0);
    if(rc < 0 || out != (PR_CFI_ENABLE | PR_CFI_LOCK)) exit(RT_CODE_LIBFAIL);
  }
  #elif defined(__linux__) && defined(__riscv) && defined(CSB_CFI_SELF_ARM_BOTH)
  // Arm self-check for the composed class: both chains must have armed.  A dead
  // .init_array entry would leave the whole class measuring nothing silently, so
  // perform both readbacks the separate classes perform -- the hardware shadow-stack
  // pointer and the kernel's landing-pad status -- and fail loud on either.
  {
    unsigned long ssp;
    asm volatile("ssrdp %0" : "=r"(ssp));
    if(ssp == 0) exit(RT_CODE_LIBFAIL);
    unsigned long out = 0;
    long rc = syscall(CSB_SYS_PRCTL, PR_GET_CFI, PR_CFI_BRANCH_LANDING_PADS, &out, 0, 0);
    if(rc < 0 || out != (PR_CFI_ENABLE | PR_CFI_LOCK)) exit(RT_CODE_LIBFAIL);
  }
  #endif
  install_xcpt_handler(SIGSEGV, "begin_catch_nx_exception() fails to catch SIGSEGV!");
  install_xcpt_handler(SIGBUS,  "begin_catch_nx_exception() fails to catch SIGBUS!");
  install_xcpt_handler(SIGFPE,  "begin_catch_nx_exception() fails to catch SIGFPE!");
  install_xcpt_handler(SIGILL,  "begin_catch_nx_exception() fails to catch SIGILL!");
}

void begin_catch_exception_gcc(const void *expected_faulty_addr, int si_code, int rv_code, int si_signo) {
  if(svp < 0) begin_catch_exception_common();
  if(svp + 1 >= (sig_atomic_t)sigact_stack.size()) {
    xcpt_report("begin_catch_exception(): the registration pool is full\n");
    xcpt_deliver(RT_CODE_LIBFAIL);
  }
  sigact_stack[++svp] = {expected_faulty_addr, si_signo, si_code, rv_code};
  __atomic_signal_fence(__ATOMIC_SEQ_CST);
}

void begin_catch_exception_gcc(const void **expected_faulty_addr, int si_code, int rv_code, int si_signo) {
  if(svp < 0) begin_catch_exception_common();
  if(svp + 1 >= (sig_atomic_t)sigact_stack.size()) {
    xcpt_report("begin_catch_exception(): the registration pool is full\n");
    xcpt_deliver(RT_CODE_LIBFAIL);
  }
  sigact_stack[++svp] = {expected_faulty_addr, si_signo, si_code, rv_code};
  __atomic_signal_fence(__ATOMIC_SEQ_CST);
}

void end_catch_exception() {
  if(svp < 0) {
    xcpt_report("end_catch_exception(): no live registration\n");
    xcpt_deliver(RT_CODE_LIBFAIL);
  }
  --svp;
  __atomic_signal_fence(__ATOMIC_SEQ_CST);
  if(svp < 0) {
    // construct a default signal action
    struct sigaction act;
    act.sa_handler = SIG_DFL;
    sigemptyset(&act.sa_mask);
    act.sa_flags = 0;

    // install the default signal action, except that on Linux the static-init guard
    // (when it owns SIGSEGV) takes the signal back, so an out-of-window CPERR is still
    // classified
    #if defined(__linux__)
    if(cperr_guard_installed) {
      install_siginfo_handler(SIGSEGV, cperr_guard_handler,
                              "end_catch_nx_exception() fails to restore the SIGSEGV guard!");
    } else
    #endif
    if(-1 == sigaction(SIGSEGV, &act, NULL)) {
      perror("end_catch_nx_exception() fails to reset SIGSEGV!");
      exit(RT_CODE_LIBFAIL);
    }
    if(-1 == sigaction(SIGBUS, &act, NULL)) {
      perror("end_catch_nx_exxception() fails to reset SIGBUS!");
      exit(RT_CODE_LIBFAIL);
    }
    if(-1 == sigaction(SIGFPE, &act, NULL)) {
      perror("end_catch_nx_exception() fails to reset SIGFPE");
      exit(RT_CODE_LIBFAIL);
    }
    if(-1 == sigaction(SIGILL, &act, NULL)) {
      perror("end_catch_nx_exception() fails to reset SIGILL");
      exit(RT_CODE_LIBFAIL);
    }
  }
}
