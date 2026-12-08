# Plan: Bench — the `=both` LPE arm (split the armed class: `=zicfiss` keeps the glibc armed class, `=both` moves to the static musl staging and arms both edges) and the deferred prose

**Project:** cpu-sec-bench (the `benchmark/` submodule of cpu-sec-test-env)
**Plan ID:** 2026-12-06-bench-both-lpe-arm
**Created:** 2026-12-06

## Issue Log

| Issue | Status | Found | Resolved | Resolved By |
|-------|--------|-------|----------|-------------|
| [both-class-calibration-anchor](./tmp/reports/2026-12-06-bench-both-lpe-arm-both-class-calibration-anchor.json) | Resolved | 2026-12-06 (coder round 1 retry) | 2026-12-06 | tester (G5: anchor gate `SELF_ARM \|\| SELF_ARM_BOTH` live) |
| [both-class-arm-selfcheck](./tmp/reports/2026-12-06-bench-both-lpe-arm-both-class-arm-selfcheck.json) | Resolved | 2026-12-06 (coder round 1 retry) | 2026-12-06 | tester (G5/G2: BOTH begin_catch branch live) |
| [docs-assigned-to-coder](./tmp/reports/2026-12-06-bench-both-lpe-arm-docs-assigned-to-coder.json) | Resolved | 2026-12-06 (coder round 1, pre-edit stop) | 2026-12-06 | tester (G5 content checks: docs landed as planner Step 2) |
| [missing-coder-checks](./tmp/reports/2026-12-06-bench-both-lpe-arm-missing-coder-checks.json) | Resolved | 2026-12-06 (coder round 1, pre-edit stop) | 2026-12-06 | tester (all (auto) checks exercised by G2/G3/G5) |
| [defer-issue-both-class-lpe-arm-gap.json](./tmp/reports/defer-issue-both-class-lpe-arm-gap.json) | Resolved | 2026-11-29 (Phase-3 investigation of plan 2026-11-29-bench-lp-class-declaration; user adjudication: declare now, defer the fix) | 2026-12-06 | tester — the gap (armed class arms only the shadow stack) is fixed by the class split and build-verified; the envelope retires at closeout with the split-supersedes-gating + genuine-31-surface-death retirement note; the measured `=both` outcome surface is the env successor's canary/re-stamp, declared bench-side in the following cycle |

Adopted by this plan: the `=both` class arms only the Zicfiss shadow stack at runtime
(`d9cc4cd` blob predates the measured `PR_SET_CFI` interface), so `=both` is
record-identical to `=zicfiss` while `=zicfilp` enforces the forward edge. This plan
lands the fix — **by the class split, not by runtime gating**: see Summary.

## Guidance for Coder

### The design (adjudicated: user's option A "static musl, both edges", re-confirmed by handover §5.5 once the corrected LP stamps existed)

**Why a prctl chain alone is not enough.** The armed blob's own comment
(`lib/posix/signal.cpp:242-246`) and the release-matrix measurement (the uninstrumented
probe child died SEGV_CPERR at glibc's ifunc'd `__strlen_vector`, 2026-11-26/27) prove
an LPE-armed process linked against the pinned uninstrumented glibc faults wholesale at
startup. LPE-arming the glibc class is not survivable; the `=both` class needs the
instrumented static musl libc — the same staging the LP class uses (which, since env
`dab009b`, carries the marked crtstuff set and class-marked libgcc). The split makes
the envelope's "advertisement-gated inert branch" unnecessary: the `=zicfiss` condition's
corpus never carries any LPE code at all (stronger than inert), and the `=both` class
*requires* the both-extension advertisement (its blob treats a negative
`PR_GET_CFI(BRANCH_LANDING_PADS)` as a loud code-20 failure, exactly like the LP blob —
a both-class corpus booted on a zicfiss-only platform is a configuration error and must
die loudly).

**Makefile** — three values of `enable_riscv64_cfi` on the riscv64 target:
- `=zicfiss` (NEW value): today's armed branch **verbatim** (lines 452-463 moved:
  `-march=rv64gc_zicfilp_zicfiss -fcf-protection=full -DCSB_CFI_SELF_ARM -fPIE -pie`,
  glibc, dynamic; all three conflict guards preserved: CHERI, CET, ARCH). Its corpus
  stays byte-identical to the pre-split `=yes` builds — the env's zicfiss-only lanes'
  stamps stay valid.
- `=yes` / `=both` (REPOINTED): the musl-CFI static template of the `=zicfilp` branch
  (line 496-497 pattern: `--sysroot=$(MUSL_CFI_ROOT)/sysroot -nostdinc++ -I…cxx/include
  -I…cxx/include-target -static -L…cxx/lib -B…libgcc -Wl,--allow-multiple-definition`,
  `MUSL_CFI_ROOT ?= build/musl-cfi`) with the armed class's arch/codegen identity:
  `-march=rv64gc_zicfilp_zicfiss -fcf-protection=full -DCSB_CFI_SELF_ARM_BOTH`.
  Both MOP sets in corpus TUs (legal: the both platform advertises zicfiss ⇒ zimop),
  marked =branch-built musl/libc (SSE-safe by the hardware push/pop argument — no
  manual MOPs needed in uninstrumented-libc code), marked crtstuff and libgcc from the
  corrected staging. Same three conflict guards.
- `=zicfilp` — unchanged.

