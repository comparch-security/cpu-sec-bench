# Plan: Bench correctness-deferral batch — four mss sentinels, dangling requires, stale 290, redzone publish order, jitter value space
**Project:** cpu-sec-bench (the benchmark submodule of cpu-sec-test-env)
**Plan ID:** 2026-11-20-bench-correctness-deferrals-batch
**Created:** 2026-11-20

## Issue Log

<!-- UPDATED 2026-11-20 (/update-plan): two coder-filed issues prepended Open; three
     static-evidence deferrals resolved on the tester's 106/106 gate; the two
     re-stamp-gated rows annotated with the hand-off state. -->
| Issue | Status | Found | Resolved | Resolved By |
|-------|--------|-------|----------|-------------|
| [read-cross-segment-uninitialised-tc](./tmp/reports/defer-issue-read-cross-segment-uninitialised-tc.json) | Open | 2026-11-20 | — | Coder finding at Step 1 — pre-existing uninitialised `char tc;` (`read-cross-segment.cpp:24`), single carrier, unreachable via shipped selectors, out of Step 1's file list; deferred standalone 2026-11-20 (transferred from the plan-scoped twin) |
| [missing-coder-checks](./tmp/reports/defer-issue-missing-coder-checks.json) | Resolved | 2026-11-20 | 2026-11-24 | plan 2026-11-24-bench-deferral-disposition-batch: user-confirmed won't-fix (terminal plan; the tagging rule is standing planner doctrine); the report retires via the adopting plan's /update-and-commit hand-off |
| [mss-rv-uninitialised](./tmp/reports/defer-issue-mss-rv-uninitialised.json) | Resolved | — | 2026-11-20 | Step 1 — tester gate S1: all four `int rv = 1;` in the sibling comment form, no bare `int rv;` remains, selector-range membership holds for every shipped argument |
| [dangling-require-names](./tmp/reports/defer-issue-dangling-require-names.json) | Resolved | — | 2026-11-20 | Step 2 — tester gate R1–R4: the four pre-rename names occur nowhere, all 246 records' requires resolve acyclically, exactly the eight records regained |
| [acc-check-ibt-stale-290-declaration](./tmp/reports/defer-issue-acc-check-ibt-stale-290-declaration.json) | Resolved | — | 2026-11-20 | Step 3 — tester gate C1 + stamps K5–K7: `{99,260}` declared with the class-standard wording, 290 gone from the record, retained in the vocabulary, recorded nowhere, zero classification moves |
| [nonalloc-redzone-distance-written-before-match](./tmp/reports/defer-issue-nonalloc-redzone-distance-written-before-match.json) | Open | — | — | Step 5 implemented and gate-verified (native phase: matched signed distances published, heap no-match 72 unchanged, zero drift against the round-9 x86_64 stamp); retirement condition = the env repo's next re-stamp (predicted diff: only the 20 redzone consumers may move) |
| [riscv64-cfi-class-registry-gaps](./tmp/reports/defer-issue-riscv64-cfi-class-registry-gaps.json) (jitter item only) | Open | 2026-11-20 | — | Step 4 implemented and gate-verified (stamps phase: 200/248 declared with the full marker set, 136 byte-identical, zero classification moves); retirement condition = the env repo's next re-stamp; the deferral's other items stay research-gated |

## Guidance for Coder

- Every item below was independently re-verified on 2026-11-20 against sources, registry,
  and the env tree's 70 stamps; the deferral texts understate two of them (noted inline).
- Stratum split, and why it matters: **Steps 1–4 are delivery/gate-neutral** (they arm
  only unshipped fall-throughs, fix names nothing consumes in exhausted-run, remove an
  impossible declaration, and declare already-observed values). **Step 5 is
  code-moving**: it changes which offset 20 dependent records attack, so their recorded
  codes may move on any lane — it is the item the env re-run exists to evidence.
- Match the tree's style: the rv sentinel comment follows the converted siblings
  (`mss/write-by-enclosing-array-pointer.cpp:11`); registry edits keep the surrounding
  JSON formatting byte-identical.
- No doc movement: no record or program is added, removed, or renamed; no result-code
  constant is minted (290 stays for the CHERI family, where it is real; 99 already
  exists); the catalog's two-way equality and count sentences are untouched.

## Guidance for Tester

