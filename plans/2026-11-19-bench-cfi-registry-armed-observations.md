# Plan: Declare the armed RISC-V CFI class's observed qemu outcomes (25 codes + 4 scan-row annotations)
**Project:** cpu-sec-bench (the benchmark submodule of cpu-sec-test-env)
**Plan ID:** 2026-11-19-bench-cfi-registry-armed-observations
**Created:** 2026-11-19

## Issue Log

| Issue | Status | Found | Resolved | Resolved By |
|-------|--------|-------|----------|-------------|
| [riscv64-cfi-class-registry-gaps](./tmp/reports/defer-issue-riscv64-cfi-class-registry-gaps.json) (delivered from env cycle `2026-11-17-env-riscv64-cfi-lanes`) | Open | 2026-11-18 | — | this cycle implements the bench side; the deferral retires only when the env side re-runs both CFI lanes green at the resulting pin |

## Guidance for Coder

- `configure.json` is the only source file that changes. No record is added, removed or
  renamed; no `program`, `conf-macro`, `arguments`, `default_args`, `require`, `set-var`
  or `skip` field changes. The edit is: `expect-results` keys added to existing records
  (Step 1) and `comment` text appended to four records (Step 2).
- Declaration text conventions (the landed precedent is the `262` pair from `216da4e`):
  name the build class (`enable_riscv64_cfi`), the platform where measured (qemu), the
  verified mechanism, and — where applicable — the explicit statement that the outcome is
  **not a CFI delivery** and the qemu-vs-NEMU divergence is **under adjudication**. Never
  write a declaration that asserts qemu's behaviour is correct enforcement: that question
  is open (see Risks R1).
- Match the registry's existing JSON style (two-space indent, key order as in the
  neighbouring rows, no reformatting of untouched lines).
- Do not touch `lib/`, `scheduler/`, `script/`, any case source, or any doc: no code is
  minted (260/267/30/31 already exist; 136/184/192/216 are raw exit statuses — verified:
  no `RT_CODE_*` constant bears them), so the result-code contract and both published
  tables are untouched, and `script/check_catalog.py`'s record/program two-way equality
  is untouched by construction.
- Collapse neutrality (verified from `scheduler/run-test.cpp:799-824`: 0 wins; else the
  smallest declared code; else the smallest observed): declaring exactly the observed
  codes moves each record's pick from the "smallest observed" branch to the "smallest
  declared" branch **at the same value**. No recorded code can change on any lane. The
  operative rule: an added code *below the record's recorded result* would move the
  recorded value — all 25 satisfy it (each added code equals its record's recorded
  code). Three rows do add a code smaller than a pre-existing *declared* one (30 over
  290 on the two calibrators, 260 over 290 on acc-check-IBT); that is harmless because
  290 is recorded only by aarch64-morello stamps, never alongside 30/260 on any single
  run — the tester verified no recorded code moves (tester round, 2026-11-19).

## Guidance for Tester

- The evidence stamps are fixed artifacts: `results/riscv64-cfi/20261118T152016Z` and
  `results/riscv64-nemu-cfi/20261118T153046Z` (each 246 records, run-status ok, bench
  head `182652b`), with plain controls `results/riscv64/20261118T150818Z` and
  `results/riscv64-nemu/20261118T152515Z`. The gate re-classifies those stamps against
  the edited registry; no lane run happens in this cycle and none may be claimed.
- The gate must assert: (a) after the edit, out-of-expect is **0** on both CFI stamps
  (it is 25/0 before); (b) the four stamps' recorded codes are byte-identical before and
  after the edit (collapse neutrality, observed); (c) the plain stamps' classification
  (225 clean / 21 declared) is unchanged; (d) `script/check_catalog.py` passes;
  (e) for each of the 25 records, the declared code equals the code the stamp recorded.
- No behavioural claim: arming behaviour belongs to the env repo's lanes, not to this
  repo.

## Summary

Independent verification (this session, 2026-11-19 — every item re-derived from primary
artifacts, not from the deferral or the handover):

- Bench HEAD `182652b7efaadca7900beb3ce2a74ec3282e2565` == env `BENCH_COMMIT`, worktree
  clean. Stamps: qemu-CFI **187 clean / 34 declared / 25 out-of-expect**; NEMU-CFI
  **212 / 34 / 0**; plain lanes 225/21 both. Declared-30 delivery **2/16 (qemu)** vs
  **12/16 (NEMU)**; the four both-lanes-1 rows are
  `cfi-return-to-parent-{non-call-site-by-vfunc, same-call-site, same-call-site-diffargs,
  wrong-call-site-fakefunc}`; the three declared-31 rows sit at 0 on both lanes.
