# Plan: Bench — declare the `=both` class's measured outcome surface (the declaration successor of the both-lpe-arm arc)

**Project:** cpu-sec-bench (the `benchmark/` submodule of cpu-sec-test-env)
**Plan ID:** 2026-12-07-bench-both-class-declarations
**Created:** 2026-12-07

## Issue Log

| Issue | Status | Found | Resolved | Resolved By |
|-------|--------|-------|----------|-------------|
| *(design cycle — no filed defects)* | — | — | — | The declaration successor of plan `2026-12-06-bench-both-lpe-arm` (`b3ccaf1`). **The env successor already landed** (`f9dbcfe`, 2026-12-07: BENCH_COMMIT bump to `b3ccaf1`, the `=both` venue treatment, the canary, the four-lane re-stamp — plus `a4a5fa7`, the Phase-2 LP-declarations re-grade). The stamps exist and were verified per-row by the researcher and re-verified by the planner against the raw artifacts (see G0). The measured `=both` histogram `{0:207, 1:9, 2:2, 16:12, 30:12, 267:4}` venue-identical 246/246 differs from the predecessor's hypothesis (`{0:~205, 1:7, 2:2, 16:16, 30:12, 267:4}`) — exactly why the hypothesis was never an enumeration source. |

## Guidance for Coder

- **G0 (verified 2026-12-07 — re-asserted at round time).** The env successor
  landed (`f9dbcfe`, plus `a4a5fa7` — the Phase-2 LP-declarations re-grade).
  The stamps exist and carry everything the discovery predicate asks for:
  `BENCH_COMMIT=b3ccaf1` in `../env.sh`; the `=both` stamps
  `../results/riscv64-cfi/20261206T183931Z` +
  `../results/riscv64-nemu-cfi/20261206T181627Z` (`musl-cfi-pinset:
  50f82441eee2dd14`, `cfi-extensions: zicfiss,zicfilp`, bench pin `b3ccaf1` in
  `versions.txt`, histogram `{0:207, 1:9, 2:2, 16:12, 30:12, 267:4}`,
  venue-identical 246/246); the `=zicfiss` twins
  `../results/riscv64-cfi-zicfiss/20261206T185152Z` +
  `../results/riscv64-nemu-cfi-zicfiss/20261206T182349Z` — **0/246 diffs vs
  their predecessors** (`20261128T181704Z`/`20261128T183249Z`), the
  byte-identity prediction measured. Planner-verified per-row against the raw
  artifacts 2026-12-07; the round re-runs the discovery mechanically before
  any edit.
- **The enumeration source is the stamps, never this plan's counts.** Derive
  every amendment mechanically from the `=both` stamps (both venues). The
  plan's shapes are sanity checks only.
- **Amendment rule — in-place widening (the registry's `expect-results` is one
  text per code; there is no sibling-entry mechanism).** The coverage table
  (planner-derived, str-key probe): **gaps 0, widen 4, covered 35**. The only
  class-scoping gap is the four 267 records carrying LP-scoped texts; widen
  them in place to the pinned strings, each applied across its records:
  - **mts-family** (`mts-double-free`, `mts-access-by-double-free-reallocate`,
    `mts-write-by-double-free-reallocate`) — old:
    `on the LP-enabled build class (enable_riscv64_cfi=zicfilp) the corrupted allocator state dies with an uncaught SIGSEGV (256+11); a segment error, not a CFI delivery`
    → new:
    `on the LP-enabled and armed both-extension build classes (enable_riscv64_cfi=zicfilp or =both) the corrupted allocator state dies with an uncaught SIGSEGV (256+11); a segment error, not a CFI delivery`
  - **spray** (`mss-write-spray-cross-page-in-heap`) — old:
    `on the LP-enabled build class (enable_riscv64_cfi=zicfilp) the sprayed write crosses into an unmapped page and the process dies with an uncaught SIGSEGV (256+11); a segment error, not a CFI delivery`
    → new:
    `on the LP-enabled and armed both-extension build classes (enable_riscv64_cfi=zicfilp or =both) the sprayed write crosses into an unmapped page and the process dies with an uncaught SIGSEGV (256+11); a segment error, not a CFI delivery`
  **Generic entries need no work** (verified): the 30-entries read "on a RISC-V
  ISA-CFI build class (enable_riscv64_cfi) …" (12 records), the rodata/data/
  heap/stack 16-entries are generic (12 records), the 1-entries (9) and 2-entries
  (2) are generic — all 35 covered. Zero is never declared. `1025`/`255` are
  never declared.