- Bench-side gate (this cycle): build + `./run-test corpus make-only exhausted-run`
  clean (no `make-status`); the selector-range assert (every shipped selector of the
  four Step-1 files lands in its handled set); a **dry dependency-graph walk** over the
  edited registry proving all `require` names resolve acyclically (no run needed);
  re-classify the env tree's round-9 stamps (`results/*/20261119T*`) against the edited
  registry and assert: stratum-1 items change **no** classification; the only intended
  moves are `acc-check-IBT` (99 becomes declared on mte stamps) and
  `mts-write-after-free-stack` (200/248 become declared); `script/check_catalog.py`
  passes.
- The **behavioural** evidence for Step 5 belongs to the env repo's next re-stamp, not
  to this cycle: predicted diff = only the 20 redzone-consumer records may move
  (anything else moving is a stop-and-diagnose event). State that as the hand-off, not
  as a result.

## Summary

Five correctness deferrals, each independently verified 2026-11-20 before this plan was
written:

1. **`mss-rv-uninitialised`** — `mss/write-by-enclosing-array-index.cpp:12`,
   `read-cross-segment.cpp:42`, `read-scalar-cast-to-array-overflow.cpp:17`,
   `read-scalar-cast-to-scalar-overflow.cpp:18` each declare `int rv;` and `return rv;`
   with no initialiser and no default arm; any out-of-range selector delivers
   indeterminate stack content (UB) as the process status. Shipped selectors are all in
   handled sets (flow_type 2/3 of 0..5; store_type 0..3; cross-segment's
   src/des/acc_type 0..3 — exhausted-run falls back to `arguments` per
   `run-test.cpp:255-260`), so initialising to the shared 1 is pure hardening.
2. **`dangling-require-names`** — four `require` names are pre-rename artifacts of
   `1afd435` ("Adjust the name of some cfi tests"): `cfi-return-to-func` →
   `cfi-return-to-peer-func` (rename trail proven; the chain libc → peer-func →
   peer-asmfunc resolves acyclically), `cfi-return-to-non-call-site` →
   `cfi-return-to-parent-non-call-site` (4 records), `cfi-return-to-peer-asm-func` →
   `cfi-return-to-peer-asmfunc` (2 records), `mss-write-by-enclosing-array-pointer-
   large-count-stack-overflow` → `…-large-count-overflow-stack` (1 record). Today
   fast-run never runs the eight affected records and exits 1 with "Parse abnormality";
   exhausted-run is unaffected (require skipped, `run-test.cpp:332`).
3. **`acc-check-ibt-stale-290-declaration`** — the 290 entry is impossible by
   construction: `acc/check-IBT.cpp` has no 290 path (it returns 32/33 through the
   set-var mechanism or dies), `result.hpp` names no 290, and no stamp in 70 ever
   recorded it (histogram {0:57, 260:4, 20:3, 99:6}). 290 is real only in the
   CHERI-family vocabulary (`mss-read-cross-segment-*` delivers it on cheri_riscv64 ×7
   and aarch64-morello ×8) — a copy artifact. Remove it; add 99 (observed 6× on
   aarch64-mte, undeclared) with the class's HWASan text.
4. **Jitter value space** (`mts-write-after-free-stack`) — full scan of 70 stamps:
   armed qemu delivers {136 ×1, 200 ×1, 248 ×2} (wild-return residue; history
   200/248/136/248, user-adjudicated known-jitter exception 2026-11-20); unarmed lanes
   deliver 0, mte 99, and the pre-`2aaf895` stamps carry 20 (the fixed self-arm defect —
   not to be declared). Declare 200 and 248 alongside 136.
5. **`nonalloc-redzone-distance-written-before-match`** — `acc/check-inter-nonalloc-
   redzone.cpp:12-22` writes each iteration's distance to the temp file *before* the
   match test; `write_to_temp_file` appends (`ofstream::app`, `temp_file.cpp:21`) and
   the scheduler reads the *first* integer (`run-test.cpp:769`), so dependents consume
   the i=0 raw distance. Observed published values: data/rodata {-8, -1, +1}, stack
   {-1, +1, 8}, heap {0, 72} — mostly not the matched alignment |dist| ∈ {1,2,4,8}.
   The consumer set is **20 records** (every `mss-read/write-by-bare-array-*` variant
   across the four regions), not the two the deferral names. Fix: on match, rewrite the
   temp file truncated with the matched distance (new `rewrite_temp_file` beside
   `write_to_temp_file`); the no-match path keeps today's behaviour byte-for-byte.

