# Plan: Bench — declare aarch64-morello's cfi-return-without-call=260 (the held row, finally observed), adopting the pending-defer envelope

**Plan ID:** 2026-11-24-bench-declare-morello-cfi-return
**Created:** 2026-11-24 (drafted by the researcher session; restructured and verified by the bench planner session 2026-11-25)

<!-- ## Immediate Actions: absent from initial plans. Populated by /update-plan for revised plans, replaced (not accumulated) on each revision. Contains per-role action-only directives (no rationale) telling agents what to do next. Agents read the full plan for context. -->

## Issue Log

Rows ordered newest-first (latest issues at top). New issues are prepended; resolved issues stay in place with updated status.

| Issue | Status | Found | Resolved | Resolved By |
|-------|--------|-------|----------|-------------|
| [declare-aarch64-morello-cfi-return](../../tmp/reports/defer-issue-declare-aarch64-morello-cfi-return.json) | Resolved | 2026-11-25 | 2026-11-25 | [tester](../../tmp/reports/2026-11-24-bench-declare-morello-cfi-return-tester-2026-11-25.json) — gates green 25/25 (SUCCESS 41/41 with the pre stage); adopted and delivered bench-side 2026-11-25 via `/defer-issue` from the env repo's `pending-defer-declare-aarch64-morello-cfi-return.json` (no `target_repo`). The deferral report retires via `/update-and-commit` Step 9.6 at close; the env-side envelope retires by user hand-off at the env cycle's close (env-side business, not this repo's). |

## Guidance for Coder

**Files to modify:**
- `configure.json`

**Step-by-step with verification:**

1. **Step 1:** Add the `260` entry to `cfi-return-without-call`'s `expect-results`. One entry; no other entry, record, or field moves; JSON formatting byte-identical outside the added entry.

   **The edit, exactly:** in the record `cfi-return-without-call` (configure.json:7944), the `expect-results` object currently ends with the `"30"` entry (configure.json:7983, no trailing comma). Append the new entry as the object's **LAST key** (the `92f7deb` append precedent): the `"30"` line gains a trailing comma, and one new line follows it, at the same 12-space indent:

   ```
               "260": "on aarch64-morello the case's pushed-out-frame return attack dies on a raw SIGILL (256+4) -- Morello's own rendering of this family (the sibling ports declare 16/266 bus-error renderings; this port's death is a signal the case's SIGBUS trip-wire does not catch, so it renders raw), reproducible across pins and payload generations (observed at the f4c916a-era stamp 20261024T134855Z, held undeclared by the 2026-10-25 intent check for one guest-side observation, and re-measured at 0eb79b6 stamp 20261124T174337Z during the eleven-lane re-stamp) -- the held observation, declared as a diagnostic, not a CFI delivery"
   ```

   The text is the user-selected corrected variant (2026-11-25) — byte-exact target, pinned identically in the gates script's `NEW_260`. Apply the edit by hand or by a python round-trip (`json.load` → `er["260"] = NEW_260` → `json.dump(reg, f, indent=4, ensure_ascii=False)`, no trailing newline); the registry's canonical form is proven (G0d), so both routes land the same bytes, and G4/G5 assert them.

   Scope invariants: the declared set grows `{1, 16, 19, 266, 30, 99}` → `{1, 16, 19, 260, 266, 30, 99}`; corpus keys are unchanged (FNV-1a over the macro map — `expect-results` is not a macro input), so no binary moves and no lane re-runs; the registry-only delta needs no armed-lane canary (the neutrality doctrine's canary trigger is `lib/`/link-input changes, none here). No result-code contract change (260 is live vocabulary — 8 PAuth-class entries and 1 mte HWASan entry already declare it); no record, program, or field-set change.

   → coder verify (auto): the `"260"` entry exists in `cfi-return-without-call`'s `expect-results`, is the object's **last key**, and its value equals the pinned text above byte-exact; the record's declared set is `{1, 16, 19, 260, 266, 30, 99}`; `git diff --numstat -- configure.json` prints exactly `2\t1\tconfigure.json` (erratum 2026-11-25: repointed from `1\t1` — the comma-modified `"30"` line counts as one insertion plus one deletion, and the appended `"260"` line adds another insertion); `git status --porcelain` prints exactly ` M configure.json`.

   → tester verify: Step 2's gates (below).

## Guidance for Tester

**Tests to create:**

- **Permanent:** none — this cycle changes registry prose only; no test case, scheduler, `lib/`, or build-input change exists to cover.
- **Temporary:** the gates script run (pre/post evidence JSON files under `./tmp/verification/`), recorded in the session report.

**Tests to investigate for retirement:**

- No test obsolescence identified — no source, build, or behavioral surface moves (registry-only delta; corpus keys and binaries unchanged).

**Step 0 — stamp pre-staging (done by the planner session 2026-11-25; verify freshness at round start):** the twelve snapshot copies at
`tmp/verification/2026-11-24-bench-declare-morello-cfi-return-stamps/` (the 2026-11-22 realignment pattern — keeps the round's reads in-tree):

| staged copy | env-repo source |
|---|---|
| `x86_64.json` | `results/x86_64/20261124T165608Z/results.json` |
| `aarch64.json` | `results/aarch64/20261124T180821Z/results.json` |
| `aarch64-pa.json` | `results/aarch64-pa/20261124T181118Z/results.json` |
| `aarch64-bti.json` | `results/aarch64-bti/20261124T181415Z/results.json` |
| `aarch64-mte.json` | `results/aarch64-mte/20261124T181715Z/results.json` |
| `riscv64.json` | `results/riscv64/20261124T183353Z/results.json` |
| `riscv64-cfi.json` | `results/riscv64-cfi/20261124T184614Z/results.json` |
| `riscv64-nemu.json` | `results/riscv64-nemu/20261124T185123Z/results.json` |
| `riscv64-nemu-cfi.json` | `results/riscv64-nemu-cfi/20261124T185709Z/results.json` |
| `cheri_riscv64.json` | `results/cheri_riscv64/20261124T171051Z/results.json` |
| `aarch64-morello.json` | `results/aarch64-morello/20261124T174337Z/results.json` |
| `aarch64-morello-oct24.json` | `results/aarch64-morello/20261024T134855Z/results.json` (the f4c916a-era stability proof) |

All eleven fresh stamps are the 2026-11-24 `e715bad` re-stamp at bench pin `0eb79b6`. If any lane re-stamps before this cycle lands, re-stage that lane's newest copy per the manifest and re-run `pre` — the G0a premise is re-proven per run, never assumed.

**Step 2 (gates — script `tmp/verification/2026-11-24-bench-declare-morello-cfi-return-gates.py`):** run `pre` against the UNEDITED tree **before** the coder's edit lands, and `post` after it — the script is never edited between runs.

- **G0 (pre stage):** classify the eleven staged fresh stamps against the unedited registry: zero out-of-expect anywhere EXCEPT exactly the one held row (`aarch64-morello` / `cfi-return-without-call` / 260), which must BE that row; the held code is 260 on both morello stamps (fresh + Oct-24 stability copy); no other lane delivers 260 on this record; the declared set is `{1,16,19,266,30,99}`; the unedited file is canonical bytes. Planner calibration 2026-11-25 on the unedited tree: **ALL GREEN, 16/16, exit 0.**
- **G1 (post stage):** zero out-of-expect anywhere; every stamp's per-record (code, verdict) identical to the pre snapshot except exactly one flip — the held row, out-of-expect → declared.
- **G2:** `git diff --stat` names `configure.json` only; `git status --porcelain` is exactly ` M configure.json`.
- **G3:** `script/check_catalog.py` exits 0 (registry-only delta — two-way name equality and count sentences unmoved).
- **G4 (shape):** 246 records; no record/program added, removed, or renamed; the record's declared set is `{1,16,19,260,266,30,99}`; the 260 text byte-exact; the 260 entry is the object's last key; the record's non-`expect-results` fields and every other record deep-equal the pre snapshot.
- **G5 (bytes):** the edited file is canonical bytes (`json.dump` indent=4, no trailing newline); `git diff --numstat` is exactly 2 added / 1 deleted line (the `"30"` entry gains a comma: 1 ins + 1 del; the appended `"260"` entry: 1 ins). *(Erratum 2026-11-25: repointed from "1 added / 1 deleted" — the draft's line-accounting was wrong by one; measured post-edit and folded before the close.)*

Planner teeth calibration 2026-11-25 (post stage against the still-unedited tree, script unedited): **RED, exit 1 — 17 PASS / 8 FAIL of 25 checks**, the FAILs exactly `G1 aarch64-morello zero out-of-expect`, `G1 exactly one verdict flip`, `G2` (both), `G4 declared set`, `G4 the 260 text`, `G4 last key`, `G5 numstat`.

- `make clean` afterwards if anything was built (nothing should be — no build input moves).

## Summary

Closes the last held row of the 2026-10-25 intent check. The env cycle
`2026-11-24-env-cheri-lane-restamp` measured the observation it was told to
schedule: morello's `cfi-return-without-call` delivers 256+SIGILL (260),
reproduced at both the f4c916a-era and `0eb79b6` pins — stable, contained, and
matching the family's pattern of platform-scoped fault renderings (16 on the
ARM trip-wire path, 266 on the x86 push fault, 16 on the sibling CHERI port).
This cycle declares it with the provenance in the text and retires the
pending-defer envelope (delivered bench-side; see Issue Log). Registry-only
delta: no binary moves, no catalog change, the eleven existing stamps keep
their recorded codes. One precision the Phase 6 review added: `expect-results`
is in general a **live scheduler input** — it feeds prerequisite gating and
expected-result selection (`scheduler/run-test.cpp`) — and this record's
addition is inert only because `cfi-return-without-call` is single-run (one
argument set, no conf-macro) with zero dependents; no recorded code anywhere
moves.

**The declare-vs-fix adjudication** (the envelope left it open; recommended by
the draft, restated without objection in the 2026-11-25 restructure, and
predicated by the user's text selection): declare is the right call. The
intent check's open question — "whether SIGILL is that family's architectural
rendering on Morello or an un-ported push macro / emulation gap" — is answered
by stability, not by a one-off: the value reproduced across two pins, two
payload generations, and months of bench change; the sibling ports' declared
renderings of the same family are platform-scoped fault codes (16/266);
nothing in the delivery-block lineage treats SIGILL-on-morello as a defect.
The alternative (a `mss/`-style source fix) is out of proportion for a stable,
contained, correctly-scoped diagnostic — see Risks.

**Mechanism wording discipline:** the pinned text claims only verified facts.
The death site was never diagnosed (the intent check's question was answered
at stability level), so the text is site-neutral ("the case's pushed-out-frame
return attack dies on a raw SIGILL"); the trip-wire clause states what the
source shows (`cfi/return-without-call.cpp:65` registers SIGBUS before the
push — a SIGILL death simply doesn't match it, so it renders raw 256+4). The
2026-11-22 realignment retired 34 entries whose mechanism claims were
falsified; this text is written to survive the same scrutiny.

**Post-landing (env repo, tiny follow-up — the envelope's closing condition):**
bump `BENCH_COMMIT` to this cycle's commit and re-grade the eleven existing
stamps through `compare_lanes.py` (the registry-only-delta evidence mode;
stamps at `0eb79b6` admitted against the amended registry pin) — the gate goes
exit 0 with zero findings, which is the envelope's closing evidence. No lane
re-runs. Out of scope for this repo's cycle; env-side.

## Repo Mode

Public. *(Erratum folded 2026-11-25: the draft said "Private" — the env-side
drafting session's known mislabel; the detector and the tracked `plans/`
precedent both say this repo is public-mode, per the 2026-11-22 precedent.)*
The commit follows the repo's own `plans/`-archive precedent (plan draft
archived with its `Plan:` footer per the established flow); no machine-local
`tmp/` artifacts are staged. Single consolidated commit at close per the
standing doctrine.

## Document Overrides

None. The declared-set growth needs no doc sync (README's results table and
`doc/architecture.html` document the code contract, which is unchanged — 260
is 256+SIGILL, a raw signal death in the existing vocabulary; the
record-scoped declaration is registry prose). No record, program, or field-set
change, so `doc/test-catalog.html`'s hooks don't fire either — `script/check_catalog.py`
exit 0 is the gate (G3).

## Risks

| Risk | Impact | Mitigation |
|------|--------|------------|
| The env-side window: between this cycle's landing and the env follow-up, `compare_lanes.py` at the old pin still grades the held row out-of-expect (exit 1). | The eleven-lane gate stays red at `0eb79b6` pins until the bump. | Expected by design; the follow-up's `--registry-pin` evidence-mode re-grade is the closing act. Bounded to one tiny env cycle. |
| Stamp freshness: a lane re-stamps before this cycle lands. | The staged snapshots diverge from the env tree; G0a's premise ages. | The gates read staged copies only; re-stage the lane's newest copy per the manifest and re-run `pre` — the premise is re-proven per run. |
| The declare-vs-fix call is the substance of this cycle. | If the 260 were ever adjudicated a defect (a new evidence base, not the stability record in hand), this plan's Step 1 is discarded and a source-level plan replaces it (canary + re-stamp tail). | The declared text is scoped as a diagnostic observation, never a mechanism claim — it remains true under either adjudication; a later defect finding amends the registry by the routine-amendment path (the `mts-write-after-free-stack` re-entry precedent). |

## Proposed Changes

Each step includes verification checks tagged with confidence (see Prime Directive 4).
`(auto)` = mechanical, coder self-verifies. `(scripted)` = deterministic multi-step, coder runs provided script.
Every step must have at least one verification check executable by its owner (coder steps: coder checks; tester steps: tester verify; planner steps: Evidence).

1. **Step 1:** Add the `260` entry to `cfi-return-without-call`'s `expect-results` (`configure.json`, last-key append, text pinned byte-exact in Guidance for Coder)
   → coder verify (auto): entry present, last key, text byte-exact vs the pinned string, declared set `{1, 16, 19, 260, 266, 30, 99}`, `git diff --numstat` = `2	1` (erratum 2026-11-25: repointed from `1	1`), `git status --porcelain` = ` M configure.json`
   → tester verify: gates `pre` ALL GREEN before the edit and `post` ALL GREEN after it (G1–G5 as specified in Guidance for Tester; script unedited between runs)

2. **Step 2:** Run the cycle's verification gates (`tmp/verification/2026-11-24-bench-declare-morello-cfi-return-gates.py pre|post`, plus `script/check_catalog.py` inside the script's G3)
   → tester verify: pre stage exit 0 on the unedited tree; post stage exit 0 on the edited tree; evidence JSONs (`…-pre.json`, `…-post.json`) written under `./tmp/verification/`; per-lane classification identical to pre except the one held-row flip; `make clean` if anything was built

## Guidance for Planner

Documentation tasks you will execute yourself (not the coder):

- **Files to modify:** none — no documentation surface changes (see Document Overrides; the registry-only delta fires no keep-in-sync hook).
- **`.claude/mega-audit-files.json`:** unchanged — this plan adds no declared audit locations.
- **When:** n/a.
- **What to sync:** nothing.

Process notes:

- **Round model:** combined coder+tester round in a bench session the user drives — the 2026-11-22/23/24 precedent (planner lanes cannot launch bench rounds; the sanctioned launch template resolves to the parent repo from `benchmark/`). Reports filed separately (`…-coder-<date>.json`, `…-tester-<date>.json`).
- **Deferral mechanics:** the bench-side deferral (`defer-issue-declare-aarch64-morello-cfi-return.json`) retires via `/update-and-commit` Step 9.6 when this plan's Issue Log row flips `Resolved`. The env-side envelope (`cpu-sec-test-env/tmp/reports/pending-defer-declare-aarch64-morello-cfi-return.json`) retires by user hand-off at the env cycle's close — never hand-write its retirement.
- **Commit:** single consolidated commit; public-mode message conventions per the repo's own precedent (`92f7deb`, `73747ad`) — the `Plan:` footer naming the archived plan, `Tested:` line carrying the gate results, no machine-local artifacts staged. Before concluding: `git -C benchmark rev-parse HEAD` equals `env.sh`'s `BENCH_COMMIT` is an ENV-repo invariant — bench-side, the equivalent closure is the env follow-up bump (Summary). The plan archives to tracked `plans/` at close.
- **Post-landing env follow-up** (tiny cycle, env-side): bump `BENCH_COMMIT` to this cycle's commit; sync README's Pins table; re-grade via `compare_lanes.py --registry-pin <amended-commit>` over the existing stamps (registry-only delta accepted); retire the env envelope by hand-off.
- Note for `/update-and-commit` in this repo: `resolve_repo_root.py` prints the parent env repo from inside `benchmark/` — override `REPO_ROOT` to the benchmark root for benchmark-owned plans (established pattern).

## History

| Date | Event | Conclusion | Dismissed |
|------|-------|------------|-----------|
| 2026-11-24 | Drafted v1 | Researcher session, from the envelope + the intent check + the sibling-rendering pattern | — |
| 2026-11-25 | Restructured and verified (bench planner session) | Envelope delivered bench-side (`defer-issue` filed, no `target_repo`); every draft claim re-verified against the live tree (both morello stamps 260; eleven-stamp classification = exactly one undeclared row; 260 in live vocabulary; canonical-bytes round-trip; `92f7deb` append precedent); Repo Mode corrected to Public (2026-11-22 erratum precedent); declaration text adjudicated — corrected site-neutral variant user-selected 2026-11-25; gates authored and calibrated on the unedited tree: pre ALL GREEN 16/16 exit 0, post RED 17 PASS / 8 FAIL over 25 checks (the 8 expected FAILs) — script unedited between runs | — |
| 2026-11-25 | Coder+tester round (user-directed in-session) | Canonical coder launch attempted first and refused as documented (exit 2: `--project-root` resolved to the parent env repo vs the launcher CWD at `benchmark` — the known bench-geometry configuration error; the user directed in-session execution with standing permission, recorded here as the round's execution shape). Step 1 applied by the planner session via Edit (pinned text verbatim, last-key append). First post run 24 PASS / 1 FAIL of 25: FAIL G5 numstat was the planner's own gate-calibration error (pinned 1 ins / 1 del; the comma-modified `"30"` line is 1 ins + 1 del and the appended `"260"` line adds 1 ins — correct 2/1); gate repointed and plan text synced (three sites + script docstring) as an in-round erratum, tree state never in doubt (24 of 25 green at first run). Final post stage ALL GREEN 25/25, exit 0; nothing built; reports [coder](../../tmp/reports/2026-11-24-bench-declare-morello-cfi-return-coder-2026-11-25.json) and [tester](../../tmp/reports/2026-11-24-bench-declare-morello-cfi-return-tester-2026-11-25.json) | — |
| 2026-11-25 | Spec revision (/update-plan) | Issue Log flipped — declare-aarch64-morello-cfi-return Resolved by tester (gates 25/25); metadata status → implemented; Audit Accumulation updated; no open or deferred-pending issues remain; report gate 3/3 PASS | — |
| 2026-11-25 | Review ([report](../../tmp/reports/2026-11-24-bench-declare-morello-cfi-return-review-2026-11-25.json)) | Verdict: issues found — non-blocking, ready to commit (0 Critical / 1 Warning / 1 Suggestion; reviewer independently confirmed byte-exactness vs plan and script constant, canonical bytes, a 2706-row classify() differential vs the real compare_lanes with 0 divergences, both stamp pins, single-run/no-dependents, and a clean 2/1 diff). Warning fixed in place: the gate tallies undercounted the post stage (G4 has 8 checks, not 6) — tallies repointed everywhere (tester report revised in place: 25/25 post, 41/41 totals, teeth 17/8, first run 24/1); Suggestion addressed: the Summary now states expect-results is a live scheduler input and why this record is inert (single-run, zero dependents). Hunches recorded in the report (null-value classify divergence inert today; post-G1 defense-in-depth covered by pre set-equality; granularity mismatch = the off-by-one root) | [gate-tally-off-by-one](../../tmp/reports/2026-11-24-bench-declare-morello-cfi-return-review-2026-11-25.json) (Warning, Testability — fixed in place), [expect-results-live-input](../../tmp/reports/2026-11-24-bench-declare-morello-cfi-return-review-2026-11-25.json) (Suggestion, Design — Summary reworded) |

## Plan Metadata

```json
{
  "plan_id": "2026-11-24-bench-declare-morello-cfi-return",
  "target_repo": "cpu-sec-bench (benchmark submodule of cpu-sec-test-env)",
  "drafted_in": "cpu-sec-test-env/tmp/plans/2026-11-24-bench-declare-morello-cfi-return.md",
  "created": "2026-11-24",
  "restructured": "2026-11-25",
  "status": "implemented (gates green 25/25 2026-11-25; review non-blocking, 1 Warning fixed, 1 Suggestion addressed; awaiting close-out commit)",
  "steps": ["Step 1: Add the 260 entry to cfi-return-without-call's expect-results (configure.json, last-key append, text pinned byte-exact in Guidance for Coder)", "Step 2: Run the cycle's verification gates (tmp/verification/2026-11-24-bench-declare-morello-cfi-return-gates.py pre|post, plus script/check_catalog.py inside the script's G3)"],
  "coder_files": ["configure.json"],
  "tester_files": ["./tmp/verification/2026-11-24-bench-declare-morello-cfi-return-gates.py"],
  "doc_files": [],
  "verification_scripts": ["./tmp/verification/2026-11-24-bench-declare-morello-cfi-return-gates.py"],
  "retire_inventory": [
    "./tmp/reports/2026-11-24-bench-declare-morello-cfi-return-coder-2026-11-25.json",
    "./tmp/reports/2026-11-24-bench-declare-morello-cfi-return-tester-2026-11-25.json",
    "./tmp/reports/2026-11-24-bench-declare-morello-cfi-return-review-2026-11-25.json",
    "./tmp/verification/2026-11-24-bench-declare-morello-cfi-return-gates.py",
    "./tmp/verification/2026-11-24-bench-declare-morello-cfi-return-pre.json",
    "./tmp/verification/2026-11-24-bench-declare-morello-cfi-return-post.json",
    "./tmp/verification/2026-11-24-bench-declare-morello-cfi-return-pre-snapshot.json",
    "./tmp/verification/2026-11-24-bench-declare-morello-cfi-return-stamps/"
  ],
  "repo_mode": "Public",
  "document_overrides": [],
  "adopts_deferral": "defer-issue-declare-aarch64-morello-cfi-return (delivered bench-side 2026-11-25 from the env pending-defer envelope)",
  "decision": "declare, corrected site-neutral text (user-selected 2026-11-25); port-fix alternative documented in Risks",
  "entry_operations": {"declare": 1, "record": "cfi-return-without-call", "code": "260"},
  "closing_condition": "env follow-up bumps BENCH_COMMIT to this cycle's commit and re-grades green via compare_lanes --registry-pin (registry-only delta); the env envelope retires by user hand-off",
  "free_mode_assessment": "Operable — one JSON edit, staged stamp copies in-tree, python3 gates; no network, no MCP"
}
```

## Audit Accumulation

*Counters reset when mega-audit runs. Used by Phase 5 entry trigger.*

| Counter | Value | Last Updated |
|---------|-------|--------------|
| issues_resolved_since_audit | 1 | 2026-11-25 |
| steps_changed_since_audit | 1 | 2026-11-25 |
| files_changed_since_audit | 0 | 2026-11-25 |

## Documentation

No documentation changes — see Document Overrides. The keep-in-sync hooks
(README's "Test results" table, `doc/architecture.html`) fire on result-code
or field-set changes, neither of which this cycle makes;
`script/check_catalog.py` remains the registry-consistency gate and stays
green (G3).

## Final Results

**Status: COMPLETED** (2026-11-25)

**Implemented:** Step 1 — one `expect-results` entry (`"260"`) appended as the last
key of `cfi-return-without-call`'s block in `configure.json`, text the
user-selected corrected site-neutral variant, applied byte-exact (reviewer-verified
against both the plan's pin and the script's `NEW_260`). Step 2 — gates green:
pre ALL GREEN 16/16 on the unedited tree; post ALL GREEN 25/25 on the edited tree
(zero out-of-expect on all eleven lanes, exactly one verdict flip — the held row
out-of-expect → declared; catalog green 246/246 + 103/103; canonical bytes; diff
exactly 2 ins / 1 del in `configure.json` only). Nothing built; no lane re-runs.

**Execution shape:** user-directed in-session round (2026-11-25 instruction
"launch it yourself, you have my permission") after the canonical launcher refusal
was evidenced (bench-geometry configuration error, recorded in History); coder and
tester reports filed per schema; report gate 3/3 PASS.

**Test results:** 41/41 gate checks pass (16 pre + 25 post; per-check granularity).
One in-round erratum (G5 numstat 1/1 → 2/1, planner calibration error) and one
review Warning (tallies undercounted the 25-check post stage) — both corrected in
place, tallies now consistent everywhere.

**Review:** [non-blocking, ready to commit](../../tmp/reports/2026-11-24-bench-declare-morello-cfi-return-review-2026-11-25.json)
— 0 Critical / 1 Warning (fixed in place: gate tallies) / 1 Suggestion (addressed:
the Summary now states `expect-results` is a live scheduler input and why this
record's addition is inert — single-run, zero dependents). Independent reviewer
confirmations: byte-exactness, canonical bytes, 2706-row `classify()` differential
vs the real `compare_lanes.py` with 0 divergences, both stamp pins delivering 260,
no collateral change.

**Issues resolved:** [declare-aarch64-morello-cfi-return](../../tmp/reports/defer-issue-declare-aarch64-morello-cfi-return.json)
— Resolved 2026-11-25 (the cycle's whole substance); its report retires via
`/update-and-commit` Step 9.6 at close.

**Deferred issues:** none open in this repo beyond the row above (whose retirement
is the close-out's Step 9.6 act). The env-side envelope
(`cpu-sec-test-env/tmp/reports/pending-defer-declare-aarch64-morello-cfi-return.json`)
retires by user hand-off at the env cycle's close — env-side business.

**Known caveats (reviewer hunches, recorded, inert today):** the gates'
`str(code) in declared` would diverge from `compare_lanes`' `meaning is not None`
only if a null expect-results value were ever introduced (zero exist); post-G1
omits compare_lanes' missing-from-lane/extra-record verdicts (defense-in-depth
covered by pre set-equality over the static staged stamps). The env follow-up
(bump `BENCH_COMMIT` to this cycle's commit, `--registry-pin` evidence-mode
re-grade over the eleven stamps) remains the envelope's closing condition and is
env-side work.
