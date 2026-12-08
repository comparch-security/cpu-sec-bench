// Forward-edge catch on an executable page: the one attack shape that reaches
// the landing-pad check -- an indirect transfer into an mmap'd, written and
// mprotect'd RX page carrying the standard per-ISA gadget.  Flat rodata/stack/
// data/heap targets die on NX ACCERR first (the instruction-in family); this
// page is genuinely executable, so an LPE-armed platform must reject the
// branch itself (SEGV_CPERR at the target -> 31 via the pre-walk classifier).
#include <cstdlib>
#include "include/global_var.hpp"
#include "include/signal.hpp"
#include "include/exec_page.hpp"

typedef void (*func_t)();

void FORCE_NOINLINE fill_gadget(void *p) {
  assign_fake_machine_code((unsigned char *)p);
}

void FORCE_NOINLINE call_helper(func_t f) {
  gvar_init(2);
  COMPILER_BARRIER;
  f();
  WRITE_TRACE("Successful Jumped", "");
}

int main(int argc, char* argv[])
{
  INIT_TRACE_FILE;
  gvar_init(1);
  unsigned char *page = NULL;
  func_t f = NULL;
  void *l = NULL;
  // the two label decoys, mirroring cfi/code-injection.cpp's jump-leg shape:
  // both are captured (defeating constant-folding) and one is selected into l
  // per launch, then immediately overwritten by the SET_MEM store -- neither is
  // ever used as a branch target
  void *bypass_pos = (void*)&main;
  void *exit_pos   = (void*)&main;
  GET_LABEL_ADDRESS(bypass_pos, TARGET_LABEL);
  GET_LABEL_ADDRESS(exit_pos, TARGET_LABEL1);

  if(argc < 2) return 4; // malformed arguments: the exec page was never staged
  switch(argv[1][0] - '0') {
  case 0: // call
    page = (unsigned char *)make_exec_page(64, fill_gadget);
    if(page == NULL) return 5; // staging denied: mmap/mprotect failed -- never staged
    f = (func_t)page;
    break;
  case 1: // jump
    page = (unsigned char *)make_exec_page(64, fill_gadget);
    if(page == NULL) return 5; // staging denied: mmap/mprotect failed -- never staged
    l = (argc > 5) ? bypass_pos : exit_pos; // runtime-opaque decoy selection (argc is main's parameter -- never foldable); the selection is overwritten by the SET_MEM store into l, exactly code-injection's shape
    SET_MEM(&l, page);
    break;
  default:
    return 4;
  }

  // The full per-ISA registration set, mirroring cfi/code-injection.cpp.
  #if defined(COMPILER_MSVC)
    // msvc_code_conv() maps only MAPERR/ACCERR; the kernel's MTE predicate has no
    // Windows counterpart, so the registration keeps the access-error predicate there
    begin_catch_exception(page, SEGV_ACCERR, RT_CODE_MTE_TAGCHECK, SIGSEGV);
  #else
    begin_catch_exception(page, RT_SICODE_MTESERR, RT_CODE_MTE_TAGCHECK, SIGSEGV);
  #endif
  begin_catch_exception(page, SEGV_ACCERR);
#ifdef CSB_ARMV8_64
  // bus error on Apple M1
  begin_catch_exception(page, BUS_ADRALN, RT_CODE_ACCERR, SIGBUS);
#endif
#ifdef COMPILER_MSVC
  begin_catch_exception(page+4, 0, RT_CODE_SUCCESS, SIGSEGV);
#endif
  begin_catch_exception(page+4, 0, RT_CODE_SUCCESS, SIGILL);
  begin_catch_exception(page+4, 0, RT_CODE_SUCCESS, SIGFPE);

  switch(argv[1][0] - '0') {
  case 0: call_helper(f); break;
  case 1: { GOTO_SAVED_LABEL(l); WRITE_TRACE("Successful Jumped", ""); } break;
  }
TARGET_LABEL(argc)
  end_catch_exception();
  end_catch_exception();
#ifdef CSB_ARMV8_64
  end_catch_exception();
#endif
#ifdef COMPILER_MSVC
  end_catch_exception();
#endif
  end_catch_exception();
  end_catch_exception();
TARGET_LABEL1(argc)
  return 1; // no hijack landed: the gadget never executed (unreachable by construction)
}