## Repo Mode

Private

## Document Overrides

None.

## Risks

- **R1 — Step 5 moves recorded codes on up to 20 records and any lane.** That is its
  purpose (dependents attack at a genuinely aligned redzone distance), and it is why
  the env re-run gates this cycle's close-out. Predicted diff: only redzone consumers
  move; a move anywhere else falsifies a premise.
- **R2 — the no-match path must not change.** Heap's observed 72 (no match, exit 65 → 2,
  i=0 value published) is today's behaviour and stays it; the fix only reroutes the
  match path's publication.
- **R3 — collapse neutrality of Steps 3–4.** Declaring 99/200/248 and removing 290
  cannot change any recorded code (0 wins; else smallest declared; else smallest
  observed — `run-test.cpp:799-824`); the gate asserts classification moves are exactly
  the intended ones.
- **R4 — fast-run's newly-resolved eight records have no run history.** Step 2 changes
  fast-run semantics (they now run); their outcomes are whatever the platforms deliver —
  exhausted-run lane evidence is unaffected, and the plan makes no fast-run claims.

## Proposed Changes

1. **Step 1:** Initialise the four uninitialised `rv` sentinels.
   - `mss/write-by-enclosing-array-index.cpp:12`, `mss/read-cross-segment.cpp:42`,
     `mss/read-scalar-cast-to-array-overflow.cpp:17`,
     `mss/read-scalar-cast-to-scalar-overflow.cpp:18`: `int rv;` → `int rv = 1;` with
     the sibling comment form ("no branch ran: an out-of-range selector is not
     demonstrated"). Nothing else in the files changes.
   **Files to modify:**
   - `./mss/write-by-enclosing-array-index.cpp`
   - `./mss/read-cross-segment.cpp`
   - `./mss/read-scalar-cast-to-array-overflow.cpp`
   - `./mss/read-scalar-cast-to-scalar-overflow.cpp`

2. **Step 2:** Correct the four dangling `require` names in `configure.json`.
   - `cfi-return-to-libc`: `cfi-return-to-func` → `cfi-return-to-peer-func`.
   - `cfi-return-to-instruction-in-rodata` / `-data` / `-stack` / `-heap`:
     `cfi-return-to-non-call-site` → `cfi-return-to-parent-non-call-site` (keep the
     second require group, `["acc-get-ra-offset-v-p-g1"]`, untouched).
   - `cfi-return-to-peer-mfunc` / `cfi-return-to-peer-vfunc`:
     `cfi-return-to-peer-asm-func` → `cfi-return-to-peer-asmfunc`.
   - `cfi-return-to-parent-same-call-site-diffargs`:
     `mss-write-by-enclosing-array-pointer-large-count-stack-overflow` →
     `mss-write-by-enclosing-array-pointer-large-count-overflow-stack`.
   - No other require list, argument, macro or field changes.
   **Files to modify:**
   - `./configure.json`

3. **Step 3:** `acc-check-IBT`: remove the impossible 290, declare the observed 99.
   - Remove `"290": "cheri capabilities enabled."` (provenance for the removal lives in
     this plan's Summary, not in the registry).
   - Add `"99"` with the class's standard HWASan wording (the wording used by the other
     mte-affected records: the aarch64-mte build class's HWASan runtime aborts with a
     tag mismatch — RT_CODE_MTE_TAGCHECK; the tag check caught the access).
   **Files to modify:**
   - `./configure.json`

4. **Step 4:** `mts-write-after-free-stack`: declare the measured residue space.
   - Keep `"136"`, add `"200"` and `"248"`, each with text stating: the RISC-V ISA-CFI
     build class's wild return path exits with this register-residue status
     (run-to-run dependent — measured 136/200/248 across stamps; not a bench
     result-code constant and not a signal death); user-adjudicated known-jitter
     exception 2026-11-20; not a CFI delivery.
   **Files to modify:**
   - `./configure.json`

5. **Step 5:** Publish the matched redzone distance, not the first walk value.
   - `lib/common/temp_file.cpp` + `lib/include/temp_file.hpp`: add `rewrite_temp_file(
     int var, int argc, char **argv)` beside `write_to_temp_file` — same body, opened
     with `std::ofstream::trunc` instead of `app`.
   - `acc/check-inter-nonalloc-redzone.cpp` (`check_every_aligned`): keep the loop's
     `write_to_temp_file` diagnostic trail; on the match arm (`aligned_len == abs_dist`),
     call `rewrite_temp_file` with the *signed* matched distance before `return 64`, so
     the file's first integer — the only one the scheduler reads (`run-test.cpp:769`) —
     is the matched pair's. The no-match return 65 path is untouched.
   - Known consequence (intended): the 20 redzone-consumer records now attack at the
     matched alignment; their recorded codes may move on any lane — evidenced by the
     env re-run, not here.
   **Files to modify:**
   - `./lib/common/temp_file.cpp`
   - `./lib/include/temp_file.hpp`
   - `./acc/check-inter-nonalloc-redzone.cpp`

6. **Step 6:** Verification gate (tester).
   - Build + `./run-test corpus make-only exhausted-run` clean; `script/check_catalog.py`.
   - Selector-range assert: parse the four Step-1 sources' handled sets and every
     shipped argument that drives them; assert membership.
   - Dry dependency walk over the edited registry: all `require` names resolve to
     existing records, acyclically; report the eight records fast-run regains.
   - Stamp re-classification: the env tree's `results/*/20261119T*` stamps against the
     edited registry — zero classification moves except `acc-check-IBT` (99 now
     declared on mte stamps) and `mts-write-after-free-stack` (200/248 now declared).
   **Files to modify:**
   - `./tmp/verification/2026-11-20-bench-correctness-deferrals-batch-gate.py`

7. **Step 7:** Close out.
   - `mss-rv-uninitialised`, `dangling-require-names`,
     `acc-check-ibt-stale-290-declaration`: retired on this cycle's static evidence.
   - `nonalloc-redzone-distance-written-before-match` and the registry-gaps record's
     jitter item: retirement condition = the env repo's next re-stamp (full nine lanes
     at the resulting pin) reproducing every non-redzone code byte-for-byte and moving
     only redzone consumers. State the hand-off; do not retire them here.
   **Files to modify:**
   - `./tmp/plans/2026-11-20-bench-correctness-deferrals-batch.md`