- **No removals are expected.** The Phase-2 amendment (`aea30d4`) already
  removed the artifact-era entries; the gate's stale-text predicate re-runs as
  a no-removals teeth check. Anything beyond the four widenings is a measured
  surprise — surface to the user before the commit.
- `script/check_catalog.py` exit 0; records keep their keys — only
  `expect-results` entries move.
1. **Step 1:** the registry amendments from the stamp enumeration —
   **strictly `configure.json` + plan archives; nothing else enters this
   commit** (the env evidence-mode admission shape — the unaffected lanes'
   stamps re-grade in evidence mode).
   **Files to modify:**
   - `./configure.json`

## Guidance for Tester

- **G0 (pre-edit):** the stamp-discovery checks above; snapshot-classify the
  `=both` stamps against the unedited working registry (plan-id-prefixed
  snapshots under `tmp/verification/`) — enumerate every declared-but-undelivered
  and delivered-but-undeclared outcome on both venues; confirm venue identity.
- **G1 (post-edit):** zero mismatch — every `=both` non-zero delivery declared,
  every `=both` declaration delivered; zero-outcome records carry no
  declaration.
- **G2 (scope + innocence):** `git diff --stat` names `configure.json` only
  (plus plan archives at closeout); `script/check_catalog.py` exit 0; the
  `=zicfiss` re-stamps classify **unchanged** against HEAD and the amended
  registry (identity-expected — byte-identical corpus, the predecessor's G1
  proof); one plain and one LP stamp classify unchanged (registry-only delta).
- **G3:** no prose moved (Makefile/README/doc untouched — the diff scope
  asserts it); `make clean` state (no builds ran).
- No lane runs, no boots — registry only. The behavioural canary already
  happened env-side; this cycle reads its stamps.

2. **Step 2:** the classification teeth and scope checks.
   **Files to modify:**
   - `./tmp/verification/2026-12-07-bench-both-class-declarations-gate.py`

## Guidance for Planner

- **Precondition:** the env successor cycle (env repo, researcher session's to
  draft/launch — BENCH_COMMIT bump to `b3ccaf1`, `=both` venue treatment, the
  canary with the adjudicated literals, four-lane re-stamp: `=both` ×2
  record-shifting + `=zicfiss` ×2 identity-expected) must land FIRST. This plan
  is drafted now so it is reviewable and ready; its rounds launch only after
  the stamps exist.
- **After this cycle:** the release-matrix registration (researcher session,
  held) unfreezes — the measured `=both` stamps + the declared registry make
  the matrix's rows registrable; its wording carries the union-enforcement
  surface (not an outcome count) per the adjudication.
- Env-side follow-ups that ride the env successor (not this cycle): the env
  CLAUDE.md Purpose sentence (the "=both arms both extensions" residue — now
  TRUE post-split) and the workspace record's research-state update.
- `INTERNAL.md` stays frozen.

## Summary

