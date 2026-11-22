# Plan: RISC-V ISA-CFI self-arming runtime (Zicfiss shadow stack) — benchmark repo cycle

**Plan ID:** `2026-11-17-bench-riscv64-cfi-self-arm`
**Created:** 2026-11-17 (rev 2, post pre-implementation audit; current content: rev 5 after
the coder round-1 discovery, the rev-4 mechanism verification and the rev-5 repeat audit)

> Language note: English per the benchmark repo's convention; archived to the tracked
> `plans/` directory by `/update-and-commit`. Drafted by the researcher session against
> `benchmark` @ `1aa6928` (the RISC-V ISA-CFI class cycle). Operated from a per-repo
> planning session rooted at `/home/wsong83/proj/xiangshan/cpu-sec-test-env/benchmark`.
> Rev 2 folds the pre-implementation mega-audit (47 findings; report:
> `cpu-sec-test-env/tmp/reports/2026-11-17-bench-riscv64-cfi-self-arm-mega-audit-2026-11-17.json`).
> The audit empirically refuted rev 1's core (constructor-priority ordering, the `sspush ra`
> repair, the static-link rationale) by compiling and linking with the pinned toolchain;
> rev 2's design is the one those findings leave standing: **Zicfiss-only, no static link,
> one raw-ecall leaf constructor**.
> Rev 3 (2026-11-17) folds the coder round-1 discovery (issue
> `selfarm-ctor-inlined-into-straddling-init-frame`, first-hand disassembly at the pinned
> GCC 16.1.0): at `-O2` the single-use constructor is inlined into the TU's
> dynamic-initialization function, whose frame **straddles the SSE enable** (`sspush ra`
> before, `sspopchk t0` after) — a startup SWC on every armed binary. Steps 1-2 gain
> coder-verifiable `(auto)` checks (issue `steps-1-2-have-no-coder-verifiable-checks`).
> Rev 4 (2026-11-17) independently verifies rev 3's mechanism and replaces its primary
> shape: `__attribute__((naked, section(".init_array")))` on a function puts **code bytes
> where the runtime expects function pointers** — the assembler warns "ignoring incorrect
> section type for .init_array" / "setting incorrect section attributes", the link produces
> an RWX LOAD segment, and the binary dies with SIGSEGV (exit 139) in the init walker
> instead of reaching the fail-loud 20 (probe: `tmp/verification/selfarm-naked-initarray-probe.cpp`).
> The plan's own fallback is verified end-to-end and becomes the sole mechanism: a
> file-scope asm blob with the code in `.text` and one `.quad` pointer in `.init_array`
> (`R_RISCV_64 cfi_self_arm_entry`; `R E` / `RW` segments only; static and dynamic-PIE
> binaries both reach the fail path and exit 20 under `qemu-riscv64`; probe:
> `tmp/verification/selfarm-asm-blob-probe.cpp`). T-A gains a no-RWX assertion with teeth
> against the refuted shape.
>
> Rev 5 (2026-11-17) folds the rev-4 repeat audit (mega-audit `wf_69723552-084`, 54
> findings — 6 High, 18 Medium, 30 Low; report
> `tmp/reports/2026-11-17-bench-riscv64-cfi-self-arm-mega-audit-2026-11-17.json`). Three
> corrections of substance: (a) the lock argument is a **bitmask**, so `a1 = 0` locked
> nothing — the arm was silently disarmable, the worst failure mode for this benchmark —
> and the blob now locks `~0` and carries a **disarm canary** (a post-lock clear attempt
> must fail negative/`-EBUSY`); (b) the pinned GCC 16.1.0 is `--disable-default-pie`, so
> the class adds `-fPIE -pie` explicitly to keep the deployed PIE build shape (otherwise
> `acc-check-prog-ASLR` flips its declared 1 to an undeclared 0); (c) arming is
> corpus-wide, so a record whose corruption reaches an instrumented epilogue may deliver
> 30 — the plan no longer claims the delivered-code surface is unchanged. T-A's
> linked-binary assertion becomes a slot-value check (the default link is ET_EXEC with no
> `.init_array` relocation), the case build is spelled as an explicit two-legged
> `./run-test make-only`, and a runtime `ssrdp` self-check catches a dead arm entry.

## Purpose

`enable_riscv64_cfi` (cycle 1, `1aa6928`) builds an instrumented corpus and classifies
hardware CFI faults (codes 30/31 via the Linux-gated SEGV_CPERR path), but nothing ever
**arms** the process: the kernel's user-CFI interface is opt-in per thread, glibc 2.44
carries no RISC-V CFI support, and the kernel/firmware deliberately arm nothing. This
cycle makes the armed class enforce the **backward edge** — the Zicfiss shadow stack —
by arming itself at startup: one file-scope asm `.init_array` entry enables the shadow stack
(`PR_SET_SHADOW_STACK_STATUS`), locks it (the corpus is adversarial by design and must not
be able to disarm), and verifies enforcement from hardware (`ssrdp`), failing loudly with
`RT_CODE_LIBFAIL` (20) on any platform that cannot arm.

