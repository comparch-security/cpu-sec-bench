# Plan: Bench — the LP-enabled corpus class (Zicfilp-only measurement), gated on the musl-CFI toolchain probe

**Plan ID:** 2026-11-26-bench-lp-enabled-class
**Created:** 2026-11-26
**Restructured:** 2026-11-27 (after the drafting-time feasibility probes; see History)

## Immediate Actions

**Planner doc sync: DONE (2026-11-28, this lane).** README gained the
build-class subsection (both class values, the two-dimension confound, the
`-Wl,--allow-multiple-definition` note, the scheduler-uninstrumented make
order) and the 31-sentence update; `doc/architecture.html` gained the 31
update, the two-blob arming narrative, and the zicfilp-only-delivery note;
the identifier sweep surfaced `doc/porting.html`'s stale "LPE arming deferred
until a CFI-built libc exists" claim — replaced with the two-condition
description. No counts anywhere.

**Tester:** the G0-G3 gates per Guidance for Tester —
- G1 (the load-bearing tooth): SS-class `signal.o` compiled from `HEAD`
  (pre-edit — none of the plan's files are committed) vs from the edited
  worktree, `cmp` byte-identical. The Makefile grew but the SS class's
  `-march=rv64gc_zicfilp_zicfiss -fcf-protection=full -DCSB_CFI_SELF_ARM`
  recipe is untouched (round-4 census `knob-armed-unchanged` green); the
  canary proves it at the object level.
- The LP blob's object-level static verification (disassembly shape:
  `lpad 0` at `cfi_self_arm_entry`, the 80/81 immediates, `ENABLE|LOCK = 5`
  comparisons, no `sspush`/`sspopchk`).
- G0: consume the standing gate evidence (round-3 GO 14/14 with the C99
  cache tooth demonstrated live; round-4 census `gate-cache` re-confirms the
  staging) — re-run the gate script only if the cache looks stale.
- G2/G3: consume the round-4 census evidence (16/16 end-to-end, 393.8 s,
  rc=0) and independently spot-check; G3's diff scope is now the three
  source files, the plan-owned verification scripts, AND the three synced
  docs (`README.md`, `doc/architecture.html`, `doc/porting.html`) — nothing
  else.

## Issue Log

| Issue | Status | Found | Resolved | Resolved By |
|-------|--------|-------|----------|-------------|
| [static-libcfi-common-symbol-collision](./tmp/reports/2026-11-26-bench-lp-enabled-class-static-libcfi-common-symbol-collision.json) | Resolved | 2026-11-28 | 2026-11-28 | [coder round 4](./tmp/reports/2026-11-26-bench-lp-enabled-class-coder-2026-11-28-4.json) — the `-Wl,--allow-multiple-definition` link flag (landed Makefile:496, link-only, with the interposition-rationale comment) makes all 19 vtable/vfunc records link: census 16/16, 246/246 records built, 145 staged units, 2978 data-reloc entries lpad-prefixed. Finding (round 3): the corpus's global-var tentatives (`cfi.hpp:24` `cfi_offset` unconditional; `builtin.hpp:26` `ra_addr` macro-guarded) are strong under GCC 16 `-fno-common`, and a static archive cannot absorb what the shared `.so` absorbed by interposition; the flag is the exact interposition semantics (case object precedes the archive in every rule → first-wins = the case's definition; every conflicting symbol is a zero-initialised tentative, so the winner is byte-equivalent). `-fcommon` measured dead (GCC 16 silently ignores it); the extern-macro route only covers `ra_addr`. |
| [musl-cxx-c99-stdlib-disabled](./tmp/reports/2026-11-26-bench-lp-enabled-class-musl-cxx-c99-stdlib-disabled.json) | Resolved | 2026-11-28 | 2026-11-28 | [coder round 3](./tmp/reports/2026-11-26-bench-lp-enabled-class-coder-2026-11-28-3.json) — the gate's libstdc++ stage is C99-on (cache tooth verified) and `lib/common/temp_file.cpp` builds; the corpus build proceeds past the round-2 wall to 126 staged units. |
| [step3-census-scheduler-check-sysinfo-echo](./tmp/reports/2026-11-26-bench-lp-enabled-class-step3-census-scheduler-check-sysinfo-echo.json) | Resolved | 2026-11-28 | 2026-11-28 | [coder round 3](./tmp/reports/2026-11-26-bench-lp-enabled-class-coder-2026-11-28-3.json) — the line-scoped `scheduler-uninstrumented` check passes. |
| [libcfi-a-clean-coverage](./tmp/reports/2026-11-26-bench-lp-enabled-class-coder-2026-11-28-2.json) | Resolved | 2026-11-28 | 2026-11-28 | [coder round 3](./tmp/reports/2026-11-26-bench-lp-enabled-class-coder-2026-11-28-3.json) — the `rubbish` entry is unconditional (verified via `make -n clean` listing the archive). |
| [musl-libgcc-bpath-contract-mismatch](./tmp/reports/2026-11-26-bench-lp-enabled-class-musl-libgcc-bpath-contract-mismatch.json) | Resolved | 2026-11-28 | 2026-11-28 | [coder round 2](./tmp/reports/2026-11-26-bench-lp-enabled-class-coder-2026-11-28-2.json) — the gate staged the flat `build/musl-cfi/libgcc/lib64/lp64d/` contract, the mandated `-B$(MUSL_CFI_ROOT)/libgcc` was used by the landed knob (`make -n` verified), and the STL probe linked and ran `STL-OK 11` on it. |
| *(design cycle — no filed defects)* | Open→gated | 2026-11-26 | — | The XiangshanLab release matrix needs the zicfilp-only row exercisable: LPE is process-wide at arm time, so an uninstrumented libc faults at its first indirect call — the row needs an instrumented libc (musl + GCC 16 `-fcf-protection=branch`; corrected from the draft's `=full` on 2026-11-27, see OQ2 in History). Step 1 is a hard feasibility gate; the class work follows only on GO. The dynamic measurement itself runs env-side (the `riscv64-cfi-zicfilp` lane from `2026-11-26-env-granular-cfi-platforms`), not in this plan. |

## Guidance for Coder

**Files to modify:**

| File | Why |
|------|-----|
| `./lib/posix/signal.cpp` | the LP self-arm blob variant (macro-selected; SS path byte-identical) |
| `./Makefile` | the `enable_riscv64_cfi=zicfilp` class knob (the Step-1 recipe verbatim, the musl pins, the static libcfi link) |
| `./.gitignore` | the `/build/` cache line (new build-cache convention this plan introduces) |

**Rules for this plan:**

- **Compile-level + static analysis only.** No lane runs, no boots, no registry
  outcome changes land here; the dynamic zicfilp-only row is the env successor
  cycle's product, and any declaration amendments follow it (the established
  rhythm: env measures → bench declares). `configure.json` is untouched.