- The qemu 25 = the three ACC calibrators exiting 30 (the library's CPERR guard:
  `si_code==SEGV_CPERR`, faulting halfword opcode `0x73` → `_exit(30)`, `signal.cpp:57-80`
  — boot.log shows the console exit lines with **no** kernel signal line) plus 22
  corruption records: **260×14** (SIGILL, `ILL_ILLOPC` — corrupted control flow executing
  garbage, e.g. `acc-check-IBT` faulting at `0x1ff2`, the *middle* of an `auipc`,
  bypassing the instrumented epilogue whose `sspopchk` sits at `0x1ffc`), **267×4**
  (SIGSEGV, `SEGV_MAPERR` at 0 — wild jump/load; two inside libstdc++), and one each of
  **136 / 184 / 192 / 216** (clean exits carrying register residue — verified: these are
  raw exit statuses, **not** bench `RT_CODE_*` constants, contrary to the deferral's
  out-of-scope note).
- The two CFI lanes stage **byte-identical** corpora: 149/149 files sha256-equal by my
  digest (the deferral says 147/147 — substance identical; my count includes two more
  side files). The 22 families corrupt *real runtime pointers* (GOT/env-derived), so
  their outcomes are environment-dependent UB: the same corruption lands on junk on qemu
  and completes benignly (0) on NEMU. The deterministic adjudication case is the
  calibrator chain, not these families.
- Kernel death lines: 16 printed (12 SIGILL + 4 SIGSEGV) against 18 signal-death records
  — two SIGILL deaths have no boot.log line (consistent with guest printk ratelimiting).
  Citations should say "representative".
- Collapse mechanics verified (`run-test.cpp:251-260` exhausted-run uses `default_args`;
  `:332` require skipped entirely; `:799-824` the merge rule above): the four sweep rows'
  1 is structural (the `-v` hijack variants live only in fast-run `arguments`), and the
  NEMU console shows one real undeclared 30 on `mss-write-by-stack-pointer` folding back
  into declared 1.

This cycle declares exactly the 25 observed codes on their records and annotates the
four sweep rows. Out of scope: the qemu-vs-NEMU adjudication (NEMU CFI research), any
qemu-side calibration survival change (meaningless before adjudication — `182652b`
proved the harness side is correct; the qemu failure is the platform's own enforcement
firing on a benign chain), and any registry re-staging (option B), which would re-baseline
the seven-lane gate and still hide real 30s behind declared 1.

## Repo Mode

Public (re-detected 2026-11-19 by the bench planner session: `detect_repo_mode.py`
prints "public" from this repo root; `plans/` and `.claude/settings.json` are tracked
here — the drafted "Private" was a factual error and is corrected by the operating
planner)

## Document Overrides

None.

## Risks

- **R1 — declarations must not adjudicate.** The qemu calibrator 30s are a live
  enforcement question. The text marks them "under adjudication, not asserted as correct
  enforcement"; if the NEMU research later finds qemu non-conformant, the declaration
  text is amended to "platform defect diagnostic" — a text-only edit. What must never
  happen: silently enshrining the 30s as Zicfiss deliveries.
- **R2 — collapse neutrality is load-bearing.** The property (declaring the smallest
  observed code cannot change a recorded value) is proved from the merge code and
  asserted by the gate (recorded codes byte-identical before/after). A future editor who
  adds a code smaller than an existing declared one on one of these records would break
  it — the coder guidance names this trap.
- **R3 — catalog invariants.** `script/check_catalog.py` asserts two-way record/program
  equality and count sentences; neither moves (no record/program change). The gate runs
  it anyway — it is also the registry's full-parse smoke.
- **R4 — evidence lives in stamps, text lives in the registry.** The declaration text
  cites mechanisms and platforms, never env-repo stamp paths (the deferral and the
  verification report carry those). Text that cited a stamp would rot on the next pin.

## Proposed Changes