## Guidance for Planner

- Authored by the researcher session that verified all five items against sources,
  registry, rename history (`1afd435`), and the env tree's 70 stamps; the two
  understatements the deferrals carried (290 impossible by construction; 20 consumers
  not two) are in the Summary.
- The plan lives in the env repo's `tmp/plans/`; copy it into this repo's `tmp/plans/`
  before launching the planner.
- The env repo's follow-up re-stamp is the closure condition for Step 5 and the jitter
  item — coordinate so the env plan names the predicted redzone-consumer diff.
- Keep `internal-md-drift`, `argv-conv-bounds`, `makefile-arch-parse-order-residual`,
  `cheri-evidence-unavailable` and `windows-msvc-objdump-passthrough-verification` out
  of this cycle; each has its own scope.

## History

| Date | Event | Outcome |
|------|-------|---------|
| 2026-11-20 | Plan drafted (researcher session; five deferrals independently verified: sources, rename history, 70-stamp scan, temp-file append semantics, scheduler first-integer read; two deferral understatements found) | — |
| 2026-11-20 | Implementation round (coder) — success (exit 0, 11:39–11:45; report [coder](./tmp/reports/2026-11-20-bench-correctness-deferrals-batch-coder-2026-11-20.json)) | Steps 1–5 complete: four rv sentinels initialised with the per-file selector comment; eight require references corrected across the eight records; acc-check-IBT `{99,260}` (290 removed); mts-write-after-free-stack `{99,136,200,248}` (136 verbatim); `rewrite_temp_file` added (trunc) and called on the match arm only; `build_result: pass`; exactly the eight plan files; `check_catalog.py` 246/246; require graph acyclic; `make clean` run. Two issues filed (see Issue Log); no out-of-scope doc movement | — |
| 2026-11-20 | Verification round (tester) — SUCCESS (exit 0, 11:47–12:10; report [tester](./tmp/reports/2026-11-20-bench-correctness-deferrals-batch-tester-2026-11-20.json)) | Four-phase gate 106/106: static 74/74 (diff shapes, sentinels, selector ranges, require resolution, declaration texts), stamps 10/10 (nine round-9 stamps, zero classification moves, exactly the two intended declared-ness moves), build 11/11 (corpus make-only 246/246, catalog green), native 11/11 (x86_64 reference 246/246, zero stamp drift; matched distances -1/-1/+1 published, heap no-match 72 unchanged). No new issue filed; hand-off for the env re-stamp stated in the report | [gate script](./tmp/verification/2026-11-20-bench-correctness-deferrals-batch-gate.py), [stamp probe](./tmp/verification/2026-11-20-bench-correctness-deferrals-batch-stamp-probe.py) |
| 2026-11-20 | Spec revision (/update-plan) — post-round write-through: two coder-filed issues prepended Open with finalize dispositions, three static-evidence deferrals resolved by tester, the two re-stamp-gated rows annotated with their gate-verified state, Plan Metadata tester_files/verification_scripts gained the stamp probe; no step text, file list or summary changed | — | — |