- **Step 1 is a hard GO/NO-GO gate.** Run
  `python3 ./tmp/verification/2026-11-26-bench-lp-enabled-class-step1-gate.py`
  (scripted check; ~20-30 min on first run — it fetches and builds the pinned
  musl-CFI toolchain under `build/musl-cfi/`, then runs and censuses the probe).
  Exit 0 = GO (continue to Step 2); non-zero = **STOP and report** — the census
  evidence lines are the facts the plan returns to the user. No partial class
  work before a GO.
- **Do not touch `README.md`, `doc/**`, or `CLAUDE.md`** — documentation is the
  planner's lane (Guidance for Planner below). Flag doc gaps in your session
  report; never close them.

**Step-by-step with verification:**

1. **Step 1:** Run the musl-CFI toolchain gate script and record its verdict.
   The script is authoritative; its phases (all idempotent, cached under
   `build/musl-cfi/`, invalidated wholesale when any pin moves):
   1. Fetch musl 1.2.6 (`https://musl.libc.org/releases/musl-1.2.6.tar.gz`,
      sha256 `d585fd3b613c66151fc3249e8ed44f77020cb5e6c1e635a616d3f9f82460512a`)
      — verify the sha256 before any build; refuse a mismatch loudly. (The
      pins comment records the CVE dispositions: CVE-2026-40200 is 32-bit-only,
      N/A on riscv64; CVE-2026-6042 is an iconv DoS the corpus cannot reach;
      CVE-2025-26519 is fixed in 1.2.6.)
   2. Build musl with the GCC 16 cross, `CFLAGS="-march=rv64gc_zicfilp
      -fcf-protection=branch"`, `--disable-shared`, installed as a canonical
      sysroot (`prefix=/usr DESTDIR=…` → `sysroot/usr/include`, `sysroot/usr/lib`).
   3. Build the binutils shim: musl-prefixed symlinks to the pinned toolchain's
      own binutils (`as ld ar ranlib nm objcopy strip readelf objdump` — the
      GCC build searches `${target}-ar`-style names; binutils are libc-agnostic).
   4. Configure the GCC 16.1.0 source tree (the pinned toolchain's own source,
      resolved `../../riscv-gnu-toolchain/gcc` from the bench root, asserted
      `BASE-VER` == the cross g++'s reported version) for
      `--target=riscv64-unknown-linux-musl`, C-only, with
      `--with-build-sysroot`/`--with-sysroot` at the musl sysroot,
      `--with-as`/`--with-ld` at the shim, and the non-essential target
      libraries disabled; `make all-gcc`.
   5. `make -C <build>/riscv64-unknown-linux-musl/libgcc all NM=<shim-nm>
      SHLIB_LINK=` — **the measured-exit-0 invocation form**: `--with-nm` is
      not a GCC top-level option (`NM_FOR_TARGET` comes via the environment
      into the `libgcc.map` rule's build-dir wrapper only at configure time),
      and an empty-value `SHLIB_LINK=` override does not survive the top-level
      MAKEFLAGS forwarding, so the gate invokes the libgcc build at the subdir
      level where the override measurably lands (exit 0, `libgcc.a` +
      `libgcc_eh.a` produced). The `-static` corpus never links `libgcc_s.so`.
   6. Build the standalone musl-targeted libstdc++ from the same source
      (`libstdc++-v3/configure --host=riscv64-unknown-linux-musl`, the cross
      g++ as `CC`/`CXX`, `--sysroot=<musl>` **inside CFLAGS/CXXFLAGS/LDFLAGS**
      — `--with-sysroot` alone does not reach the compile lines and the
      glibc-shaped `__has_include(<sys/single_threaded.h>)` branch then links a
      glibc-only symbol —, **`-nostdinc++` inside CXXFLAGS** — without it the
      stock g++'s glibc-configured C++ wrapper chain intercepts configure's
      C-header probes (`<stdlib.h>` → `cstdlib` → glibc `os_defines.h` →
      `__GLIBC_PREREQ` error) and every C99 detection lands `no`
      (measured, coder round 2; the cache tooth below catches it) —,
      `--enable-clocale=generic` — the gnu locale model
      does not compile against musl's ctype tables —, `--disable-shared
      --disable-libstdcxx-pch --disable-multilib --disable-rpath`), installed
      to `build/musl-cfi/cxx/` as `include/` + `include-target/` (the
      `<triple>/bits/c++config.h` dir) + `lib/libstdc++.a`. The stage's cache
      verifies `_GLIBCXX11_USE_C99_STDLIB` is **defined** in the staged
      `c++config.h` and rebuilds the stage when not.
   7. Compile, link and RUN the STL probe under qemu-user (the corpus's STL
      set — `<map> <set> <vector> <string> <iostream>` — plus the corpus's
      C99 surface (`<cstdlib>` `std::strtoll`, the `lib/common/temp_file.cpp`
      usage) and a designed
      indirect call to an `lpad`-prefixed benign target and a mid-function
      attack position; the class's exact flag set including `-std=c++11`):
      the run must exit 0 and print its `STL-OK` marker.
   8. The lpad census (the feasibility evidence): `lpad` count > 0 and
      `sspush`/`sspopchk` count == 0 in the probe binary AND in the musl
      `libc.a`; plus the **data-reloc function-entry check** — every
      `STT_FUNC` symbol referenced by an `R_RISCV_64`/`R_RISCV_32` relocation
      from a data section (`.data*`, `.rodata*`, `.data.rel.ro`;
      `.eh_frame*`/`.gcc_except_table`/`.sframe` excluded) must carry `lpad`
      as its entry instruction, in the probe binary and in every `libc.a`
      member that carries such references. This is the
      "uninstrumentable-codegen" detector: a data-referenced function without
      an `lpad` entry is a NO-GO fact.
   → coder verify (scripted): the gate script itself — exit 0 plus its
     `PASS <label>` evidence lines are the GO record; a NO-GO exit ends the
     plan (report the evidence, no Step-2 work).

2. **Step 2:** The LP class — three edits, in this order.
   - **`lib/posix/signal.cpp`** — the LP blob variant, macro-selected so the
     SS path compiles byte-identical:
     - The existing SS block's guard
       `#if defined(__linux__) && defined(__riscv) && defined(CSB_CFI_SELF_ARM)`
       gains `#elif defined(__linux__) && defined(__riscv) &&
       defined(CSB_CFI_SELF_ARM_LP)` for the LP blob. The shared syscall
       numbers (`CSB_SYS_PRCTL 167`, `CSB_SYS_EXIT_GROUP 94`) stay defined in
       whichever branch compiles — no duplicate-definition path.
     - The LP fallback defines (the GCC 16 sysroot's `linux/prctl.h` lacks
       them — measured, same as the env probe found; the comment names the
       pinned kernel header as source of truth,
       `kernel/include/uapi/linux/prctl.h:405-419` of the env tree's built
       kernel): `PR_GET_CFI 80`, `PR_SET_CFI 81`,
       `PR_CFI_BRANCH_LANDING_PADS 0`, `PR_CFI_ENABLE (1UL<<0)`,
       `PR_CFI_DISABLE (1UL<<1)`, `PR_CFI_LOCK (1UL<<2)`.
     - The blob (file-scope asm, same shape as the SS blob — `.init_array`
       carries one pointer to the label, the code lives in `.text`,
       `lpad 0` first, `exit_group(RT_CODE_LIBFAIL)` on any failure):
       reserve a 16-byte stack slot; `PR_GET_CFI(80, LANDING_PADS(0), &slot)`
       — rc < 0 ⇒ zicfilp not advertised ⇒ fail (the env probe's measured
       readiness signature); `PR_SET_CFI(81, 0, ENABLE|LOCK = 5)` — rc < 0 ⇒
       fail; disarm canary `PR_SET_CFI(81, 0, PR_CFI_DISABLE = 2)` — a clear
       that **succeeds** proves the lock failed ⇒ fail (the SS blob's
       lock-proof pattern); `PR_GET_CFI` readback into the slot — the slot
       must equal `ENABLE|LOCK = 5` ⇒ else fail; `addi sp,sp,16; ret`.
       (a7 = 167 prctl, a0 = option, a1 = selector, a2 = value-or-pointer,
       a3/a4 = 0; `ecall`; the GET's arg3 is a **user pointer** — measured.)
     - `begin_catch_exception_common`'s self-check block gains the LP branch:
       under `CSB_CFI_SELF_ARM_LP`, after the SS branch, a
       `syscall(167, 80, 0, &out, 0, 0)` (or the inline `ecall` form) whose
       rc and `out` must show `ENABLE|LOCK = 5`, else
       `exit(RT_CODE_LIBFAIL)` — the dead-`.init_array`-entry detector, the
       LP analogue of the `ssrdp` readback. Guarded strictly inside the
       existing `__linux__/__riscv` block so every other build is untouched.
     - **Verify the prctl numbers against the guest kernel's headers at
       implementation** (`kernel/include/uapi/linux/prctl.h` +
       `arch/riscv/kernel/usercfi.c` of the env tree's built kernel) and
       record them in the source comments — the env plan's probe verifies the
       same numbers independently; the two must agree.
     → coder verify (auto): the SS block's preprocessed text is unchanged —
       `g++ -march=rv64gc_zicfilp_zicfiss -fcf-protection=full -DCSB_CFI_SELF_ARM
       -O2 -E lib/posix/signal.cpp` (the SS-class flag set, GCC 16 cross)
       diffs clean against the same pre-edit invocation's output saved first;
       and the LP blob's assembly appears only under
       `-DCSB_CFI_SELF_ARM_LP` (grep the `-E` output for `PR_GET_CFI`'s `80`
       fallback block and the blob's `cfi_self_arm_entry` label).
     → tester verify: the SS canary (G1 below) — the compiled SS-class
       `signal.o` is byte-identical pre/post edit.
   - **`Makefile`** — the class knob:
     - A new `ifeq ($(enable_riscv64_cfi),zicfilp)` block beside the existing
       `=yes` block (same location, after the scheduler-flag freeze so the
       scheduler stays uninstrumented), with the same conflict guards as the
       armed class: `enable_riscv64_cheri` conflict, `enable_cet_shadow_stack`
       conflict, `ARCH=riscv64` requirement — each with the established
       `$(error …)` fail-fast form.
     - The block adds, to `CXXFLAGS` (compile+link) and `OBJECT_CXXFLAGS`
       (compile): `-march=rv64gc_zicfilp -fcf-protection=branch
       -DCSB_CFI_SELF_ARM_LP --sysroot=$(MUSL_CFI_ROOT)/sysroot
       -nostdinc++ -I$(MUSL_CFI_ROOT)/cxx/include
       -I$(MUSL_CFI_ROOT)/cxx/include-target`; and to `CXXFLAGS` only (link):
       `-static -L$(MUSL_CFI_ROOT)/cxx/lib -B$(MUSL_CFI_ROOT)/libgcc
       -Wl,--allow-multiple-definition`. The linker flag is the interposition
       translation: the corpus's global-var pattern (`cfi.hpp:24`'s
       unconditional `cfi_offset` tentative, `builtin.hpp:26`'s `ra_addr`)
       is strong under GCC 16 `-fno-common`, and the static archive's copy
       cannot be absorbed the way the shared `.so` absorbs it — the case
       object precedes the archive in every link rule, so first-wins resolves
       to the case's definition, exactly what the shared-lib classes get from
       ELF interposition. (GCC 16 silently ignores `-fcommon` — measured — so
       that route is not available; the alternative extern-in-header fix is a
       `lib/` source change and out of this plan's scope.) No
       `-fPIE`/`-pie` (static musl, non-PIE — the measured probe profile).
       `MUSL_CFI_ROOT ?= build/musl-cfi` (make/env overridable — the env
       successor points it at its staged location; the directory layout is
       the gate script's output contract: `sysroot/`, `cxx/{include,
       include-target,lib}`, `libgcc/` carrying `lib64/lp64d/` copies of
       `libgcc.a`+`libgcc_eh.a` so the `-B` multilib-relative search hits the
       musl archives before the stock ones).
     - The class pins live in the block's comment: the musl release + tarball
       sha256, the GCC source-tree assertion, the shim provenance, and the
       house artifact model (tracked pins + shas; the `build/` cache is
       untracked and invalidated wholesale by any pin move). The comment also
       carries the CVE dispositions from Step 1.
     - cpi/cfi static libcfi: the block sets `dynlibcfi :=
       lib/common/libcfi.a` and `DYNCFI_OPTION := lib/common/libcfi.a`, with
       an `ar rcs` rule compiling `lib/common/cfi.cpp` under
       `$(OBJECT_CXXFLAGS)` (mirroring the Windows `libcfi.lib` precedent —
       no shared-lib closure; self-contained binaries), and `rubbish`
       gains the archive **unconditionally** (outside the class block — a
       non-LP `make clean` also removes a stale LP-mode archive, which the
       env lanes' submodule-clean post-assert would otherwise flag as dirt;
       coder round 2's note).
     - The flag menu comment (near the existing `enable_riscv64_cfi` note)
       gains the `=zicfilp` value and one line on what it selects.
     → coder verify (auto): `make -n ARCH=riscv64 enable_riscv64_cfi=zicfilp
       test/mts-double-free` shows the `-march=rv64gc_zicfilp
       -fcf-protection=branch -DCSB_CFI_SELF_ARM_LP --sysroot=… -static`
       flag set and the scheduler recipe (`make -n run-test`) shows none of
       them; the conflict guards fire (`make ARCH=x86_64
       enable_riscv64_cfi=zicfilp` and the cheri/cet pairings exit with the
       `$(error)` message); `enable_riscv64_cfi=yes` still prints its armed
       flag set unchanged.
     → coder verify (scripted): Step 3's census script (below) — its
       class-knob assertions cover the same ground deterministically.
   - **`.gitignore`** — add the `/build/` line (the cache the gate script and
     the class default create; nothing else changes).
     → coder verify (auto): `git status --porcelain` after a gate-script run
       names nothing under `build/`.
   → tester verify: G2 below (the full LP-class corpus census).

3. **Step 3:** Close-out checks — run
   `python3 ./tmp/verification/2026-11-26-bench-lp-enabled-class-step3-census.py`:
   1. The class knob is accepted (`make -n ARCH=riscv64
      enable_riscv64_cfi=zicfilp` for a representative case prints the LP
      flag set; the same for `=yes` prints the armed set — the two are
      disjoint).
   2. The full LP-class corpus builds in-tree (`./run-test corpus make-only`
      with the GCC 16 cross steered via the environment, as the venue does):
      **zero build failures** — every record's make-status must be success;
      a `1025` build failure against musl is a gate finding, triaged as a
      fix, never a silent skip (the registry is untouched this cycle).
   3. Per-binary census over the staged corpus: `lpad` > 0, `sspush`/`sspopchk`
      = 0, the LP blob's prctl chain present (the `80`/`81` immediates before
      `ecall` in the disassembly), and the data-reloc function-entry check
      green (the Step-1 detector, applied corpus-wide).
   4. `script/check_catalog.py` exits 0 (registry untouched) and
      `git diff --stat` names only `lib/posix/signal.cpp`, `Makefile`,
      `.gitignore` and the verification scripts.
   → coder verify (scripted): the census script's exit 0 with its per-check
     evidence lines.
   → tester verify: G2/G3 below.

## Guidance for Tester

**Tests to create:**

- **Temporary — `./tmp/verification/2026-11-26-bench-lp-enabled-class-ss-canary.py`**
  (the load-bearing tooth): archive the SS-class `signal.o` compiled from the
  **pre-edit** tree (`riscv64-unknown-linux-gnu-g++ -march=rv64gc_zicfilp_zicfiss
  -fcf-protection=full -DCSB_CFI_SELF_ARM -O2 -I./lib -std=c++11 -c
  lib/posix/signal.cpp`), then after the coder's edits rebuild the same
  object from the edited tree and require **byte-identity** (`cmp`). Any
  drift is a stop-and-diagnose: the armed lanes' records depend on those
  bytes. Archive the pre-edit object by checking it out from `HEAD` (or a
  saved copy made before the coder round), never by trusting a later rebuild.
- **Temporary — the LP blob's static verification:** disassemble an
  LP-class-built `signal.o` and assert the blob shape — `lpad 0` at
  `cfi_self_arm_entry`, the `80`/`81` prctl immediates, the
  `ENABLE|LOCK = 5` comparisons, and no `sspush`/`sspopchk` anywhere in the
  object. (Complements the census's binary-level check with an
  object-level one.)
- **Permanent:** none — this cycle lands no behavior a permanent test would
  own; the dynamic LP measurement and its outcome declarations belong to the
  successor cycles.

**Verification scripts to create:** the SS canary above; optional helper
scripts under `./tmp/verification/` referencing the two plan-owned scripts.

**Tests to investigate for retirement:**

- No test obsolescence identified — no existing test or verification script
  exercises `signal.cpp`'s SS blob bytes or the Makefile's class blocks
  directly; the canary is additive. The tester may identify additional
  candidates during test work.

**Gates (the plan's acceptance evidence):**

- **G0 (Step-1 gate evidence):** the gate script's exit 0 and its evidence
  lines — the four-artifact build logs' tails, the probe's run output
  (`STL-OK` marker), the census numbers (lpad/sspush counts per artifact,
  the data-reloc check's per-symbol result). A NO-GO ends the plan with the
  facts.
- **G1 (SS canary — the load-bearing tooth):** byte-identical SS-class
  `signal.o` pre/post edit (above).
- **G2 (LP class build):** the full corpus cross-builds under the LP class
  with zero build failures; the census reports lpad coverage corpus-wide;
  the blob chain is found in every armed binary.
- **G3:** `script/check_catalog.py` exit 0; `git diff --stat` names only
  `lib/posix/signal.cpp`, `Makefile`, `.gitignore`, and the verification
  scripts.

## Summary

Gives the release matrix its zicfilp-only row. LPE is process-wide at arm
time, so an uninstrumented libc faults at its first indirect call — the row
needs an instrumented libc, and the drafting-time probes (2026-11-27) proved
the full recipe works: musl 1.2.6 builds with the GCC 16 cross under
`-march=rv64gc_zicfilp -fcf-protection=branch`; a musl-targeted libstdc++
(generic locale) and libgcc (subdir build, shared machinery off) come from
the toolchain's own pinned source; the C++ STL probe links fully static,
runs clean under qemu-user, and censuses at 4914 `lpad` / 0 `sspush`. The
class knob `enable_riscv64_cfi=zicfilp` carries that recipe verbatim, the
self-arm blob gains a macro-selected LP variant (the measured
`PR_GET_CFI=80`/`PR_SET_CFI=81` chain — GET-advertisement check, SET
ENABLE|LOCK, disarm canary, GET readback; the SS path stays byte-identical,
canary-proven), and libcfi links statically — no new closure machinery,
self-contained binaries. Compile-level and registry-clean by design; the
dynamic row and the declaration amendments (31/FCFI is the expected headline
of the successor's measurement) belong to the successor cycles.

**Two-dimension confound (stated in the docs):** the LP row differs from the
both-armed row in the extension set (zicfilp-only vs zicfiss+zicfilp) *and*
in libc/codegen (musl-CFI static vs glibc-plain dynamic). That is inherent —
an instrumented libc is what makes LPE exercisable — and the registration
wording carries it.

**Alternatives considered and rejected:** `-fcf-protection=full` (demands
zicfiss in `-march`, bakes `sspush` MOPs needing zimop on a zicfilp-only
platform — measured); stock GCC libstdc++/libgcc against musl (glibc-shaped:
locale model, `__GLIBC_PREREQ`, `_dl_find_object` — measured failures);
third-party musl toolchains (new unverified-codegen provenance when the
pinned GCC 16.1.0 source is already the workspace's toolchain origin).
`musl-cross-make` was not adopted for the same provenance reason — its GCC
is a different source tree than the pinned toolchain's.

**Out of scope:** any `configure.json` change; lane or venue changes (env
side); the dynamic measurement; Windows/MSVC paths; the scheduler.

## Repo Mode

Public. The plan archives to the tracked `plans/` at closeout; commit
messages carry the `Plan:` footer per the repo's public-mode convention.
Single consolidated commit at close per the standing doctrine.

## Document Overrides

*(empty — every documented rule is in force; the README and
doc/architecture.html changes are new/updated content in the planner's lane,
not overrides)*

| Document | Rule Overridden | Reason |
|----------|----------------|--------|

## Risks

| Risk | Impact | Mitigation |
|------|--------|------------|
| The Step-1 gate can NO-GO on the census (a data-referenced function without an `lpad` entry — e.g. an asm-authored libc function whose address lands in data) | the LP-class design returns to the user with measured facts | by design a measured stop; the data-reloc check names the symbol |
| The `libgcc.map` edge (shared-libgcc symbol map) needs the measured `NM`+`SHLIB_LINK=` invocation form | the gate script exits non-zero despite healthy archives | the script encodes the measured-exit-0 form; the `-static` corpus never consumes `libgcc_s.so` |
| Corpus sources vs musl headers — the corpus was never built against musl | per-record build failures | the census asserts **zero** build failures; a failure is a gate finding, triaged as a fix, never a silent skip |
| Static libcfi + static musl change the LP class's link profile relative to the other classes | the row's registration wording must state it | the confound note; planner-owned doc sync |
| The prctl constants are verified only against the env tree's built kernel headers until implementation | a wrong constant would fail loudly (code 20) in the successor's measurement, not silently | both this plan and the env plan verify independently against the same headers and must agree; the blob fails closed |
| The static corpus is ~1.7 MB per binary (vs ~100 KB dynamic) — staging size grows | the env successor's share/image sizing | noted for the successor cycle; no bench-side action |

## Proposed Changes

1. **Step 1:** The musl-CFI toolchain gate: fetch/pin, the four-artifact
   build (musl sysroot, binutils shim, musl libgcc, musl libstdc++), the STL
   probe run, the lpad + data-reloc census. **Gate: GO/NO-GO measured here.**
   **Files to modify:**
   - `./tmp/verification/2026-11-26-bench-lp-enabled-class-step1-gate.py`
   → coder verify (scripted): the gate script, exit 0 = GO (evidence lines
     are the record); non-zero = NO-GO, stop and report.
2. **Step 2:** The LP blob variant (macro-selected `CSB_CFI_SELF_ARM_LP`),
   the `enable_riscv64_cfi=zicfilp` class knob with the Step-1 recipe
   verbatim, the static libcfi link, the `/build/` gitignore line.
   **Files to modify:**
   - `./lib/posix/signal.cpp`
   - `./Makefile`
   - `./.gitignore`
   → coder verify (auto): the SS-path preprocessed-text identity check and
     the class-knob flag/ guard checks listed in Guidance for Coder Step 2.
   → tester verify: the SS canary (byte-identical `signal.o`) and the LP
     blob's object-level shape check.
3. **Step 3:** Registry-clean check + full LP-class corpus build + corpus-wide
   census (lpad/sspush, blob chain, data-reloc check) + catalog + diff scope.
   **Files to modify:**
   - `./tmp/verification/2026-11-26-bench-lp-enabled-class-step3-census.py`
   → coder verify (scripted): the census script, exit 0 with per-check
     evidence lines.
   → tester verify: G2/G3.

## Guidance for Planner

**Files to modify:**

- `./README.md`
- `./doc/architecture.html`

**When:** after the coder finishes (sync against the landed Makefile class
block and blob), before `## Final Results`.

**What to sync:**

- `README.md`: a new build-class subsection under "Usage (Linux variants)" —
  the class flag values (`=yes` armed, `=zicfilp` LP-only), the LP class's
  recipe summary (musl-CFI toolchain from pinned sources, static link,
  `-fcf-protection=branch`), and the two-dimension confound note; plus the
  result-code sentence at lines ~151-153 ("31 requires landing-pad
  enforcement that can arm, which needs a CFI-built libc and is not that
  class's platform") gains the LP class as the CFI-built-libc platform that
  can deliver it — with the successor-cycle caveat that the delivery is
  measured env-side first.
- `doc/architecture.html`: the same three touch points — the 31 forward-edge
  sentence (~line 260-263), the `.init_array` blob narrative (~line 338)
  gains the macro-selected LP variant, and the landing-check note (~line
  357) gains the LP class's arming story. No counts, no figures — behavior
  prose only.
- No other doc surface names the class system (`grep` the changed
  identifiers across doc/ and CLAUDE.md at sync time as the sweep).

## History

| Date | Event | Detail |
|------|-------|--------|
| 2026-11-26 | Drafted v1 | Researcher session, from the release-matrix discussion and the LPE process-wide analysis |
| 2026-11-27 | Drafting-time feasibility probes + Phase 3 decisions | Five probes measured the musl-CFI recipe end-to-end (musl 1.2.6 build, pure-`=branch` codegen, musl-targeted libstdc++ via generic locale + `--sysroot` in CFLAGS, mus-targeted libgcc via the subdir build with `NM`+`SHLIB_LINK=` overrides, STL probe run: `STL-OK 11`, 4914 `lpad`/0 `sspush`); five open questions decided with the user: OQ1 GO on the four-artifact recipe, OQ2 `=branch` correction, OQ3 Public repo mode, OQ4 `=zicfilp` class value, OQ5 `CSB_CFI_SELF_ARM_LP` macro name; plan restructured accordingly |
| 2026-11-27 | Gate scripts authored + calibrated | Both plan-owned scripts written and calibrated: the step-3 census proven RED pre-change (4 genuine reds: unhandled knob value, missing guards, unbuilt gate cache) with token-matched flag assertions (substring discrimination cannot separate `-march=rv64gc_zicfilp` from the armed march); the step-1 gate proven GREEN — full build-to-census run exits 0 with 14/14 checks (probe `STL-OK 11`, 4911 `lpad`/0 `sspush`; libc.a 1730/0; `attack_position` unprefixed; 8 data-referenced function entries all lpad-prefixed); three script bugs fixed during calibration (relative toolchain prefix under a foreign cwd, the target-libgcc subdir configure not in `all-gcc`'s wake, `libgcc_eh.a` outside the `all` target once shared is off) — the script now carries all three lessons |
| 2026-11-28 | Spec revision (/update-plan) | Coder round 1: Step 1 GO (14/14, cache-warm rerun), Step 2 blocked on [musl-libgcc-bpath-contract-mismatch](./tmp/reports/2026-11-26-bench-lp-enabled-class-musl-libgcc-bpath-contract-mismatch.json) before any edit (tree pristine); the revision fixes the gate script to stage the flat `build/musl-cfi/libgcc/lib64/lp64d/` contract — the plan text and the `-B$(MUSL_CFI_ROOT)/libgcc` knob literal stay unchanged — and the planner re-verified GREEN (gate 14/14 with flat staging; the coder's reproduction command links rc=0, runs `STL-OK 11`); Issue Log row Fix Planned, counters unchanged |
| 2026-11-28 | Spec revision (/update-plan), round 2 | Coder round 2: Steps 1-2 complete (the knob landed; the SS-path byte-identity proven by object comparison, stronger than the plan's text-diff check), Step 3 blocked on [musl-cxx-c99-stdlib-disabled](./tmp/reports/2026-11-26-bench-lp-enabled-class-musl-cxx-c99-stdlib-disabled.json) plus two smaller findings ([step3-census-scheduler-check-sysinfo-echo](./tmp/reports/2026-11-26-bench-lp-enabled-class-step3-census-scheduler-check-sysinfo-echo.json), the libcfi.a clean-coverage prose note); the revision fixes the gate's libstdc++ configure (`-nostdinc++` in CXXFLAGS — planner root-caused and verified end-to-end: detections yes, define present, strtoll probe links/runs), adds the strtoll probe surface and the C99-define cache tooth, scopes the census's scheduler assertion to the real compile lines, and makes the libcfi.a rubbish entry unconditional in the Step-2 text; the bpath issue flips Resolved on the round-2 evidence |
| 2026-11-28 | Spec revision (/update-plan), round 3 | Coder round 3: the gate re-verified (the cache tooth detected and rebuilt the C99-off staging live), the rubbish amendment landed, and the census ran END-TO-END (389 s) at 15/16 — 126 staged binaries all lpad/sspush/blob-green, 2598 data-referenced function entries all lpad-prefixed — with one red: 19 vtable/vfunc records fail on `cfi_offset`/`ra_addr` multiple-definition ([static-libcfi-common-symbol-collision](./tmp/reports/2026-11-26-bench-lp-enabled-class-static-libcfi-common-symbol-collision.json)); the revision adds `-Wl,--allow-multiple-definition` to the LP class's link flags (planner-measured: GCC 16 ignores `-fcommon`; the flag verified on a failing record — link rc=0, 5220 `lpad`/0 `sspush`, one merged symbol); the three round-2/3 findings flip Resolved on the round-3 evidence |
| 2026-11-28 | Spec revision (/update-plan), round 4 | Coder round 4: the one-delta directive landed (`-Wl,--allow-multiple-definition` at Makefile:496, link-only — verified on the final link line, never on a compile line; the armed class untouched) and the census re-ran END-TO-END (393.8 s) at **16/16 GREEN** — 246/246 records built (the 19 vtable/vfunc records now link), staged units 126 → 145, 2978 data-reloc entries all lpad-prefixed, G2/G3 met; [static-libcfi-common-symbol-collision](./tmp/reports/2026-11-26-bench-lp-enabled-class-static-libcfi-common-symbol-collision.json) flips Resolved on this evidence — no in-scope issues remain; the revision hands the plan to close-out: planner doc sync (README + doc/architecture.html, the static-profile confound and the flag note), then the tester round (G1 SS canary + LP blob object check, G0-G3) |
| 2026-11-28 | Tester round + finalize | [Tester](./tmp/reports/2026-11-26-bench-lp-enabled-class-tester-2026-11-28.json) **SUCCESS 15/15** — G1 the SS-class `signal.o` byte-identical HEAD vs worktree (17120 B both, `cmp` equal; preprocessed token text identical), the LP blob object-verified to shape (`lpad`-first at `cfi_self_arm_entry`, 80/81 immediates, ENABLE\|LOCK==5 readback, zero shadow-stack ops), G2 spot-check green (mts-double-free LP-linked: 5283 `lpad`/0 `sspush`), G0 consumed standing, G3 diff scope exactly the three source files + three synced docs, catalog clean; no issue filed. Planner close-out on the round's evidence: the planner doc sync landed (README build-class subsection + the 31 sentence; architecture.html three touch points; porting.html's stale "LPE arming deferred" claim found by the sweep and replaced), the census script's diff-scope allowlist grew to the six-file set (tester's informational finding), retire_inventory gained this plan's disposable scratch (ss-preproc artifacts, the four lp-* probe scripts, lp-unit/tf-with-D objects, the musl build logs); the three plan-owned verification scripts are deliberately NOT swept — retained machine-local for the successor env cycle. Final Results written; awaiting user approval for /update-and-commit |

## Plan Metadata

```json
{
  "plan_id": "2026-11-26-bench-lp-enabled-class",
  "steps": ["Step 1: the musl-CFI toolchain gate (fetch/pin, four-artifact build, STL probe run, lpad + data-reloc census)", "Step 2: the LP class (CSB_CFI_SELF_ARM_LP blob variant, enable_riscv64_cfi=zicfilp knob with the Step-1 recipe verbatim, static libcfi, /build/ gitignore)", "Step 3: close-out checks (class-knob assertions, zero-build-failure corpus build, corpus-wide census, catalog + diff scope)"],
  "coder_files": ["lib/posix/signal.cpp", "Makefile", ".gitignore"],
  "tester_files": ["./tmp/verification/2026-11-26-bench-lp-enabled-class-ss-canary.py"],
  "doc_files": ["./README.md", "./doc/architecture.html", "./doc/porting.html", "./CLAUDE.md (commit-run Commands sync)"],
  "verification_scripts": ["./tmp/verification/2026-11-26-bench-lp-enabled-class-step1-gate.py", "./tmp/verification/2026-11-26-bench-lp-enabled-class-step3-census.py"],
  "retire_inventory": ["./tmp/reports/2026-11-26-bench-lp-enabled-class-coder-2026-11-28.json", "./tmp/reports/2026-11-26-bench-lp-enabled-class-coder-2026-11-28-2.json", "./tmp/reports/2026-11-26-bench-lp-enabled-class-coder-2026-11-28-3.json", "./tmp/reports/2026-11-26-bench-lp-enabled-class-coder-2026-11-28-4.json", "./tmp/reports/2026-11-26-bench-lp-enabled-class-tester-2026-11-28.json", "./tmp/verification/plan-probe-scratch", "./tmp/verification/2026-11-26-bench-lp-enabled-class-step1-gate.trace", "./tmp/verification/2026-11-26-bench-lp-enabled-class-step3-census.trace", "./tmp/verification/2026-11-26-bench-lp-enabled-class-ss-preproc-after.ii", "./tmp/verification/2026-11-26-bench-lp-enabled-class-ss-preproc-after.o", "./tmp/verification/2026-11-26-bench-lp-enabled-class-ss-preproc.baseline", "./tmp/verification/2026-11-26-bench-lp-enabled-class-ss-preproc-before.ii", "./tmp/verification/2026-11-26-bench-lp-enabled-class-ss-preproc-before.o", "./tmp/verification/lp-ss-preproc.py", "./tmp/verification/lp-blob-check.py", "./tmp/verification/lp-knob-check.py", "./tmp/verification/lp-prctl-dispatch-probe.py", "./tmp/verification/lp-unit.ii", "./tmp/verification/lp-unit.o", "./tmp/verification/tf-with-D.o", "./tmp/verification/musl-build.log", "./tmp/verification/musl-configure.log", "./tmp/verification/musl-install.log"],
  "repo_mode": "Public",
  "document_overrides": [],
  "hard_gate": "Step 1 musl-CFI toolchain feasibility (four-artifact build + probe run + lpad/data-reloc census); NO-GO stops the plan with measured facts",
  "external_gate": "env plan 2026-11-26-env-granular-cfi-platforms D0 readiness fact (measured GO 2026-11-27)",
  "registry_changes": "none this cycle (declarations follow the env successor's measurements)",
  "successors": ["env bump + zicfilp-only LP-class run (the real matrix row + the forward-edge 31 measurements)", "bench declaration amendments for the measured row"],
  "free_mode_assessment": "Not operable — Step 1 fetches the musl tarball and builds a toolchain (network egress beyond api.anthropic.com), which a --free round cannot do"
}
```

## Audit Accumulation

| Counter | Value | Last Updated |
|---------|-------|--------------|
| issues_resolved_since_audit | 5 | 2026-11-28 |
| steps_changed_since_audit | 0 | 2026-11-28 |
| files_changed_since_audit | 3 | 2026-11-28 |

## Documentation

- [README.md](README.md) — user-facing overview; gains the build-class
  subsection (planner-owned sync this cycle).
- [doc/architecture.html](doc/architecture.html) — the CFI narrative touch
  points listed in Guidance for Planner (planner-owned sync).
- [doc/test-catalog.html](doc/test-catalog.html) — untouched this cycle
  (`configure.json` unchanged); `script/check_catalog.py` is the on-demand
  measure.

## Final Results

**Completed:** 2026-11-28 · **Status:** COMPLETED

**What landed** — the zicfilp-only LP-enabled corpus build class, compile-level
and registry-clean by design:

- `lib/posix/signal.cpp` — the macro-selected LP self-arm blob
  (`CSB_CFI_SELF_ARM_LP`): a file-scope asm `.init_array` entry that reads the
  kernel's landing-pad advertisement (`PR_GET_CFI`=80), enables and locks in
  one call (`PR_SET_CFI`=81, `ENABLE|LOCK`=5), proves the lock with a disarm
  canary that must be refused and a status readback that must equal 5, and
  exits `RT_CODE_LIBFAIL` (20) where any step fails; the catch-window LP
  self-check in `begin_catch_exception_common`; the prctl fallback defines
  pinned to the guest kernel's uapi. The SS path is byte-identical
  (G1-proven: the SS-class `signal.o` from `HEAD` and from the worktree
  compare equal at 17,120 bytes).
- `Makefile` — the `enable_riscv64_cfi=zicfilp` class knob: the guards
  (`ARCH=riscv64` required; refuses `enable_riscv64_cheri` and
  `enable_cet_shadow_stack`), the Step-1 recipe verbatim
  (`-march=rv64gc_zicfilp -fcf-protection=branch` against the musl-CFI
  staging — sysroot, cxx includes/lib, flat libgcc — `-static`, non-PIE, and
  the link-only `-Wl,--allow-multiple-definition` with the interposition
  rationale), the static libcfi archive rule, and the unconditional `rubbish`
  coverage so a plain clean removes LP-mode artifacts. The armed class
  (`=yes`) is untouched.
- `.gitignore` — `/build/` (the gate's machine-local staging cache).
- Docs (planner sync, no counts anywhere): README's "Build classes
  (RISC-V ISA-CFI)" subsection and the `31` result-code sentence;
  `doc/architecture.html`'s 31 update, the two-blob arming narrative and the
  zicfilp-only-delivery note; `doc/porting.html`'s two-condition rewrite
  (the sweep replaced the stale "LPE arming deferred until a CFI-built libc
  exists" claim); `CLAUDE.md`'s Commands menu gains the two class forms
  (the commit-run sync).

**Test results:**

- Step-1 gate: **GO 14/14** (standing trace; the C99 cache tooth demonstrated
  live in round 3 — detected a stale stage and rebuilt it).
- Step-3 census: **16/16 GREEN** end-to-end (393.8 s, rc=0) — 246/246 records
  built with zero build failures, 145 staged units all lpad>0 / sspush=0 /
  blob-chain-present, 2,978 data-referenced function entries all
  lpad-prefixed, catalog clean, diff scope green.
- Tester round: **SUCCESS 15/15** ([report](./tmp/reports/2026-11-26-bench-lp-enabled-class-tester-2026-11-28.json))
  — G1 SS-object byte-identity (the load-bearing tooth), the LP blob
  object-verified to shape, a G2 LP spot-check green, G0 consumed standing,
  G3 diff scope exactly the three source files + three synced docs.

**Issues resolved: 5/5, no deferrals.** musl-libgcc-bpath-contract-mismatch
and musl-cxx-c99-stdlib-disabled and step3-census-scheduler-check-sysinfo-echo
and libcfi-a-clean-coverage (coder rounds 2-3), then
static-libcfi-common-symbol-collision (coder round 4, the
`-Wl,--allow-multiple-definition` route after two alternatives measured
dead). The Issue Log table above is the durable record; the linked reports
retire through `/update-and-commit` (Step 9.6 + the post-commit sweep).

**Not this plan (successors):** the env `BENCH_COMMIT` bump and the
`riscv64-cfi-zicfilp` LP-class lane run — the real release-matrix row and the
forward-edge `31` measurements — then the bench declaration amendments from
those measurements. The three plan-owned verification scripts
(ss-canary, step1-gate, step3-census) are deliberately retained machine-local
(`tmp/`, gitignored) for that cycle; everything under `retire_inventory` rides
the close-out sweep.