**The static-libcfi rule (Makefile ~line 608):** the `=zicfilp`-only static
`$(dynlibcfi)` rule must cover both musl-backed classes (`=zicfilp` and `=yes`) — the
`else` shared-library rule is wrong for a `-static` class. Keep the `=zicfilp` output
byte-identical (the rule's command line must not change for that value).

**lib/posix/signal.cpp** — new third branch `#elif … defined(CSB_CFI_SELF_ARM_BOTH)`,
composed from the two existing blobs (both stay verbatim): the SS chain (enable 75 /
`PR_SHADOW_STACK_ENABLE`, lock 76 with a1=0, disarm canary requiring refusal, `ssrdp`
nonzero readback), then the LPE chain in the LP blob's shape (`addi sp,sp,-16` slot;
`PR_GET_CFI(80, 0, sp)` — **negative → fail 20**, not inert: this class requires the
advertisement; `PR_SET_CFI(81, 0, ENABLE|LOCK = 5)`; disarm canary requiring refusal;
`PR_GET_CFI` readback word == 5), one fail label → `exit_group(RT_CODE_LIBFAIL)`.
Same skeleton invariants: file-scope asm, `.init_array` pointer entry, `lpad 0` at
entry, no compiler frame straddling either enable. SS arms first, LPE second; after
LPE arms the blob `ret`s into the walker, whose remaining `.init_array` entries are
all lpad-marked (the staging census contract — re-land `83ae714`'s Makefile comment
text and generalize it to name both musl-backed classes).

**Docs** (**Step 2 — planner lane**: the repo's Subagents lane table assigns doc/,
README.md and this file to the planner; the docs-assigned-to-coder finding blocked
round 1 on exactly this. All prose lands here, deferred by Phase 2 for the admission
constraint):
- `README.md` Build classes: the `=yes` bullet rewritten (static musl, both edges
  armed, `-fcf-protection=full` over the musl staging; the `=zicfiss` value named as
  the glibc shadow-stack-only class); the result-code note (~lines 191-193: `31`
  "needs a CFI-built libc" now names both musl-backed conditions).
- `doc/architecture.html`: the arming-chain section (~lines 340-367) gains the BOTH
  blob branch; the class/outcome narrative (~259-267) gains `=both` as a forward-edge
  platform alongside `=zicfilp`; keep outcome statements mechanism-neutral (no counts —
  the measured surface arrives with the env re-stamps).
- `./CLAUDE.md` (bench): the Commands block (three build-class values; staging
  requirement scoped to the two musl-backed classes). The drafting draft's
  "Purpose sentence / Architecture arming-chain paragraph" items were a false
  premise for this repo — the "runtime-arms the Zicfiss shadow stack only; the
  =both arc, not yet landed" residue lives in the **env** repo's CLAUDE.md and
  rides the env successor (tester-identified 2026-12-06; corrected here).
- Makefile's menu comment (~line 67): the three values.

**Envelope note (planner-side at closeout):** `updates` entry recording the design
adjudication — the split supersedes the envelope's runtime-gating sketch (class-level
separation is stronger than an inert branch) — **and recording the death of the
envelope's genuine-31 outcome surface**: a real CPERR 31 requires an executable
unmarked target; the split's musl-static link profile has NX rodata (the true LP
stamps measure all four `cfi-*rodata` rows at 16, ACCERR fetch fault pre-empting the
landing-pad check), so FCFI=31's delivered instances on armed classes stay **zero by
design of the instrumented link profile**. The both-row registration wording is the
union enforcement surface, not an outcome count.

1. **Step 1:** the split + the blob — **code only**; the three prose sites are
   Step 2, planner lane (docs-assigned-to-coder). **Files to modify:**
   - `./Makefile`
   - `./lib/posix/signal.cpp`
   - `./acc/get-ra-offset.cpp` — the both-class-calibration-anchor fix: the
     `ra_site_<FT>` link-time anchor's gate (line 16) extends to
     `defined(CSB_CFI_SELF_ARM_BOTH)` alongside `CSB_CFI_SELF_ARM` — the `=both`
     class compiles under `-fcf-protection=full`, the exact regime that required
     the anchor (`182652b`: the computed-goto label gains `lpad 0` and the
     label-only scan matches nothing → calibration exits 2, the
     `cfi-return-to-parent` family loses its calibrated offset). Mechanism-matched
     minimal fix (option a); the LP class's identical gating question under
     `=branch` predates this plan and stays out of scope.
   - `./lib/posix/signal.cpp` additionally carries the both-class-arm-selfcheck
     fix: `begin_catch_exception_common` gains a third
     `#elif … defined(CSB_CFI_SELF_ARM_BOTH)` branch performing BOTH loud checks —
     `ssrdp` nonzero **and** `syscall(CSB_SYS_PRCTL, PR_GET_CFI,
     PR_CFI_BRANCH_LANDING_PADS, &out, 0, 0) >= 0` with
     `out == (PR_CFI_ENABLE|PR_CFI_LOCK)` — exiting `RT_CODE_LIBFAIL` on either
     failure (the dead-`.init_array`-entry guard the sibling classes carry; the
     PR_* macros from the LP branch are in scope).

   **Coder checks (mechanical, no corpus build — the missing-coder-checks fix):**
   - (auto) macro presence: `CSB_CFI_SELF_ARM_BOTH` appears in both `./Makefile`
     and `./lib/posix/signal.cpp`; `CSB_CFI_SELF_ARM` and `CSB_CFI_SELF_ARM_LP`
     still present in `./lib/posix/signal.cpp` (existing branches verbatim);
     `acc/get-ra-offset.cpp`'s anchor gate names `CSB_CFI_SELF_ARM_BOTH`.
   - (auto) guard teeth — six refusals exit non-zero naming the conflict:
     `enable_riscv64_cfi=both enable_riscv64_cheri=yes`; `=both` +
     `enable_cet_shadow_stack=yes`; `=both` + `ARCH=x86_64`; and the same three
     with `=zicfiss`.
   - (auto) `make -n` dry runs (no build): the `=both` recipe for
     `test/mts-double-free` carries `--sysroot`, `-static`,
     `-fcf-protection=full`, `-DCSB_CFI_SELF_ARM_BOTH` and the staging `-B`/`-L`
     paths; the `=zicfiss` dry run carries the glibc armed flags verbatim
     (`-march=rv64gc_zicfilp_zicfiss -fcf-protection=full -DCSB_CFI_SELF_ARM
     -fPIE -pie`); the `=zicfilp` dry run still selects the static libcfi
     archive rule.