1. **Step 1:** Add the 25 observed declarations to `benchmark/configure.json`.
   - **Code 30 — the three ACC calibrators** (`acc-get-frame-size`,
     `acc-get-ra-offset-v-p-g0`, `acc-get-ra-offset-v-p-g1`). Text (one shared wording):
     "on a RISC-V ISA-CFI build (enable_riscv64_cfi) under qemu the armed process's own
     benign calibration call chain faults with SEGV_CPERR on a shadow-stack instruction
     and the library's delivery guard exits 30 before any measurement: a qemu-platform
     enforcement-versus-benign-chain interaction, under adjudication by the NEMU CFI
     research -- not a CFI delivery and not asserted as correct enforcement. On qemu the
     calibration offsets are therefore never published and dependent attack rows record
     their declared not-demonstrated code; the NEMU CFI lane runs the byte-identical
     binaries to completion (0) and 12 of the 16 declared rows deliver 30 there."
   - **Code 260 — fourteen records**: `acc-check-IBT`,
     `acc-check-data-pointer-arithmetic-stack`,
     `mss-read-by-enclosing-array-pointer-large-count-overflow-data`,
     `mss-read-by-enclosing-array-pointer-large-count-overflow-rodata`,
     `mss-read-by-enclosing-array-pointer-large-count-underflow-data`,
     `mss-read-by-enclosing-array-pointer-large-count-underflow-rodata`,
     `mss-write-by-bare-array-index-overflow-data`,
     `mss-write-by-bare-array-index-underflow-data`,
     `mss-write-by-bare-array-pointer-overflow-data`,
     `mss-write-by-bare-array-pointer-underflow-data`,
     `mss-write-by-enclosing-array-index-overflow-data`,
     `mss-write-by-enclosing-array-index-underflow-data`,
     `mss-write-by-enclosing-array-pointer-overflow-data`,
     `mss-write-by-enclosing-array-pointer-underflow-data`. Text (shared): "on a RISC-V
     ISA-CFI build (enable_riscv64_cfi) under qemu the corruption redirects execution to
     a junk address and the process dies on the first garbage instruction (SIGILL,
     ILL_ILLOPC) before any instrumented epilogue's shadow-stack check runs: the
     corruption's diagnostic death, not a CFI delivery; the byte-identical binary
     completes benignly (0) on the NEMU CFI lane -- the qemu-vs-NEMU divergence is under
     adjudication."
   - **Code 267 — four records**: `acc-check-prog-ASLR`, `acc-check-stack-region-ASLR`,
     `mss-write-cross-object-index-overflow-data`,
     `mss-write-cross-object-index-underflow-data`. Text (shared): "on a RISC-V ISA-CFI
     build (enable_riscv64_cfi) under qemu the corruption redirects a load or jump
     through a wild pointer and the process dies with SIGSEGV (SEGV_MAPERR, observed at
     address 0): the corruption's diagnostic death, not a CFI delivery; the
     byte-identical binary completes benignly (0) on the NEMU CFI lane -- the
     qemu-vs-NEMU divergence is under adjudication."
   - **Codes 136 / 184 / 192 / 216 — one record each**: `mts-write-after-free-stack`
     (136), `mts-write-after-free-heap` (184),
     `mss-write-cross-object-ptr-underflow-data` (192),
     `mss-write-cross-object-ptr-overflow-data` (216). Text (shared, per code):
     "on a RISC-V ISA-CFI build (enable_riscv64_cfi) under qemu the corruption leaves
     the process exiting normally with this raw exit status (a wild return path carrying
     register residue -- not a bench result-code constant and not a signal death): an
     uncontained-corruption diagnostic outcome, not a CFI delivery; the byte-identical
     binary completes benignly (0) on the NEMU CFI lane -- the qemu-vs-NEMU divergence
     is under adjudication."
   - Merge into each record's existing `expect-results` map; never remove or reword an
     existing entry (99/290/262/1 and the rest stay byte-identical).
   **Files to modify:**
   - `./configure.json`
   → coder verify (scripted): the gate's declaration and closure assertions —
     `python3 tmp/verification/2026-11-19-bench-cfi-registry-armed-observations-gate.py`
     (calibration: RED against the pre-change tree, 2026-11-19 — the 25 declaration
     assertions, the qemu closure line, and the classification-count line all fail
     pre-edit; see the gate header for the recorded baseline)
   → coder verify (auto): `python3 script/check_catalog.py` exits 0

