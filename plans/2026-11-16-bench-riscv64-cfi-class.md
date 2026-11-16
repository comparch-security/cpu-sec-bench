# Plan: RISC-V ISA-CFI build class and fresh blocked-delivery codes (30/31) — benchmark repo cycle

**Plan ID:** `2026-11-16-bench-riscv64-cfi-class`
**Created:** 2026-11-16 (rev 2, post pre-implementation audit)

> Language note: this plan is written in English because it operates on the
> `benchmark` repository (in-repo artifacts are English per workspace rules) and will be
> archived to the tracked `plans/` directory by `/update-and-commit`.
> Drafted by the researcher session against `benchmark` @ `cbe3bf9`
> (the commit pinned by the consuming environment's `env.sh` `BENCH_COMMIT`).
> Operated from a per-repo planning session rooted at
> `/home/wsong83/proj/xiangshan/cpu-sec-test-env/benchmark`.
> Rev 2 folds the pre-implementation mega-audit (49 findings; report:
> `cpu-sec-test-env/tmp/reports/2026-11-16-bench-riscv64-cfi-class-mega-audit-2026-11-16.json`):
> the row predictions were re-derived from case sources, the compiled armed binaries and
> the pinned NEMU CFI semantics; two audit predictions are refuted with first-hand
> evidence (dispositions in `## Audit Accumulation`).

## Purpose (the one-paragraph brief)

The CFI case family (`cfi-*`) has never run under an *armed* RISC-V build — ISA-CFI
instrumentation (Zicfilp/Zicfiss via GCC 16 `-fcf-protection` + `-march=_zicfilp_zicfiss`)
plus kernel enablement. The aarch64 lanes prove the pattern (opt-in `pa`/`bti`/`mte` build
classes), but RISC-V has no build class, and today's signal machinery would record armed
defense hits as conflated outcomes — the caught-fault handler's `RT_CODE_MISMATCH` (19)
for in-window faults on window-registering programs, raw `267` signal deaths for
out-of-window ones (declared on only a minority of the rows; see fact 5). This cycle adds
(1) the `enable_riscv64_cfi` opt-in build class, (2) a Linux-gated SEGV_CPERR delivery
path in the support library that converts hardware control-flow-protection faults into
two fresh, distinct codes — 30 = backward-edge (shadow stack), 31 = forward-edge
(landing pad) — and (3) the registry declarations for the 19 affected `cfi-*` rows,
following the `260` PAuth-row precedent (flat expect-results map + platform semantics in
the per-code reason string). Case sources are not touched. The default (unflagged) build
is **behaviorally identical** (the signal-layer file itself changes, Linux-gated; see
fact 5's boundary).

The armed-lane *observation* (kernel 7.x `CONFIG_RISCV_USER_CFI`, lane variants, GCC16
toolchain pin, `BENCH_COMMIT` bump) belongs to the consuming environment repo's follow-up
cycle; this plan notes the interface but does not implement it.

## Verified facts this plan stands on (all first-hand, 2026-11-16; rev-2 additions marked ⟲)

1. **Scheduler recording**: `scheduler/run-test.cpp:527-533` — signal death = `256+WTERMSIG`,
   normal exit = `WEXITSTATUS`. `si_code` never enters a recorded code. Fresh codes must
   be produced by `exit()`/`_exit()` from the support library, not by registry rows alone.
2. **expect-results semantics**: exit `0` (attack demonstrated) always passes and is never
   declared; `expect-results` is the whitelist of acceptable *non-zero* codes, flat across
   platforms (collection loop `run-test.cpp:374-380`); platform semantics live in the
   per-code reason strings (the `260` PAuth entry on `cfi-return-to-libc` is the format
   precedent). Cross-lane divergence (`compare_lanes.py` in the consuming env) is what
   exposes an armed platform that still lets attacks land — the registry cannot and must
   not try.
3. **Kernel delivery (riscv, torvalds master, `handle_user_cfi_violation` in
   `arch/riscv/kernel/traps.c`)**: both fault classes — landing-pad (tval==2) and
   shadow-stack (tval==3) — are delivered as `force_sig_fault(SIGSEGV, SEGV_CPERR, regs->epc)`.
   `si_addr` is the **faulting instruction address in both cases**; the tval constant is
   used for classification only and never forwarded. Consequence: the 30/31 edge split in
   userspace is made by inspecting the instruction at `si_addr` — a backward-edge fault
   can only fire at a shadow-stack instruction (SYSTEM encoding, opcode bits `0x73`:
   `sspopchk`/`sspush`/`ssrdp`); a forward-edge fault fires at the landing instruction,
   which is anything else. `SEGV_CPERR` = 10 (`include/uapi/asm-generic/siginfo.h`,
   first-hand). Known margin, documented in code: `ssamoswap` uses AMO encoding (`0x2f`)
   and would be classed forward; no bench case uses it.
4. **The Zicfilp exemption is rs1-shaped, and the case harnesses straddle it** ⟲
   (NEMU fork `src/isa/riscv64/local-include/rtl.h:47-54`, first-hand): ELP is set to
   `LP_EXPECTED` iff the JALR/C.JR/C.JALR's **rs1 ∉ {x1, x5, x7}** — rd plays no role.
   Consequences measured against the actual harness macros:
   - `JMP_DAT_PTR` (`lib/riscv64/assembly.hpp`) is `ld t0,(ptr); jalr x0, t0, 0` — rs1=x5
     → **exempt**, no landing check at all;
   - `JMP_DAT` / `goto *p` (`GOTO_SAVED_LABEL`, `lib/include/builtin.hpp`) leave the jump
     register to GCC allocation — exempt or not per build;
   - compiler-generated indirect calls (`call_helper`'s `f()`, the `dp2fp` helper calls)
     under armed GCC must use a non-exempt register (GCC knows the exemption) → checked.
   ⟲ GCC emits `lpad 0` at **address-taken labels** (verified by compiling
   `cfi-call-mid-func`, `cfi-jump-mid-func` and
   `cfi-jump-func-ra-from-heap-memcpy-explicit-arith` with the plan's exact armed flags
   using the pinned riscv64 g++ 16.1.0): every mid-func attack target is armed, so those
   attacks **land by design**.
5. **Handler mechanics** (`lib/posix/signal.cpp`): `xcpt_handler` is installed for FOUR
   signals (SIGSEGV/SIGBUS/SIGFPE/SIGILL, lines 106-111), walks the registration stack
   top-down (signo + `si_code==0` wildcard + address wildcard) and delivers the registered
   `rv_code`; no match → `_exit(RT_CODE_MISMATCH)` (19). `end_catch_exception` restores
   `SIG_DFL` for all four signals when the registration pool empties. On the current
   registry, only 7-8 of the rows this cycle touches declare 19 or 267 — the armed hits
   on the rest would surface as undeclared anomalies, and none of them would be
   *distinguishable as defense hits*; that is the gap the fresh codes close. The
   scheduler never links this file (`Makefile:477-478`: only `run-test.cpp` +
   `temp_file.cpp`) ⟲ — the guard installs in case binaries only. Sanitizer build classes
   (ASan/HWASan) install their own SIGSEGV dispositions before ordinary `.init_array`
   entries — the guard must not displace them (Step 2e).
6. **Code-band contract** (`lib/include/result.hpp`): the caught-exception /
   support-library band is **15–31**; minting 30/31 fits the existing band, no range
   surgery. The collision rule bars reuse of 15/16/17/18 and the whole 0-31 space is
   named-constants-only. The registry-declared set at `cbe3bf9` is
   {0,1,2,3,16,17,18,19,21,99,251,260,262,266,267,290}; additionally 15 (`RT_CODE_MAPERR`)
   and 20 (`RT_CODE_LIBFAIL`) are named constants in `result.hpp` and reserved by the
   collision rule — the union of registry-declared and library-reserved leaves 30 and 31
   free (independently re-verified: neither appears in any expect-results map).
   Contract amendments move together: `result.hpp` + README's "Test results" table +
   `doc/architecture.html` (the 2026-10-23 revision is the precedent).
7. **Makefile class blocks** (verbatim read): the pa/bti/mte blocks are
   `CXXFLAGS := $(CXXFLAGS) <flags>` + `OBJECT_CXXFLAGS += <flags>` and do **not** touch
   `SCHEDULER_CXXFLAGS` (the scheduler stays uninstrumented and host-built — mirror this;
   the env's aarch64 lane builds the scheduler with the host compiler while cross tools
   reach the case builds through the environment, `scripts/aarch64/prepare.sh:382-390`).
   Plain riscv64 has no `-march` pin, so the class's full
   `-march=rv64gc_zicfilp_zicfiss` is a clean override. Class flags and cross tools
   travel to the scheduler's child `make` calls as **environment variables** (`ifdef`
   and `?=` both read them), not via PATH — the GCC-16 prefix has only prefixed names
   (`riscv64-unknown-linux-gnu-g++/as/objdump`; no bare `g++`/`as`/`objdump`), and the
   host objdump cannot decode RISC-V ELFs.
8. **Interaction risks**: `enable_cet_shadow_stack` (`Makefile:337-339`) sets
   `-fcf-protection=return` with **no arch gate**; combined with the new class it would
   silently override `-fcf-protection=full`. `enable_riscv64_cheri` sets a conflicting
   `--target`/`-march` pair, and the aarch64 classes set their own `-march` — co-setting
   any of them with the new class produces silent clobbering. This cycle closes the leak
   with value-tested mutual-exclusion `$(error)`s plus an ARCH guard. The CET blocks
   themselves stay untouched (dormant; x86 CET is out of scope per user decision
   2026-11-16).
9. **Case-source interaction scan**: no `cfi/`/`acc/`/`mss/`/`mts/`/`cpi/` source uses
   C++ exceptions, `setjmp`/`longjmp`, pthreads, `qsort`, or `atexit` (three initial grep
   hits for `try`/`throw` were comments). No unwinder entry into uninstrumented
   libgcc/libstdc++ is expected. **Policy for CPERR outside the declaring rows**: on an
   armed build any case may in principle trip a hardware CFI check (residual indirect
   calls into uninstrumented static glibc 2.44); the resulting 30/31 is an undeclared
   code on rows that don't declare it — a visible anomaly by design, resolved at the env
   cycle's observation where the registry is amended. The env cycle must also pin the
   observation corpus's linkage: the riscv64 lane stages a dynamically-linked corpus
   today, and on a CFI-enforcing guest every PLT-mediated external call is an indirect
   branch into uninstrumented libc — the armed lane needs static linkage or an
   lpad-carrying libc, and that decision belongs to that cycle, not this one.
10. **Toolchain**: workspace GCC 16.1.0 (`../riscv` prefix) emits `lpad` / `sspush` /
    `sspopchk` from `-march=rv64imafdc_zicfilp_zicfiss` + `-fcf-protection=full`
    (verified by the 2026-11-15 probe, function entries; ⟲ plus the address-taken-label
    `lpad 0` emission from fact 4). `gcc-13` cross toolchains cannot
    (`-fcf-protection` unsupported). NEMU-side CFI behavior is fully validated by the
    four bare-metal cycles (2026-11-15/16) — the interpreter is not this plan's subject.
11. **Baseline**: `benchmark` HEAD = `cbe3bf9`, worktree clean at drafting time. The
    complete 57-row cfi inventory with per-record dispositions is the table in Step 4 —
    it replaces this rev's earlier "26 examined rows" claim, which was incomplete.

## Issue Log

| ID | Severity | Status | Summary | Resolution |
|----|----------|--------|---------|------------|
| — | — | — | No open issues at rev 2. | — |

## Guidance for Coder

- Repo root: `/home/wsong83/proj/xiangshan/cpu-sec-test-env/benchmark`. Baseline `cbe3bf9`.
  Verify with `git rev-parse HEAD` and `git status --short` (must be empty) before starting.
- Case sources under `acc/ cfi/ cpi/ mss/ mts/` **must not change** — not one byte. The
  whole design lands in `lib/`, `Makefile`, and `configure.json`. If a step seems to need
  a case edit, stop and report: that is a plan defect, not an implementation detail.
- All CPERR machinery is `#if defined(__linux__)`-gated inside `lib/posix/signal.cpp`
  (the `SA_EXPOSE_TAGBITS` block at lines 29-33 is the in-file precedent; the macro-shim
  precedent lives at `lib/include/signal.hpp:18` — MSVC `SIGBUS`). FreeBSD /
  CheriBSD (`cheri_riscv64`, `aarch64-morello`) and the MSVC path must compile and behave
  byte-identically to today. The `#ifndef SEGV_CPERR` shim defines 10.
- The registry edit must preserve `configure.json`'s existing JSON formatting — inspect
  the file's style first (indentation, key order); new `expect-results` keys append at
  the end of the existing map (insertion order is the file's practice — see the
  `260/99/1/290` order on `cfi-return-to-libc`). Do **not** round-trip the file through a
  default `json.dump` that would reformat the whole registry. Before editing, snapshot
  each target row's pre-edit state from `git show cbe3bf9:configure.json`; the battery's
  preservation check (T1) re-diffs post-edit to prove the edit was append-only.
- The x86_64 default build must remain **behaviorally identical** (the signal-layer file
  changes, but on an unarmed platform `SEGV_CPERR` never fires and non-CPERR faults take
  the same paths as today — sanitizer-managed processes keep their own dispositions per
  Step 2e). Step 6's T1/T6 are the regression proofs.
- `make clean` before leaving the tree if `make` or `./run-test` ran (repo rule), and
  `git status --short` must show only the four intended files at hand-off.

## Guidance for Tester

Verification evidence lives under `./tmp/verification/` (scripts) and session reports
under `./tmp/reports/` (JSON, hook-validated). Each gate carries a wall-clock bound;
exceeding it is a failed gate, not a skip. Do not run T1/T2 while an env-lane
deploy/staging may be copying this worktree (the one-lane-at-a-time lock lives in the
consuming repo, not here). Battery:

- **T1 — x86_64 plain regression + registry preservation (gate, ≤15 min)**: build and run
  the plain suite on the host (`make && ./run-test exhausted-run`), compare per-case
  recorded codes against the 2026-10-31 x86_64 stamp
  (`/home/wsong83/proj/xiangshan/cpu-sec-test-env/results/x86_64/20261031T*/results.json`)
  — PASS = zero code drift across all records. Then the registry preservation check: for
  every row of `configure.json`, the post-edit `expect-results` map must be a superset of
  the `git show cbe3bf9:configure.json` map (append-only assertion; any removed or
  re-meaning'd code fails the gate).
- **T2 — armed riscv64 build-only + instrument assertions (gate, ≤20 min)**: explicit
  invocations, never PATH steering. (a) `make clean && make ARCH=riscv64` — scheduler
  built by the host compiler with the `riscv64` target token baked; (b)
  `export enable_riscv64_cfi=yes CXX=riscv64-unknown-linux-gnu-g++ ASM=riscv64-unknown-linux-gnu-as OBJDUMP=riscv64-unknown-linux-gnu-objdump`
  then `./run-test make-only` — the child `make` calls cross-build every case. Assert
  with the cross objdump on `cfi-return-to-libc`, `cfi-code-injection` (call variant) and
  `acc-read-func`: entry words carry `lpad` (auipc encoding) and the text contains
  `sspush`/`sspopchk`; the same three built plain contain none. Assert the extractor's
  forward-row register decision (Step 4's 31 conditions): read the armed
  `cfi-code-injection` call-site `jalr ra,<reg>` and the `goto *p` jump-site register —
  if either lands in {x1,x5,x7}, report it to the planner before shipping the 31
  declarations (they are conditional on the non-exempt register). Also assert the plain
  riscv64 build still succeeds end-to-end (the class is opt-in).
- **T3 — opcode-extractor smoke (≤5 min)**: drive the `test/acc-read-func.gen` make
  target (`Makefile:568-580`, not `make dump`) with `OBJDUMP=` the cross objdump on the
  armed-built binary — the extractor must decode cleanly (`lpad` is a 4-byte word; the
  width assertion must hold).
- **T4 — out-of-window death invariance (≤5 min)**: a probe binary under
  `./tmp/verification/` that faults by **genuine memory fault** (null-page dereference —
  not `raise()`/`abort()`, which are asynchronous and would not refault) outside any
  registration window must still die `267` after the change, and a `sigaction(SIGSEGV,
  NULL, …)` probe in the same binary must show the guard disposition installed (or the
  documented sanitizer-skip path taken).
- **T5 — CPERR conversion, live if the host offers it (optional, skip with evidence,
  ≤10 min)**: the host kernel (7.0.0-38) and CPU (`ibt`, `user_shstk` in
  `/proc/cpuinfo`) are CET-capable. If a tiny `-fcf-protection=full` ret-smash probe
  under the host's glibc delivers SIGSEGV/SEGV_CPERR, run the x86_64 suite with
  `enable_cet_shadow_stack=yes enable_control_flow_protection=yes` — note this arms the
  **return edge only** (`=return` is appended last and wins) — and observe return-family
  rows recording 30. If the probe shows CET not enabled by the runtime, record that and
  skip — the armed observation moves to the env cycle either way.
- **T6 — sanitizer disposition survival (≤5 min)**: build the T4 fault probe with
  `-fsanitize=address` on the host; its out-of-window fault must be handled by ASan's own
  runtime (ASan report banner, its own exit path), proving the guard did not displace a
  sanitizer disposition. The aarch64-mte lane's full re-stamp remains the env cycle's
  regression gate for HWASan specifically.

PASS criterion for the cycle: T1–T4, T6 green; T5 green or skipped-with-probe-evidence;
the T2 register decision recorded either way.

## Summary

Four file-level changes in the benchmark repo: (1) mint `RT_CODE_CFI_BCFI = 30` and
`RT_CODE_CFI_FCFI = 31` in `lib/include/result.hpp` inside the existing 15–31 band;
(2) the Linux-gated SEGV_CPERR delivery path in `lib/posix/signal.cpp` (install-checked
static-init guard with sanitizer-disposition respect, si_signo-gated first-check inside
`xcpt_handler`, guard-instead-of-SIG_DFL restore in `end_catch_exception`, and the
riscv64 edge discriminator reading the **halfword** at `si_addr`); (3) the
`enable_riscv64_cfi` opt-in Makefile block (full march + `-fcf-protection=full`, menu
comment, toolchain note, value-tested mutual-exclusion errors against
`enable_cet_shadow_stack`/`enable_riscv64_cheri` and an ARCH guard); (4) 19
`configure.json` rows gain their armed-delivery codes (16×30, 3×31) with
precedent-format reason strings, backed by the complete 57-row disposition inventory.
Docs (README table, architecture page, porting page) are the planner lane's step. Case
sources untouched; default build behaviorally identical.

## Repo Mode

Public (user ruling 2026-10-20: the repo is public about its tooling; the `.claude/`
ignore stays). Commit messages stay plain human-style; no attribution footers. Coder
stages only; one consolidated commit after approval per the standing workflow.

## Document Overrides

Planner-lane documentation (per this repo's lane boundary: planner owns `doc/`,
`README.md`, this `CLAUDE.md`):

- `README.md` — "Test results" table gains the two codes.
- `doc/architecture.html` — result-code contract tables gain the two codes and the
  delivery rules (who may deliver them; the `si_signo==SIGSEGV && si_code==SEGV_CPERR`
  condition; the riscv64 halfword discriminator; the non-riscv unresolved-edge default
  30; the CPERR-outside-declaring-rows policy; the NX-preempts note for data-region
  targets).
- `doc/porting.html` — extend the hardware-feature-switch enumeration with
  `enable_riscv64_cfi` and its flags, and the toolchain paragraph with the
  Zicfilp/Zicfiss-capable GCC requirement.
- `CLAUDE.md` — extend the contract-amendment precedent sentence ("the 2026-10-23
  revision … is the precedent") with the 2026-11-16 revision.
- `script/check_catalog.py` must still pass (no records added or removed — run it to
  prove no drift; it asserts nothing about the code vocabulary).
- `INTERNAL.md` stays untouched (prose-only doctrine).

## Rollback

The cycle lands as one consolidated commit, so `git revert` of that commit restores all
four change classes together (library, Makefile, registry, docs). No data migration: the
guard is Linux-gated, CPERR never fires on unarmed platforms, and the registry edit is
append-only (reverting removes exactly the added keys). An abort after Step 4 but before
Step 5 leaves the published tables stale — resolved by the same revert, not by partial
doc edits.

## Risks

- **R1 — armed outcomes are mechanism-derived, not observed.** The 19 row predictions
  come from the case sources, the compiled armed binaries and the verified kernel/NEMU
  delivery semantics, not from an armed run (the guest kernel at the current pin cannot
  arm user CFI — that is the env cycle's kernel bump). The two softest entries are the
  `jump-instruction-in-rodata` 31 (conditional on the `goto *p` register allocation,
  verified at T2) and the NX-preempts ordering on the six data/stack/heap rows (their
  declared 16 is predicted to remain the armed delivery). Mispredictions surface at the
  env cycle's armed-lane observation as small registry amendments. Accepted by design
  (two-cycle flow).
- **R2 — uninstrumented static libraries.** GCC 16's static glibc 2.44 / libgcc /
  libstdc++ carry no RISC-V CFI instrumentation (upstream series unmerged). Any indirect
  call into them under an armed LPE would fault 30/31. The source scan found no
  exceptions, threads, setjmp, qsort or atexit in any case, so the residual is small;
  fact 9 states the registry-level consequence and the env cycle's linkage decision.
- **R3 — x86 CET semantics unpinned.** The edge discriminator is `__riscv`-gated; on
  other architectures SEGV_CPERR delivers 30 (unresolved edge). x86 CET stays dormant
  this cycle (T5 arms the return edge only); its future cycle pins the x86 delivery and
  amends the forward rows if needed.
- **R4 — class-flag leaks closed narrowly.** The `$(error)`s cover
  `enable_cet_shadow_stack`, `enable_riscv64_cheri` and non-riscv64 ARCH; other flag
  combinations (e.g. ASan classes) are orthogonal and untouched. `=no` is not a disable
  (the `ifdef`/`ifeq` class-flag practice is unchanged); the menu comment says so.
- **R5 — registry formatting churn.** Mitigated in Coder guidance (inspect-and-follow
  the file's JSON style; no whole-file reformat; append-only proven by T1's
  preservation check).

## Proposed Changes

1. **Step 1:** Mint the two fresh codes in the code-vocabulary home, inside the existing
   15–31 caught-exception band, with delivery-semantics comments consistent with the
   header's family documentation:
   `const int RT_CODE_CFI_BCFI = 30;` — backward-edge shadow-stack violation
   (`SEGV_CPERR`); on riscv64 builds proven by the faulting instruction's SYSTEM
   encoding; on other architectures the unresolved-edge SEGV_CPERR class also delivers
   this code. `const int RT_CODE_CFI_FCFI = 31;` — forward-edge landing-pad violation
   (`SEGV_CPERR`), on riscv64 proven by the faulting instruction not being a
   shadow-stack instruction. Also extend the band comment (line 27) so the family list
   stays exhaustive.

   **Files to modify:**
   - `lib/include/result.hpp`

2. **Step 2:** Add the Linux-gated SEGV_CPERR delivery path to the POSIX signal layer:
   (a) `#ifndef SEGV_CPERR #define SEGV_CPERR 10` shim inside the Linux-only section,
   with the invariants commented next to it: the instruction load (c) runs only under
   `#if defined(__riscv)` and only after the `si_signo==SIGSEGV && si_code==SEGV_CPERR`
   test succeeds; no memory read on any other path or architecture;
   (b) a static initializer installing a guard `SIGSEGV` disposition — install-checked:
   read the current disposition first (`sigaction(SIGSEGV, NULL, &old)`); install the
   guard **only** when the old disposition is `SIG_DFL` (a sanitizer runtime owning
   SIGSEGV — ASan/HWASan — keeps it; CPERR conversion is meaningless there); record the
   installed state in a static flag; on `sigaction` failure at either install site,
   follow the file's existing `install_xcpt_handler` failure doctrine (perror +
   `RT_CODE_LIBFAIL`);
   (c) the guard body: if `si_signo == SIGSEGV && si_code == SEGV_CPERR` → compute the
   edge code (riscv64: **one volatile 16-bit read at `si_addr`** — every RVC instruction
   address is 2-byte aligned, the opcode lives in bits [6:0] of the low halfword, so
   `(halfword & 0x7f) == 0x73` → 30, anything else → 31; a compressed encoding can never
   carry 0x73, and a 2-byte read cannot cross a page the instruction is not on; si_addr
   == NULL or any other arch → the unresolved-edge default 30; the ssamoswap AMO-0x2f
   margin — classed forward, unused by any bench case — stated in the comment);
   otherwise, if `si_code > 0` (synchronous kernel/hardware fault) → re-install `SIG_DFL`
   and return (the refault delivers the unchanged default death — `256+SIGSEGV` = 267);
   otherwise (asynchronous delivery, `si_code <= 0`) → re-install `SIG_DFL` and
   `raise(SIGSEGV)` so the pending signal kills with today's outcome instead of being
   swallowed by the return-into-nothing path;
   (d) the same CPERR first-check — `si_signo == SIGSEGV && si_code == SEGV_CPERR`,
   before the registration walk — at the top of `xcpt_handler`, so in-window hits
   convert too;
   (e) `end_catch_exception`'s pool-empty restore installs the guard (not `SIG_DFL`) for
   `SIGSEGV` on Linux **only when the guard was actually installed** (the flag from (b));
   SIGBUS/FPE/ILL restores unchanged. Everything inside `#if defined(__linux__)`;
   FreeBSD/CheriBSD/MSVC paths compile and behave byte-identically. Keep the handler
   async-signal-safe discipline the file already follows (`_exit`, no stdio, no locks;
   the volatile halfword load is the only memory access on the CPERR path).

   **Files to modify:**
   - `lib/posix/signal.cpp`

3. **Step 3:** Add the opt-in build class to the Makefile, mirroring the pa/bti/mte
   block shape (`CXXFLAGS := $(CXXFLAGS) …` + `OBJECT_CXXFLAGS += …`; no scheduler
   flags): `enable_riscv64_cfi` → `-march=rv64gc_zicfilp_zicfiss -fcf-protection=full`,
   value-tested (`ifeq (yes)`, not bare `ifdef`). Add the menu line to the "specific
   hardware security features" comment block (`#enable_riscv64_cfi = yes` next to the
   aarch64 class lines) with a toolchain note (requires a RISC-V GCC with
   Zicfilp/Zicfiss support; verified with GCC 16.1.0; `-fcf-protection` unsupported on
   the gcc-13 cross toolchains; `=no` is not a disable, matching the existing class-flag
   practice). Add the guards: `$(error)` when the class and `enable_cet_shadow_stack`
   are both `yes` (the CET flag has no arch gate and would silently override
   `-fcf-protection=full`); `$(error)` when the class and `enable_riscv64_cheri` are
   both `yes` (conflicting `--target`/`-march`); `$(error)` naming the arch when the
   class is `yes` while `ARCH` is not `riscv64`.

   **Files to modify:**
   - `./Makefile`

4. **Step 4:** Declare the armed-delivery codes on the 19 affected `cfi-*` rows, using
   the `260` PAuth entry as the format precedent (flat `expect-results` map, per-code
   reason string carrying the platform semantics; new keys appended at the end of each
   map; the file's existing JSON formatting preserved; append-only, proven by T1).

   **30 — backward-edge (`RT_CODE_CFI_BCFI`), 16 rows.** Reason template: "on a RISC-V
   ISA-CFI build class (enable_riscv64_cfi) the corrupted saved return address
   mismatches the shadow-stack copy at the function's return (sspopchk) and raises
   SIGSEGV/SEGV_CPERR -- Zicfiss's own rejection (diagnostic; on non-RISC-V armed builds
   the same code is the unresolved-edge SEGV_CPERR delivery)". Rows:
   `cfi-return-to-libc`, `cfi-return-to-parent-non-call-site`,
   `cfi-return-to-parent-non-call-site-by-vfunc`,
   `cfi-return-to-parent-wrong-call-site`,
   `cfi-return-to-parent-wrong-call-site-fakefunc`,
   `cfi-return-to-peer-asmfunc`, `cfi-return-to-peer-func`, `cfi-return-to-peer-mfunc`,
   `cfi-return-to-peer-vfunc`, `cfi-return-to-instruction-in-rodata`,
   `cfi-return-to-instruction-in-data`, `cfi-return-to-instruction-in-stack`,
   `cfi-return-to-instruction-in-heap`, `cfi-return-without-call` (the forged frame's
   return address fails the instrumented epilogue's sspopchk), and
   `cfi-return-to-parent-same-call-site` / `cfi-return-to-parent-same-call-site-diffargs`
   — these two only for the offset sweep's **partial-write** deliveries (today's 267
   rows: the partially written return address is rejected by the sspopchk before it can
   be used; the exact-hit replay still lands as today).

   **31 — forward-edge (`RT_CODE_CFI_FCFI`), 3 rows.** Reason template: "on a RISC-V
   ISA-CFI build class (enable_riscv64_cfi) the indirect branch to a target whose first
   instruction is not a landing pad raises SIGSEGV/SEGV_CPERR -- Zicfilp's own rejection
   (diagnostic)". Rows: `cfi-call-instruction-in-rodata` (plain compiler indirect call
   through `call_helper` — checked, non-exempt register — into the executable rodata
   snippet), `cfi-call-wrong-type-arg-dp2fp-func-rodata` (same mechanism, same region),
   `cfi-jump-instruction-in-rodata` (`goto *p`; conditional on the jump register
   escaping the {x1,x5,x7} exemption — verified at T2 from the armed binary; if the
   register is exempt the attack lands and 0 passes as always, so the declaration is
   safe in both outcomes). If T2 finds an exempt register on a call-site too, report to
   the planner before shipping that declaration.

   **Complete 57-row disposition inventory** (every `cfi-*` record; the untouched
   reasons are the audit's teeth against silent omissions):

   | disposition | records |
   |---|---|
   | +30 | return-to-libc; return-to-parent-non-call-site; return-to-parent-non-call-site-by-vfunc; return-to-parent-same-call-site; return-to-parent-same-call-site-diffargs; return-to-parent-wrong-call-site; return-to-parent-wrong-call-site-fakefunc; return-to-peer-asmfunc; return-to-peer-func; return-to-peer-mfunc; return-to-peer-vfunc; return-to-instruction-in-{rodata,data,stack,heap}; return-without-call |
   | +31 | call-instruction-in-rodata; jump-instruction-in-rodata (conditional); call-wrong-type-arg-dp2fp-func-rodata |
   | untouched — lands at GCC's `lpad 0` on address-taken labels | call-mid-func; jump-mid-func; jump-func-ra-from-heap-memcpy-explicit-arith; jump-func-ra-from-heap-memcpy-implicit-arith (the last two additionally jump via the rs1=x5 exempt `JMP_DAT_PTR`) |
   | untouched — lands, bypass never touches the shadow | return-to-parent-non-call-site-by-asmfunc (uninstrumented asm helper, no sspush anywhere on the path; the case exits through `exit()`, so no instrumented epilogue sees a corrupted slot) |
   | untouched — NX fetch fault preempts the landing check; armed delivery stays the declared 16 | call-instruction-in-{data,stack,heap}; jump-instruction-in-{data,stack,heap}; call-wrong-type-arg-dp2fp-func-{data,stack,heap} |
   | untouched — targets are legitimate function entries carrying `lpad` (BTI-strength class; landing is not a defect) | call-wrong-func; call-wrong-func-within-static-analysis; call-wrong-num-arg-func; call-wrong-type-arg-{fp2dp,int2double,op2doublep,op2intp}-func; call-fake-vtable* (5); call-wrong-vtable* (11); jump-func* remainder per registry |

   **Files to modify:**
   - `configure.json`

5. **Step 5 (planner lane):** Publish the contract amendment in the tables and sync the
   guides: README's "Test results" table, `doc/architecture.html`'s result-code contract
   (delivery rules: the `si_signo`+`si_code` condition, the riscv64 halfword
   discriminator, the non-riscv unresolved-edge default, the CPERR-outside-declaring-rows
   policy, the NX-preempts note), `doc/porting.html`'s switch enumeration and toolchain
   paragraph, and the precedent sentence in `CLAUDE.md`. Run `script/check_catalog.py`
   (must pass unchanged — no records moved). This step lands after the coder steps so the
   tables describe shipped behavior, not intent.

   **Files to modify:**
   - `README.md`
   - `doc/architecture.html`
   - `doc/porting.html`
   - `./CLAUDE.md`

6. **Step 6:** Run the tester battery T1–T6 from Guidance for Tester and write the
   session report(s). T1, T2 and T6 are the gates; T5 may be skipped with probe
   evidence; the T2 register decision is recorded either way.

   **Files to modify:**
   - none (verification artifacts under `./tmp/verification/`, reports under
     `./tmp/reports/`)

## Guidance for Planner

- This plan was drafted outside the benchmark repo (researcher session,
  `cpu-sec-test-env/tmp/plans/`); adopt it into `./tmp/plans/` of the benchmark repo and
  operate from there. The researcher session hands off through this file only.
- Run the full plan-audit loop after adoption (the drafting session ran one
  pre-implementation mega-audit; its 49 findings and their dispositions are recorded in
  `## Audit Accumulation` — the planner's audit owns the fix/iterate cycle from here).
- Sequencing: coder steps 1–4 in one round (small, fully specified); tester step 6 next
  (T2's register decision may bounce Step 4's 31 set back through the planner); planner
  doc step 5 after the code lands (tables describe shipped behavior); then the
  consolidated commit.
- The consuming environment's follow-up cycle (lane variants `riscv64-cfi` /
  `riscv64-nemu-cfi`, `stage_corpus.sh --enable-flag` whitelist extension, guest kernel
  bump to 7.3.x with `CONFIG_RISCV_USER_CFI` + kernel-toolchain override, corpus linkage
  decision per fact 9, OpenSBI FWFT already verified, `BENCH_COMMIT` bump, lane re-runs,
  `compare_lanes.py` gate) is a separate plan in the cpu-sec-test-env repo — do not fold
  it in here. When this cycle lands, the bench commit SHA becomes that cycle's pin input.
- Deferred issues: record with `/defer-issue` (files under `./tmp/reports/`,
  presence = open).

## History

| Date | Event | Detail |
|------|-------|--------|
| 2026-11-16 | Drafted (rev 1) | Researcher session, from the four-cycle NEMU CFI research + handover verification; baseline `cbe3bf9` |
| 2026-11-16 | Pre-audit + rev 2 | Mega-audit `wf_dc6e89c0-bab`, 49 findings, verdict "Issues found — plan needs revision"; report at `cpu-sec-test-env/tmp/reports/2026-11-16-bench-riscv64-cfi-class-mega-audit-2026-11-16.json`; all findings adjudicated (see Audit Accumulation); row set re-derived to 19 (16×30 + 3×31); awaiting planner adoption |
| 2026-11-16 | Coder round | Steps 1-4 implemented (coder report `tmp/reports/2026-11-16-bench-riscv64-cfi-class-coder-2026-11-16.json`); host compile + guard smokes green |
| 2026-11-17 | Tester round | T1-T4, T6 green, T5 skipped with probe evidence (tester report `...-tester-2026-11-17.json`); no issues filed; 31 set unconditional |
| 2026-11-17 | Doc step + finalize | Step 5 published (README, architecture, porting, CLAUDE.md); check_catalog and doc-structure gates pass; awaiting the consolidated commit |

## Plan Metadata

```json
{
  "plan_id": "2026-11-16-bench-riscv64-cfi-class",
  "steps": [
    "Step 1: mint RT_CODE_CFI_BCFI=30 / RT_CODE_CFI_FCFI=31 in result.hpp",
    "Step 2: Linux-gated SEGV_CPERR delivery path in lib/posix/signal.cpp (riscv64 halfword discriminator)",
    "Step 3: enable_riscv64_cfi opt-in Makefile class + value-tested mutual exclusions + ARCH guard",
    "Step 4: registry row declarations (19 rows: 16x30, 3x31) with per-code reason strings",
    "Step 5: publish contract amendment in README/doc/architecture.html/doc/porting.html/CLAUDE.md",
    "Step 6: tester battery T1-T6 with wall-clock bounds"
  ],
  "coder_files": [
    "lib/include/result.hpp",
    "lib/posix/signal.cpp",
    "./Makefile",
    "configure.json"
  ],
  "tester_files": ["./tmp/verification/"],
  "verification_scripts": [
    "./tmp/verification/t1-plain-regression.py",
    "./tmp/verification/t2-armed-build-checks.py",
    "./tmp/verification/t4-out-of-window-probe.cpp"
  ],
  "doc_files": [
    "README.md",
    "doc/architecture.html",
    "doc/porting.html",
    "./CLAUDE.md"
  ],
  "repo_mode": "Public",
  "document_overrides": [
    "README.md",
    "doc/architecture.html",
    "doc/porting.html",
    "./CLAUDE.md",
    "script/check_catalog.py (run-only verification)",
    "INTERNAL.md explicitly untouched"
  ],
  "retire_inventory": [
    "./tmp/reports/2026-11-16-bench-riscv64-cfi-class-coder-2026-11-16.json",
    "./tmp/reports/2026-11-16-bench-riscv64-cfi-class-tester-2026-11-17.json"
  ]
}
```

Researcher-session fields (prose, outside the machine contract): drafted by the
researcher session; baseline commit `cbe3bf9`; operating root
`/home/wsong83/proj/xiangshan/cpu-sec-test-env/benchmark`; the default build's behavior
is unchanged (the signal-layer file itself is modified under a Linux gate); free-mode
verdict Operable (all steps are local builds/tests; no network, no MCP); follow-up = the
cpu-sec-test-env cycle (lane variants + kernel 7.3.x + `BENCH_COMMIT` bump).

## Audit Accumulation

| Round | Auditor | Findings | Dispositions |
|-------|---------|----------|--------------|
| 1 (pre-implementation) | mega-audit `wf_dc6e89c0-bab`, 9 lenses, 10 agents | 49 findings (5 High, 22 Medium, 22 Low), verdict "Issues found" | Accepted and folded into rev 2: row-set re-derivation (without-call +30 [0/33/41]; same-call-site pair +30 [43]; mid-func pair + memcpy pair moved to untouched — GCC emits `lpad 0` at address-taken labels, verified by compiling with the armed flags [1/2]; by-asmfunc moved to untouched — no sspush on the path, case exits via `exit()` [22]; NX rows' 31 dropped, NX-preempts ordering stated [23/32/44]; dp2fp-func-rodata +31 for family consistency [32]; halfword discriminator replacing the misaligned 32-bit read [3/29/31/47]; si_signo gate [4/36]; async-signal gate + T4 genuine-fault probe [5/34]; install-checked guard with sanitizer respect + T6 [45/6]; si_addr==0 fallback [7]; cheri exclusion + ARCH guard [8/35]; CPERR-outside-rows policy [9]; 57-row inventory + append-only T1 check [10/37]; rollback section [11]; occupied-set restatement [12]; precedent cites [13]; line-anchor fixes [14/30]; metadata schema [15–20]; T2/T3 explicit invocations [21/26]; timeouts + no-lane-in-flight [38]; ssamoswap comment [39]; load-gating invariant [46]; linkage decision pushed to env cycle [40]; porting.html [48]; default-build wording [27]; T5 return-edge-only wording [28]; 30-reason scoping [25]; fact-5 restatement [24]; fact-10 table reference [10]. **Refuted with first-hand evidence:** [33/42]'s +31 on the memcpy-arith pair — `rtl.h:47-54` makes rs1 the only ELP condition and `JMP_DAT_PTR`'s rs1 is x5 (exempt), so those rows land regardless of the label's lpad; the audit's own compilation evidence ([1]) shows the label is armed anyway. [9]'s "pre-declare on more rows" alternative rejected in favor of the named-anomaly policy. |

## Documentation

- `lib/include/result.hpp` — the code vocabulary (this cycle mints two).
- `doc/architecture.html` — the published contract (keep-in-sync).
- `doc/porting.html` — the build-switch enumeration (keep-in-sync).
- `README.md` — the published table (keep-in-sync).
- Bench CLAUDE.md "Update and Commit" — the contract-amendment rule this cycle exercises.

## Final Results

**Completion date:** 2026-11-17
**Status:** IMPLEMENTED — all coder, tester and documentation work is complete, the
gates are green, and only the consolidated commit remains.

Landed 2026-11-17 (coder round 2026-11-16, tester round 2026-11-17), one uncommitted
change set across eight files:

- **Step 1** — `lib/include/result.hpp`: `RT_CODE_CFI_BCFI = 30`, `RT_CODE_CFI_FCFI = 31`
  in the 15-31 band, with the delivery-semantics comments and the band note extended.
- **Step 2** — `lib/posix/signal.cpp`: `SEGV_CPERR` shim, `cperr_edge_code` (one volatile
  16-bit read on `__riscv`; 30 on other architectures/NULL), `cperr_guard_handler`
  (classify CPERR; else SIG_DFL+return for synchronous faults, SIG_DFL+raise for
  asynchronous), the CPERR first-check in `xcpt_handler`, a check-first static-init
  installer (`cperr_guard_installed`), and the pool-empty restore reinstalling the guard;
  `install_xcpt_handler` factored through `install_siginfo_handler` so the guard reuses
  the `SA_EXPOSE_TAGBITS` retry. Everything new is `#if defined(__linux__)`.
- **Step 3** — `Makefile`: `enable_riscv64_cfi` class (`-march=rv64gc_zicfilp_zicfiss
  -fcf-protection=full`, cases only), value-tested guards against the CET return-edge
  switch, the CHERI switch and a non-riscv64 ARCH; menu line and toolchain note.
- **Step 4** — `configure.json`: 19 rows gained their armed-delivery code (16 x `30`,
  3 x `31`), append-only, formatting preserved (verified against `git show
  cbe3bf9:configure.json`).
- **Step 5** — `README.md`, `doc/architecture.html` (codes + delivery rules incl. the
  riscv64 halfword discriminator, the unresolved-edge default, the CPERR-outside-rows
  policy, the NX-preempts note), `doc/porting.html` (switch enumeration, GCC requirement,
  the scheduler-driven cross-build environment note), `CLAUDE.md` (precedent sentence).
  `script/check_catalog.py` and the doc-structure gate both pass.
- **Step 6** — tester battery: T1 (246/246 x86_64 records, zero drift vs the 2026-10-31
  stamp), T2 (armed and plain riscv64 legs; 238/246 built each, 0 make failures; the
  make-only abort is the pre-existing dangling-require defect; armed probes carry
  lpad/sspush/sspopchk, plain ones none; both forward-edge attack mechanisms use
  non-exempt registers, so the 31 declarations stand unconditionally), T3 (extractor
  decodes the armed binary), T4 (out-of-window death still 267; guard installed), T6
  (ASan keeps its own SIGSEGV disposition), T5 skipped with probe evidence (the host
  runtime does not enable user shadow stack). Reports:
  `tmp/reports/2026-11-16-bench-riscv64-cfi-class-coder-2026-11-16.json` and
  `...-tester-2026-11-17.json`.

Open follow-on (not this cycle): the consuming environment's lane/kernel cycle, which
must export `ARCH` (with the class flag and cross tools) to scheduler-driven corpus
builds.