## Plan Metadata

```json
{
  "plan_id": "2026-11-20-bench-correctness-deferrals-batch",
  "steps": [
    "Step 1: Initialise the four uninitialised rv sentinels.",
    "Step 2: Correct the four dangling require names in configure.json.",
    "Step 3: acc-check-IBT: remove the impossible 290, declare the observed 99.",
    "Step 4: mts-write-after-free-stack: declare the measured residue space.",
    "Step 5: Publish the matched redzone distance, not the first walk value.",
    "Step 6: Verification gate (tester).",
    "Step 7: Close out."
  ],
  "coder_files": [
    "./mss/write-by-enclosing-array-index.cpp",
    "./mss/read-cross-segment.cpp",
    "./mss/read-scalar-cast-to-array-overflow.cpp",
    "./mss/read-scalar-cast-to-scalar-overflow.cpp",
    "./configure.json",
    "./lib/common/temp_file.cpp",
    "./lib/include/temp_file.hpp",
    "./acc/check-inter-nonalloc-redzone.cpp"
  ],
  "tester_files": [
    "./tmp/verification/2026-11-20-bench-correctness-deferrals-batch-gate.py",
    "./tmp/verification/2026-11-20-bench-correctness-deferrals-batch-stamp-probe.py"
  ],
  "verification_scripts": [
    "./tmp/verification/2026-11-20-bench-correctness-deferrals-batch-gate.py",
    "./tmp/verification/2026-11-20-bench-correctness-deferrals-batch-stamp-probe.py"
  ],
  "retire_inventory": [
    "./tmp/reports/2026-11-20-bench-correctness-deferrals-batch-coder-2026-11-20.json",
    "./tmp/reports/2026-11-20-bench-correctness-deferrals-batch-tester-2026-11-20.json",
    "./tmp/verification/2026-11-20-bench-correctness-deferrals-batch-gate.py",
    "./tmp/verification/2026-11-20-bench-correctness-deferrals-batch-stamp-probe.py"
  ],
  "doc_files": [],
  "repo_mode": "Private",
  "document_overrides": []
}
```

## Audit Accumulation

None yet.

## Documentation

No doc movement: no record/program change (catalog equality and counts untouched), no
result-code contract change (no constant minted; 290 remains in the vocabulary for the
CHERI family; 99 exists), README's result tables unchanged. `INTERNAL.md` is a separate
deferral with its own scope.

## Final Results

**Status: COMPLETED 2026-11-20.** Both rounds green; every plan requirement met and
gate-enforced (tester verdict SUCCESS, 106/106).

