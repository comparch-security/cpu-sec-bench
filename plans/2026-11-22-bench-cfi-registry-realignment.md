# Plan: Bench CFI registry realignment — retire the defect-era qemu declarations (the reverse of 92f7deb), reword peer-func, retire the residue set and the sweep-row 30 predictions

**Project:** cpu-sec-bench (the `benchmark/` submodule of cpu-sec-test-env)
**Plan ID:** 2026-11-22-bench-cfi-registry-realignment
**Created:** 2026-11-22

## Issue Log

| Issue | Status | Found | Resolved | Resolved By |
|-------|--------|-------|----------|-------------|
| [riscv64-cfi-class-registry-gaps](../../tmp/reports/defer-issue-riscv64-cfi-class-registry-gaps.json) | Open | 2026-11-19 | — | This cycle completes the deferral's remaining scope: item (b2)'s declarations (landed `92f7deb`/`216da4e`/`eb19132`) are retired as defect-era; item (c) is done (adjudication 2026-11-22 + healed restamp `0416b29`); the "four NEMU sweep rows" decision lands here (retire the undelivered 30 predictions, keep the generic 1s). Retirement condition = the env repo's follow-up cycle bumps `BENCH_COMMIT` to this cycle's commit and re-runs the classification gate over the existing 2026-11-22 stamps (no re-stamp — registry-only delta). |

## Guidance for Coder