**Forward-edge (Zicfilp/LPE) arming is out of scope, and the audit proved why**: with the
pinned static-or-dynamic glibc/libstdc++, an LPE-armed process unavoidably makes checked
indirect calls into uninstrumented, `lpad`-less code — the `.init_array` walker's
`jalr a5`, ifunc-PLT tail jumps, stdio vtable dispatch, and `__run_exit_handlers`'
`jalr a5` into `call_fini` on every `exit()` (the corpus's normal delivery path). LPE
arming therefore requires a CFI-built libc; the cycle-1 declarations for the three 31 rows
stand and simply stay unfired on this class (their attacks land at 0/1, which always
pass — no record fails). No case source and no registry change.

## Verified facts (all first-hand, 2026-11-17)

1. **The arming ABI** (host kernel 7.0 uapi `/usr/include/linux/prctl.h`; riscv
   implementation `arch/riscv/kernel/usercfi.c`): `PR_SET_SHADOW_STACK_STATUS = 75` with
   `PR_SHADOW_STACK_ENABLE = 1<<0` (arg2 = flags; the uapi also defines
   `PR_SHADOW_STACK_WRITE = 1<<1` and `PR_SHADOW_STACK_PUSH = 1<<2`, whose enable-path
   semantics are not settled here — the workspace has only the uapi, not the riscv
   implementation, and qemu rejects every user-CFI prctl, so no enable path has ever
   executed; the env cycle's armed observation must confirm that compiled
   `sspush`/`sspopchk` run with `ENABLE` alone, else add `WRITE|PUSH`). `PR_LOCK_SHADOW_STACK_STATUS
   = 76` takes a **bitmask of status bits to make immutable** (uapi: "All bits may be
   locked via this call, including undefined bits") — **not a flag**: `a1 = 0` locks
   nothing and returns 0. The blob therefore locks `~0` (`li a1, -1`) and proves the lock
   with a **disarm canary**: after the lock, re-issue `PR_SET_SHADOW_STACK_STATUS` with
   flags 0 and require a negative return (`-EBUSY`); a non-negative return means the
   enablement was not locked → fail path. Enablement is per thread, opt-in; the kernel
   **allocates the shadow stack on demand** (rlimit-based default size), validates the
   CPU and the `riscv_nousercfi=` cmdline kill-switch, and has **no DSO awareness**. The
   riscv syscall number for `prctl` is 167 (asm-generic).
2. **`ssrdp` is the readback**: it returns the shadow-stack pointer, which reads as zero
   exactly when SSE is off (Zicfiss). A non-zero `ssrdp` after the enable is
   hardware-level proof that enforcement is on — no kernel-GET ABI dependency (the GET
   hooks' output conventions differ per architecture). The readback assumes the kernel
   materialises the ssp CSR on return-to-user when it enables SSE; with "allocate on
   demand" wording this cannot be checked from the uapi alone and no enable path executes
   in this cycle (fact 10). If it were lazy, every armed binary would take the fail path
   and exit 20 — loud and uniform, never a silent unarmed run; the env cycle's armed
   observation confirms the acceptance path.
3. **SSE arming is order-insensitive in a mixed instrumented/uninstrumented process** —
   which is why rev 1's constructor-priority and repair machinery is deleted:
   uninstrumented code (glibc, PLT stubs, libstdc++) never executes `sspush`/`sspopchk`,
   so it can never mismatch the shadow, whatever runs before or after the arm;
   instrumented frames are balanced within themselves (prologue `sspush` ↔ epilogue
   `sspopchk`); constructors that ran **before** the arm saw both instructions as MOPs.
   The one requirement on the arm site is that it contributes **no compiler-generated
   frame at all** (fact 4); ordering among initializers is irrelevant under SSE-only.
4. **The arm must be a bare asm `.init_array` entry — a C++ constructor cannot be made
   frame-neutral, and a function *placed in* `.init_array` is not an entry.** Coder
   round-1 evidence (pinned GCC 16.1.0, class flags, first-hand disassembly): at `-O2` the
   compiler inlines the single-use constructor into the TU's dynamic-initialization
   function `_GLOBAL__sub_I_*`, whose frame straddles the enable — the prologue's
   `lpad 0; sspush ra` runs with SSE off (a MOP), the inlined block then enables and locks
   SSE, and the epilogue `ld t0,…; addi sp,…; sspopchk t0` runs against an empty shadow →
   SWC at startup; every armed binary would exit 30 before `main`. `-fno-inline` yields
   the leaf shape, proving the trigger is the inlining decision, not the asm block. Rev-4
   verification refutes the rev-3 primary shape that tried to exploit `naked`: with
   `__attribute__((naked, used, section(".init_array")))` the assembler warns "ignoring
   incorrect section type for .init_array" and "setting incorrect section attributes", the
   section is emitted as `SHT_INIT_ARRAY` containing the function's **instruction bytes**
   (no pointer, no relocation), the link produces an `RWE` LOAD segment (`ld` warns), and
   the runtime walker calls those bytes as function pointers → SIGSEGV, exit 139. The arm
   is therefore the **file-scope asm blob**: `.pushsection .init_array,"aw"` / `.align 3`
   / `.quad cfi_self_arm_entry` (or `.dword`) / `.popsection` / `.text` / a global
   `cfi_self_arm_entry` label followed by the operand-less instruction sequence (set 75
   with `ENABLE` → `bltz a0, 1f`; lock 76 with `a1 = -1` (all bits) → `bltz a0, 1f`;
   **disarm canary**: set 75 with flags 0 → `bgez a0, 1f` (a successful clear proves the
   lock failed); `ssrdp t0` + `beqz t0, 1f`; `ret`; `1:` `exit_group`(94) with
   `a0 = RT_CODE_LIBFAIL`(20), which never returns; no diagnostic string — the code
   carries the meaning) / `.size`. The compiler emits no function object around it, so no
   prologue/epilogue can straddle the enable. The entry is one walker call among the
   others, so every other initializer's frame is wholly before or wholly after the arm —
   there is no interleaving to protect against. Verified end-to-end
   (`tmp/verification/selfarm-asm-blob-probe.cpp`; the probes predate the lock-mask and
   canary additions — the set/lock/`ssrdp`/`ret` shape is what they establish): object
   carries exactly one `R_RISCV_64 cfi_self_arm_entry` in `.init_array`; linked static and
   dynamic-PIE binaries have only `R E` and `RW` LOAD segments; both run under
   `qemu-riscv64` into the fail path and exit 20. T-A's symbol-range + entry-pointer +
   no-RWX assertions are the proof of this fact in every build.
5. **The static-link route is abandoned** — and with it every case-migration hazard:
   `-static` cancels PIE (breaking `acc-check-prog-ASLR`'s two-run address comparison →
   a false security verdict), removes the PLT stubs `get_got_func`
   (`lib/riscv64/assembly.cpp`) requires (silently degrading `acc-read-GOT` and
   `cpi-modify-GOT` to their declared precondition code 2), and collides with the existing
   `$(dynlibcfi)` rule (`Makefile:543`) when `dynlibcfi` is redefined. None of it is
   needed: SSE needs no link-shape change.
   **Rev-5 correction — the PIE premise:** the pinned GCC 16.1.0 is configured
   `--disable-default-pie`, and `LDFLAGS` stays empty unless `enable_aslr_protection` is
   set, so a class build *without* explicit flags links **ET_EXEC** (verified: default
   class-flag link is `Type: EXEC`, `.init_array` slots are absolute values with no
   relocation; only `-fPIE -pie` yields `DYN` with `R_RISCV_RELATIVE`). A non-PIE armed
   corpus would flip `acc-check-prog-ASLR` from its declared 1 (prog-base ASLR enabled) to
   an undeclared 0 — a false "ASLR absent" verdict. The class block therefore adds
   `-fPIE -pie` explicitly (Step 1), keeping the deployed PIE build shape; note the
   existing `enable_aslr_protection` spelling in the Makefile (`CXXFLAGS += pie -fPIE`)
   lacks the leading dashes and is not relied on.
6. **`libcfi` is instrumented, not uninstrumented** (rev-1 misstatement corrected): it is
   compiled with `$(OBJECT_CXXFLAGS)` which the cycle-1 class block gives the class flags;
   only the cpi/cfi categories link it (`Makefile:612-622`). The uninstrumented parties
   are glibc/libstdc++ and the linker's PLT stubs — the class that forces SSE-only.
7. **Some cases do carry C++ global constructors** (rev-1 claim corrected):
   `acc/check-ASLR.cpp:20` (`std::string`) and `mts/double-free.cpp:21` (`std::vector`)
   emit `_GLOBAL__sub_I_*` entries; they are instrumented and (fact 3) harmless under SSE
   ordering.
8. **The class guard's menu text has a lingering inaccuracy worth fixing in passing**: the
   cycle-1 block is value-tested (`ifeq (…,yes)`, so `=no` disables it) while the shared
   menu note still says "presence is the switch: `=no` does not disable it" — true for the
   `ifdef` classes only.
9. **The arm applies corpus-wide** (signal.cpp is linked into every case class — intended:
   the whole corpus runs armed), **on the main thread only** (per-thread opt-in). No
   current case spawns threads; `acc/check-ASLR`'s `system()` forks (inherits the armed
   state; `exec` is *believed* to reset it — unverified locally: the riscv `usercfi.c`
   source is not in this workspace and qemu has no enable path). If the locked state did
   survive `execve`, the re-exec'd binary's set(ENABLE) would return `-EPERM` and the case
   would exit 20; the env cycle must therefore confirm `acc-check-prog-ASLR` still
   delivers its declared 1 on the armed class — a future thread-spawning case needs its
   own arm.
10. **No gate in this cycle can execute a successfully-armed binary** — the bench host has
    no CFI-capable riscv target (qemu-user rejects the prctl; T-C observes exactly that).
    All successful-arm runtime behavior is first proven by the consuming env cycle
    (kernel 7.3.4 + lane variants + re-stamp), and that cycle's armed observation is the
    precondition of any `BENCH_COMMIT` pin bump — stated, not implied.
11. **Baseline**: `benchmark` @ `1aa6928`, worktree clean at drafting; the cycle-1 battery
    (T1–T4/T6 green, T5 skipped on probe evidence) is the regression reference.

## Issue Log

| ID | Severity | Status | Summary | Resolution |
|----|----------|--------|---------|------------|
| [cfi-require-names-absent-from-registry](tmp/reports/2026-11-17-bench-riscv64-cfi-self-arm-cfi-require-names-absent-from-registry.json) | Medium | Resolved | Pre-existing: four `require` names match no record, so a plain `./run-test make-only` builds 99 of 103 programs and exits 1. Unchanged since cycle 1; out of this plan's write scope (configure.json untouched). | Deferred — same condition as the existing open deferral `defer-issue-dangling-require-names.json` (2026-10-22); a dated update with this cycle's evidence was appended there and the plan-scoped report annotated `superseded_by`. No plan row work remains. Resolved 2026-11-20 by plan 2026-11-20-bench-correctness-deferrals-batch (its Issue Log row for `dangling-require-names`): the four pre-rename names occur nowhere and all 246 records' requires resolve acyclically; re-verified 2026-11-22 (0 dangling references across the registry). The plan-scoped report retires via the 2026-11-22 residue audit; this row is the record. |
| [aslr-protection-class-flag-cannot-build](tmp/reports/2026-11-17-bench-riscv64-cfi-self-arm-aslr-protection-class-flag-cannot-build.json) | Medium | Resolved | Pre-existing, adjacent: the `enable_aslr_protection` block spells `pie` and `-Wl, pie` (bare word + empty linker arg), so every case build under that switch fails at the link (first-hand x86_64). Not caused by this cycle; no lane sets the switch. | Resolved by coder round 3 and verified in T-B: `make -B ARCH=x86_64 enable_aslr_protection=yes test/acc-check-ASLR` succeeds and yields `Type: DYN`. Object-side `-fPIE` deliberately not added (two-line repair; class links; no lane uses it). |
| [selfarm-ctor-inlined-into-straddling-init-frame](tmp/reports/2026-11-17-bench-riscv64-cfi-self-arm-selfarm-ctor-inlined-into-straddling-init-frame.json) | High | Resolved | Coder round 1: at `-O2` the single-use constructor inlines into `_GLOBAL__sub_I_*`; the init frame straddles the SSE enable (`sspush ra` before, `sspopchk t0` after) → every armed binary exits 30 before `main` (first-hand disassembly at the pinned GCC 16.1.0; `-fno-inline` yields the leaf shape). | Resolved (tester, 2026-11-17): the arm is the file-scope asm blob; T-A proves on every armed cfi binary — one `.init_array` slot to `cfi_self_arm_entry`, zero `sspush`/`sspopchk` in its range, no ecalls in `_GLOBAL__sub_I_*`, no RWX segment. |
| [steps-1-2-have-no-coder-verifiable-checks](tmp/reports/2026-11-17-bench-riscv64-cfi-self-arm-steps-1-2-have-no-coder-verifiable-checks.json) | Medium | Resolved | Neither code step carried a coder-verifiable check, so the straddle invariant was first exercised only at the tester stage. | Resolved (tester, 2026-11-17): Steps 1-2 carry `(auto)` checks, and both coder rounds ran them with per-assertion evidence (831 T-A checks green). |

## Guidance for Coder

- Repo root: `/home/wsong83/proj/xiangshan/cpu-sec-test-env/benchmark`. Baseline
  `1aa6928`; `git rev-parse HEAD` is `1aa6928` and `git status --short --untracked-files=no`
  shows **exactly round 1's two modified files** (`Makefile`, `lib/posix/signal.cpp`) and
  nothing else. Proceed from that dirty worktree: Step 1 is already landed — verify it, do
  not re-apply it; Step 2 replaces the round-1 constructor.
- Case sources and `configure.json` **must not change**. Do not claim the delivered-code
  surface is unchanged: arming is corpus-wide, so a record whose corruption reaches an
  instrumented epilogue may deliver 30 (see Risks R5).
- The arm lives in `lib/posix/signal.cpp` under
  `#if defined(__linux__) && defined(__riscv) && defined(CSB_CFI_SELF_ARM)` as a
  **file-scope asm blob** (fact 4) — no C++ constructor object, no `naked` attribute, no
  function placed in a data section. Exact shape: `.pushsection .init_array,"aw"` /
  `.align 3` / `.quad cfi_self_arm_entry` / `.popsection` / `.text` /
  `.globl cfi_self_arm_entry` / `.type cfi_self_arm_entry, @function` /
  `cfi_self_arm_entry:` / instructions / `.size cfi_self_arm_entry, .-cfi_self_arm_entry`
  in one top-level `asm(...)`. Instruction sequence: `lpad 0`; `li a7,167; li a0,75;
  li a1,1; li a2,0; li a3,0; li a4,0; ecall; bltz a0, 1f` (set + enable) → `li a7,167;
  li a0,76; li a1,-1; li a2,0; li a3,0; li a4,0; ecall; bltz a0, 1f` (lock **all** status
  bits — the argument is a bitmask, not a flag) → `li a7,167; li a0,75; li a1,0; li a2,0;
  li a3,0; li a4,0; ecall; bgez a0, 1f` (**disarm canary**: a clear that succeeds or is
  not refused proves the lock failed) → `ssrdp t0; beqz t0, 1f` (hardware readback) →
  `ret` → `1: li a7,94; li a0,20; ecall` (exit_group with `RT_CODE_LIBFAIL`; never
  returns). No diagnostic string (the code carries the meaning). Do **not** emit the
  function into `.init_array` itself — rev-4 verification shows that puts instruction
  bytes where the walker expects pointers (SIGSEGV) and produces an RWX segment; the
  pointer entry is the only thing `.init_array` carries.
- Add a runtime arm self-check in `begin_catch_exception_common()` under the same macro:
  read `ssrdp`; if it is zero, the arm entry did not run (a linker dropped the
  `.init_array` pointer, a venue relinked, `--gc-sections`) and the whole class would
  measure nothing silently — exit `RT_CODE_LIBFAIL` (20) instead. This is a plain CSR
  read inside an ordinary instrumented function (no frame-neutrality requirement).
- Constants live in local `#ifndef` shims (`PR_SET_SHADOW_STACK_STATUS 75`,
  `PR_SHADOW_STACK_ENABLE (1UL<<0)`, `PR_LOCK_SHADOW_STACK_STATUS 76`, syscall numbers
  167/94) — no `<sys/prctl.h>` include, no `prctl()` call.
- Add a comment stating the straddle invariant (no compiler-generated frame may
  surround the enable — fact 4's round-1 evidence) and that LPE arming is deferred until
  a CFI-built libc exists.
- Makefile: extend the existing `enable_riscv64_cfi` `ifeq` block with
  `-DCSB_CFI_SELF_ARM` in both `CXXFLAGS` and `OBJECT_CXXFLAGS`; keep the three guards;
  fix the shared menu note per fact 8 (one sentence: this class is value-tested, `=no`
  disables it) and extend the class's own comment with "self-arms the Zicfiss shadow stack
  at startup; requires a CFI-capable kernel/firmware; exits 20 where it cannot arm".
- Cleanup: run `make clean` **or `./run-test`-equivalent cleanup** before leaving the
  tree if `make` or `./run-test` ran (the repo rule covers both); final
  `git status --short` shows only the intended files.

## Guidance for Tester

Evidence under `./tmp/verification/`; reports under `./tmp/reports/`. Gate discipline per
`~/.claude/guides/engineering-doctrine.md` — in particular the assertion/implementation
blind-spot trap (a disassembly-only gate passes a binary that faults at runtime) and the
evidence-snapshot trap: **no gate here executes a successfully-armed binary; fact 10
makes that boundary explicit, and the env cycle's armed observation is the execution
gate**. Bounds are wall-clock; a timeout is a failed gate.

- **T-A — armed riscv64 build-only, static assertions (gate, ≤20 min)** — implemented by
  `./tmp/verification/t-a-armed-static-checks.py`. Two explicit legs, with a `make clean`
  between them (make does not rebuild on variable changes): (plain leg) export
  `ARCH=riscv64 CXX=/home/wsong83/proj/xiangshan/riscv/bin/riscv64-unknown-linux-gnu-g++
  ASM=…-as OBJDUMP=…-objdump` and build the case corpus with `./run-test make-only` (the
  default `make` target builds only the scheduler — the scheduler's child `make` calls
  inherit only the environment, and `ARCH` must be exported or every child build aborts
  on the class's ARCH guard); snapshot `readelf -h/-l/-d` for a cfi binary into
  `./tmp/verification/armed-evidence/plain/`, then `make clean`; (armed leg) additionally
  export `enable_riscv64_cfi=yes` and run `./run-test make-only` again, snapshot
  `readelf -h/-l/-d/-r` into `armed-evidence/armed/`. Assertions: (a) armed binaries stay
  **dynamically linked** with the same `libcfi.so` NEEDED as plain (linkage unchanged —
  fact 5) and are `Type: DYN` (the class's `-fPIE -pie`, Step 1); (b) the object
  `lib/posix/signal.o` carries exactly one `.rela.init_array` entry against
  `cfi_self_arm_entry` (`R_RISCV_64`; the section's other entry is the TU's
  `_GLOBAL__sub_I_*`), with no code bytes in the section; the linked binary's
  `.init_array` slot value equals the `nm` address of `cfi_self_arm_entry` (the pinned
  toolchain's default link is ET_EXEC with no `.init_array` relocation; for a `-pie`
  build assert the `R_RISCV_RELATIVE` addend instead) — and the objdump of that symbol's
  address range contains the set / lock / canary / `ssrdp` ecall sites, `li a1,-1` before
  the lock, `bgez` after the canary, and **zero `sspush`/`sspopchk`** (fact 4 — the range
  is the whole proof that no frame surrounds the enable); (c) no `_GLOBAL__sub_I_*`
  function contains the ecall sites (the arm is not inlined — regression guard); (d) plain
  builds contain no arm symbol; (e) `make -n` in both modes emits no override warning;
  (f) no LOAD segment is RWX (`readelf -lW` shows only `R E` and `RW`) and the object
  build emits no "incorrect section type" / "setting incorrect section attributes"
  assembler warnings — the two signatures of the refuted `section(".init_array")` shape
  (rev-4 verification: it SIGSEGVs, exit 139, instead of reaching 20); (g) the
  `begin_catch_exception_common()` runtime `ssrdp` self-check is present in the armed TU.
  Treat any missing binary, missing symbol, missing entry value or empty disassembly as a
  hard failure, never an implicit pass; check **every** built cfi binary, not a sample.
- **T-B — x86_64 plain regression (gate, ≤15 min)**: full suite, per-case codes zero drift
  vs the 2026-10-31 x86_64 stamp. Also re-run the repaired ASLR class smoke:
  `make ARCH=x86_64 enable_aslr_protection=yes test/acc-check-ASLR` must succeed and
  `readelf -h` must report `Type: DYN` (the issue `aslr-protection-class-flag-cannot-build`
  is resolved on this evidence).
- **T-C — arm-fail-loud observation (≤5 min)** — implemented by
  `./tmp/verification/t-c-arm-fail-probe.py`. Run one armed cfi case under the host's
  `qemu-riscv64` (with `-L <toolchain>/sysroot` for the dynamic loader); expected: the
  kernel-emulation rejects the prctl → **exit 20**, silently (no diagnostic string — the
  code carries the meaning; fact 10's fail-loud path). The planner's minimal probes
  pre-observed exit 20 for both static and dynamic-PIE shapes (rev-4 verification), so
  this gate confirms the same path through the real corpus link. If qemu unexpectedly
  arms, record the observed outcome — evidence either way; do not treat a surprise as a
  failure.
- **T-D — registry/linkage preservation (≤5 min)**: `configure.json` byte-identical to
  `1aa6928`; armed cfi binaries' NEEDED set equals plain's; `acc-check-prog-ASLR`,
  `acc-read-GOT`, `cpi-modify-GOT` build shapes unchanged apart from the class's
  PIE-forcing flags — armed binaries are `Type: DYN` and static-PIE is absent (no static
  link anywhere — fact 5). Record the delivered code of `acc-check-prog-ASLR` on the
  armed build (declared 1 expected because the class forces PIE) so the env cycle can
  compare it against its stamps.

PASS criterion: T-A, T-B, T-D green; T-C records a deterministic outcome.

## Summary

Two code surfaces: (1) the `enable_riscv64_cfi` block gains `-DCSB_CFI_SELF_ARM` and
`-fPIE -pie` (plus the fact-8 menu-note fix); (2) `lib/posix/signal.cpp` gains one
file-scope asm blob — code in `.text`, a `.quad` pointer in `.init_array` — whose single
instruction sequence enables the Zicfiss shadow stack, locks **all** status bits
(`a1 = -1`, the argument is a bitmask), proves the lock with a disarm canary, verifies
with `ssrdp`, and fails loud with `RT_CODE_LIBFAIL` via `exit_group`; a runtime `ssrdp`
self-check in `begin_catch_exception_common()` catches a dead arm entry — no
compiler-generated frame can surround the enable, so there is no shadow transition to
repair and no inlining decision to fight (coder round 1's straddle is structurally
excluded; rev-4 verification refuted the alternative "function placed in `.init_array`"
shape with a SIGSEGV at startup). No static link, no libcfi changes, no priority tricks,
no registry or case changes — but the delivered-code surface **does** widen: the armed
class may deliver 30 for any record whose corruption reaches an instrumented epilogue
(R5). Forward-edge (Zicfilp) arming is deferred and documented: it requires a CFI-built
libc (the audit's empirical finding). Docs: the class's delivery semantics for 30 vs 31
and code 20's extended meaning (planner lane).

## Repo Mode

Public (user ruling 2026-10-20). Commit messages plain human-style; coder stages only;
one consolidated commit after approval.

## Document Overrides

Planner lane:

- `doc/architecture.html` — the delivery rules: 30 is delivered on builds that armed the
  shadow stack (this class); **31 is delivered only where LPE can arm**, which requires a
  CFI-built libc and is not this class's platform — the three 31 declarations remain
  potential deliveries on such a platform. Extend the **20** ("library failure") rule:
  on this class it also covers the library's self-arm startup guard (enable/lock/canary/
  `ssrdp` failure exits 20).
- `doc/porting.html` — the `enable_riscv64_cfi` entry: self-arms Zicfiss at startup
  (main thread, all status bits locked with a canary, `ssrdp`-verified, runtime
  self-check), requires a CFI-capable kernel/firmware/CPU, exits `RT_CODE_LIBFAIL` (20)
  where it cannot arm; Zicfilp arming deferred pending a CFI-built libc.
- `README.md` — the 30/31 armed-delivery condition **inside the existing result-group
  bullets and the existing 30/31 row** (do not add a new bullet or row: the exit-code
  parity check treats a new group as a failure), the 20 row's extended meaning, and the
  class line ("self-arming shadow stack").
- `lib/include/result.hpp` — comment-only extension of `RT_CODE_LIBFAIL` (coder lane,
  Step 2); `script/check_catalog.py` must still pass (no record changes);
  `tmp/verification/2026-09-30-init-claude-structure-exit-code-parity.py` must still pass;
  `INTERNAL.md` untouched.

## Rollback

One consolidated commit: `git revert` removes the macro and the asm arm blob; the cycle-1
class returns to instrument-and-classify without enforcement. No registry, stamp or
linkage migration.

## Risks

- **R1 — successful-arm behavior is unexecuted in this cycle** (fact 10). The design is
  the audit's residue after three empirically refuted alternatives; its runtime proof is
  the env cycle's armed observation, which gates the pin bump. Named, not implied.
- **R2 — kernel-side corners** the arm trusts: per-thread enablement's signal-frame
  handling, fork inheritance, `exec` reset of the locked state (fact 9: believed, not
  verified — if it survives, `acc-check-prog-ASLR`'s re-exec exits 20), `ssrdp`
  materialisation on return-to-user (fact 2), `riscv_nousercfi` honoring, and whether
  compiled `sspush`/`sspopchk` need `PR_SHADOW_STACK_WRITE|PUSH` (fact 1 — unverified;
  the workspace has only the uapi). T-C probes the rejection path; the env cycle's armed
  observation must confirm the acceptance path, including that a normal case's
  instrumented prologue executes without trapping.
- **R3 — the arm's link-time shape** is asserted by T-A(b)/(f): the blob must land in
  `.text` with exactly one pointer entry in `.init_array` and no RWX segment. The rev-4
  refutation shows the failure mode is loud (SIGSEGV 139 at startup, or a linker warning
  naming the RWX segment); a dead entry that survives the static checks is caught at run
  time by the `ssrdp` self-check (exit 20), never by a silent unarmed run.
- **R4 — Zicfilp deferral** narrows detection to the 16×30 backward-edge family this
  cycle; the 3×31 rows stay declared and unfired (benign: landing delivers 0/1, which
  pass). Recorded in the docs.
- **R5 — the delivered-code surface widens corpus-wide.** Arming applies to every case
  class (signal.cpp is in `extra_objects`), so any record whose corruption reaches a
  saved return address at an instrumented epilogue may deliver 30 where its
  `expect-results` does not declare it (`mss-write-by-stack-pointer` is the measured
  example: its `267` becomes unreachable and it emits an unexpected 30). The registry is
  not changed this cycle: the env cycle's armed observation must diff the deliveries and
  either declare 30 there or document the reading rule. Do not read "no record fails" as
  "no delivery changed".
- **R6 — disarm-canary semantics** assume a clear of a locked bit returns a negative
  errno (`-EBUSY`). A kernel that instead ignores the change and returns 0 would send
  every armed binary to exit 20 — loud and uniform, resolved by the env cycle's first
  armed observation. The alternative (no canary) leaves the rev-5 lock bug undetectable
  from inside the process.

## Proposed Changes

1. **Step 1:** Extend the `enable_riscv64_cfi` Makefile block with
   `-DCSB_CFI_SELF_ARM` (CXXFLAGS + OBJECT_CXXFLAGS) **and `-fPIE -pie`** (CXXFLAGS;
   `-fPIE` alone in OBJECT_CXXFLAGS — a `-pie` on compile-only and shared-library rules
   is wrong, and `-fPIE` precedes the rule's `-fPIC`, which wins), keep the three guards,
   fix the shared menu note (fact 8), and extend the class comment with the self-arming
   description. Round 1 already landed the macro and the menu/comment text — verify, and
   add only the PIE flags. Also repair the adjacent pre-existing `enable_aslr_protection`
   block (issue `aslr-protection-class-flag-cannot-build`): `CXXFLAGS += pie -fPIE` →
   `-pie -fPIE` and `LDFLAGS += -Wl, pie` → `-Wl,-pie` (a bare `pie` is passed as an
   input file and `-Wl,` as an empty linker argument, so that class cannot link today).
   `(auto)` check: `grep -c CSB_CFI_SELF_ARM Makefile` is 2; `grep -c -- "-fPIE"` is 2
   and `grep -c -- "-pie"` is 1 in the block; the three `$(error)` guards are present;
   `make -n` with the class unset and with it set emits no override warning; a class-flag
   link produces `Type: DYN`; `make -n ARCH=x86_64 enable_aslr_protection=yes
   test/acc-check-ASLR` shows `-pie -fPIE` and `-Wl,-pie` and no bare `pie`.

   **Files to modify:**
   - `./Makefile`

2. **Step 2:** Replace the arm in `lib/posix/signal.cpp` under
   `#if defined(__linux__) && defined(__riscv) && defined(CSB_CFI_SELF_ARM)`: local
   `#ifndef` shims (fact 1 constants + syscall numbers), the **file-scope asm blob**
   (fact 4: code in `.text` under a global `cfi_self_arm_entry` label, one `.quad`
   pointer in `.init_array` — enable 75 → lock 76 with `a1 = -1` → **disarm canary**
   (set 0 must return negative) → `ssrdp` readback → `ret`; fail → `exit_group`(20)),
   the straddle-invariant comment, and the deferral note; plus the **runtime `ssrdp`
   self-check** in `begin_catch_exception_common()` under the same macro (zero → exit 20).
   If coder round 1 left a constructor in the file, replace it (do not keep both).
   Also extend `lib/include/result.hpp`'s `RT_CODE_LIBFAIL` comment: the code now also
   covers the library's self-arm startup guard (contract extension, doc-synced in Step 3).
   `(auto)` check: compile the TU with the class flags and assert on the emitted
   object/disassembly — (i) the `cfi_self_arm_entry` symbol exists in `.text` and
   `.init_array` carries exactly one relocation to it (no code bytes in `.init_array`);
   (ii) its address range contains the set/lock/canary/`ssrdp` ecall sites, `li a1,-1`
   before the lock, `bgez` after the canary, and no
   `sspush`/`sspopchk`; (iii) no `_GLOBAL__sub_I_*` function contains the ecall sites;
   (iv) the compile emits no "incorrect section type" / "setting incorrect section
   attributes" assembler warnings, a linked probe has no RWX LOAD segment, and the
   `begin_catch_exception_common()` self-check is present under the macro. Evidence
   lines go in the coder report; any miss fails the step (this is the check whose absence
   let round 1's straddle reach the tester stage).

   **Files to modify:**
   - `lib/posix/signal.cpp`
   - `lib/include/result.hpp` (comment only)

3. **Step 3 (planner lane):** Publish the doc changes per Document Overrides, express the
   armed-delivery condition **inside the existing** README bullet and architecture row
   (the exit-code parity script fails on a new group), and run `script/check_catalog.py`
   plus `tmp/verification/2026-09-30-init-claude-structure-exit-code-parity.py`.

   **Files to modify:**
   - `doc/architecture.html`
   - `doc/porting.html`
   - `README.md`

4. **Step 4:** Run the tester battery T-A–T-D (with the plain-artifact snapshot ordering)
   and write the session report.

   **Files to modify:**
   - none (verification artifacts under `./tmp/verification/`, reports under
     `./tmp/reports/`)

## Guidance for Planner

- Adopt into `./tmp/plans/` of the benchmark repo; run the full plan-audit loop. The
  rev-1/rev-2 history shows the design's danger zone is startup codegen — the audit
  should re-derive the leaf-frame claim empirically (compile the constructor with the
  pinned flags and read the disassembly) rather than trusting prose.
- Sequencing: coder steps 1-2; tester step 4; planner doc step 3 after the code lands;
  consolidated commit.
- The consuming env cycle follows: kernel 7.3.4 + `CONFIG_RISCV_USER_CFI`, lane variants,
  `stage_corpus.sh --enable-flag` whitelist extension, GCC16 corpus/kernel toolchains,
  OpenSBI v1.9 `-bios` for the qemu lane, `BENCH_COMMIT` bump to this cycle's commit,
  re-stamp, and the **first armed observation** (the execution gate for R1 — a
  precondition of the pin bump).

## History

| Date | Event | Detail |
|------|-------|--------|
| 2026-11-17 | Drafted (rev 1) | Researcher session; baseline `1aa6928`; LPE+SSE arm, static link, constructor priority |
| 2026-11-17 | Pre-audit + rev 2 | Mega-audit `wf_c9a23530-41c`, 47 findings, verdict "Issues found — plan needs revision"; report at `cpu-sec-test-env/tmp/reports/2026-11-17-bench-riscv64-cfi-self-arm-mega-audit-2026-11-17.json`; three empirical refutations (constructor-priority is default; the repair pushes the callee's ra; static LPE still hits uninstrumented dispatch) force the Zicfiss-only, no-static, leaf-ecall design; all findings adjudicated (Audit Accumulation) |
| 2026-11-17 | Coder round 1 + rev 3 | Round 1 landed Steps 1-2 and **blocked on Step 2**: the constructor inlines into `_GLOBAL__sub_I_*` at `-O2` and the init frame straddles the enable (startup SWC, code 30) — issues `selfarm-ctor-inlined-into-straddling-init-frame` (High) and `steps-1-2-have-no-coder-verifiable-checks` (Medium). Rev 3 replaced the mechanism with a naked `.init_array` entry (structurally immune to inlining and to compiler frames — fact 4) and added the two `(auto)` checks; both issues stay Open until the round-2 code and gates are green |
| 2026-11-17 | Rev 4 (mechanism verification) | Independently verified rev 3 first-hand: a function placed *in* `.init_array` is code bytes in a pointer array — assembler "incorrect section type/attributes" warnings, RWX LOAD segment at link, SIGSEGV (exit 139) in the init walker under `qemu-riscv64`; the plan's file-scope asm blob (code in `.text`, `.quad` pointer in `.init_array`) links with `R E`/`RW` segments only and both static and dynamic-PIE probes reach the fail path and exit **20**. Plan revised: the blob is the sole mechanism; Step 2 and T-A gain the pointer-entry + no-code-in-`.init_array` + no-RWX assertions; probes at `tmp/verification/selfarm-naked-initarray-probe.cpp`, `selfarm-asm-blob-probe.cpp` | — |
| 2026-11-17 | Mega-audit 2 + rev 5 | Mega-audit `wf_69723552-084` (9 lenses, 10 agents, 54 findings — 6 High, 18 Medium, 30 Low; report `tmp/reports/2026-11-17-bench-riscv64-cfi-self-arm-mega-audit-2026-11-17.json`), verdict "Issues found — plan needs revision". Folded: **lock argument is a bitmask** — `a1 = 0` locked nothing, leaving the arm disarmable (false "no defense" verdict) → lock `~0` + disarm canary [46]; pinned GCC 16.1.0 is `--disable-default-pie`, so the class adds `-fPIE -pie` (non-PIE would flip `acc-check-prog-ASLR`'s declared 1 to an undeclared 0) [21]; T-A's linked-binary relocation assertion is unsatisfiable on the ET_EXEC default link → object-reloc + slot-value checks [0/22/32]; T-A never built the case corpus and had no plain→armed clean → explicit two-legged `./run-test make-only` [1/24/36]; round-2 baseline said "clean worktree" while round 1 left two modified files → restated [4/23/51]; code 20's meaning extended in the contract (result.hpp/README/architecture) [3]; runtime `ssrdp` self-check added against a dead arm entry [8]; corpus-wide 30 deliveries documented rather than denied [33/44/48]; exec-reset / ssrdp-materialisation / PUSH-WRITE flags recorded as env-cycle preconditions [34/35/47]; exit-code parity constraint on the doc edits [45]; metadata scripts named in prose [18]; round-1 tree state is round-2 work, not a plan defect [16/17] | Low findings 30 — acknowledged, no fix: #5-#7,#9-#15,#19,#20,#25-#31,#37-#43,#49,#50,#52,#53 (audit report) |
| 2026-11-17 | Coder round 2 | Steps 1-2 re-landed per rev 5: `-fPIE -pie` (CXXFLAGS) / `-fPIE` (OBJECT_CXXFLAGS); the arm is the file-scope blob with enable → lock `a1=-1` → disarm canary (`bgez`) → `ssrdp` → `ret` → `exit_group(20)`; runtime `ssrdp` self-check in `begin_catch_exception_common()`; `RT_CODE_LIBFAIL` comment extended. Evidence (pinned toolchain): object arm symbol 0x0-0x60 with the set/lock/canary/`ssrdp` sites and zero `sspush`/`sspopchk`; `.rela.init_array` = arm at offset 0 + `_GLOBAL__sub_I_*` at 8; no ecalls in `_GLOBAL__sub_I_*`; class link `Type: DYN`, `.init_array` slot `R_RISCV_RELATIVE` addend = arm address, no RWX segment; plain build has no arm symbol; `make` green, `make clean` run, tracked status = the three intended files. New issue: `aslr-protection-class-flag-cannot-build` (pre-existing adjacent typo), folded into Step 1 for round 3 | — |
| 2026-11-17 | Coder round 3 | Step 1 only: repaired the `enable_aslr_protection` spelling (`-pie -fPIE`, `-Wl,-pie`); arm code untouched. Verified first-hand: `make -n` shows the corrected flags with no bare `pie`; the real x86_64 class build now links (`Type: DYN`, previously `cannot find pie`); host `make` green, `make clean` run. Residual decision recorded: object-side `-fPIE` for that class not added (two-line repair; class links; no lane sets the switch) | — |
| 2026-11-17 | Tester round | T-A 831 checks green on both legs (40 armed cfi binaries `Type: DYN` with one `.init_array` slot resolving to the arm, clean arm range — 4 ecalls, `li a1,-1`, `bgez` canary, zero `sspush`/`sspopchk` — no RWX, no `_GLOBAL__sub_I_*` ecalls, self-check present); T-B 246/246 records, zero delivered-code drift vs the 2026-10-31 stamp, ASLR-class repair verified (`Type: DYN`); T-C exit 20 twice through the real corpus link under qemu; T-D registry/case sources byte-identical, shapes preserved, catalog + exit-code parity scripts green. New pre-existing issue `cfi-require-names-absent-from-registry` deduped into the open `defer-issue-dangling-require-names.json` (no new deferral). Issues resolved: `selfarm-ctor-inlined-into-straddling-init-frame`, `steps-1-2-have-no-coder-verifiable-checks`, `aslr-protection-class-flag-cannot-build`. R1 stands: no gate here executes a successfully-armed binary | — |
| 2026-11-17 | Review | Reviewer verdict: "Issues found — non-blocking" (no Critical); 2 findings, both in the planner-lane docs, both addressed in-line: (1) Warning — "an unarmed run is loud, never silent" overstated the `ssrdp` self-check's coverage (only the 9 catch-window programs reach `begin_catch_exception_common()`; the corpus-wide site is `install_cperr_guard()`), wording scoped in `doc/architecture.html` and the residual recorded in Final Results; (2) Suggestion — "exits 20 where it cannot arm" is not universal (a non-Zicfiss CPU traps SIGILL in a case ctor's `sspush` before the arm), scoped in `doc/porting.html`. Audit obligations were confirmed by measurement, not re-flagged (arm placement re-derived with the pinned toolchain; canary bitmask semantics; self-check inlined, no frame-insecure construct; `-fPIE -pie`; R5 reading rule already stated). Doc checks re-run green (catalog, exit-code parity, doc-structure). Report `tmp/reports/2026-11-17-bench-riscv64-cfi-self-arm-review-2026-11-17.json` | — |

## Plan Metadata

```json
{
  "plan_id": "2026-11-17-bench-riscv64-cfi-self-arm",
  "steps": [
    "Step 1: add -DCSB_CFI_SELF_ARM and -fPIE -pie to the enable_riscv64_cfi block, fix the menu note, repair the enable_aslr_protection spelling",
    "Step 2: Zicfiss self-arm as a file-scope asm .init_array entry (lock ~0 + disarm canary; runtime ssrdp self-check) in lib/posix/signal.cpp (auto check: symbol range, pointer entry, no shadow ops, no inlining, no RWX)",
    "Step 3: document the self-arming class, the 30-vs-31 delivery conditions and code 20's extended meaning",
    "Step 4: tester battery T-A to T-D"
  ],
  "coder_files": [
    "./Makefile",
    "lib/posix/signal.cpp",
    "lib/include/result.hpp"
  ],
  "tester_files": ["./tmp/verification/"],
  "verification_scripts": [
    "./tmp/verification/t-a-armed-static-checks.py",
    "./tmp/verification/t-c-arm-fail-probe.py"
  ],
  "doc_files": [
    "doc/architecture.html",
    "doc/porting.html",
    "README.md"
  ],
  "repo_mode": "Public",
  "retire_inventory": [
    "./tmp/reports/2026-11-17-bench-riscv64-cfi-self-arm-coder-2026-11-17.json",
    "./tmp/reports/2026-11-17-bench-riscv64-cfi-self-arm-coder-2026-11-17-2.json",
    "./tmp/reports/2026-11-17-bench-riscv64-cfi-self-arm-coder-2026-11-17-3.json",
    "./tmp/reports/2026-11-17-bench-riscv64-cfi-self-arm-tester-2026-11-17.json",
    "./tmp/reports/2026-11-17-bench-riscv64-cfi-self-arm-mega-audit-2026-11-17.json",
    "./tmp/reports/2026-11-17-bench-riscv64-cfi-self-arm-review-2026-11-17.json",
    "./tmp/reports/2026-11-17-bench-riscv64-cfi-self-arm-selfarm-ctor-inlined-into-straddling-init-frame.json",
    "./tmp/reports/2026-11-17-bench-riscv64-cfi-self-arm-steps-1-2-have-no-coder-verifiable-checks.json",
    "./tmp/reports/2026-11-17-bench-riscv64-cfi-self-arm-aslr-protection-class-flag-cannot-build.json",
    "./tmp/reports/2026-11-17-bench-riscv64-cfi-self-arm-cfi-require-names-absent-from-registry.json",
    "./tmp/verification/t-a-armed-static-checks.py",
    "./tmp/verification/t-b-x86-regression.py",
    "./tmp/verification/t-c-arm-fail-probe.py",
    "./tmp/verification/t-d-registry-linkage.py",
    "./tmp/verification/.check-ta-fix.py",
    "./tmp/verification/t-a-plain-make-only.log",
    "./tmp/verification/t-a-armed-make-only.log",
    "./tmp/verification/t-b-x86-exhausted-run.log",
    "./tmp/verification/armed-evidence/",
    "./tmp/verification/selfarm-naked-initarray-probe.cpp",
    "./tmp/verification/selfarm-asm-initarray-probe.cpp",
    "./tmp/verification/selfarm-asm-blob-probe.cpp",
    "./tmp/verification/selfarm-probe-main.cpp",
    "./tmp/coder-selfarm-signal.dis",
    "./tmp/coder-selfarm-acc-check-ASLR.relocs",
    "./tmp/review-signal.o",
    "./tmp/review-check-ASLR.o",
    "./tmp/review-double-free.o",
    "./tmp/review-global_var.o",
    "./tmp/review-temp_file.o",
    "./tmp/review-assembly.o",
    "./tmp/review-cfi.o"
  ],
  "document_overrides": [
    "doc/architecture.html",
    "doc/porting.html",
    "README.md",
    "script/check_catalog.py (run-only verification)",
    "INTERNAL.md explicitly untouched",
    "configure.json explicitly untouched"
  ]
}
```

Researcher-session fields (prose): baseline commit `1aa6928`; operating root
`/home/wsong83/proj/xiangshan/cpu-sec-test-env/benchmark`; free-mode verdict
**Operable** (local builds and host probes only; no network, no MCP); follow-up = the
cpu-sec-test-env armed-lane cycle (whose armed observation gates the pin bump).

## Audit Accumulation

| Round | Auditor | Findings | Dispositions |
|-------|---------|----------|--------------|
| 1 (pre-implementation) | mega-audit `wf_c9a23530-41c`, 9 lenses, 10 agents | 47 findings (9 High, 16 Medium, 22 Low), verdict "Issues found" | Accepted and folded into rev 2: **empirical refutations** — constructor(65535) = default priority, numbered sections sort before plain `.init_array` [0/20/34/42]; the `sspush ra` repair pushes the callee's return address, never the ctor's [1/33]; static linking does not remove uninstrumented indirect dispatch (ifunc PLT, stdio vtables, exit path) [21/7] → **LPE dropped this cycle, SSE-only scope, static link dropped**. Folded: `.init_array`-order and execution-gate demands [6/37] → fact 10 (unexecuted-here boundary + env-cycle gate); GOT/ASLR case breakage from `-static` [39/40/41/44/46] dissolved by dropping static; libcfi.a rule collisions [3/10/24/36] dissolved; menu `=no` inaccuracy [27] → fact 8 fix; `#include <sys/prctl.h>` [12/29] moot (raw ecall); `sspush ra` numeric fallback 0xce504073 vs 0xce104073 [23/35] moot (no sspush); partial-arm ordering [5] moot (single arm + lock); lock-the-enablement [43] → lock step + adversarial rationale; `ssrdp` readback [45] → fact 2; per-thread/main-thread scope [38] → fact 9; libcfi-is-instrumented correction [25] → fact 6; C++ global ctors exist [26] → fact 7; metadata schema fixes [13/14/15/28]; T-A env (ARCH + absolute tools + plain-artifact snapshot ordering + hard-fail inputs) [8/11/22/32]; crash-rule cleanup wording [18]; menu-text instruction conflict [19/27]; README Test-results table sync [17]; env-cycle touch-point accuracy [31] (whitelist verified present; libcfi.a coupling moot). |
| 2 (pre-implementation, after coder round 1) | mega-audit `wf_69723552-084`, 9 lenses, 10 agents | 54 findings (6 High, 18 Medium, 30 Low), verdict "Issues found — plan needs revision" | Folded into rev 5: lock-argument bitmask + disarm canary [46]; explicit `-fPIE -pie` for the non-PIE pinned toolchain [21]; T-A relocation→slot-value + two-legged case build [0/1/22/24/32/36]; round-2 dirty-worktree baseline [4/23/51]; code-20 contract extension [3]; runtime `ssrdp` self-check [8]; corpus-wide 30 deliveries recorded [33/44/48]; env-cycle preconditions for exec-reset/ssrdp/PUSH-WRITE [34/35/47]; exit-code parity constraint [45]; metadata scripts named [18]; round-1 tree state is round-2 work [16/17]. Remaining High after folding: 0. Low findings acknowledged, not fixed (see History). |

## Documentation

- `doc/architecture.html` — the published delivery contract (30 vs 31 conditions).
- `doc/porting.html` — the class/switch reference (self-arming semantics).
- `README.md` — the published tables (keep-in-sync).
- `lib/include/result.hpp` — `RT_CODE_LIBFAIL`'s comment gains the self-arm guard
  meaning (comment-only; no code minted or renamed).

## Final Results

**Status: COMPLETED — 2026-11-17.**

**What was implemented** (rev 5; coder rounds 2-3, tester round, reviewer gate):

- `Makefile` — `-DCSB_CFI_SELF_ARM -fPIE -pie` in `CXXFLAGS` and `-DCSB_CFI_SELF_ARM
  -fPIE` in `OBJECT_CXXFLAGS` inside the value-tested `enable_riscv64_cfi` block; the
  shared menu note corrected; the class comment extended; the adjacent
  `enable_aslr_protection` spelling repaired (`-pie -fPIE`, `-Wl,-pie`).
- `lib/posix/signal.cpp` — the Zicfiss self-arm as a file-scope asm blob: code in `.text`
  under `cfi_self_arm_entry`, one `.quad` pointer in `.init_array`; enable (75/1) → lock
  (76, `a1 = -1`, all status bits) → disarm canary (clear must return negative) → `ssrdp`
  non-zero → `ret`; fail → `exit_group(20)`. Plus the runtime `ssrdp` self-check in
  `begin_catch_exception_common()`.
- `lib/include/result.hpp` — `RT_CODE_LIBFAIL`'s comment extended to the self-arm guard.
- `README.md`, `doc/architecture.html`, `doc/porting.html` — the 30-vs-31 armed-delivery
  conditions, code 20's extended meaning, the arming mechanism, the class flags and
  semantics (all inside the existing result groups; catalog and parity checks green).

**Test results:** tester SUCCESS — T-A 831 checks (both build legs), T-B 246/246 records
with zero delivered-code drift vs the 2026-10-31 x86_64 stamp plus the ASLR-class repair,
T-C deterministic exit 20 through the real corpus link, T-D registry byte-identical to
`1aa6928`. Reviewer: "Issues found — non-blocking", no Critical; its two doc findings
addressed in-line.

**Issues:** Resolved — `selfarm-ctor-inlined-into-straddling-init-frame`,
`steps-1-2-have-no-coder-verifiable-checks`, `aslr-protection-class-flag-cannot-build`.
Deferred — `cfi-require-names-absent-from-registry` (pre-existing; the existing open
deferral `defer-issue-dangling-require-names.json` was updated with this cycle's evidence
and the plan-scoped report marked superseded; that deferral stays open on disk).

**Known caveats (carried forward, not defects of this cycle):**

- **R1** — no gate here executed a successfully-armed binary; the env cycle's first armed
  observation is the execution gate and a precondition of the `BENCH_COMMIT` bump.
- The runtime `ssrdp` self-check covers the catch-window classes only (9 of 103 programs
  reach `begin_catch_exception_common()`); the corpus-wide site `install_cperr_guard()`
  exists and is a named follow-up.
- Kernel-side preconditions unverified in this workspace: `exec` reset of the locked state,
  `ssrdp` materialisation on return-to-user, and whether compiled `sspush`/`sspopchk` need
  `PR_SHADOW_STACK_PUSH|WRITE`.
- **R5** — corpus-wide arming can deliver 30 on records that do not declare it (e.g.
  `mss-write-by-stack-pointer`, whose declared 267 becomes unreachable on the armed class);
  documented in the architecture page as the reading rule for armed lanes.