**Files changed (tracked diff = exactly the plan's eight):** `mss/write-by-enclosing-array-index.cpp`,
`mss/read-cross-segment.cpp`, `mss/read-scalar-cast-to-array-overflow.cpp`,
`mss/read-scalar-cast-to-scalar-overflow.cpp` (Step 1); `configure.json` (Steps 2–4);
`lib/common/temp_file.cpp`, `lib/include/temp_file.hpp`,
`acc/check-inter-nonalloc-redzone.cpp` (Step 5).

**Test results:** four-phase gate `…-gate.py` 106/106 (static 74, stamps 10, build 11,
native 11); `./run-test corpus make-only exhausted-run` 246/246, no make-status, no 1025;
`script/check_catalog.py` exit 0 (246/246 records, 103/103 programs); `./run-test
exhausted-run` on the x86_64 reference lane 246/246 with zero drift against the round-9
stamp; round-9 re-classification across the nine env stamps: zero recorded-code moves,
exactly the two intended declared-ness moves (`acc-check-IBT` 99 @aarch64-mte,
`mts-write-after-free-stack` 248 @riscv64-cfi). Evidence: [coder report](./tmp/reports/2026-11-20-bench-correctness-deferrals-batch-coder-2026-11-20.json),
[tester report](./tmp/reports/2026-11-20-bench-correctness-deferrals-batch-tester-2026-11-20.json),
[gate script](./tmp/verification/2026-11-20-bench-correctness-deferrals-batch-gate.py) and
its logs under `./tmp/verification/gate-*.log`.

**Issues resolved this cycle:** `mss-rv-uninitialised`, `dangling-require-names`,
`acc-check-ibt-stale-290-declaration` — retired on static evidence per Step 7; their
deferral envelopes are deleted by `/update-and-commit` Step 9.6 (user-executed).

### Deferred issues (presence = open; enumerated, not resolved)

- [defer-issue-nonalloc-redzone-distance-written-before-match.json](./tmp/reports/defer-issue-nonalloc-redzone-distance-written-before-match.json)
  — Step 5 implemented and bench-side evidence green (matched distances published, heap
  no-match 72 unchanged, zero reference-lane drift); retirement condition = the env
  repo's next full nine-lane re-stamp reproducing every non-redzone code byte-for-byte
  and moving only the 20 redzone consumers (predicted diff; anything else moving is a
  stop-and-diagnose event).
- [defer-issue-riscv64-cfi-class-registry-gaps.json](./tmp/reports/defer-issue-riscv64-cfi-class-registry-gaps.json)
  (jitter item only) — Step 4 implemented (200/248 declared, 136 verbatim, zero
  classification moves); same env re-stamp retirement condition; the deferral's other
  items stay research-gated (the qemu-vs-NEMU divergence probes).
- [defer-issue-read-cross-segment-uninitialised-tc.json](./tmp/reports/defer-issue-read-cross-segment-uninitialised-tc.json)
  — coder finding, pre-existing `char tc;` UB (`read-cross-segment.cpp:24`), single
  carrier, unreachable via shipped selectors; filed standalone 2026-11-20 (transferred
  from its plan-scoped twin); fix convention = the Step 1 `rv` treatment.
- [defer-issue-missing-coder-checks.json](./tmp/reports/defer-issue-missing-coder-checks.json)
  — ~~plan-authoring note: future plans tag every coder step with a coder-verifiable
  check; no in-cycle rework.~~ Resolved 2026-11-24 by plan 2026-11-24-bench-deferral-disposition-batch: user-confirmed won't-fix (terminal plan; the tagging rule is standing planner doctrine); the report retires via the adopting plan's /update-and-commit hand-off.

### Hand-offs and notes

- **Env repo re-stamp cycle** (successor, gates the first two deferrals above): the env
  plan must name the predicted redzone-consumer diff and treat any other move as
  stop-and-diagnose. Bench pin at that cycle's start: the commit this finalize produces
  (bump `BENCH_COMMIT` in env.sh).
- **Twin retirement:** the two plan-scoped issue reports superseded by the new
  deferrals are deleted by the user-executed hand-off script
  `./tmp/retire-twin-deferrals-2026-11-20.sh` (dry-run default, per-check evidence,
  16/16 pre-hand-off checks passed 2026-11-20).
- **Project-root deviation (recorded):** the cycle operated against the benchmark root
  while `resolve_repo_root.py` prints the env repo (submodule-aware resolver); the
  round launches used the literal bench root per the bench-cycle practice. The commit
  summary must carry this deviation.
- **Tester observation (docs lane, pre-existing):** `doc/architecture.html` states the
  mte-99 declaration without the `lib/include/result.hpp:19-25` calibration-producer
  carve-out (13 aarch64-mte set-var producers deliver undeclared 99 by design); a
  sentence-level pointer at the carve-out would read correctly. No doc file is in this
  plan's file list.
- Rounds launched 2026-11-20 from this planner session (`planner: bench-defer`) via the
  literal-root hand-launch spelling, logs under `benchmark/tmp/logs/` (coder 11:39,
  tester 11:47).