1. **Step 1: Registry surgery — 36 entry operations across 32 records, `configure.json` only.**
   Every retired entry below is (a) undelivered by ALL ELEVEN lanes' newest stamps
   (verified 2026-11-22, see Guidance for Tester G0) and (b) carries a defect-era text
   whose mechanism the 2026-11-22 adjudication falsified
   (env-repo `tmp/research/nemu-divergence-adjudication-2026-11-20.md`: QEMU ≤ 11.1.0
   `trans_sspopchk` CF_PCREL defect, upstream #4118, fixed `6187f92`; the healed
   11.1.3 restamp reproduced the adjudicated prediction record-for-record, 246/246).
   JSON formatting stays byte-identical outside the edited entries. Record keys,
   `program` fields, and all non-`expect-results` fields are untouched. No source,
   scheduler, Makefile, or doc change — the delta is registry-only, so corpus keys
   (FNV-1a over the macro map) are unchanged and no lane's binaries move.

   **Files to modify:**
   - `configure.json`

   **R1 — Family A, calibrators (3 entries; blame `92f7deb`):** retire the `30`
   entries of `acc-get-frame-size` (its `expect-results` becomes `{}` — legal, 8
   existing records carry empty/absent `expect-results`), `acc-get-ra-offset-v-p-g0`
   and `acc-get-ra-offset-v-p-g1` (each keeps `{290}`). Era text blamed verbatim:
   "on a RISC-V ISA-CFI build (enable_riscv64_cfi) under qemu the armed process's own
   benign calibration call chain faults with SEGV_CPERR …". At the healed pin both
   armed lanes deliver 0 on all three (calibration publishes offset 2, identical to
   NEMU's).

   **R2 — Family C, memory-corruption defect-era entries (24 records, 27 entries):**
   - Retire the `260` entries (text: "on a RISC-V ISA-CFI build (enable_riscv64_cfi)
     **under qemu** the corruption redirects execution to a junk address …", blamed
     `92f7deb`) on exactly these 14 records: `acc-check-IBT`,
     `acc-check-data-pointer-arithmetic-stack`, `mss-read-by-enclosing-array-pointer-large-count-{overflow-data,overflow-rodata,underflow-data,underflow-rodata}`,
     `mss-write-by-bare-array-{index-overflow-data,index-underflow-data,pointer-overflow-data,pointer-underflow-data}`,
     `mss-write-by-enclosing-array-{index-overflow-data,index-underflow-data}`,
     `mss-write-by-enclosing-array-pointer-{overflow-data,underflow-data}`.
     Do NOT touch the `260` entries whose text names aarch64-pa PAuth rejection —
     those are a different, live class (delivered on `aarch64-pa` stamps).
   - Retire the `267` entries (text: "**under qemu** the corruption redirects a load
     or jump through a wild pointer …", `92f7deb`) on: `acc-check-prog-ASLR`,
     `acc-check-stack-region-ASLR`, `mss-write-cross-object-index-overflow-data`,
     `mss-write-cross-object-index-underflow-data`. Do NOT touch
     `cfi-return-to-instruction-in-stack`'s `267` (MAC M1 text, pre-class) or
     `cfi-return-to-parent-non-call-site-by-vfunc`'s `267` (generic native text).
   - Retire the `262` entries (text: "… (free(): invalid pointer/size **on the qemu
     CFI stamp**) …", blamed `216da4e`) on:
     `mss-write-by-enclosing-array-pointer-large-count-{overflow-data,underflow-data}`.
     Do NOT touch `cfi-return-to-parent-same-call-site{-diffargs,}`'s `262`
     (stack-canary text, pre-class).
   - Retire the raw-residue singles (text: "**under qemu** the corruption leaves the
     process exiting normally with this raw exit status … the qemu-vs-NEMU divergence
     is under adjudication", `92f7deb`): `216` on
     `mss-write-cross-object-ptr-overflow-data`, `192` on
     `mss-write-cross-object-ptr-underflow-data`, `184` on `mts-write-after-free-heap`.
   - Retire the open-ended residue set — all four entries `120`, `136`, `200`, `248`
     on `mts-write-after-free-stack` (text: "the RISC-V ISA-CFI build class's wild
     return path exits with a raw register-residue status from an open-ended set …",
     blamed `eb19132`). The wild-return path WAS the qemu defect's derailment; the
     healed pin delivers 0 on both armed lanes and on all eleven lanes (CHERI
     included). The record keeps `{99}` (aarch64-mte HWASan, delivered). Re-entry
     path if a raw residue value ever recurs: routine bench amendment, with the env
     README's exception-class posture (record, never stop) unchanged.
   - After R2 each touched record's `expect-results` retains exactly its
     non-era entries: `{99}` (the IBT/data-ptr pair, `mts-*`), `{290, 99}`
     (the mss rows), `{1, 290, 99}` (the bare-array rows — their generic
     not-demonstrated `1`s predate the class and stay), `{1, 99}` (the ASLR rows).

   **R3 — Family B, peer-func reword (2 entries, 1 record; blame `eb19132`):**
   on `cfi-return-to-peer-func`:
   - `30`: replace the text with the class-standard wording (the same text
     `cfi-return-to-libc` carries, keeping the helper specificity):
     "on a RISC-V ISA-CFI build class (enable_riscv64_cfi) the corrupted saved return
     address mismatches the shadow-stack copy at the helper's return (sspopchk) and
     raises SIGSEGV/SEGV_CPERR -- Zicfiss's own rejection (diagnostic; on non-RISC-V
     armed builds the same code is the unresolved-edge SEGV_CPERR delivery)".
     This drops the "where the calibration publishes (the NEMU CFI lane)" scoping and
     the "qemu-side 30 claims are retracted …" sentence — both falsified: at the
     healed pin BOTH armed lanes publish the calibration and deliver 30 here.
   - `1`: replace the text with its first sentence only: "the RA was not hijacked to
     the peer function (not demonstrated; observed as 1 on aarch64-morello)." —
     dropping the "structural … deterministic at the pin" sentence (false at the
     healed pin) and the "The prior 30 … accidental exit-path CFI fault" retraction
     (the prior 30 was the true delivery; NEMU delivered it at every pin).
   - The other ten Family B records get NO edit: their `30` texts are already the
     class-standard wording and deliver on both armed lanes (12/19 declared-30 rows
     deliver at the healed pin, up from 1/19); their generic `1` texts are
     morello-delivered and stay.

   **R4 — Sweep rows, the deferral's "decide the four NEMU sweep rows" (4 entries;
     blame `1aa6928`):** retire the `30` entries on
     `cfi-return-to-parent-same-call-site`,
     `cfi-return-to-parent-same-call-site-diffargs`,
     `cfi-return-to-parent-non-call-site-by-vfunc`,
     `cfi-return-to-parent-wrong-call-site-fakefunc`. Before retiring each, run
     `git blame -L <line>,<line> configure.json` and confirm `1aa6928` ("Add the
     RISC-V ISA-CFI build class and the hardware CFI result codes"); if any entry
     blames an earlier commit, STOP and report instead of retiring. These are
     class-era predictions ("the offset sweep's partial write … rejected by the
     function's instrumented epilogue") that no lane has ever delivered — NEMU's
     sweep rows returned 1 at every measured pin and both healed armed lanes deliver
     1 today. The decision the deferral asked for: the generic not-demonstrated `1`
     declarations (delivered on every lane: 1 on x86_64/aarch64/riscv64/armed/
     morello, folded morello values, `290` on both CHERI lanes for diffargs/fakefunc)
     are the measured truth; the aspirational 30s go. After R4:
     same-call-site keeps `{1,251,260,262,267,290}`, diffargs keeps
     `{1,251,262,267,290}`, by-vfunc keeps `{1,267,290,99}`, fakefunc keeps `{1,21,290}`.
     *(Erratum folded 2026-11-22: the draft's by-vfunc set omitted the record's
     live `99` — aarch64-mte HWASan, delivered; the Deliberately-untouched
     doctrine keeps every delivered `99`, so the applied post-set is
     `{1,267,290,99}`.)*

   **Deliberately untouched** (undelivered-by-eleven but generic, pre-class texts —
   the `9645e57` IBT precedent fires on impossible-by-construction codes, not on
   undelivered history): same-call-site's `{251, 260, 262, 267}`, by-vfunc's `267`,
   `cfi-return-to-instruction-in-stack`'s `{267, 19}`, `cfi-return-without-call`'s
   `{16, 266}`, and every `290`/`99` (CHERI/mte-delivered, live).

2. **Step 2: Close-out.** Stage nothing beyond `configure.json`; the commit is the
   registry delta alone (the plan archive rides per the established flow). Do not
   bump any pin, run no lane, build nothing — there is no behavioural surface in
   this cycle.

## Guidance for Tester

0. **Hand-off prerequisite (user, before the round):** copy the eleven newest
   stamps' `results.json` into
   `tmp/verification/2026-11-22-bench-cfi-registry-realignment-stamps/<lane>.json`
   (lanes: `x86_64`, `aarch64`, `aarch64-pa`, `aarch64-bti`, `aarch64-mte`,
   `riscv64`, `riscv64-cfi`, `riscv64-nemu`, `riscv64-nemu-cfi`, `cheri_riscv64`
   @ `20261024T132608Z`, `aarch64-morello` @ `20261024T134855Z` — newest stamp per
   lane under the env repo's `results/<lane>/`). This keeps the round's reads
   in-tree.

1. **Step 1 gates (script `tmp/verification/2026-11-22-bench-cfi-registry-realignment-check.py`):**
   - **G0 (pre-edit baseline):** against the UNEDITED registry, classify all eleven
     snapshot stamps: every delivered non-`1024`/`1025` code is declared or clean-0
     (the gate-green precondition) — EXCEPT the two pre-existing, user-adjudicated
     CHERI rows (2026-10-25 disposition, env repo
     `tmp/reports/2026-10-24-uniform-pin-comparison-snapshot-new-out-of-expect-codes.json`,
     still Open, owner of both: `cheri_riscv64`/`cfi-call-mid-func` delivers `50`, a
     label-address layout fragment that must NOT be declared; `aarch64-morello`/
     `cfi-return-without-call` delivers `260`, deliberately held for one guest-side
     observation; both stamps predate the landing-block fix and the CHERI lanes
     never re-ran — neither record is touched by this cycle, and their classification
     must hold identical pre/post); and each of the 34 entries listed in R1/R2/R4 is
     undelivered across all eleven stamps (the retirement-safety proof), while
     peer-func's `30` IS delivered (`riscv64-cfi`, `riscv64-nemu-cfi`) and its `1`
     IS delivered (`aarch64-morello`) — reword, not retire.
     *(Erratum folded 2026-11-22: the draft's G0 universal was written believing
     eleven-lane gate-green held; it holds at nine lanes and except the two
     adjudicated rows at the CHERI stamps.)*
   - **G1 (post-edit):** re-classify all eleven stamps against the edited registry:
     zero undeclared codes beyond the same adjudicated CHERI set, and every stamp's
     classification is IDENTICAL to G0's
     (retired codes were undelivered, so no lane's clean/declared counts move).
   - **G2:** `riscv64-cfi` and `riscv64-nemu-cfi` remain per-record identical
     (246/246).
   - **G3:** the armed lanes' declared-30 delivery stays 12/19 (the twelve delivering
     records keep their `30` declarations).
   - **G4:** `script/check_catalog.py` exits 0 (registry-only delta — two-way
     equality and count sentences must not move).
   - **G5 (shape):** the registry parses; 246 records; no record or `program` added,
     removed, or renamed; `acc-get-frame-size`'s `expect-results` is `{}`; and an
     era-vocabulary sweep over all `expect-results` texts finds ZERO occurrences of
     "under adjudication", "qemu-side 30 claims are retracted", "deterministic at the
     pin", "wild return path", "the NEMU CFI lane", "under qemu", or "on the qemu
     CFI stamp".
   - **G6 (diff scope):** `git diff --stat` names `configure.json` only.
   - **G7 (blame audit):** the R1/R2-era entries blame `92f7deb`/`216da4e`/`eb19132`
     and the R4 entries blame `1aa6928` (log the blame lines; any outlier is a
     stop-and-report).
   - `make clean` afterwards if anything was built (nothing should be).

## Summary

The 2026-11-22 adjudication (env repo `tmp/research/nemu-divergence-adjudication-2026-11-20.md`)
proved the qemu↔NEMU CFI divergence was QEMU 10.2.1's `trans_sspopchk` CF_PCREL
translator defect (upstream #4118, fixed `6187f92`; release census: everything
≤ 11.1.0 buggy, 11.1.1+ fixed), and the env cycle `0416b29` pinned source-built
qemu 11.1.3 and re-stamped the riscv64 family: the 38-record divergence set went to
zero, `riscv64-cfi` ≡ `riscv64-nemu-cfi` on all 246 records, and the gate evidence
(env repo `tmp/verification/2026-11-22-env-qemu-1113-gate.json`) shows 38 stale
declarations, 0 undeclared, declared-30 delivery 12/19 (was 1/19). The registry's
defect-era declarations — `92f7deb`'s 25 qemu-outcome texts, `216da4e`'s 262 pair,
`eb19132`'s peer-func retraction and open-ended residue set, and `1aa6928`'s four
never-delivered sweep-row 30 predictions — are now both falsified in mechanism and
undelivered on every lane. This cycle retires them surgically (34 entries / 32
records) and rewords peer-func's two surviving entries back to the class-standard
truth. Precedent: `9645e57`'s IBT 290→99 replacement (retire what no lane delivers
and the mechanism condemns); the bar here is stricter — every retired entry is
undelivered across all eleven lanes' newest stamps AND era-attributed by blame.
Catalog equality, result-code vocabulary, and every binary are untouched.

**Post-landing (env repo, separate small cycle — the deferral's closing act):**
bump `BENCH_COMMIT` in `env.sh` to this cycle's commit; sync README's Pins table;
re-run `scripts/common/compare_lanes.py` evidence-mode over the EXISTING 2026-11-22
stamps (no lane re-run: registry-only delta, corpus keys unchanged) asserting
stale 0 / undeclared 0 / gate exit 0; flip README's `mts-write-after-free-stack`
allowance sentence ("stays …" → retired at this commit, re-entry by routine
amendment, exception-class posture kept); retire the deferral through
`/update-and-commit`.

## Repo Mode

*(Erratum folded 2026-11-22: the draft said "Private" — the env-side drafting
session's known mislabel; the detector and the tracked `plans/` precedent both
say this repo is public-mode.)* Public. The commit follows the repo's own
`plans/`-archive precedent (plan draft archived with its `Plan:` footer per the
established flow); no machine-local `tmp/` artifacts are staged. Single
consolidated commit at close per the standing doctrine.

## Document Overrides

None. No record or program is added, removed, or renamed and no result-code constant
is minted or re-meaning-ed, so `doc/test-catalog.html`, README's "Test results"
table, and `doc/architecture.html` have nothing to sync (their hooks fire on
record-set and contract changes, not on `expect-results` text/entry edits).
`INTERNAL.md`'s known drift is unrelated.

## Risks

- **Residue retirement rests on one post-fix stamp** (the phenomenon was itself
  multi-run variable pre-fix). Mitigation: the mechanism is adjudicated and fixed at
  the platform pin (probe p1d: wild SIGILL → clean rc=0), the eleven-lane matrix
  shows 0 everywhere, and the re-entry path is cheap (routine amendment; env README
  keeps record-not-stop). If the user prefers the env README's fresh "allowance
  stays" stance instead, the alternative is keeping the four entries as
  undelivered-open-ended — flag to the user before the round; this plan recommends
  retirement (user-approved 2026-11-22).
- **Sweep-row blame**: if any R4 entry blames an earlier-than-`1aa6928` commit, it
  may document a real historical platform — G7 stops the round rather than guessing.
- **The env README's "allowance stays" sentence** (env repo, lines ~581–592) will
  contradict the retired set between this cycle's landing and the env follow-up's
  documentation round — bounded by one cycle, and the follow-up must touch that
  section anyway for the pin bump.

## Proposed Changes

- `configure.json` — 36 entry operations (34 retirements, 2 rewords) across 32
  records, per the R1–R4 tables above; all other JSON byte-identical.

## Guidance for Planner

- This plan was drafted by the researcher session from the adjudication + gate
  evidence + an eleven-lane declared-vs-delivered matrix + per-entry blame (all
  2026-11-22); re-verify any single disposition against the tree before the round —
  especially the R4 blame precondition.
- The deferral's Issue Log row resolves on G0–G7 green; its file is retired by the
  env repo's follow-up cycle via `/update-and-commit` (cross-cycle hand-off, not
  this repo's rounds).
- Plan archive: `tmp/plans/` while active → tracked `plans/` at close (established
  flow). The draft lives env-side at
  `cpu-sec-test-env/tmp/plans/2026-11-22-bench-cfi-registry-realignment.md`; copy it
  into `benchmark/tmp/plans/` before launching the bench planner.

## History

| Date | Event | Detail |
|------|-------|--------|
| 2026-11-22 | Drafted v1 | Researcher session, from the 2026-11-22 adjudication, the healed restamp's gate evidence, the eleven-lane matrix, and per-entry blame |
| 2026-11-22 | Round complete, all gates green | Combined coder+tester round in the bench session: 36 operations applied (`tmp/apply-registry-realignment.py`), pre 84 / post 103 checks PASS (187 total); reports `…-coder-2026-11-22.json` and `…-tester-2026-11-22.json`; two errata found and folded (by-vfunc post-set's live `99`; G0's CHERI premise vs the two 2026-10-25-adjudicated rows) plus the Repo Mode mislabel corrected |

## Plan Metadata

```json
{
  "plan_id": "2026-11-22-bench-cfi-registry-realignment",
  "target_repo": "cpu-sec-bench (benchmark submodule of cpu-sec-test-env)",
  "drafted_in": "cpu-sec-test-env/tmp/plans/2026-11-22-bench-cfi-registry-realignment.md",
  "created": "2026-11-22",
  "status": "implemented (gates green 2026-11-22, errata folded; awaiting close-out commit)",
  "steps": 2,
  "files_to_modify": ["configure.json", "tmp/verification/2026-11-22-bench-cfi-registry-realignment-check.py"],
  "entry_operations": {"retire": 34, "reword": 2, "records_touched": 32},
  "source_commits_reversed": ["92f7deb", "216da4e", "eb19132", "1aa6928 (partial: sweep-row 30 predictions only)"],
  "evidence_bases": [
    "cpu-sec-test-env/tmp/research/nemu-divergence-adjudication-2026-11-20.md",
    "cpu-sec-test-env/tmp/verification/2026-11-22-env-qemu-1113-gate.json",
    "eleven-lane newest-stamp declared-vs-delivered matrix (2026-11-22)",
    "per-entry git blame on configure.json (2026-11-22)"
  ],
  "closing_condition": "env follow-up cycle bumps BENCH_COMMIT to this cycle's commit, gate re-run over existing stamps is green, deferral retired via /update-and-commit",
  "free_mode_assessment": "Operable provided the Guidance-for-Tester Step-0 stamp pre-staging is done at hand-off; without it Step 1 reads outside the round's PWD"
}
```