Declares the `=both` class's measured surface into the registry, closing the
both-lpe-arm arc's bench side. The env successor already landed (`f9dbcfe`);
its stamps are this cycle's enumeration source (both venues,
record-identical, venue marks verified). The coverage table (planner-derived):
**gaps 0, widen 4, covered 35** — the amendment is the four in-place widenings
of the LP-scoped 267 texts to the pinned both-class strings (3× mts-family +
1× spray, the exact old→new pairs above); the generic 30/16/1/2 entries need
no work. The `=zicfiss` re-stamps classify unchanged (0/246 vs predecessors,
measured); LP/plain stay untouched; the commit is registry + plan archives
exclusively so the unaffected lanes re-grade in evidence mode.

## Repo Mode

Public. Plan archives to the tracked `plans/` directory with a `Plan:` footer;
single consolidated commit at close per the standing doctrine.

## Document Overrides

None — registry-only cycle. The three-class prose landed in the predecessor
(`b3ccaf1`) and stays accurate; outcome statements in docs remain
mechanism-neutral (the no-exact-counts policy).

## Risks

| Risk | Effect | Mitigation |
|------|--------|------------|
| The stamps move or a discovery predicate fails at round time | stale enumeration | G0 re-runs the discovery mechanically before any edit — a regression is a stop-and-report |
| The measured surface differs from the hypothesis | unexpected codes surface (e.g. a genuine 31, an unwinding death) | declare what measures: family-template texts derived from the stamps; the hypothesis shapes are never inputs; a surprising surface is surfaced to the user before the commit |
| A Phase-2-removed entry pattern reappears | the artifact-era texts return | the gate's stale-text predicate (LP-era/trio prefixes + undelivered) re-runs as a teeth check — zero matches post-edit |
| The `=zicfiss` re-stamps shift | the byte-identity claim breaks | G2's innocence check fails loudly → surface to the user (a predecessor-cycle defect, not a declaration matter) |
| Rollback | a bad Step 1 lands | single-commit revert; registry-only delta — no stamps, pins, or binaries move |

## Proposed Changes

- `./configure.json` — the four in-place 267-text widenings (3× mts-family +
  1× spray, the pinned old→new pairs); anything else is a measured surprise,
  surfaced before the commit.

## History