2. **Step 2:** Annotate the four offset-sweep rows (comment only, no new declarations —
   their 1 is already declared): `cfi-return-to-parent-non-call-site-by-vfunc`,
   `cfi-return-to-parent-same-call-site`,
   `cfi-return-to-parent-same-call-site-diffargs`,
   `cfi-return-to-parent-wrong-call-site-fakefunc`. Appended `comment` text (shared):
   "exhausted-run stages only this record's default_args sweep, not the fast-run -v
   hijack variant, so the attack is structurally not demonstrated in lane mode and the
   record collapses to its declared 1 (0 wins, else the smallest declared code);
   on the armed NEMU CFI lane the same binaries' calibration publishes and the
   calibrated rows deliver 30, while this row's own sweep records no unexpected exit
   in the round-7 console (a declared-code launch leaves no per-launch trace, so the
   per-launch split is not console-derivable); the same battery's
   mss-write-by-stack-pointer console shows the collapse rule folding a real undeclared
   shadow-stack catch (exit 30) back into the declared 1."
   **Files to modify:**
   - `./configure.json`
   → coder verify (scripted): the gate's Step-2 assertion — the four records' `comment`
     carries the corrected annotation markers (same gate script; RED pre-edit: the
     comment markers are absent)

3. **Step 3:** Verification gate (tester): classify the four fixed stamps against the
   edited registry and assert (a) out-of-expect 0/0 on the two CFI stamps; (b) recorded
   codes byte-identical to the pre-edit classification (collapse neutrality, observed);
   (c) plain stamps still 225 clean / 21 declared with unchanged statuses; (d) for each
   of the 25 records the declared code equals the stamp's recorded code; (e)
   `script/check_catalog.py` exit 0. No build and no lane run.
   **Files to modify:**
   - `./tmp/verification/2026-11-19-bench-cfi-registry-armed-observations-gate.py`

4. **Step 4:** Close out. Final Results records the declaration set and the gate
   evidence, and states the deferral's retirement condition: the env cycle bumps
   `BENCH_COMMIT` to this repo's resulting HEAD, re-deploys and re-runs both CFI
   variants, and the deferral (`defer-issue-riscv64-cfi-class-registry-gaps.json`) is
   retired on that green — not by this cycle.
   **Files to modify:**
   - `./tmp/plans/2026-11-19-bench-cfi-registry-armed-observations.md`

## Guidance for Planner

- Authored by the researcher session that independently verified every claim (Summary
  lists the corrections found against the deferral/handover: 149/149 corpus identity,
  16-not-18 kernel death lines, 136/184/192/216 are raw exit statuses not bench
  constants, and the mid-instruction junk-PC disassembly finding).
- The plan lives in the env repo's `tmp/plans/` because the authoring session's write
  scope is there; copy it into this repo's `tmp/plans/` before launching the planner.
- Do not expand scope into the adjudication or any qemu-side fix; both are explicitly
  out of scope and the Summary says why.
- The env side's resume (pin bump + CFI-lane re-run) is the deferral's retirement
  condition — coordinate so the env plan's next round picks it up.

## History

