# Plan: Declare the LP-class observed outcomes in the registry (bench-lp-class-declaration-successor)

**Plan ID:** 2026-11-29-bench-lp-class-declaration
**Created:** 2026-11-29

<!-- ## Immediate Actions: absent from initial plans. Populated by /update-plan for revised plans, replaced (not accumulated) on each revision. Contains per-role action-only directives (no rationale) telling agents what to do next. Agents read the full plan for context. -->

## Immediate Actions

**Tester:** round 2 of verification — re-verify the FINAL tree (the T1/T3 texts changed after your round): update your field-isolation audit's F5 sanctioned-change set (the three TRIO rewords **plus** the 212 T1/T3 value replacements), then re-run all three scripts (`step2.py` exit 0 **16/16**; `-sweep.py` exit 0, eight stamps 246/246; your audit exit 0), re-run `python3 script/check_catalog.py`, and file an updated report. numstat stays `470  224` vs HEAD (HEAD-relative diffs collapse intermediate rounds — the coder proved the round-2→round-3 delta is exactly 212/212).
**Planner:** post-tester — flip the round3-numstat row, Final Results, present for approval.

## Issue Log

| Issue | Status | Found | Resolved | Resolved By |
|-------|--------|-------|----------|-------------|
| [round3-numstat-misexpectation](./tmp/reports/2026-11-29-bench-lp-class-declaration-round3-numstat-misexpectation.json) | Resolved | 2026-12-01 | 2026-12-01 | [tester](./tmp/reports/2026-11-29-bench-lp-class-declaration-tester-2026-12-01-round2.json) |
| [step2-verify-unsatisfiable](./tmp/reports/2026-11-29-bench-lp-class-declaration-step2-verify-unsatisfiable.json) | Resolved | 2026-11-30 | 2026-12-01 | [tester](./tmp/reports/2026-11-29-bench-lp-class-declaration-tester-2026-12-01.json) |
| [bench-lp-class-declaration-successor](./tmp/reports/defer-issue-bench-lp-class-declaration-successor.json) | Resolved | 2026-11-29 | 2026-12-01 | [tester](./tmp/reports/2026-11-29-bench-lp-class-declaration-tester-2026-12-01.json) |

## Guidance for Coder

**Files to modify:** `./configure.json` ONLY. No other file — not the scheduler, not `lib/`, not docs.

**The amendment set** comes from the gate script's calibration literals — read them from `./tmp/verification/2026-11-29-bench-lp-class-declaration-step2.py` (the byte-exact authority; do not re-derive or transcribe):