## Guidance for Tester

- **G1 (non-`=both` byte-identity — the neutrality evidence, build-level):** rebuild
  representatives and sha256-compare against pre-fix builds: (a) x86_64 default class,
  (b) riscv64 plain, (c) riscv64 `=zicfiss` vs a pre-fix `=yes` build of the same
  record — must be byte-identical (the branch is a verbatim move), (d) the scheduler
  binary for each. CHERI excluded (hours-long world build; its class flags do not
  intersect the edit). A pre-fix reference build happens BEFORE the coder round starts
  (capture `test/<program>__<key>` + run-test sha256 into `tmp/verification/`), then
  the same configs rebuild post-fix.
- **G2 (`=both` build-level proof, standalone leg with `MUSL_CFI_ROOT=../build/musl-cfi`):**
  one representative corpus unit, verified fully static (`file`: statically linked, no
  INTERP; the scheduler is never class-instrumented and stays dynamic in every class —
  corrected per the tester's 2026-12-06 finding); objdump census on the unit: `sspush`/`sspopchk` **and** `lpad`
  present (both MOP sets — the class's identity); the `.init_array` entry disassembles
  to the composed chain (both prctl sequences, both disarm canaries, `ssrdp`, the ==5
  readback check, single code-20 exit); the staged marked `crtbeginT.o` pulled via `-B`
  (the Phase-1 staging contract); `.fini_array` entries lpad-led.
- **G3 (teeth):** `=both` + `enable_riscv64_cheri=yes` → `$(error)`; `=both` +
  `enable_cet_shadow_stack=yes` → `$(error)`; `=both` off-riscv64 → `$(error)`;
  `=zicfiss` carries the same three guards.
- **G4 (no-regression on the LP class):** one `=zicfilp` unit rebuilds byte-identical
  to its pre-fix build (the 608-rule edit must not touch it). Coverage note
  (tester-identified 2026-12-06): the G1 unit (`mts-double-free`) does not link
  libcfi, so the 608 static-libcfi rule needs its own proof — the archive itself
  (`lib/common/libcfi.a`) built under `=zicfilp` pre- and post-fix must be
  byte-identical (closed by `…-g4-libcfi-identity.py`).
- **G5 (docs sync):** the four prose sites consistent with the implemented knob; no
  exact counts introduced; `script/check_catalog.py` exit 0 (registry untouched);
  `make clean` at close (bench CLAUDE.md rule — builds ran).
- **G6 (corpus pre-check for the SSE-on-musl risk):** grep the corpus for
  `setjmp`/`longjmp`/`vfork` usage — musl's longjmp is not shadow-stack-aware; report
  hits (if any) as named risks for the env canary, not blockers (glibc's armed class
  had the same exposure with an aware libc; the measurement decides).
- No lane runs, no boots — builds only. The **armed-lane canary** (the bench CLAUDE.md
  neutrality rule) is the consuming env cycle's first act, gating its re-stamp
  planning. **Canary literals (user/researcher adjudication 2026-12-06, replacing the
  drafting draft's rodata-31 prediction):** one `=both` lane boot must show (a)
  startup survival with both chains locked (the composed arming chain runs clean),
  (b) the rodata family (all four `cfi-*rodata` rows) delivering **16** — musl-static
  NX rodata, ACCERR pre-empts, exactly the true LP stamps' values; a genuine CPERR 31
  is unreachable on this link profile, (c) the label-hijack population staying **0**
  (GCC 16 marks address-taken labels), and (d) — the "both means both" outcome — the
  backward-edge population flipping to **30** on the musl corpus (SS armed; the LP
  class delivered 0 on those records). Working hypothesis for the `=both` surface,
  measured never assumed: ≈ the LP distribution plus twelve 30s —
  `{0:~205, 1:7, 2:2, 16:16, 30:12, 267:4}` — with mid-func records passing (0 on the
  LP class). Named canary probe (reviewer hunch, adjudicated into the successor
  2026-12-06): **SSE + static musl + C++ exception unwinding** — the `_Unwind_`
  paths are a surface G6's setjmp/longjmp/vfork grep does not cover, and one never
  yet exercised with the shadow stack armed on musl; the env canary forces one
  throw/catch path and records it. One `=zicfiss` run must stay record-identical to its pre-split stamp.
  This bench cycle makes **no armed-lane neutrality claims** — its cross-class claims
  are byte-identity (G1/G4), which build-level evidence proves outright.
- **G1 baseline (captured 2026-12-06, pre-fix @ `aea30d4`):**
  `tmp/verification/2026-12-06-bench-both-lpe-arm-baseline/` — scheduler + corpus unit
  (`mts-double-free`) per config: x86-default, riscv-plain, riscv-yes (the post-fix
  `=zicfiss` reference), riscv-zicfilp (G4 reference); manifest `baselines.txt` carries
  the shas and the exact rebuild commands (cross `CXX`/`ASM` must be passed — the
  Makefile takes the compiler from the venue: `CXX ?= g++`, `ASM ?= as`). Measured
  baseline fact: the three riscv64 schedulers are byte-identical across classes
  (sha `6290b091…`) — the class flags bind corpus units, not the scheduler; the corpus
  binaries are the discriminating artifacts.

3. **Step 3:** the verification battery above, scripts under
   `./tmp/verification/2026-12-06-bench-both-lpe-arm-*.py` / `*.sh`. G5 (docs sync)
   runs after Step 2's prose lands.

## Guidance for Planner

- **Repo state:** master at the Phase-2 commit (`aea30d4`), clean tree. The redo line
  `redo/lp-true-measurement` stays abandoned; `83ae714`'s comment content re-lands on
  master here (generalized to both musl-backed classes).
- **Successor chain (draft after this lands):**
  1. **Env successor:** BENCH_COMMIT bump; the env's `=both` condition passes `=yes`
     and the `=zicfiss` condition passes the new `=zicfiss` value; `=both` lanes gain
     the LP-class venue treatment (memory raise, staging advertisement, an identity
     gate variant: static + zicfilp-tagged + lpad-present + **sspush-present**);
     canary first (per the bench CLAUDE.md rule, with the adjudicated literals in the
     Tester guidance), then **re-stamp four lanes**: `=both` ×2 (record-shifting,
     hypothesis ≈ LP + twelve 30s) and `=zicfiss` ×2 (identity-expected — the byte-
     identical corpus still re-stamps: the evidence-mode admission is file-name-based,
     and the split commit's delta is corpus-key, so the `90ce6db`-era zicfiss-only
     stamps are refused at the split pin regardless; a full stamp costs the same as
     the canary boot and carries durable evidence). The plain/LP pair stays excluded
     with honest marks (byte-identical corpora; the object-identity teeth are G1/G4).
     Worktree hazard (Phase-2 precedent): bench rounds must not leave the worktree off
     the branch the env pin expects — the split commit moves master past `aea30d4`, so
     the env gitlink goes pending-bump (normal) and clears at this successor's bump.
  2. **Bench declaration successor:** declare the measured `=both` outcome surface
     (declare-after-measure; predictions: label-hijacks stay 0 — GCC 16 marks
     address-taken labels; the executable-rodata trio flips to genuine CPERR 31; the
     12×30 backward-edge deliveries stay; the rest is measured, not predicted).
  3. **Release-matrix registration** (researcher session, held) unfreezes after 2 —
     the "zicfiss ≡ both record-identical" claim is false by design after the split;
     the matrix's measured rows need the new stamps.
- The env-side CLAUDE.md Purpose sentence correction (workspace record) rides the env
  successor; the workspace `./tmp/research` notes are the researcher's scope.
- `INTERNAL.md` stays frozen (header doctrine).

2. **Step 2:** the prose against the landed code (planner lane — `doc/`,
   `README.md`, this file). **Files to modify:**
   - `./README.md`
   - `./doc/architecture.html`
   - `./CLAUDE.md`

   **Step 1 addendum — round 3 (Phase-6 review fixes, comment/text-only; landed
   code and all verified byte-identity evidence unaffected):**
   - `./Makefile` comment (Warning, Makefile ~466-478): the musl-classes comment
     must state there is **one shared staging built `-fcf-protection=branch`**
     (env `stage_musl_cfi.sh`) serving both musl classes — only the `=both`
     class's **corpus TUs** compile `=full`; the staged libc stays `=branch`. The
     current text ("built with the class's -fcf-protection instrumentation") reads
     as a `=full` staging and could steer a maintainer into building one that
     breaks `=zicfilp`.
   - `./Makefile` `$(error)` texts (Suggestion): the `=both` branch's three
     messages hardcode `=both` — under the `=yes` alias they name a value the
     user did not pass; render the class name alias-inclusive
     (`enable_riscv64_cfi=both(=yes) …`). Guard behavior unchanged (G3's rc=2
     naming-the-conflict contract holds).

## Summary

Splits the armed build class so `both` finally means both. The `enable_riscv64_cfi`
knob gains `=zicfiss` (today's glibc armed class, verbatim — its corpus and the
zicfiss-only lanes' stamps stay byte-valid) and repoints `=yes`/`=both` at a new
musl-CFI static class: both MOP sets in the corpus (`-fcf-protection=full` over the
corrected staging — marked musl, crtstuff, libgcc) and a composed
`CSB_CFI_SELF_ARM_BOTH` blob arming the shadow stack, then landing pads, with the LP
blob's loud failure teeth (negative `PR_GET_CFI` advertisement → code 20 — a
both-class corpus on a zicfiss-only platform is a configuration error). The gap
envelope's runtime-gating sketch is superseded by the class split: no LPE code exists
in the zicfiss-only corpus at all. All prose deferred by Phase 2 lands (README,
architecture.html, the Makefile staging-contract comment re-landing `83ae714`
generalized to both musl-backed classes, bench CLAUDE.md). Cross-class neutrality is
claimed only as build-level byte-identity (G1/G4); the `=both` behavioral surface is
the env successor's canary + re-stamp, declared bench-side in the following cycle.
Registry untouched — no record changes, no catalog churn.

## Repo Mode

Public. Plan archives to the tracked `plans/` directory with a `Plan:` footer; single
consolidated commit at close per the standing doctrine.

## Document Overrides

This cycle **is** the prose cycle Phase 2 deferred: README build-class subsection,
`doc/architecture.html` arming-chain narrative, the Makefile LP-knob comment's
staging-contract text (re-landing `83ae714`'s content, generalized), bench
`CLAUDE.md` Purpose/Commands/Architecture. The no-exact-counts policy applies
throughout — outcome statements stay mechanism-neutral until the env re-stamps exist.

## Risks

| Risk | Impact | Mitigation |
|------|--------|------------|
| musl longjmp/signal paths break under SSE (musl is not shadow-stack-aware) | `=both` records fault atlibc paths, not at their attack sites | G6 pre-check names the exposure; the env canary measures it; declare-after-measure keeps the registry honest |
| The `=zicfiss` branch drifts from the old `=yes` text | zicfiss-only corpora shift, invalidating their stamps silently | verbatim move + G1(c) byte-identity against a pre-fix `=yes` build |
| The 608 static-libcfi edit regresses `=zicfilp` | LP-class binaries change | G4 byte-identity |
| LPE arms mid-`.init_array`-walk and a later entry is unmarked | startup CPERR wholesale — the class measures nothing | the staging census contract (83ae714 text) asserts entry-lpad corpus-wide; G2 asserts it on the built unit |
| `=yes` semantic change surprises a stale env lane run | a lane builds the new class unknowingly | the env successor lands the lane changes before any `=both` lane run; lane lock discipline unchanged |
| Rollback | a bad step lands | single-commit revert; registry and pins untouched; `build/` churn is gitignored |

## Proposed Changes

- `./Makefile` — the knob split (`=zicfiss` verbatim move; `=yes` repointed to the
  musl-CFI static template with the armed identity), the static-libcfi rule covering
  both musl-backed classes, the menu comment, the generalized staging-contract
  comment (re-landing `83ae714`).
- `./lib/posix/signal.cpp` — the `CSB_CFI_SELF_ARM_BOTH` composed blob (new `#elif`;
  existing branches verbatim).
- `./README.md`, `./doc/architecture.html`, `./CLAUDE.md` — the deferred prose.
- `./tmp/reports/defer-issue-both-class-lpe-arm-gap.json` — the design-adjudication
  `updates` entry (untracked).

## History

| Date | Event | Detail |
|------|-------|--------|
| 2026-12-06 | Coder round 3 (review fixes) — SUCCESS | Exactly the Step-1 addendum's two text sites, landed code untouched (all flags, the blob, begin_catch, the anchor gate, the prose, the registry): (1) the musl-classes comment now states **ONE shared `-fcf-protection=branch` staging** (the env `stage_musl_cfi.sh` recipe) serving both musl classes — branch-built = lpad-only, SSE-safe under the armed shadow stack — and names the LP breakage a `=full` staging would cause; (2) the three `=both` `$(error)` texts alias-inclusive (`enable_riscv64_cfi=both(=yes) …`). Post-fix teeth re-run by the planner: all six refusals rc=2 naming the conflict under **both** spellings; the `=both` dry run still carries `-DCSB_CFI_SELF_ARM_BOTH`; report_check 7/7. No issues filed; report replaces the round-2 report of the same name (prior rounds preserved in History) | — |
| 2026-12-06 | Phase-6 review — non-blocking; round 3 scoped | Verdict "issues found — non-blocking": 1 Warning / 1 Suggestion / 0 Critical; report [2026-12-06-…-review-2026-12-06.json](./tmp/reports/2026-12-06-bench-both-lpe-arm-review-2026-12-06.json); report_check 7/7. The high-stakes surface verified **correct independently**: the composed BOTH asm checked instruction-for-instruction against the tester's G2 disassembly (all eight branches target the one fail label), prctl ABI args, canary polarities, 16-byte slot, lpad entry, no straddle; begin_catch BOTH branch correct with no sibling shadowing; the Makefile split byte-verbatim (=zicfiss) and guard-ordered (=both); scope discipline exact. **Warning:** the rewritten Makefile musl-classes comment reads as a `=full`-built staging — there is ONE shared `=branch` staging (env `stage_musl_cfi.sh`) for both musl classes; only the `=both` corpus TUs are `=full`; a maintainer following the comment could build a staging that breaks `=zicfilp`. **Suggestion:** the `=both` `$(error)` texts name `=both` under the `=yes` alias. Both are text-only coder-lane fixes → **round 3 scoped** (Step 1 addendum; no landed-code or verified-evidence impact). Reviewer hunches adjudicated: (a) architecture.html's "(a bitmask…)" pre-existing inaccuracy — **fixed now** (planner prose: "all-or-nothing — this ABI takes no status mask"); (b) the LP class's anchor-gate exclusion — stays plan-adjudicated out of scope; (c) SSE + static musl + C++ exception unwinding — **added as a named env-canary probe** (Tester guidance) |
| 2026-12-06 | Step 3 verification round (tester) — SUCCESS | **74/74, zero blocking failures, zero new issues**, build-level only (no lane runs, no boots). G1 16/16: four configs rebuilt vs the `aea30d4` baselines — x86-default, riscv-plain, riscv-`=zicfiss`-vs-pre-fix-`=yes` (the verbatim move proven byte-identical), riscv-`=zicfilp` — schedulers and units; the three riscv64 schedulers byte-identical to each other and to the pre-fix one (never class-instrumented). G4 extended 5/5: the plan's named unit doesn't link libcfi, so the tester closed the coverage gap directly — `=zicfilp`'s `lib/common/libcfi.a` byte-identical pre/post (sha `6b79bd62…`, recipe lines identical). G2 24/24: the `=both` unit fully static (no INTERP), 45 SS MOPs + 5339 lpads, the 69-insn composed chain disassembled correct (both prctl sequences, both canaries, `ssrdp`, ==5 readback, single code-20), `.init_array` idx-3 entry + all 6 post-arm entries and both `.fini_array` entries lpad-led, `-B` resolving the staged marked `crtbeginT.o`. G3 6/6: all six guard refusals rc=2 naming the conflict. G5 22/22: docs/registry/prose checks green, `check_catalog` exit 0, no exact counts. G6: zero setjmp/longjmp/vfork hits corpus-wide. Three non-blocking plan-text findings corrected in this plan (G2 scheduler-static wording, G4 libcfi coverage, the bench-CLAUDE.md Purpose false premise — the residue is env-side); one cosmetic noted (`$(error)` texts say `=both` under the `=yes` alias). Report [2026-12-06-…-tester-2026-12-06.json](./tmp/reports/2026-12-06-bench-both-lpe-arm-tester-2026-12-06.json); report_check 6/6. All five Issue Log rows flip Resolved | — |
| 2026-12-06 | Step 2 landed (planner) | The three prose sites written against the landed code: README Build classes (three bullets — `=zicfiss` shadow-stack class, `=both`/`yes` armed both-extension class over the musl staging with the composed arm, `=zicfilp` unchanged; the confound paragraph rewritten — `=zicfiss` is the only dynamic-glibc class, the two musl classes share one staging; the result-code note names both musl-backed classes as the `31` platforms; the usage example names all three values), `doc/architecture.html` (the result-code table row names both `30` platforms and both `31` platforms; the arming-chain paragraph covers all three macros with the BOTH chain's loud-advertisement-failure semantics and the both-class double re-check; the both class noted as live for both classifications), bench `CLAUDE.md` (Commands block: three build-class examples, staging requirement scoped to the two musl-backed classes). Stale-prose sweep clean; tree exactly the six Step-1/2 files |
| 2026-12-06 | Spec revision (/update-plan, post-coder-round-1-retry) | Coder round 1 retry **completed Step 1** (tree: exactly `Makefile` + `lib/posix/signal.cpp`, 201 insertions; all (auto) checks pass; the two prior findings' fixes landed; the `$(error)` messages name `=zicfiss` — flags untouched, byte-identity unaffected) and filed two non-blocking Plan Gaps on `CSB_CFI_SELF_ARM_BOTH` consumer sites outside the plan's file list: [both-class-arm-selfcheck](./tmp/reports/2026-12-06-bench-both-lpe-arm-both-class-arm-selfcheck.json) — `begin_catch_exception_common` has no BOTH branch, so `=both` alone loses the loud dead-init-entry self-check; [both-class-calibration-anchor](./tmp/reports/2026-12-06-bench-both-lpe-arm-both-class-calibration-anchor.json) — `acc/get-ra-offset.cpp:16` gates the `182652b` link-time anchor on `CSB_CFI_SELF_ARM` only, so `=both` (=`-fcf-protection=full`, the exact regime that required the anchor) reverts to the broken label-only scan and the `cfi-return-to-parent` family loses its calibrated offset. Adjudication: fix both — Step 1's file list gains the two sites (third self-check branch: ssrdp nonzero AND PR_GET_CFI == ENABLE\|LOCK; anchor gate extended), the (auto) macro check gains the anchor-gate grep. Coder round 2 relaunches | — |
| 2026-12-06 | Spec revision (/update-plan, post-coder-round-1) | Coder round 1 stopped **pre-edit** (clean stop; tree verified untouched at `aea30d4`) filing two Plan Errors: [docs-assigned-to-coder](./tmp/reports/2026-12-06-bench-both-lpe-arm-docs-assigned-to-coder.json) — Step 1 assigned README/architecture.html/CLAUDE.md to the coder, contradicting the repo lane table (docs = planner); [missing-coder-checks](./tmp/reports/2026-12-06-bench-both-lpe-arm-missing-coder-checks.json) — no coder-side mechanical gate. Fixes: the plan re-scopes to **three steps** — Step 1 coder (Makefile + signal.cpp, code only, with (auto) macro/guard-teeth/dry-run checks), Step 2 planner (the three prose sites against the landed code), Step 3 tester (the battery; G5 sequenced after Step 2). Both rows Fix Planned. Relaunch as coder round 1 retry (the blocked round's report may be overwritten by the retry — its content is preserved here and in the two issue reports) |
| 2026-12-06 | Approved with measured corrections (user/researcher) | The split approved ("correct and necessary"); three corrections folded: (1) the canary's rodata-31 literal was unreachable — musl-static NX rodata measures the rodata family at 16, the genuine-31 surface was glibc R-E-layout arithmetic and dies with the split (recorded in the envelope's retirement note); the canary asserts LP-measured values instead, with the backward-edge 30-flip as the "both means both" outcome and the working hypothesis {0:~205, 1:7, 2:2, 16:16, 30:12, 267:4}, measured never assumed; (2) the env successor re-stamps four lanes (=both ×2, =zicfiss ×2) — the corpus-key split delta refuses the `90ce6db`-era zicfiss stamps at the split pin regardless of byte-identity; plain/LP stay excluded with marks; (3) the G1 pre-fix baselines captured before the coder round (done: `tmp/verification/2026-12-06-bench-both-lpe-arm-baseline/`, four configs; measured side-fact: riscv64 schedulers byte-identical across classes) |
| 2026-12-06 | Drafted | Bench planner, from the code grounding (armed blob comment 242-246 + the LP blob's measured chain), the release-matrix probe evidence (uninstrumented child CPERR at glibc's ifunc'd `__strlen_vector`), handover §5.5 (option A un-held by `dab009b`), and the envelope's outcome surface. Design adjudication: class split over runtime gating — the split supersedes the envelope's sketch and keeps the zicfiss-only stamps valid by byte-identity | — |

## Final Results

**Status: COMPLETED — 2026-12-06.** Three coder rounds (one clean pre-edit stop
forcing a three-step re-scope; two implementation rounds; one review-fix round),
one planner prose step, one tester battery (74/74 SUCCESS), one Phase-6 review
(non-blocking; its two text findings fixed in round 3, its three hunches
adjudicated — one fixed in prose, one standing out-of-scope, one added as a
named env-canary probe).

**Implemented.** The class split: `enable_riscv64_cfi=zicfiss` is the old
`=yes` glibc armed branch verbatim (byte-identity proven); `=yes`/`=both` is a
new musl-CFI static class — `-march=rv64gc_zicfilp_zicfiss
-fcf-protection=full -DCSB_CFI_SELF_ARM_BOTH` over the ONE shared `=branch`
staging (only the corpus TUs are `=full`; the staged libc stays `=branch`) —
with a composed `CSB_CFI_SELF_ARM_BOTH` asm blob (SS chain, then the LP chain,
loud code-20 on any failure including a negative advertisement) and the
`begin_catch` BOTH self-check; `=zicfilp` untouched (libcfi archive
byte-identical); the `182652b` calibration anchor extends to `=both`; the
static-libcfi rule covers both musl classes; the `83ae714` staging-contract
comment re-landed and generalized; README/architecture.html/CLAUDE.md carry the
three-class prose. Registry untouched.

**Files changed.** `./Makefile`, `./lib/posix/signal.cpp`,
`./acc/get-ra-offset.cpp`, `./README.md`, `./doc/architecture.html`,
`./CLAUDE.md`. The plan archive rides the closeout commit.

**Verification evidence.**
- Tester 74/74 SUCCESS (build-level only): G1 16/16 byte-identity across four
  configs vs the `aea30d4` baselines (`tmp/verification/2026-12-06-bench-both-lpe-arm-baseline/`,
  manifest `baselines.txt`; riscv64 schedulers byte-identical across classes —
  the class flags bind corpus units, not the scheduler); G4 5/5 (the libcfi
  archive the plan's named unit never linked, closed tester-side);
  G2 24/24 (static unit, 45 SS MOPs + 5339 lpads, the 69-insn composed chain
  correct, all init/fini-array entries lpad-led, marked `crtbeginT.o` via `-B`);
  G3 6/6 guards; G5 22/22 docs/registry/prose; G6 zero longjmp-family hits.
  Round 3 re-checked: six guard refusals rc=2 under both spellings.
- Reviewer: non-blocking (1 Warning + 1 Suggestion, both fixed in round 3);
  the composed asm verified instruction-for-instruction against the G2
  disassembly (all eight branches → the one fail label); prctl ABI args, canary
  polarities, 16-byte slot, lpad entry, no straddle all confirmed; scope exact.
- `report_check.py --plan`: 7 reports examined, 0 failed.

**Deferred issues.** None open in this repo for this arc. The adopted gap
envelope (`defer-issue-both-class-lpe-arm-gap.json`) retires at this closeout
(Step 9.6) with the retirement note: the split supersedes the envelope's
runtime-gating sketch, and the envelope's genuine-31 outcome surface **dies
with the glibc R-E layout** — the musl-static NX-rodata link profile measures
the rodata family at 16 (ACCERR pre-empts), so FCFI=31's delivered instances on
armed classes stay zero by design of the instrumented link profile; the
both-row registration wording is the union enforcement surface, not an outcome
count. Four plan-scoped issue reports retire with it (all Resolved,
tester-verified).

**Residual observations (recorded, not acted on).**
- `$(error)` texts now alias-inclusive; the guards' rc=2 behavior verified
  post-reword.
- The LP class's own anchor-gate exclusion (`CSB_CFI_SELF_ARM_LP` not named at
  `acc/get-ra-offset.cpp:16`) predates this plan — plan-adjudicated out of
  scope; a future cycle settles it with a build (needs a `=branch`-regime
  lpad-at-label check).
- SSE + static musl + C++ exception unwinding: named env-canary probe (in the
  canary literals above); G6's grep family does not cover it.

**Closeout.** Public mode; single consolidated commit naming the six files +
`plans/` archive; no pins move; `make clean` state verified by the tester.
**Successor chain:** (1) env successor — BENCH_COMMIT bump, the `=both`
condition gains the LP-class venue treatment (memory raise, staging
advertisement, identity gate: static + zicfilp-tagged + lpad-present +
sspush-present), canary first with the adjudicated literals (rodata → 16,
backward-edge → 30 flip, label-hijacks → 0, hypothesis
`{0:~205, 1:7, 2:2, 16:16, 30:12, 267:4}` measured never assumed, the
exception-unwinding probe), then **four-lane re-stamp** (`=both` ×2
record-shifting, `=zicfiss` ×2 identity-expected; plain/LP excluded with
marks); (2) bench declaration successor — declare the measured `=both` surface;
(3) the held release-matrix registration unfreezes.

## Retrospective (2026-12-07, post =both measurement)

Dated retirement of this plan's canary mandates and prediction literals,
recorded after the env successor (`f9dbcfe`) and the declaration successor
(`0858000`) landed. Three points, per the env cycle's carried obligations:

1. ~~**The exception-unwinding probe was not performed.** The Tester guidance's
   mandate ("the env canary forces one throw/catch path and records it") was
   unperformable as a lane-level canary step, and the corpus contains no
   exception-throwing unit. Disposition: standalone deferral
   `defer-issue-exception-unwinding-cfi-probe-unexercised.json` (filed
   2026-12-07), adopted by a future corpus-unit cycle. The surface (SSE +
   static musl + `_Unwind_` paths) remains unexercised — the =both stamps'
   207 zero outcomes are not evidence it is safe.~~ Resolved 2026-12-09 by plan 2026-12-08-bench-cfi-corpus-units: the corpus-unit cycle landed cfi/cxx-exception-unwind.cpp plus the three unwind records, and the =both G2 link proved in-cycle that the staged class-marked libgcc_eh/libstdc++ carries the unwind machinery -- the measurement is enabled; the deferral file retires when E1's measurement lands and B2 declares.
2. **The prediction literals are retired by the two `=both` stamps**
   (`20261206T183931Z`/`20261206T181627Z`, venue-identical 246/246): the
   measured surface is `{0:207, 1:9, 2:2, 16:12, 30:12, 267:4}` — this plan's
   hypothesis `{0:~205, 1:7, 2:2, 16:16, 30:12, 267:4}` measured 12 sixteens
   (not 16) and 9 ones (not 7); the rodata → 16 and backward-edge → 30-flip
   predictions measured **true**; label-hijacks → 0 held; **zero genuine 31s
   anywhere** — the FCFI=31-zero-by-design standing confirmed by measurement.
   Declared bench-side in `0858000`.
3. **The split superseded the gated-branch design** (already in this plan's
   Final Results and the envelope's retirement note): class-level separation
   left no LPE code in the zicfiss-only corpus — stronger than the inert
   branch the envelope sketched — and the loud-advertisement inversion
   followed from it.

## Plan Metadata

```json
{
  "plan_id": "2026-12-06-bench-both-lpe-arm",
  "target_repo": "cpu-sec-bench (benchmark submodule of cpu-sec-test-env)",
  "drafted_in": "benchmark/tmp/plans/2026-12-06-bench-both-lpe-arm.md",
  "created": "2026-12-06",
  "status": "completed",
  "completed": "2026-12-06",
  "steps": 3,
  "step_owners": {"1": "coder (Makefile + signal.cpp, code only)", "2": "planner (README, doc/architecture.html, CLAUDE.md)", "3": "tester (G1-G6 battery)"},
  "files_to_modify": ["./Makefile", "./lib/posix/signal.cpp", "./acc/get-ra-offset.cpp", "./README.md", "./doc/architecture.html", "./CLAUDE.md", "./tmp/reports/defer-issue-both-class-lpe-arm-gap.json"],
  "design": "class split: =zicfiss keeps the glibc armed class verbatim (stamps stay byte-valid); =both moves to the musl-CFI static staging with -fcf-protection=full and a composed CSB_CFI_SELF_ARM_BOTH blob (SS chain then LPE chain, LP-blob teeth); runtime gating superseded by class-level separation",
  "neutrality_doctrine": "cross-class claims are build-level byte-identity only (G1/G4); no armed-lane neutrality claims — the armed-lane canary is the env successor's first act and gates its re-stamp planning",
  "registry_only": false,
  "registry_untouched": true,
  "phase": "3 of 3 (the corrected-work contract's final phase; prose lands here)",
  "successor_chain": ["env successor: BENCH_COMMIT bump, =both venue treatment + canary, =both re-stamps, all-else re-grade", "bench declaration successor: declare the measured =both surface", "release-matrix registration unfreezes"],
  "adopted_deferral": "defer-issue-both-class-lpe-arm-gap.json",
  "retire_inventory": [
    "./tmp/verification/2026-12-06-bench-both-lpe-arm-g1-g4-identity.py",
    "./tmp/verification/2026-12-06-bench-both-lpe-arm-g4-libcfi-identity.py",
    "./tmp/verification/2026-12-06-bench-both-lpe-arm-g2-both-proof.py",
    "./tmp/verification/2026-12-06-bench-both-lpe-arm-g3-teeth.py",
    "./tmp/verification/2026-12-06-bench-both-lpe-arm-g5-docs.py",
    "./tmp/reports/2026-12-06-bench-both-lpe-arm-coder-2026-12-06.json",
    "./tmp/reports/2026-12-06-bench-both-lpe-arm-tester-2026-12-06.json",
    "./tmp/reports/2026-12-06-bench-both-lpe-arm-review-2026-12-06.json"
  ],
  "retire_residue_user_instruction": [
    "./tmp/logs/2026-12-06-bench-both-lpe-arm-coder-2026-12-06.log",
    "./tmp/logs/2026-12-06-bench-both-lpe-arm-tester-2026-12-06.log",
    "./tmp/verification/2026-12-06-bench-both-lpe-arm-baseline/",
    "./tmp/verification/2026-12-06-bench-both-lpe-arm-g1.work/",
    "./tmp/verification/2026-12-06-bench-both-lpe-arm-g2.work/",
    "./tmp/verification/2026-12-06-bench-both-lpe-arm-g3.work/",
    "./tmp/verification/2026-12-06-bench-both-lpe-arm-g4.work/",
    "./tmp/verification/2026-12-06-bench-both-lpe-arm-g5.work/"
  ],
  "retire_step96_site": [
    "./tmp/reports/defer-issue-both-class-lpe-arm-gap.json",
    "./tmp/reports/2026-12-06-bench-both-lpe-arm-docs-assigned-to-coder.json",
    "./tmp/reports/2026-12-06-bench-both-lpe-arm-missing-coder-checks.json",
    "./tmp/reports/2026-12-06-bench-both-lpe-arm-both-class-arm-selfcheck.json",
    "./tmp/reports/2026-12-06-bench-both-lpe-arm-both-class-calibration-anchor.json"
  ],
  "repo_mode": "Public",
  "free_mode_assessment": "Operable — Makefile/asm/docs edits, cross builds via the pinned GCC 16 toolchain and the env musl staging (MUSL_CFI_ROOT=../build/musl-cfi), byte-identity compares, all local; no network, no MCP, no boots"
}
```