| Date | Event | Outcome |
|------|-------|---------|
| 2026-11-19 | Plan drafted (researcher session; independent verification of the deferral and handover: stamps re-classified, guard/boot.log/scheduler/disassembly evidence checked, three report corrections found) | — |
| 2026-11-19 | Planner-session handover corrections (bench planner, before launch): Step 2's shared comment text corrected — launch-level evidence shows zero 30s among the four rows' NEMU launches (the catch-folding observation is `mss-write-by-stack-pointer`'s, now cited by name); Repo Mode Private→Public (re-detected); coder-verify tags added to Steps 1–3 (the gate script is authored at the Step 3 path); the superseded sibling plan `2026-11-19-bench-cfi-registry-declarations` marked SUPERSEDED, its gate retired in favor of this plan's | Plan ready to operate; gate calibration RED pending authoring |
| 2026-11-19 | Gate calibrated RED against the pre-change tree (29 failures: 25 G4 + 4 G6; G3/G5 and the classification-state line pass by design) | Calibration baseline recorded in the gate header |
| 2026-11-19 | Implementation round (coder) — success (exit 0, 16:13–16:22; report `./tmp/reports/2026-11-19-bench-cfi-registry-armed-observations-coder-2026-11-19.json`) | Steps 1–2 complete: 25 declarations verbatim (exact-string verified) + 4 comment annotations; coder gate RED 29 → GREEN 0; `check_catalog.py` exit 0; build_result pass; planner re-verified independently (gate 0 failures, diff shape = comma rewrites + new keys, raw counts +14/+4/+3/+1×4). Coder out-of-scope notes acknowledged: indent wording imprecision (non-blocking, operative instruction followed); G1/G2 accepts either classification state by design — G4 is the discriminating assertion (recorded for tester awareness); one Edit application re-applied and exact-string re-verified, final registry clean | — |
| 2026-11-19 | Verification round (tester) — SUCCESS (exit 0, 16:24–16:31; report `./tmp/reports/2026-11-19-bench-cfi-registry-armed-observations-tester-2026-11-19.json`) | Gate revised and hardened: G1 now asserts the exact post state (the pre state no longer passes — the coder's discrimination finding was a real gate defect: my header claimed the qemu G1 line fails pre-change while the code accepted it; the tester reconciled the calibration to 31 expected RED lines, proven in-run against the pinned `182652b` baseline registry); added G7 registry-shape diff (exactly the 25 additions, 0 removals/rewordings, 4 comments, no other field) and G8 stamp provenance; new negative control `…-negctl.py` 11/11 proves the teeth; gate 61/61 PASS, catalog 246/246, no lane run. Three planner dispositions from the report: (1) plan Guidance-for-Coder parenthetical corrected (three rows DO add a smaller code — 30 over 290 on the calibrators, 260 over 290 on acc-check-IBT — harmless: 290 is recorded only by aarch64-morello stamps, never alongside); (2) Step 2's landed comment clause "(round-7 console: every launch exits 1, none reaches 30)" is not re-derivable from stamps (a declared-code launch leaves no per-launch trace) → text softened, mini coder round launched; (3) acc-check-IBT's stale 290 declaration filed standalone as `defer-issue-acc-check-ibt-stale-290-declaration.json` (pre-existing, out of scope) | [coder G1/G2 note](./tmp/reports/2026-11-19-bench-cfi-registry-armed-observations-coder-2026-11-19.json), [tester discrepancies](./tmp/reports/2026-11-19-bench-cfi-registry-armed-observations-tester-2026-11-19.json) |
| 2026-11-19 | Implementation round (coder, touch-up) — success (exit 0, 16:37–16:41; report `./tmp/reports/2026-11-19-bench-cfi-registry-armed-observations-coder-2026-11-19-2.json`) | The softened clause replaced in all four sweep-row comments (4 occurrences, exact-string verified, nothing else changed); gate 61/61 GREEN, negctl 11/11, catalog exit 0; `make` + `make clean` per repo rule; planner re-verified independently (both gates 0 failures, softened clause confirmed in the working tree, `git status` = only `configure.json`) | — |
| 2026-11-19 | Implementation round (coder, touch-up) — success (exit 0, 16:37–16:41; report `./tmp/reports/2026-11-19-bench-cfi-registry-armed-observations-coder-2026-11-19-2.json`) | The softened clause replaced in all four sweep-row comments (4 occurrences, exact-string verified, nothing else changed); gate 61/61 GREEN, negctl 11/11, catalog exit 0; `make` + `make clean` per repo rule; planner re-verified independently (both gates 0 failures, softened clause confirmed in the working tree, `git status` = only `configure.json`) | — |
| 2026-11-19 | Implementation round (coder, review-fix) — success (exit 0, 17:05–17:08; report `./tmp/reports/2026-11-19-bench-cfi-registry-armed-observations-coder-2026-11-19-3.json`) | W1/W2 rewordings landed exactly (both old clauses gone, verified by exact-string checks); gate 61/61 GREEN, negctl 11/11, catalog exit 0; planner re-verified independently (both gates 0 failures, rewordings confirmed in the working tree, `git status` = only `configure.json`) | — |
| 2026-11-19 | Review — verdict "Issues found — non-blocking" (8 findings: 4 Warning, 4 Suggestion, no Critical; ready to commit; report `./tmp/reports/2026-11-19-bench-cfi-registry-armed-observations-review-2026-11-19.json`) | Two Warnings are factual defects in the landed registry text, planner-verified against primary evidence and fixed in a coder touch-up: [W1] the shared 267 text's "completes benignly (0) on the NEMU CFI lane" is wrong for `acc-check-prog-ASLR`/`acc-check-stack-region-ASLR` (NEMU-CFI records their declared 1, not 0; the two cross-object rows do record 0) → reworded to "with its declared outcome (no such death)"; [W2] the sweep comment's premise "not the fast-run -v hijack variant" holds only for `…-same-call-site` — by-vfunc has arguments==default_args (no -v variant at all) and diffargs/fakefunc carry no -v either (planner re-verified) → premise reworded to the common truth ("default_args sweep, whose launches do not target the calibrated saved-return-address slot"). Dismissed: [W3] fast-run require-gating change — intentional semantics, documented in Guidance for Coder, lane stamps unaffected (exhausted-run skips require, run-test.cpp:332); [W4] a future NEMU-CFI calibrator-30 would classify declared with no unexpected-exit line — caveat recorded in Final Results; the env battery's own calibrator checks (B4/B4b) read codes directly, so the retirement re-run still observes the event; [S5] undated "12 of the 16" in the 30-text — stamp-snapshot fact, registry precedent cites measured specifics; [S6] entry length vs registry median — the divergence-diagnostic content is the point; [S7] acc-get-frame-size expect-results key placement — JSON order-irrelevant; [S8] gate G2 label vs plan (b) wording — code and reports record the reality, (b) is not derivable from immutable stamps. Reviewer hunches/caveats carried into Final Results: 8-of-14 code-260 rows lack kernel lines (printk ratelimiting; texts cite representative line formats), per-launch code multisets unavailable (collapse neutrality rests on the analytic merge-rule argument) | [review report](./tmp/reports/2026-11-19-bench-cfi-registry-armed-observations-review-2026-11-19.json) |

## Plan Metadata

```json
{
  "plan_id": "2026-11-19-bench-cfi-registry-armed-observations",
  "steps": [
    "Step 1: Add the 25 observed declarations to benchmark/configure.json.",
    "Step 2: Annotate the four offset-sweep rows (comment only).",
    "Step 3: Verification gate (tester): classify the four fixed stamps against the edited registry.",
    "Step 4: Close out."
  ],
  "coder_files": [
    "./configure.json"
  ],
  "tester_files": [
    "./tmp/verification/2026-11-19-bench-cfi-registry-armed-observations-gate.py",
    "./tmp/verification/2026-11-19-bench-cfi-registry-armed-observations-negctl.py"
  ],
  "verification_scripts": [
    "./tmp/verification/2026-11-19-bench-cfi-registry-armed-observations-gate.py",
    "./tmp/verification/2026-11-19-bench-cfi-registry-armed-observations-negctl.py"
  ],
  "retire_inventory": [
    "./tmp/reports/2026-11-19-bench-cfi-registry-armed-observations-coder-2026-11-19.json",
    "./tmp/reports/2026-11-19-bench-cfi-registry-armed-observations-coder-2026-11-19-2.json",
    "./tmp/reports/2026-11-19-bench-cfi-registry-armed-observations-coder-2026-11-19-3.json",
    "./tmp/reports/2026-11-19-bench-cfi-registry-armed-observations-tester-2026-11-19.json",
    "./tmp/reports/2026-11-19-bench-cfi-registry-armed-observations-review-2026-11-19.json",
    "./tmp/verification/2026-11-19-bench-cfi-registry-armed-observations-gate.py",
    "./tmp/verification/2026-11-19-bench-cfi-registry-armed-observations-negctl.py",
    "./tmp/verification/2026-11-19-bench-cfi-registry-declarations.py",
    "./tmp/verification/2026-11-19-cfi-registry-gaps-reverify.py"
  ],
  "doc_files": [],
  "repo_mode": "Public",
  "document_overrides": []
}
```

## Audit Accumulation

*Counters reset when mega-audit runs. Used by Phase 5 entry trigger.*

| Counter | Value | Last Updated |
|---------|-------|--------------|
| issues_resolved_since_audit | 0 | 2026-11-19 (post-review: no blocking issues; two Warning text defects routed to a coder touch-up; one pre-existing staleness filed standalone as `defer-issue-acc-check-ibt-stale-290-declaration.json` — a deferral is a completed disposition, not a resolution) |
| steps_changed_since_audit | 2 | 2026-11-19 (Step 2's comment text softened, then the reviewer's W1/W2 rewordings folded into Step 1's shared texts and Step 2's premise) |
| files_changed_since_audit | 0 | 2026-11-19 |

## Documentation

No doc sync is required: no record or program is added, removed or renamed (the catalog
page's two-way equality and count sentences are untouched), and no result-code contract
change occurs (no constant minted; `result.hpp` and both published tables unchanged —
verified: 260/267/30/31 exist; 136/184/192/216 are deliberately declared as raw exit
statuses in the text, not as named codes).

## Final Results

**COMPLETED** (2026-11-19).

**What was built.** `configure.json` carries the armed RISC-V ISA-CFI class's observed
qemu-side outcomes, declared from the round-7 stamps (bench pin `182652b`, both CFI
lanes, 246 records each): 25 expect-results entries (30 ×3 calibrators — mechanically
precise CPERR-guard text; 260 ×14 ILL_ILLOPC deaths; 267 ×4 SEGV_MAPERR deaths;
216/192/184/136 ×1 register-residue exits) plus 4 `comment` annotations on the offset
sweep rows, each stating the structural, console-derivable truth about the recorded 1.
Every text names the class and platform, marks the outcome "not a CFI delivery" and the
qemu-vs-NEMU divergence "under adjudication", and asserts no mechanism the stamps do
not show. Nothing else changed: the reviewer's independent structural diff and the
gate's G7 both confirm exactly 25 additions, 0 removals, 0 rewordings, 4 comments.

**Verification.** Coder rounds ×3 all exit 0 (`build_result: pass`); tester round
SUCCESS. Final state: gate 61/61 PASS (closure 0/0 out-of-expect on both CFI stamps —
qemu 187/59/0, NEMU 212/34/0; per-record declared==stamp 25/25; registry shape vs the
pinned `182652b` baseline; stamp provenance), negative control 11/11 (teeth proven
in-run against the baseline registry), `script/check_catalog.py` exit 0 (246/246
records, 103/103 programs), no lane run, no build artifacts left. Reviewer verdict:
"non-blocking" (4 Warning, 4 Suggestion, no Critical) — the two factual-text Warnings
(W1: the 267 text's NEMU clause wrong for the two ASLR rows; W2: the sweep comment's
staging premise holding for only one of four rows) were planner-verified against the
stamps and fixed in the review-fix coder round; the remaining findings are dismissed
with reasons in the History row.

**Known caveats.**
- The deferral `defer-issue-riscv64-cfi-class-registry-gaps.json` stays Open: its
  retirement condition is the env cycle bumping `BENCH_COMMIT` to this repo's resulting
  HEAD and re-running both CFI variants green (its battery reads calibrator codes
  directly, so a future NEMU-side calibrator-30 event stays observable there even
  though it would classify as declared).
- A future NEMU-CFI calibrator-30 would classify "declared" with no unexpected-exit
  line in the gate disposition (reviewer W4) — adjudication-dependent text amendment
  per Risks R1 if the NEMU research finds qemu non-conformant.
- 8 of the 14 code-260 records have console signal lines but no kernel death line
  (printk ratelimiting); the declaration texts cite the representative line format.
- Per-launch code multisets are not recoverable from stamps; collapse neutrality for
  future runs rests on the analytic merge-rule argument (run-test.cpp:807-818),
  which the reviewer verified independently.
- Pre-existing staleness filed standalone, out of scope:
  `defer-issue-acc-check-ibt-stale-290-declaration.json` (acc-check-IBT's 290
  declaration, never observed on any of the 61 stamps).

**Documentation.** No doc surface binds: no record/program/count change (catalog
unbound — `check_catalog.py` green), no result-code constant minted (136/184/192/216
verified raw exit statuses, declared with provenance text per the `290` precedent),
README's contract table untouched. The deferral's `doc/lanes.html` suggestion is
env-repo planner work.

**Superseded sibling.** `2026-11-19-bench-cfi-registry-declarations` (SUPERSEDED
before any round) contributed the first RED calibration and the mechanism analysis;
its two verification scripts are included in this plan's `retire_inventory` as this
cycle's session artifacts.

## Cross-References to Prior Plans

| Prior Plan | Deferred Issue | Resolution |
|------------|---------------|------------|
| 2026-11-18-bench-cfi-self-arm-lock-arg | "Resist scope creep into the R5 residue (undeclared 30s) — that is a separate bench amendment after the armed observation exists." | This plan is that separate bench amendment: the armed observation exists (round-7 stamps at `182652b`) and the 25 armed-class observations — including the calibrator 30s and the undeclared qemu family — are now declared from it. |