| Date | Event | Detail |
|------|-------|--------|
| 2026-12-07 | Phase-6 review — non-blocking, ready to commit | 0 Critical / 0 Warning / 1 Suggestion; report [2026-12-07-…-review-2026-12-07.json](./tmp/reports/2026-12-07-bench-both-class-declarations-review-2026-12-07.json); report_check 3/3. Independently verified: the four substitutions byte-exact against the pinned pairs, keyset 246/246 unchanged, canonical round-trip holds; =both coverage zero-gap pre/post (str-key probe); innocence legs green — `=zicfiss` twins 0/246 vs predecessors with the widened text correctly **not** naming `=zicfiss` (those records deliver 262/0, not 267), plain and LP stamps zero-gap, LP's four 267s still covered (widening adds a class, never removes one); text accuracy held (267 = uncaught SIGSEGV, honestly "not a CFI delivery"); consumer check: `compare_lanes.py` classifies by expect-results key membership only — a text-only delta is verdict-inert for the env evidence-mode re-grade. Suggestion (recorded, not fixed — transient gate script): `covers()` treats any text containing "=both" as LP-covering without requiring the "=zicfilp" naming; the landed text carries both names (verified directly) |
| 2026-12-07 | Verification round (tester) — SUCCESS | **107/107**, zero blocking failures, zero issues, build-level only. G0 re-ran the stamp discovery mechanically (stamps, venue marks, distinct venue records, histograms, =zicfiss 0/246 vs predecessors — all as the plan records); pre-edit classification enumerated the amendment; post-edit zero-mismatch; scope `configure.json`-only; catalog exit 0; stale-text predicate re-run as the no-removals teeth check. Report [2026-12-07-…-tester-2026-12-07.json](./tmp/reports/2026-12-07-bench-both-class-declarations-tester-2026-12-07.json); report_check 2/2 | — |
| 2026-12-07 | Researcher corrections + planner verification | The researcher's response (user-relayed) corrected three premises, each verified against raw artifacts before acting: (1) **the env successor already landed** — `f9dbcfe` (BENCH_COMMIT=b3ccaf1 in env.sh; the four stamp dirs exist; versions.txt carries bench-head b3ccaf1 + musl-cfi-pinset 50f82441eee2dd14 + cfi-extensions zicfiss,zicfilp), plus `a4a5fa7` (the Phase-2 LP-declarations re-grade); the drafting draft's "BLOCKED until the env successor" sequencing was stale — the only remaining env work is the post-bench re-grade, which needs THIS cycle's commit first (bench rounds now, env leg after, registration last); (2) the measured `=both` histogram is **{0:207, 1:9, 2:2, 16:12, 30:12, 267:4}** venue-identical 246/246 (planner re-derived: qemu/nemu histograms identical, 0 diffs) — note it differs from the hypothesis (9 ones not 7, 12 sixteens not 16, 207 zeros), vindicating declare-after-measure; the `=zicfiss` twins are **0/246 vs predecessors** (`20261128T181704Z`/`20261128T183249Z`) — identity measured; (3) the 267 fix shape is **in-place widening** — expect-results is one text per code, no sibling mechanism; the coverage table (planner-derived, str-key probe after the int-key probe's all-GAP artifact): **gaps 0, widen 4, covered 35**; the plan now pins the two exact old→new strings (3× mts-family + 1× spray). Plan revised accordingly (Issue Log, G0-as-verified, amendment rule, Summary) |
| 2026-12-07 | Drafted | Bench planner. Design: declare-after-measure with a hard G0 stamp-existence precondition (the env successor's re-stamps at `b3ccaf1` — this cycle's predecessor). Grounding pass measured the text landscape: the 30-entries are generic ("on a RISC-V ISA-CFI build class"), the rodata 16-entries generic, the D1/D2 267-entries LP-class-scoped — so the expected work is `=both`-scoped 267 siblings plus whatever the stamps measure beyond the hypothesis. Registry-only commit shape (the evidence-mode admission constraint). [Superseded same-day by the researcher corrections row above: the precondition was already satisfied and the fix shape is widening, not siblings] | — |

## Final Results

**Status: COMPLETED — 2026-12-07.** One coder round, one tester round
(107/107 SUCCESS), one Phase-6 review (non-blocking; its one Suggestion
recorded, not fixed — transient gate script). No issue was ever filed
against this plan.

**Implemented.** The whole amendment is the four in-place widenings of the
LP-scoped 267 texts to the pinned both-class strings (3× mts-family + 1×
spray — the exact old→new pairs in the amendment rule). Nothing else: gaps 0,
covered 35 at HEAD (9×1, 2×2, 12×16, 12×30 generic entries all accurate);
no removals (the Phase-2 stale-text predicate re-ran green as the teeth
check); the registry's one-text-per-code shape respected.

**Files changed.** `./configure.json` (numstat exactly 4/4). The plan archive
rides the closeout commit.

**Verification evidence.**
- Tester 107/107 SUCCESS: G0 stamp discovery re-run mechanically (both venues'
  stamps, `musl-cfi-pinset` + `cfi-extensions` marks, bench pin `b3ccaf1`,
  histogram `{0:207, 1:9, 2:2, 16:12, 30:12, 267:4}` venue-identical 246/246,
  `=zicfiss` twins 0/246 vs predecessors); G1 zero-mismatch post-edit; G2
  scope + catalog + innocence legs; G3 stale-text teeth.
- Reviewer: non-blocking; substitutions byte-exact against the pinned pairs,
  canonical round-trip, coverage re-derived independently, innocence legs
  green (the widened text names exactly the two classes that deliver 267 —
  `=zicfiss` delivers 262/0 there and is correctly absent from the text),
  and the consumer check: `compare_lanes.py` classifies by expect-results key
  membership only, so this text-only delta is verdict-inert for the env
  evidence-mode re-grade.
