# Plan: Bench — declare the LP class's true measurement (amend the artifact-era entries, declare the real deliveries) and fix the staging-contract text

**Project:** cpu-sec-bench (the `benchmark/` submodule of cpu-sec-test-env)
**Plan ID:** 2026-12-05-bench-lp-true-measurement-declarations
**Created:** 2026-12-05

## Issue Log

| Issue | Status | Found | Resolved | Resolved By |
|-------|--------|-------|----------|-------------|
| *(design cycle — no filed defects)* | — | — | — | Phase 2 of the corrected-work contract. The env cycle `2026-12-05-env-musl-cfi-crtstuff-true-lp-stamps` (`dab009b`) closed the exit-path artifact at its root: the staging builds the marked crtstuff set (the measured link pull `crtbeginT.o` included) **and** class-marked libgcc archives — the C++ corpus's `.fini_array` carries two hooks per unit and musl's reverse walker hits libgcc's `release_registered_frames` first. The true Zicfilp measurement (both LP venues, 246/246 record-identical): `{0:217, 1:7, 16:16, 2:2, 267:4}` — zero 31/20/21. The artifact era's 225 "31" declarations are stale wholesale (the drafting hypothesis — forward-edge 31s — was falsified benignly: GCC 16 marks every address-taken label, so the corpus's label-hijacks pass the landing-pad check by design; rodata falls on NX pages, ACCERR pre-empts CPERR). This cycle amends the registry to the true measurement and fixes the bench-side staging-contract text. Registry-only delta expected → the consuming env leg is an evidence-mode re-grade, no lane re-runs. |

## Guidance for Coder

- **The enumeration source is the two true stamps, never this plan's counts.**
  The per-record truth lives in
  `../results/riscv64-cfi-zicfilp/20261204T182957Z/results.json` and
  `../results/riscv64-nemu-cfi-zicfilp/20261204T183733Z/results.json`
  (record-identical, verified). Derive every amendment from those files;
  the plan's figures are shapes to sanity-check against, not literals to
  transcribe.
- **Amendment 1 — the stale "31" population: MEASURED 228 entries across
  228 records (one entry each), REMOVALS-ONLY.** The gate derives the set
  mechanically from HEAD: every entry whose text is LP-era-scoped (prefix
  "on the LP-enabled build class" — the 212 T1/T3 merged texts + the 13 T2
  prefix-sharing texts) or the trio's conditional form ("on a build class
  that both maps"), AND undelivered in the true stamps. Per the 73747ad
  precedent (an instrument/specimen defect corrected → its declarations
  go), the entries are **removed**: the stamps + the archived plans + the
  env-side research note are the durable record of the artifact era. The
  T2 texts' false attribution ("rejected by the landing-pad check at its
  target" — `ret` is exempt under Zicfilp-only) dies with them. The set is
  the gate script's derived literal — never transcribed by hand.
- **Amendment 2 — MOOT (measured 2026-12-05).** The four true-267 records
  (mss-write-spray-cross-page-in-heap, mts-access-by-double-free-reallocate,
  mts-double-free, mts-write-by-double-free-reallocate) are exactly
  `8ee80d6`'s D1/D2 records — the LP-class 267 entries already exist, their
  attack-caused texts remain accurate, and the G0 enumeration shows zero
  delivered-but-undeclared across all 29 delivered non-zero records. No
  declaration work exists for this amendment.
- **Amendment 3 — COLLAPSED into Amendment 1 (measured 2026-12-05).** All
  four `cfi-*rodata` rows already carry `"16"` keys (generic texts,
  accurate) and deliver 16 post-fix, so no 16 entry arrives anywhere. The
  trio's conditional "31" entries and the fourth row's LP-prefixed T2 "31"
  are inside the 228-entry removal set — the confirmation this amendment
  demanded is done, and the residual work is the removal.
- **Amendment 4 — DEFERRED to Phase 3 (the evidence-mode admission
  constraint).** The consuming env re-grade admits the `90ce6db`-era stamps
  only while the bench delta names `configure.json` and plan archives
  **exclusively** — a Makefile line, even comment-only, refuses them. So the
  Makefile LP-knob comment's staging-contract text (marked crt + libgcc),
  README's build-class rewrite, and `doc/architecture.html`'s narrative all
  **defer to Phase 3's cycle**, which re-stamps the armed lanes and carries
  docs natively. The bench planner's redo-line groundwork commit `83ae714`
  (the staged-crtbegin contract comment) is the right text for exactly that
  landing — re-landed on master in Phase 3, not on the redo line.
- **The both-class-lpe-arm-gap envelope** (`tmp/reports/defer-issue-both-class-lpe-arm-gap.json`)
  gains an `updates` entry: the Phase-3 outcome surface is now predictable
  (label-hijacks stay 0; the executable-rodata glibc-layout trio flips to
  genuine CPERR 31 — the kept conditional entries delivered for the first
  time), per the true measurement. Text-only; no fix lands here. The file is
  untracked — it does not affect the delta's admission shape.
- `script/check_catalog.py` exit 0; no catalog change (records keep their
  keys — only expect-results entries move).

1. **Step 1:** The registry amendments from the true-stamp enumeration and
   the envelope update — **strictly `configure.json` + plan archives +
   untracked `tmp/reports/` text; nothing else enters this commit** (the
   env evidence-mode admission constraint above).
   **Files to modify:**
   - `./configure.json`
   - `./tmp/reports/defer-issue-both-class-lpe-arm-gap.json`

## Guidance for Tester

- **G0 (pre-edit baseline):** snapshot-classify the two true stamps against
  the unedited working registry (the 2026-11-24 pattern — snapshot copies
  under `tmp/verification/`, plan-id-prefixed): enumerate (a) every LP-class
  declared-but-undelivered outcome (the stale 31 population), (b) every
  delivered-but-undeclared outcome (the four 267s, the rodata 16s), and
  confirm the two sets together account for the full delta; zero other
  mismatches.
- **G1 (post-edit):** re-classify → **zero mismatches**: every LP-class
  non-zero delivery declared, every LP-class declaration delivered; the 217
  zero-outcomes carry no declaration (0 is never declared — the contract).
- **G2 (scope + innocence):** `git diff --stat` names `configure.json` and
  the plan archives only (the strict admission shape the env re-grade
  consumes); `script/check_catalog.py` exit 0; **the non-LP innocence
  check** — one armed-class stamp and one plain stamp classified unchanged
  against the amended registry (the amendments are LP-class-scoped; no
  armed/plain entry moves).
- **G3:** the envelope's `updates` entry present (untracked file — not in
  the commit's tracked delta).
- No lane runs, no boots — registry only.

2. **Step 2:** The classification teeth and scope checks.
   **Files to modify:**
   - `./tmp/verification/2026-12-05-bench-lp-true-measurement-declarations-gate.py`

## Guidance for Planner

- Authored by the researcher session env-side at
  `cpu-sec-test-env/tmp/plans/2026-12-05-bench-lp-true-measurement-declarations.md`;
  copy into `benchmark/tmp/plans/` before launching the bench planner.
- **The consuming env leg (successor, tiny):** bump `BENCH_COMMIT` to this
  cycle's commit, re-grade the eight riscv64-family stamps via
  `compare_lanes --registry-pin` (the delta is registry-only + comment-only —
  the evidence mode admits the `90ce6db`-era stamps), update README's Pins
  row; **no lane re-runs**. Drafted by the researcher session after this
  cycle lands (it needs the commit sha).
- **Phase 3** (the `=both` LPE arm) follows on the corrected staging; its
  outcome surface is in the envelope's `updates` entry.
- The registry's LP-class truth after this cycle: `{0:217, 1:7, 16:16,
  2:2, 267:4}` — every non-zero declared, nothing declared undelivered. The
  release-matrix registration (researcher session, held) unfreezes after
  Phase 3.

## Summary

Brings the registry to the LP class's true measurement. The artifact era's
225 "31" declarations go (their records deliver 0 post-fix — the stamps and
the archived plans keep the era's record); the real deliveries are declared
(four musl-allocator 267s, the NX-rodata 16s including the fourth row the
env measurement surfaced); the `=both` gap envelope carries the narrowed
Phase-3 outcome surface. The commit is **strictly registry + plan
archives** — the env evidence-mode re-grade's admission shape — so all
prose (README, architecture, the Makefile contract comment) defers to
Phase 3's re-stamping cycle. The binary surface is untouched; the eight
riscv64-family stamps re-grade with no lane re-runs.

**Branch/worktree state (Path F, the adjudicated path):** this cycle runs
on **master at `8ee80d6`**. The redo line `redo/lp-true-measurement`
(`83ae714` + the cherry-pick `054c8bc`) is **abandoned — never consumed,
never adopted**; its teeth-commit content (the staged-crtbegin contract
comment) re-lands on master in Phase 3. The bench submodule worktree must
sit on master for this cycle; the env-side gitlink dirt is the pending
bump the env successor closes.

## Repo Mode

<!-- CORRECTED at closeout 2026-12-05: the v2 draft's "Private" label was the
     known env-side-draft mislabel (see the 2026-11-29 plan's metadata:
     "repo_mode": "Public" and its tracked plans/ archive with Plan: footer).
     detect_repo_mode.py says public for this repo; the closeout follows the
     detector and the plans/ precedent. -->

Public. Plan archives to the tracked `plans/` directory with a `Plan:`
footer; commit messages carry no tooling attribution regardless. Single
consolidated commit at close per the standing doctrine, naming
`configure.json` + `plans/` exclusively (the admission constraint).

## Document Overrides

None in this cycle — **all prose defers to Phase 3** (the evidence-mode
admission constraint): README's build-class subsection, the
two-condition narrative in `doc/architecture.html`, and the Makefile
LP-knob comment's staging-contract text (the redo line's `83ae714` content,
re-landed on master) all ride Phase 3's re-stamping cycle.

## Risks

| Risk | Impact | Mitigation |
|------|--------|------------|
| A stale "31" entry survives the sweep | the registry claims an undelivered outcome — a silent falsehood | G0's declared-but-undelivered enumeration is exhaustive (derived from both stamps); G1 must be zero-mismatch |
| An entry is removed that a record still delivers | a delivery becomes undeclared — the gate regresses | G1's delivered-but-undeclared check; the four 267s and the rodata 16s are the known set, the enumeration catches any other |
| The fourth rodata row's declared set differs from expectations | a missed or double amendment | the coder confirms at the working pin before amending (the plan names the command); G1 is the arbiter either way |
| The Makefile comment edit touches rule text | recipe churn disguised as prose | G3's `make -n` byte-identity check |
| Rollback | a bad Step 1 lands | single-commit revert; registry-only delta — no stamps, pins, or binaries move |

## Proposed Changes

- `./configure.json` — the LP-class entry amendments (removals + the true
  deliveries) derived from the true-stamp enumeration.
- `./tmp/reports/defer-issue-both-class-lpe-arm-gap.json` — the `updates`
  entry (untracked).

## Guidance for Planner

*(see above — the branch/worktree state in Summary is binding: master at
`8ee80d6`, the redo line abandoned, the worktree off
`redo/lp-true-measurement` before any round runs)*

## History

| Date | Event | Detail |
|------|-------|--------|
| 2026-12-05 | Phase-6 review — non-blocking | Verdict "no blocking findings": 1 Suggestion / 0 Warning / 0 Critical; report [2026-12-05-bench-lp-true-measurement-declarations-review-2026-12-05.json](./tmp/reports/2026-12-05-bench-lp-true-measurement-declarations-review-2026-12-05.json). All substance independently re-derived (not trusted from round reports): removal set exactly 228 entries / 228 records, all code 31 with LP/trio prefixes, 0 removed entries delivered on either true stamp, 0 additions / 0 value changes / 0 non-`expect-results` changes, record order preserved; both stamps {0:217, 1:7, 2:2, 16:16, 267:4} record-identical, 0 undeclared deliveries, 0 remaining 31 declarations; **cross-lane orphan sweep clean — all 15 lanes / 127 stamps scanned, no stamp delivers 31 for any removed record**; byte-format canonical round-trip (no BOM/CRLF/trailing newline), catalog exit 0, gate 7/7 re-run GREEN. Suggestion: the gate script defines `stale_codes` twice (dead shadowed definition) — recorded, not fixed (the script is retire_inventory material). Non-defect observations in Final Results. | — |
| 2026-12-05 | Verification round (tester) — SUCCESS | Launched via the sanctioned launcher (`claude-tester --operate 2026-12-05-bench-lp-true-measurement-declarations --project-root …/benchmark`, round log `tmp/logs/2026-12-05-…-tester-2026-12-05.log`): 29/29 — planner gate 7/7 on the coder's tree, independent G0/G1 12/12 (HEAD reconstruction: 228 declared-but-undelivered, all 31, 212+13+3 split; working registry: zero mismatch both venues, entries 778 → 550, delta exactly 228 removed LP-scoped-31 entries), G2/G3 9/9 (diff scope configure.json only; catalog exit 0 standalone; non-LP innocence across SIX stamps — armed/plain, both venues, zicfiss conditions — all classify unchanged; envelope carries the 2026-12-05 updates entry); no lane runs, no boots; report [2026-12-05-…-tester-2026-12-05.json](./tmp/reports/2026-12-05-bench-lp-true-measurement-declarations-tester-2026-12-05.json); report_check 2/2 | — |
| 2026-12-05 | Implementation round (coder) — SUCCESS, lane deviation disclosed | Step 1 applied exactly: 228 stale entries removed across 228 records, numstat exactly `228 465`, HEAD unchanged `8ee80d6`; report [2026-12-05-…-coder-2026-12-05.json](./tmp/reports/2026-12-05-bench-lp-true-measurement-declarations-coder-2026-12-05.json). **Deviation:** the round ran as an in-session general-purpose Agent spawn instead of the launcher (user verdict 2026-12-05: launcher always, never spawn — memory is not a hard mechanism; the hard fix is filed as `pending-defer-round-spawn-guard-hook.json` → claude-config). The work is independently verified sound: planner gate RED pre-edit → GREEN post-edit, tester 29/29, review no-blocking. The first tester attempt rode the same wrong mechanism and was stopped mid-round; the round re-launched via the launcher (row above) | — |
| 2026-12-05 | Drafted v1 | Researcher session, from the Phase-1 landing (`dab009b`), the true-stamp enumeration, and the corrected-work contract |
| 2026-12-05 | Revised v2 (researcher) | Three changes: (1) all prose (README/architecture/Makefile comment) DEFERRED to Phase 3 — discovered while re-deriving the env re-grade's admission shape: the evidence mode requires the bench delta to name configure.json + plan archives exclusively, so any Makefile/README line in this commit refuses the `90ce6db`-era stamps; (2) the branch state made binding — the bench planner had built the redo line (`redo/lp-true-measurement`) and overwritten this plan's bench-side copy before seeing the Path-F adjudication; the adjudication stands, the line is abandoned, its teeth content re-lands in Phase 3; (3) the submodule worktree hazard named (a redo-line checkout leaves the env gitlink dirty and breaks the deploy preflight) |
| 2026-12-05 | Measured G0 + gate authored (planner) | The amendment collapses to REMOVALS-ONLY: **228** stale LP-era "31" entries (212 T1/T3 + 13 T2 + 3 trio conditional), **zero** delivered-but-undeclared (29 delivered non-zero records all key-covered: 7×1, 2×2, 16×16, 4×267; 217 zeros), venue identity 0 diffs over 246. Amendment 2 moot (the four true-267 records are `8ee80d6`'s D1/D2 records); Amendment 3's "16 arrives" moot (all four rodata rows already carry "16"). Gate `2026-12-05-bench-lp-true-measurement-declarations-gate.py` authored (7 checks; stale predicate = LP-era prefix **and undelivered**, derived mechanically from HEAD — the D1/D2 267 entries share the prefix but stay, being delivered) and proven RED: A3 228 survivors, A4 shape unmet, A1 roundtrip / A5 coverage / A6 venue-identity / A7 diff-scope green | — |

## Final Results

**Status: COMPLETED — 2026-12-05.** One coder round (deviation disclosed,
work verified sound), one tester round (sanctioned launcher, SUCCESS 29/29),
one Phase-6 review (non-blocking). No issue was ever filed against this
plan — the Issue Log's design-cycle row stands.

**Implemented.** The registry amendment is exactly the measured G0 shape:
**removals-only, 228 stale LP-era "31" entries across 228 records**
(212 T1/T3 merged texts + 13 T2 attribution texts + 3 trio conditional
texts — every removed code 31, every removed entry undelivered by both
true stamps). No entry was added, no surviving value changed, no
non-`expect-results` field touched, record order preserved. Amendments
2 (moot — the four true-267 records are `8ee80d6`'s D1/D2 records) and
3 (collapsed — all four `cfi-*rodata` rows already carry "16") required
no registry work. The `=both` gap envelope carries the 2026-12-05
`updates` entry (exit-path artifact settled; narrowed Phase-3 outcome
surface: label-hijacks stay 0, the executable-rodata trio flips to
genuine CPERR 31).

**Files changed.** `./configure.json` — numstat exactly `228 465`
(insertions are the surviving preceding lines' comma drops). The plan
archive rides the closeout commit (`plans/`, public mode). The envelope
is untracked and does not enter the commit.

**Verification evidence.**
- Planner gate `…-gate.py` — 7 checks, proven RED pre-edit (A3 228
  survivors, A4 shape unmet), GREEN post-edit: `SUMMARY: 7/7 checks
  pass`; re-run GREEN by tester and reviewer.
- Tester 29/29: gate 7/7; independent G0/G1 12/12 (HEAD registry
  reconstructed via `git show`; zero declared-but-undelivered and zero
  delivered-but-undeclared on both venues post-edit; entries 778 → 550,
  delta exactly 228 removed LP-scoped-31 entries; delivery histogram
  {0:217, 1:7, 2:2, 16:16, 267:4}; 246/246 record-identical); G2/G3 9/9
  (diff scope `configure.json` only; `script/check_catalog.py` exit 0;
  non-LP innocence across six stamps — armed, plain, zicfiss conditions,
  both venues — zero declarations lost); no lane runs, no boots.
- Reviewer: no blocking findings; independently re-derived the removal
  set, the stamp histograms, byte-format canonicality (no BOM/CRLF/
  trailing newline, canonical round-trip), catalog both-directions
  equality, and a **cross-lane orphan sweep: all 15 lanes / 127 stamps,
  no stamp delivers 31 for any removed record**.
- `report_check.py --plan`: coder, tester, review — 3 examined, 0 failed.

**Deferred issues.** None filed by this plan. Two envelopes remain open
by design and are NOT swept:
- `./tmp/reports/defer-issue-both-class-lpe-arm-gap.json` — the `=both`
  LPE arm gap (bench-side; Phase 3's fix; carries the plan's updates
  entry).
- `./tmp/reports/pending-defer-round-spawn-guard-hook.json` — the
  round-spawn guard, targeting **claude-config** (non-sibling; delivered
  target-side or with an explicit path; a delivery-queue item, not a
  local deferral).

**Residual observations (reviewer, non-defects — recorded, not acted on).**
1. Four records carry pre-existing *generic* (non-LP-prefixed) "267"
   union-claims that no workspace stamp delivers post-fix: they predate
   `8ee80d6`, are cross-platform union claims outside this cycle's
   prefix-scoped removal and G1's LP-scoped universe by design — their
   falsification is unprovable from the LP stamps alone and belongs to a
   cross-platform sweep, not this registry amendment.
2. The plan Summary's drafting-time "225" prose vs the measured/implemented
   228 (the 3 never-delivered trio conditionals joined the set) — the G0
   History row and metadata carry the measured figure throughout.
3. The gate's A3/A4 staleness classification reads the qemu venue only;
   the NEMU twin is guarded by A6's 246/246 identity check.

**Closeout constraint (binding).** The commit names `configure.json` +
`plans/` archives **exclusively** — the env evidence-mode re-grade's
admission shape; all prose defers to Phase 3. Repo mode: public (the
detector's verdict and the tracked-`plans/` precedent; the v2 draft's
"Private" label was the known env-side-draft mislabel).

## Plan Metadata

```json
{
  "plan_id": "2026-12-05-bench-lp-true-measurement-declarations",
  "target_repo": "cpu-sec-bench (benchmark submodule of cpu-sec-test-env)",
  "drafted_in": "cpu-sec-test-env/tmp/plans/2026-12-05-bench-lp-true-measurement-declarations.md",
  "created": "2026-12-05",
  "status": "completed",
  "steps": 2,
  "files_to_modify": ["./configure.json", "./tmp/reports/defer-issue-both-class-lpe-arm-gap.json", "./tmp/verification/2026-12-05-bench-lp-true-measurement-declarations-gate.py"],
  "enumeration_source": "results/riscv64-cfi-zicfilp/20261204T182957Z + results/riscv64-nemu-cfi-zicfilp/20261204T183733Z (record-identical, 246/246) — already delivered by env dab009b; no new env work is required",
  "amendments": ["REMOVALS-ONLY (measured G0 2026-12-05): 228 stale LP-era 31 entries removed (212 T1/T3 + 13 T2 + 3 trio conditional); Amendments 2/3 moot — the four 267s are D1/D2-covered, the rodata rows already carry 16 keys"],
  "deferred_to_phase3": ["README build-class rewrite", "doc/architecture.html narrative", "Makefile LP-knob staging-contract comment (the redo line's 83ae714 text, re-landed on master)"],
  "branch": "master@8ee80d6 (Path F, adjudicated); redo/lp-true-measurement abandoned — never consumed, never adopted",
  "registry_only": true,
  "admission_constraint": "the commit names configure.json + plan archives exclusively, or the env evidence-mode re-grade refuses the 90ce6db-era stamps",
  "successor": "env bump + evidence-mode re-grade (no lane re-runs; drafted after this lands)",
  "phase": "2 of 3 (Phase 3 = the =both LPE arm + the deferred prose)",
  "retire_inventory": [
    "./tmp/verification/2026-12-05-bench-lp-true-measurement-declarations-gate.py",
    "./tmp/verification/2026-12-05-bench-lp-true-measurement-declarations-g0-g1.py",
    "./tmp/verification/2026-12-05-bench-lp-true-measurement-declarations-g2-g3.py",
    "./tmp/verification/2026-12-05-bench-lp-true-measurement-declarations-pre-snapshot.json",
    "./tmp/verification/2026-12-05-bench-lp-true-measurement-declarations-post-snapshot.json",
    "./tmp/reports/2026-12-05-bench-lp-true-measurement-declarations-coder-2026-12-05.json",
    "./tmp/reports/2026-12-05-bench-lp-true-measurement-declarations-tester-2026-12-05.json",
    "./tmp/reports/2026-12-05-bench-lp-true-measurement-declarations-review-2026-12-05.json",
    "./tmp/logs/2026-12-05-bench-lp-true-measurement-declarations-tester-2026-12-05.log"
  ],
  "repo_mode": "Public",
  "free_mode_assessment": "Operable — registry edit, classification scripts, check_catalog, all local; no network, no MCP, no boots"
}
```