- `AMENDED` — the 229 records and each one's template id (`T1`×190, `T2`×13, `T3`×22, `D1`×1, `D2`×3).
- `T` — the six exact meaning strings (reproduced below for review; the gate's `A9`/`A10` pins enforce byte equality).
- `TRIO` — the three records whose existing `"31"` entry is reworded in place.

**Step-by-step with verification:**

1. **Step 2 of Proposed Changes is your only step.** Edit `configure.json` exactly once, programmatically:
   - `json.load` the file (dict preserves file order),
   - <!-- UPDATED 2026-11-30: setdefault form — 8 AMENDED records carry no expect-results object at all (issue step2-verify-unsatisfiable (A)) --> for each record in `AMENDED`: `er = rec.setdefault("expect-results", {})` then `er[code] = T[template]`, where `code` is `"31"` for `T1`/`T2`/`T3` and `"267"` for `D1`/`D2` (record-state note, measured: 220 of the 229 have a non-empty `expect-results` — the new key appends after the existing keys; 1 has an empty `"expect-results": {}` — `acc-get-frame-size`; 8 have none — the `acc-check-{inter,intra}-obj-{data,heap,rodata,stack}-redzone` records, all T3 — `setdefault` creates the object; no reordering of existing keys anywhere),
   - for each record in `TRIO`: assign `rec["expect-results"]["31"] = T["TRIO31"]` (the key exists, so this replaces the value in place — the old text is exactly `"on a RISC-V ISA-CFI build class (enable_riscv64_cfi) the indirect branch to a target whose first instruction is not a landing pad raises SIGSEGV/SEGV_CPERR -- Zicfilp's own rejection (diagnostic)"`; the trio's `"16"` entries are NOT touched),
   - write back with `json.dumps(reg, indent=4, ensure_ascii=False)` and **no trailing newline** (byte-verified round-trip identity of the current file — the rewrite changes only the edited lines).
   → coder verify (scripted): `python3 ./tmp/verification/2026-11-29-bench-lp-class-declaration-step2.py` exits 0 with `SUMMARY: 16/16 checks pass`. <!-- UPDATED 2026-12-01: A12 added (review suggestion) -->
   <!-- UPDATED 2026-11-30: numstat constant corrected to the measured value (issue step2-verify-unsatisfiable (B)) — inserting a key commas the previous last-key line (1 del + 2 ins per non-empty object; whole new blocks for the 8 absent; +1/-1 rewords) --> → coder verify (auto): `git diff --stat` names only `configure.json`; `git diff --numstat -- configure.json` shows exactly `470  224` (measured on the scratch-proven correct amendment, confirmed twice by the coder and once by the planner); `python3 -c "import json;json.load(open('configure.json'))"` parses.

**The six texts (verbatim):** <!-- UPDATED 2026-12-01: T1/T3 merged into the mechanism-neutral text per the Phase-6 review (review finding 1: 15 acc probes carry no indirect branch yet deliver 31 — the record's own transfer is not the verified faulting site); T2/D1/D2/TRIO31 unchanged -->

- **T1** (190 records) and **T3** (22 records) share the mechanism-neutral text: `on the LP-enabled build class (enable_riscv64_cfi=zicfilp) the armed landing-pad enforcement rejects an indirect branch to an unmarked target (SIGSEGV/SEGV_CPERR, RT_CODE_CFI_FCFI, diagnostic)`
- **T2** (13 records): `on the LP-enabled build class (enable_riscv64_cfi=zicfilp) no shadow stack is armed, so the hijacked return is rejected by the landing-pad check at its target rather than by a shadow-stack mismatch (SIGSEGV/SEGV_CPERR, RT_CODE_CFI_FCFI, diagnostic)`
- **D1** (1 record): `on the LP-enabled build class (enable_riscv64_cfi=zicfilp) the sprayed write crosses into an unmapped page and the process dies with an uncaught SIGSEGV (256+11); a segment error, not a CFI delivery`
- **D2** (3 records): `on the LP-enabled build class (enable_riscv64_cfi=zicfilp) the corrupted allocator state dies with an uncaught SIGSEGV (256+11); a segment error, not a CFI delivery`
- **TRIO31** (3 records, replaces the old `"31"` text): `on a build class that both maps the target page executable and arms landing-pad enforcement, the indirect branch to the non-lpad target raises SIGSEGV/SEGV_CPERR (Zicfilp's own rejection; design prediction -- undelivered on current classes: the armed class arms the shadow stack only and its rodata target is executable (0), the LP class arms LPE but its rodata is NX and the fetch fault (16) fires first)`

**Do not:** touch any record's non-`expect-results` fields; add or remove records; change `lib/`, `scheduler/`, `Makefile`; reformat the file beyond the byte-stable round-trip.

## Guidance for Tester

**Tests to create:**
- **Permanent:** none — declarations carry no runtime surface to test permanently.
- **Temporary:** a field-isolation audit script under `./tmp/verification/` (yours to author): load `git show HEAD:configure.json` and the amended `configure.json`, and assert every record's non-`expect-results` fields are deep-equal (`program`, `conf-macro`, `arguments`, `default_args`, `require`, `skip`, `set-var`, `get-code-offset`, and every other field). This is the corpus-key invariance proof (keys hash only `conf-macro`).

**Tests to investigate for retirement:**
- No test obsolescence identified — no code path, endpoint, or behavior is removed or changed by this plan.

**Verification to run (behavioral):**

1. Run both gate scripts and record their output:
   - `python3 ./tmp/verification/2026-11-29-bench-lp-class-declaration-step2.py` → exit 0, 16/16.
   - `python3 ./tmp/verification/2026-11-29-bench-lp-class-declaration-sweep.py` → exit 0, all EIGHT stamps `246/246 covered` (the superset regression leg: the six non-LP stamps were 246/246 pre-change and must stay so).
2. Run your field-isolation audit (above) → exit 0.
3. Registry-only-delta semantics evidence for the report: cite `scheduler/run-test.cpp:285-286` and `:332` (require gating bypassed under `exhausted_run` — the mode every system lane's legs run) and `:342-352` (the require pass rule the bypass disables); note the gate's own `A7` (no 1024/1025 on the LP stamps) and `A11` (no `-r`/`-l` expansions on the 229; scheduler references no `multitry`) lines as the measured legs.
4. `python3 script/check_catalog.py` → exit 0 (registry/catalog two-way equality unaffected by meaning-text changes).
   → tester verify: session report at `./tmp/reports/2026-11-29-bench-lp-class-declaration-tester-<date>.json` with `overall_result: "SUCCESS"`, the four evidence groups above, and no issues filed.

## Summary

**Problem.** The LP-enabled corpus class (`enable_riscv64_cfi=zicfilp`) measured at bench pin `90ce6db` on both venues (qemu `20261128T184546Z`, NEMU `20261128T185306Z` — record-identical, 0 differences over 246 records) delivers 229 non-zero outcomes the registry does not declare: 225 records deliver 31 (`RT_CODE_CFI_FCFI` — the class arms landing-pad enforcement process-wide over a fully static, fully instrumented musl corpus, so nearly every attack's diverted indirect branch is rejected) and 4 records deliver 267 (uncaught SIGSEGV deaths under the static musl allocator). Separately, the three `*-rodata` records' existing `"31"` entries (design-time predictions minted 2026-11-16 with the class, never boot-validated) are delivered by no current build class: the armed classes deliver 0 there (their `.rodata` sits in the executable `R E` segment and they arm only the shadow stack), the LP class delivers 16 (NX fetch fault precedes the landing check). This plan is the delivered deferral envelope `defer-issue-bench-lp-class-declaration-successor.json`'s named owner.

**Approach.** A registry-only amendment of `configure.json`: 229 new `expect-results` entries (five family templates, texts approved by the user 2026-11-29) plus the trio's three `"31"` meaning texts reworded to the conditional + measured-status form (user decision: keep the entries, reword the text). Nothing else changes.

**Why this is behaviorally inert (the registry-only-delta proof).** (a) Corpus keys hash only `conf-macro` — untouched. (b) `expect-results` feeds require gating only under non-exhausted runs (`run-test.cpp:285-286,332`); every system lane's legs are exhausted-run, proven by the stamps (all 246 records carry real codes, no 1024/1025). (c) <!-- UPDATED 2026-12-01: 233 → 232 — the touched set is AMENDED 229 + TRIO 3, disjoint (tester audit F4b) --> None of the 232 touched records carries `-r`/`-l` expansions, so each delivers a single code per run and the recorded-code selection (`run-test.cpp:817-828`) is unchanged; the recorded LP codes (16/21/31/267) are unaffected by the reword. (d) `multitry` has zero scheduler references. (e) `results.dat`/`results.json` carry no declaration-derived content. Net effect: stderr labels and the registry's explanatory power only.

**Key decisions (Phase 3, user-confirmed 2026-11-29).**
- The trio's `"31"` entries are KEPT (the conditional defense outcome they describe is real — executable target page + armed LPE would deliver 31 — and keeping them changes no measured result) and their text is reworded to state the condition and the undelivered status.
- The investigation's larger finding — no lane arms both edges, so `=both` (shadow-stack arm only) catches less than `=zicfilp` (landing-pad arm only), and the env-side doc sentence claiming `=both` arms landing pads overstates — is dispositioned as a bench-side deferral filed in Step 4 (no plan row at filing; a successor cycle adopts it).
- The LP rows' texts are family-templated, each naming the build class, the mechanism, and (for 267) the not-a-CFI-delivery mark, per the `92f7deb`/`73747ad` declaration conventions.

**Alternatives rejected.** Retiring the trio's entries (user chose keep+reword); keeping them as-is (the present-tense text is measured-false); per-record hand-written texts for 225 records (noise at this scale — family templates carry the same mechanism); a full registry reformat (byte-stable round-trip makes the diff minimal).

**Out of scope.** The `=both` landing-pad arm gap (deferred, Step 4); the env-side consuming cycle (pins the new `BENCH_COMMIT` and re-grades the eleven stamps evidence-mode via `compare_lanes --registry-pin` — no lane re-runs; the env plan `2026-11-28-env-lp-class-matrix-rows`' successor clause is the standing trigger); any corpus, scheduler, or `lib/` change; the workspace-level notes.

## Repo Mode

Public

*Detected at plan creation (detect_repo_mode.py: public — matches the bench repo's tracked-plans precedent).*

## Document Overrides

| Document | Rule Overridden | Reason |
|----------|----------------|--------|

## Risks

| Risk | Impact | Mitigation |
|------|--------|------------|
| A future LP-class stamp delivers codes outside the new declarations | New undeclared anomalies surface at the next env grading | The declarations pin the measured stamps exactly (gate `A6`); any drift is a new measurement requiring its own cycle, not a silent declaration |
| The reword/insertion subtly reformats the file | Large noisy diff, churn for future blame | Byte-stable round-trip proven pre-change; gate `A3` (superset) + the tester's field-isolation audit bound the delta to `expect-results` values only |
| 267 texts attribute a mechanism (allocator corruption) beyond the bare code | Over-claiming in the registry | Texts marked "diagnostic"; the class-conditional phrasing states the observed death, not a verified internals trace |
| <!-- UPDATED 2026-12-01: review finding 2 --> Fast-run require-gate hazard on the three calibration producers | Under a non-exhausted run, `acc-get-ra-offset-v-p-g0`/`-g1`/`acc-get-frame-size` delivering their declared 31 satisfy their own require gate (`run-test.cpp:342-352`), so dependents (`cfi-return-to-parent-same-call-site`, `cfi-return-without-call`, `cfi-return-to-instruction-in-*`) run without the calibrated variable — the hazard `result.hpp:22-25` names for undeclared producer constants | Dormant on every current lane (all run exhausted-run — stamps prove it, gate `A7`); recorded here and in the registry texts' class scoping; a future non-exhausted LP-class run must treat these three producers' outcomes accordingly |

## Proposed Changes

1. **Step 1:** Author the verification gate (`./tmp/verification/2026-11-29-bench-lp-class-declaration-step2.py`) and the cross-stamp sweep (`./tmp/verification/2026-11-29-bench-lp-class-declaration-sweep.py`) with pre-change calibration literals embedded, and prove both RED against the pre-change tree.
   → Evidence (recorded at drafting): gate exit 1, `SUMMARY: 12/15 checks pass -- 3 FAIL` — A8 458 undeclared (229 per stamp × 2), A9 229 missing texts, A10 3 missing rewords; sweep exit 1, `458 undeclared outcomes across the 8 stamps`, the six non-LP stamps PASS at 246/246. An initial A2 ascending-order assertion was measured unsatisfiable against the pre-change tree (90 existing records unsorted) and removed before baselining — the gate as baselined asserts only digit-string keys and non-empty meanings.

2. **Step 2:** Amend `configure.json` per Guidance for Coder: 229 new declarations (T1×190, T2×13, T3×22, D1×1, D2×3) + the trio's three `"31"` texts reworded in place; byte-stable load-modify-dump (`indent=4`, `ensure_ascii=False`, no trailing newline); `setdefault("expect-results", {})` before inserting on the 8 records that carry no such object. <!-- UPDATED 2026-11-30: procedure + numstat per issue step2-verify-unsatisfiable -->
   → coder verify (scripted): `python3 ./tmp/verification/2026-11-29-bench-lp-class-declaration-step2.py` exits 0, `SUMMARY: 16/16 checks pass`.
   → coder verify (auto): `git diff --stat` names only `configure.json`; `git diff --numstat -- configure.json` = exactly `470  224`; the file parses as JSON.

3. **Step 3:** Tester verification round per Guidance for Tester: both gates green, the eight-stamp sweep 246/246 everywhere, the field-isolation audit green, the scheduler-semantics citations recorded, `script/check_catalog.py` exit 0; session report filed.
   → tester verify: `./tmp/reports/2026-11-29-bench-lp-class-declaration-tester-<date>.json` with `overall_result: "SUCCESS"` and the four evidence groups.

4. **Step 4:** Planner closeout: docs sweep across `README.md`, `doc/*.html`, `./CLAUDE.md` (expected no-op — no bench doc becomes false: `doc/architecture.html` already states the NX-first rule and the amend-where-observed practice, README's class bullets already state the per-class arming; evidence recorded); file the `=both` arm-gap deferral via `/defer-issue` (bench-side `defer-issue-both-class-lpe-arm-gap.json`, no plan row at filing); write `## Final Results`, populate `retire_inventory`, present for approval.
   → Evidence: the sweep's grep output recorded in this plan's Final Results; the deferral file present under `./tmp/reports/`.

## Guidance for Planner

- **Files to modify:** none — the docs sweep is a verification pass, expected no-op. (Bench docs carry no per-record declaration claims and must not gain counts per the no-exact-counts policy; `doc/test-catalog.html` is name/count-indexed by `script/check_catalog.py` and unaffected by meaning-text changes.)
- **When:** after the tester round (Step 4).
- **What:** (a) run the identifier/figure sweep (`git grep` for the changed codes' new-text fragments and for any count the cycle might tempt into docs) and record the evidence; (b) file the deferral with `/defer-issue` — issue covers the `=both` class's missing landing-pad arm (blob arms only the shadow stack, `d9cc4cd` lineage; platform advertises both extensions; measured `=both ≡ =zicfiss` record-identical on both venues; ELF finding: the armed class's `.rodata` sits in the executable `R E` segment) and names the env-side doc sentence that overstates ("arms Zicfiss shadow stacks + Zicfilp landing pads" in the workspace CLAUDE.md Purpose — the env repo's own fix, noted in the report's context for the successor); (c) `## Final Results`, `retire_inventory` (the two verification scripts + this cycle's session reports), present for approval.
- **Hand-off notes for the workspace record:** the consuming env cycle pins the new `BENCH_COMMIT` and re-grades evidence-mode (`compare_lanes --registry-pin`, no lane re-runs); the workspace-level "Next" list is the researcher session's to update.

## History

| Date | Event | Conclusion | Dismissed |
|------|-------|------------|-----------|
| 2026-12-01 | Verification round 2 (tester) — SUCCESS | 41/41 checks on the FINAL tree: field-isolation audit 10/10 with the widened sanctioned set (trio + the 212 T1/T3 merged-text replacements, each verified new-key vs HEAD), step2 gate 16/16 (A12 included), eight-stamp sweep 246/246, `check_catalog.py` exit 0; numstat 470/224; a teeth check (`f5b-teeth.py`) proves the widened F5 can fail; no issues filed; report [2026-11-29-bench-lp-class-declaration-tester-2026-12-01-round2.json](./tmp/reports/2026-11-29-bench-lp-class-declaration-tester-2026-12-01-round2.json). round3-numstat-misexpectation flipped Resolved | — |
| 2026-12-01 | Spec revision (/update-plan, post-round-3) | Coder round 3 SUCCESS with a non-blocking plan-defect filing: [round3-numstat-misexpectation](./tmp/reports/2026-11-29-bench-lp-class-declaration-round3-numstat-misexpectation.json) — the planner's 682/436 expectation was arithmetically impossible (HEAD-relative diffs collapse intermediate rounds; correct constant 470/224, restored in the plan; the coder proved the round-2→round-3 delta is exactly 212/212, T1/T3 text lines only). Stale 15/15 mentions corrected to 16/16 (A12). Tree verified: gate 16/16, numstat 470/224 | — |
| 2026-12-01 | Spec revision (/update-plan, post-review) | Review verdict non-blocking (no Critical): report [2026-11-29-bench-lp-class-declaration-review-2026-12-01.json](./tmp/reports/2026-11-29-bench-lp-class-declaration-review-2026-12-01.json). User-directed fix of Warning 1: T1+T3 merged into the mechanism-neutral text (the 15 verified no-indirect-branch probes make the owned-transfer attribution unmeasured; the LP class's zero-0 hunch noted in Final Results caveats); gate `A12` added closing the stray-declaration blind spot (suggestion); Warning 2's fast-run hazard recorded in Risks. Round-3 baseline measured: gate 15/16, A9 failing on exactly the 212 T1/T3 text mismatches | — |
| 2026-12-01 | Verification round (tester) — SUCCESS | 34/34 checks across four evidence groups: field-isolation audit 9/9 (touched set exactly AMENDED∪TRIO = 232; corpus keys and all non-`expect-results` fields byte-identical to HEAD; no `-r`/`-l` on any touched record), step2 gate 15/15, eight-stamp sweep 246/246 everywhere, `check_catalog.py` exit 0; diff exactly `configure.json` at 470/224; no issues filed; report [2026-11-29-bench-lp-class-declaration-tester-2026-12-01.json](./tmp/reports/2026-11-29-bench-lp-class-declaration-tester-2026-12-01.json). Both Issue Log rows flipped Resolved; the tester's plan-prose note (233 → 232 touched records) corrected in the Summary | — |
| 2026-12-01 | Implementation round (coder) — SUCCESS | Step 2 applied per the corrected procedure: 229 declarations + 3 trio rewords on `configure.json`, numstat exactly `470 224`, step2 gate 15/15, output byte-identical (`cmp` clean) to the round-1 scratch amendment; no issues filed; report [2026-11-29-bench-lp-class-declaration-coder-2026-12-01.json](./tmp/reports/2026-11-29-bench-lp-class-declaration-coder-2026-12-01.json). The step2-verify-unsatisfiable row flips to Resolved when the tester report confirms | — |
| 2026-11-30 | Spec revision (/update-plan) | Coder round 1 stopped pre-edit per the pre-implementation rule — Step 2 could not pass its own checks: issue [step2-verify-unsatisfiable](./tmp/reports/2026-11-29-bench-lp-class-declaration-step2-verify-unsatisfiable.json) (Plan Error ×2). Fixes: the procedure now `setdefault("expect-results", {})` before inserting (8 redzone records carry no such object; 1 is empty; 220 non-empty), and the numstat (auto) expectation corrected `232 3` → `470 224` (measured on the coder's scratch amendment, planner re-measured). Amendment content unchanged — gate 15/15 proven on the scratch copy. Relaunch as coder round 2 | — |
| 2026-11-29 | Initial plan | Drafted from the delivered envelope; Phase 3 adjudications recorded (trio keep+reword; `=both` arm gap deferred; six texts approved); investigation findings (trio predictions never delivered; no lane arms both edges) measured and folded into scope; gate + sweep authored and proven RED (gate 12/15 with the 3 expected FAILs; sweep 458 undeclared on the LP pair only) | — |

## Plan Metadata

```json
{
  "plan_id": "2026-11-29-bench-lp-class-declaration",
  "steps": [
    "Step 1: Author the verification gate and sweep; prove RED",
    "Step 2: Amend configure.json — 229 declarations + trio reword",
    "Step 3: Tester verification round",
    "Step 4: Planner closeout — docs sweep, deferral filing, Final Results"
  ],
  "coder_files": ["./configure.json"],
  "tester_files": [
    "./tmp/verification/2026-11-29-bench-lp-class-declaration-sweep.py",
    "./tmp/verification/2026-11-29-bench-lp-class-declaration-step2.py"
  ],
  "doc_files": [],
  "verification_scripts": [
    "./tmp/verification/2026-11-29-bench-lp-class-declaration-step2.py",
    "./tmp/verification/2026-11-29-bench-lp-class-declaration-sweep.py"
  ],
  "retire_inventory": [
    "./tmp/verification/2026-11-29-bench-lp-class-declaration-step2.py",
    "./tmp/verification/2026-11-29-bench-lp-class-declaration-sweep.py",
    "./tmp/verification/2026-11-29-bench-lp-class-declaration-field-isolation.py",
    "./tmp/verification/2026-11-29-bench-lp-class-declaration-f5b-teeth.py",
    "./tmp/reports/2026-11-29-bench-lp-class-declaration-coder-2026-11-30.json",
    "./tmp/reports/2026-11-29-bench-lp-class-declaration-coder-2026-12-01.json",
    "./tmp/reports/2026-11-29-bench-lp-class-declaration-coder-2026-12-01-round3.json",
    "./tmp/reports/2026-11-29-bench-lp-class-declaration-tester-2026-12-01.json",
    "./tmp/reports/2026-11-29-bench-lp-class-declaration-tester-2026-12-01-round2.json",
    "./tmp/reports/2026-11-29-bench-lp-class-declaration-review-2026-12-01.json"
  ],
  "repo_mode": "Public",
  "document_overrides": []
}
```

## Audit Accumulation

| Counter | Value | Last Updated |
|---------|-------|--------------|
| issues_resolved_since_audit | 3 | 2026-12-01 |
| steps_changed_since_audit | 2 | 2026-12-01 |
| files_changed_since_audit | 0 | 2026-11-30 |

## Documentation

- `README.md` — evaluated: no change required. The class bullets already state the per-class arming (armed class: "The startup arm enables and locks the Zicfiss shadow stack"; LP class: landing-pad arm via its blob); the result-code table gains no new codes (31/16/21/267 all exist in the current tables/vocabulary).
- `doc/architecture.html` — evaluated: no change required. It already documents the amend-where-observed practice, the NX-first rule, and "31 is the only hardware CFI delivery that condition can produce".
- `doc/test-catalog.html` — unaffected (names and counts unchanged; `script/check_catalog.py` is the on-demand measure).
- `CLAUDE.md` — no change (no new command, pin, or lane).

## Final Results

**Status: COMPLETED** — 2026-12-01.

**Implemented.** The registry-only amendment of `configure.json` (final form): 229 new `expect-results` declarations — T1×190 and T3×22 carrying the mechanism-neutral landing-pad text, T2×13 the return-family text, D1×1 and D2×3 the two 267 crash texts — plus the three `*-rodata` records' `"31"` texts reworded in place to the conditional + measured-status form (user decision: keep the entries). Diff vs HEAD: exactly 470 insertions / 224 deletions, `configure.json` only. The consuming env cycle pins the new `BENCH_COMMIT` and re-grades the eleven stamps evidence-mode (`compare_lanes --registry-pin`, no lane re-runs).

**Rounds.** Coder 1 stopped pre-edit per the pre-implementation rule (two plan defects filed and fixed in the 2026-11-30 revision); coder 2 applied the amendment (numstat 470/224, gate 15/15, byte-identical to the scratch-proven copy); tester 1 verified 34/34; the Phase-6 reviewer found no Critical findings and two Warnings — the user directed the Warning-1 fix (T1/T3 merged into the mechanism-neutral text after 15 no-indirect-branch probes falsified the owned-transfer attribution), coder 3 applied it (minimal delta 212/212 proven) and filed the planner's numstat-arithmetic slip as a non-blocking issue; tester 2 re-verified the final tree.

**Test results (final tree).** Tester round 2: **41/41 checks, SUCCESS** — field-isolation audit 10/10 (touched set exactly AMENDED∪TRIO = 232; corpus keys and all non-`expect-results` fields byte-identical to HEAD; the widened sanctioned set verified with a teeth check), step2 gate **16/16** (coverage of both LP stamps, distribution pin, exhausted-run proof, exact-text pins on all 232 touched records, touched-set shape via the review-driven `A12`), eight-stamp sweep 246/246 everywhere, `script/check_catalog.py` exit 0. Coder reports: `build_result: "pass"` on all rounds.

**Review processing.** Verdict non-blocking (no Critical). Warning 1 (T1/T3 mechanism attribution) — fixed per the user's direction; Warning 2 (fast-run require-gate hazard on the three calibration producers) — recorded in the Risks table, dormant on every current lane; Suggestion (stray-declaration gate blind spot) — implemented as gate assertion `A12`. Reviewer hunches and not-fully-verified areas are carried in Known Caveats.

**Known caveats.**
- ~~*LP mechanism question:* the LP class delivers 31 on 225 records and 0 on none, and 15 pure-measurement probes with no indirect branch deliver 31 on both venues — the faulting transfer behind many LP-class 31s is not identified, and the per-record forward-edge-stop reading is unproven at corpus scale. The mechanism-neutral texts claim only the rejection, not the site. Measuring one probe's faulting `si_addr` is recorded in `defer-issue-both-class-lpe-arm-gap.json`'s `updates` as successor-arc input.~~ Resolved 2026-12-09 by plan 2026-12-08-bench-cfi-corpus-units: the exec-page unit is the missing indirect-branch probe -- an LPE-armed platform must reject the branch into the genuinely-executable page (CPERR at the non-lpad nop target), delivering the first genuine forward-edge catch with a recordable si_addr at E1; carried as defer-issue-lp-forward-edge-catch-unmeasured.
- *Fast-run hazard:* under a non-exhausted run, the three amended calibration producers delivering their declared 31 satisfy their own require gate, weakening the producer/consumer contract (`result.hpp:22-25` names it). Dormant on every current lane (all exhausted-run, proven by gate `A7`); see Risks.
- *Host-lane inertness at the new pin* is inferred (static registry-only-delta proof + exhausted-run semantics), not measured — the host-lane stamps on disk are one bench pin old.
- *267 vocabulary split:* the four pre-existing 267 meanings stay unqualified while the four new D texts are class-qualified — a scope decision (the plan sanctioned only the trio reword), noted for a future wording pass if desired.

**Deferred issues.** [defer-issue-both-class-lpe-arm-gap.json](./tmp/reports/defer-issue-both-class-lpe-arm-gap.json) — filed this cycle (user adjudication: proceed-and-defer), standalone and OPEN (presence = open): the `=both` class arms only the shadow stack, the env-side Purpose sentence overstates, and the successor arc carries the LP-mechanism measurement. A successor bench cycle adopts it (its fix re-arms LPE on the armed class — a corpus change requiring env re-stamps, and it would deliver the trio's kept `31` entries again).

**Issues resolved (reports retire via `/update-and-commit` Step 9.6).** [defer-issue-bench-lp-class-declaration-successor.json](./tmp/reports/defer-issue-bench-lp-class-declaration-successor.json) (the delivered envelope — this plan's adopting row), [step2-verify-unsatisfiable](./tmp/reports/2026-11-29-bench-lp-class-declaration-step2-verify-unsatisfiable.json), [round3-numstat-misexpectation](./tmp/reports/2026-11-29-bench-lp-class-declaration-round3-numstat-misexpectation.json).

**Documentation.** Evaluated no-op with evidence (sweep recorded 2026-12-01: no counts, no meaning-text leakage, no contradicted claims; `doc/architecture.html`'s amend-where-observed practice, NX-first rule, and per-condition delivery statements all remain accurate; `check_catalog.py` exit 0). The reviewer independently confirmed no Document Overrides were needed.

**Transient artifacts.** Recorded in `retire_inventory` (four verification scripts + six session/review reports); the post-commit sweep sweeps exactly that record. The `=both` deferral and the three resolved-issue reports are NOT swept (deferral stays open; resolved-issue reports retire via Step 9.6).