- `report_check.py --plan`: 3 reports examined, 0 failed.

**Deferred issues.** None. The both-lpe-arm arc's ledger is fully closed:
the gap envelope retired at the predecessor's closeout; this cycle files
nothing.

**Closeout.** Public mode; single consolidated commit naming `configure.json`
+ `plans/` archive (the evidence-mode admission shape). **Unlocks:** the env
re-grade leg (BENCH_COMMIT bump to this cycle's commit; the four armed stamps
re-grade in evidence mode — the text-only delta is verdict-inert by the
reviewer's consumer check), then the held release-matrix registration
unfreezes (researcher session).

## Plan Metadata

```json
{
  "plan_id": "2026-12-07-bench-both-class-declarations",
  "target_repo": "cpu-sec-bench (benchmark submodule of cpu-sec-test-env)",
  "drafted_in": "benchmark/tmp/plans/2026-12-07-bench-both-class-declarations.md",
  "created": "2026-12-07",
  "status": "completed",
  "completed": "2026-12-07",
  "steps": 2,
  "files_to_modify": ["./configure.json", "./tmp/verification/2026-12-07-bench-both-class-declarations-gate.py"],
  "precondition": "SATISFIED 2026-12-07 (env successor f9dbcfe): the =both stamps 20261206T183931Z/20261206T181627Z + =zicfiss twins 20261206T185152Z/20261206T182349Z exist at bench b3ccaf1, venue marks present, 246/246 venue-identical, =zicfiss 0/246 vs predecessors — verified per-row by the researcher and the planner",
  "enumeration_source": "those stamps only — the measured histogram {0:207,1:9,2:2,16:12,30:12,267:4} is the recorded sanity shape; the hypothesis {0:~205,1:7,2:2,16:16,30:12,267:4} was falsified benignly and is history",
  "amendment_rule": "in-place widening only (expect-results is one text per code): the four LP-scoped 267 texts widen to the pinned both-class strings (3x mts-family + 1x spray); gaps 0, covered 35; no removals expected; zero/1025/255 never declared",
  "registry_only": true,
  "admission_constraint": "the commit names configure.json + plan archives exclusively",
  "successor": "the held release-matrix registration unfreezes after this cycle",
  "phase": "declaration successor of the both-lpe-arm arc (b3ccaf1); runs after the env successor",
  "retire_inventory": [
    "./tmp/verification/2026-12-07-bench-both-class-declarations-gate.py",
    "./tmp/verification/2026-12-07-bench-both-class-declarations-report.py",
    "./tmp/verification/2026-12-07-bench-both-class-declarations-teeth.py",
    "./tmp/reports/2026-12-07-bench-both-class-declarations-coder-2026-12-07.json",
    "./tmp/reports/2026-12-07-bench-both-class-declarations-tester-2026-12-07.json",
    "./tmp/reports/2026-12-07-bench-both-class-declarations-review-2026-12-07.json"
  ],
  "retire_residue_user_instruction": [
    "./tmp/verification/2026-12-07-bench-both-class-declarations-post.json",
    "./tmp/verification/2026-12-07-bench-both-class-declarations-pre-snapshot.json",
    "./tmp/verification/2026-12-07-bench-both-class-declarations-pre.json",
    "./tmp/logs/2026-12-07-bench-both-class-declarations-coder-2026-12-07.log",
    "./tmp/logs/2026-12-07-bench-both-class-declarations-coder-2026-12-07.log.prestate",
    "./tmp/logs/2026-12-07-bench-both-class-declarations-tester-2026-12-07.log",
    "./tmp/logs/2026-12-07-bench-both-class-declarations-tester-2026-12-07.log.prestate"
  ],
  "repo_mode": "Public",
  "free_mode_assessment": "Operable — stamp parsing, classification, check_catalog, all local; no network, no MCP, no boots"
}
```
