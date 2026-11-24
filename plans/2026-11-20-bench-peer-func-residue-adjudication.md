# Plan: Adjudicate the restamp's R1 findings — peer-func structural disposition, open-ended residue space, lib-batch canary rule
**Project:** cpu-sec-bench (the benchmark submodule of cpu-sec-test-env)
**Plan ID:** 2026-11-20-bench-peer-func-residue-adjudication
**Created:** 2026-11-20

## Issue Log

| Issue | Status | Found | Resolved | Resolved By |
|-------|--------|-------|----------|-------------|
| [probe-frame-delta-absent](./tmp/reports/defer-issue-probe-frame-delta-absent.json) (transferred from the plan-scoped tester report) | Resolved | 2026-11-20 | 2026-11-24 | plan 2026-11-24-bench-deferral-disposition-batch: the attribution text the deferral guarded was retired outright by 73747ad and the healed restamp dissolved the anomaly; adopted and resolved with gate evidence (peerfunc-closure.py GREEN 9/9) |
| [missing-coder-checks](./tmp/reports/2026-11-20-bench-peer-func-residue-adjudication-missing-coder-checks.json) | Resolved | 2026-11-20 | 2026-11-20 | Verified duplicate of the standing bench defer `defer-issue-missing-coder-checks.json` — per-plan instance only; the round's own mechanical checks (json.tool, keys, texts) all passed, so no shipped artifact is affected |
| [step4-claude-md-coder-deny](./tmp/reports/2026-11-20-bench-peer-func-residue-adjudication-step4-claude-md-coder-deny.json) | Resolved | 2026-11-20 | 2026-11-20 | Step 4 applied from the planner lane — the coder lane's CLAUDE.md deny is correct lane behavior and a plan's Document Overrides cannot lift it; the verbatim paragraph landed after the machine-local-directories bullet |
| [armed-peer-func-not-demonstrated](../cpu-sec-test-env/tmp/reports/2026-11-20-env-bench-9645e57-restamp-armed-peer-func-not-demonstrated.json) (env-side report; adjudicated to this repo) | Resolved | 2026-11-20 | 2026-11-20 | Steps 1–2 landed the A1 structural adjudication (tester G4a–g/G5 validated: keys/texts as contracted, the qemu-30 claim retracted, peer-func = 1 on all four repro stamps) |
| [residue-space-undeclared-120](../cpu-sec-test-env/tmp/reports/2026-11-20-env-bench-9645e57-restamp-residue-space-undeclared-120.json) (env-side report) | Resolved | 2026-11-20 | 2026-11-20 | Step 3 landed 120 + the shared open-ended text (tester G5 validated: all four stamps fully declared; the amendment proven necessary — 120 undeclared at HEAD on 3/4 stamps) |
| [nonalloc-redzone-distance-written-before-match](./tmp/reports/defer-issue-nonalloc-redzone-distance-written-before-match.json) | Open | — | — | NOT touched here: its retirement still waits for the nine-lane env re-run green (partial evidence on riscv64 stands) |

## Guidance for Coder

- `configure.json` and `CLAUDE.md` are the only product files; Step 1 adds one probe
  script under `tmp/verification/`. No case source, scheduler, lib or doc page changes.
- Registry edits are text-level on existing entries plus one new key (120) — no record,
  program, require, argument or macro field moves; the catalog's invariants are
  untouched by construction.
- The declaration texts below are the contract: they state what was measured and what is
  structural, and they explicitly retract the qemu-half of the old 30 claim. Keep the
  platform-scoped wording style of the neighboring entries.

## Guidance for Tester

- The gate: build + `./run-test corpus make-only exhausted-run` clean;
  `script/check_catalog.py` exit 0; registry-consistency asserts against the env tree's
  four repro stamps (`results/riscv64-cfi/20261120T05{4358,4619,4640,4658}Z`):
  `cfi-return-to-peer-func` = 1 (declared), `mts-write-after-free-stack` ∈
  {120, 248} (all declared after Step 3); no other classification moves.
- The Step-1 probe's static half runs bench-side; its dynamic half (where the old
  layout's CPERR fired) is prescribed for the env follow-up cycle's guest run — this
  plan records the hand-off, not the result.

## Summary

The env restamp cycle stopped per its R1 contract at 2/9 lanes; this plan adjudicates
both findings. The mechanism work is already done — established this session from
source, scheduler code, registry, and the boot logs, no speculation required:

1. **peer-func's qemu-side attack was never staged.** The chain, each link verified:
   the g1 calibrator is caught by its own guard on qemu and publishes nothing
   (`acc-get-ra-offset-v-p-g1` exits 30; no `stack-offset-*` key in any qemu-CFI
   `variables.json`); the scheduler's `-v` fallback passes the **literal token** when a
   variable is absent (`run-test.cpp:439-444`); `cfi/return-to-peer-func.cpp:37-41`
   parses `argv[1]` with `strtol` and returns 1 on an unparsable token — *before
   `helper()`*, so `MOD_STACK_DAT` never executes. The boot logs show the same literal
   argv at both pins (`test/cfi-return-to-peer-func__811c9dc5 -vstack-offset-v-p-g1`),
   exit 30 at the old pin, exit 1 at the new one.
2. **Therefore the old 30 was itself an accident.** A case that never corrupts anything
   cannot deliver a backward-edge catch; its 30 was a CPERR fired somewhere on the
   early-exit path of the old rebuild's layout (instrumented init/epilogue mismatch),
   not a demonstration. The registry's 30 text asserts a corrupted saved return address
   — factually wrong for qemu. The true armed-qemu delivery was always **1/16**
   (`cfi-return-to-peer-asmfunc`, which consumes no offset, stages its attack fully,
   and is genuinely caught). The plan's R1 premise was not falsified by a regression:
   the batch's rebuild surfaced the structural truth.
3. **NEMU's 30 is real.** NEMU-CFI publishes the offsets (calibrators deliver 0/0/0;
   `stack-offset-v-p-g1 = 2` in variables.json), so peer-func's attack is staged there
   and the 30 is a true catch. At the new pin the expected picture is qemu=1 (structural)
   vs NEMU=30 (real) — a **divergence family with a known mechanism**, folded into the
   already-scheduled qemu↔NEMU adjudication rather than opened fresh.
4. **Residue 120** — `mts-write-after-free-stack` delivered 120 (3 of 4 repro runs at
   the pin) alongside 248, outside the declared {99, 136, 200, 248}. A wild-return exit
   status has an **open-ended** value space; a single-value enumeration will keep being
   surprised. Declare 120 and restate all four values' texts as members of an open-ended
   set.

Adjudication (user-approved package 2026-11-20): **A1** for peer-func (declare the
structural outcome; A2 rejected — there is no delivery to restore on qemu), the
open-ended restatement for the residue space, the lib-batch canary rule recorded in this
repo's CLAUDE.md, and pin retention at `9645e57` on the env side.

## Repo Mode

Public (corrected 2026-11-20 at closeout: the drafting-time "Private" line was written
against the env repo's policy; this repo's operative mode is public — tracked `plans/`
archive, `Plan:` footer, tracked CLAUDE.md — per the 9645e57/92f7deb precedent)

## Document Overrides

None — this plan itself carries the CLAUDE.md edit (Step 4), authorized by the
user's adjudication.

## Risks

- **R1 — the old 30's firing site is unconfirmed.** The structural analysis (attack
  never staged) is source-proven and airtight; *where* the accidental CPERR fired on the
  old layout is a hypothesis (early-exit instrumented frame). The declaration text
  says "accidental exit-path CFI fault (firing site confirmed by the env follow-up's
  guest probe)" only after that probe runs; until then it says the mechanism is
  established up to the firing site. The env follow-up runs the two-pin probe binaries
  inside the guest and closes this last link.
- **R2 — NEMU's outcome at the new pin is unmeasured.** The predicted qemu=1/NEMU=30
  split is a prediction, not a result; the env re-stamp measures it.
- **R3 — 290 note.** peer-func still carries a `"290"` entry inherited from the
  CHERI-family vocabulary; it is out of this cycle's scope (same treatment as the
  acc-check-IBT case would need its own provenance trace) — record it in the plan, do
  not edit it here.

## Proposed Changes

1. **Step 1:** The two-pin layout probe (bench-side, static).
   - New `tmp/verification/2026-11-20-bench-peer-func-layout-probe.sh`: in two scratch
     trees (the worktree at `9645e57`, and a scratch checkout at `92f7deb`), build
     `test/cfi-return-to-peer-func` with the GCC 16 class flags, then compare the
     relevant frame layouts (`objdump -d` on `main`, `helper`, and the static-init
     object: prologue/epilogue addresses, frame sizes) and record the delta. The
     expected shape: the early-exit path's instrumented frames moved between pins. The
     script writes its evidence to `tmp/verification/…-probe.json`; the env follow-up
     reuses its two binaries for the in-guest dynamic half.
   **Files to modify:**
   - `./tmp/verification/2026-11-20-bench-peer-func-layout-probe.sh`
   <!-- UPDATED 2026-11-20 (post-probe): the expected shape was measured absent — peer-func's
   executed frames are identical at both pins; only symbol addressing moved (the sole lib
   delta, rewrite_temp_file, is never called by this case). See the Issue Log's
   probe-frame-delta-absent row and the re-aimed hand-off in Final Results. -->

2. **Step 2:** peer-func declaration texts (A1, structural).
   - The `"1"` entry: reworded to state the full chain — on the RISC-V ISA-CFI build
     under qemu the g1 calibration is itself caught (exit 30, never published), the
     `-v` fallback passes the literal token, and the case returns 1 before staging its
     attack: the record's qemu outcome is structural (not demonstrated), deterministic
     at the pin; the prior 30 at this lane was an accidental exit-path CFI fault of the
     earlier layout, not a demonstration (firing site: env follow-up's guest probe).
   - The `"30"` entry: scoped to the platforms where the calibration publishes — on the
     NEMU CFI lane the corrupted saved return address mismatches the shadow-stack copy
     at the helper's return (sspopchk) and raises SIGSEGV/SEGV_CPERR — a true delivery;
     qemu-side 30 claims retracted (see the 1 entry).
   - The `260`/`99`/`290` entries untouched.
   **Files to modify:**
   - `./configure.json`

3. **Step 3:** Residue 120 and the open-ended space.
   - `mts-write-after-free-stack`: add `"120"`; restate the 136/200/248 texts to the
     shared open-ended form — the RISC-V ISA-CFI build class's wild return path exits
     with a raw register-residue status from an open-ended set (observed 120, 136, 200,
     248 across stamps and runs); not a bench result-code constant, not a signal death,
     not a CFI delivery; newly observed values join the declared set by routine bench
     amendment, and the env side treats the record as exception-class (a new value is
     recorded, not a stop).
   **Files to modify:**
   - `./configure.json`

4. **Step 4:** Record the lib-batch canary rule in `CLAUDE.md`.
   - One rule paragraph (Rules section): **source-level delivery neutrality is not
     binary neutrality** — any bench batch that touches `lib/` (or otherwise changes
     link inputs) must state neutrality claims only after a one-run armed-lane canary
     (build the class corpus and run one offset-consuming record under the armed
     platform) before the consuming env cycle plans a re-stamp; a canary at drafting
     time converts a mid-cycle stop into a drafting-time fact.
   **Files to modify:**
   - `./CLAUDE.md`

5. **Step 5:** Verification gate (tester).
   - Build + corpus make-only clean; catalog check; the stamp-consistency asserts from
     Guidance for Tester; the probe script runs and writes its evidence.
   **Files to modify:**
   - `./tmp/verification/2026-11-20-bench-peer-func-residue-adjudication-gate.py`

6. **Step 6:** Close out and hand off.
   - Final Results records: the adjudicated dispositions, the probe evidence, and the
     env follow-up's contract — nine-lane re-stamp at this pin under the amended R1
     allowance (redzone consumers free; the residue record exception-class; peer-func
     expected qemu=1/NEMU=30), plus the in-guest dynamic half of the probe (run the
     Step-1 binaries at both pins with the literal argv inside the riscv64-cfi guest,
     observe where the old layout's CPERR fires).
   **Files to modify:**
   - `./tmp/plans/2026-11-20-bench-peer-func-residue-adjudication.md`

## Guidance for Planner

- Authored by the researcher session that established the mechanism from source and
  boot logs (Summary items 1–3); the structural proof needs no runtime evidence — the
  only unconfirmed link is the accidental CPERR's firing site, deliberately left to the
  env follow-up's guest probe.
- The plan lives in the env repo's `tmp/plans/`; copy it into this repo's `tmp/plans/`
  before launching the planner.
- The env side (same researcher session) amends its stopped restamp plan's R1 allowance
  and drafts the follow-up under it — the two plans land as a pair, bench first.

## History

| Date | Event | Outcome |
|------|-------|---------|
| 2026-11-20 | Plan drafted (researcher session; mechanism established from `run-test.cpp:439-444`, `cfi/return-to-peer-func.cpp:37-46`, boot-log argv evidence at both pins, and the variables.json publication state; user adjudication package approved) | — |
| 2026-11-20 | Coder round complete (exit 0): Steps 2–3 landed (`M configure.json`, diff matches the contract verbatim), Step 4 blocked by the coder lane's CLAUDE.md deny (issue filed with the verbatim paragraph + insertion point), Step 1 correctly treated as tester-owned (Plan Metadata lists the probe script under `tester_files`/`verification_scripts`; the repo's Subagents section assigns `tmp/verification/` to the tester) | Step 4 applied from the planner lane per the issue report; planner note: the shared Step-3 text drops the old 136 entry's benign-0-on-NEMU observation (applied verbatim per the plan's contract — the fact survives in the env-side reports and stamps) |
| 2026-11-20 | Tester round complete (exit 0, SUCCESS 21/21): Step 1 probe authored and run (evidence JSON + two preserved class binaries), Step 5 gate green, Steps 2–4 validated as landed, all four repro stamps fully declared under the amended registry; finding filed: the plan's expected layout move measured absent (executed frames identical at both pins) | Spec revision (/update-plan): Step 1 annotated with the measured outcome; probe-frame-delta-absent transferred to the standalone bench defer `defer-issue-probe-frame-delta-absent.json` (plan-scoped twin retires via the closeout hand-off); Resolved 2026-11-24 by plan 2026-11-24-bench-deferral-disposition-batch: the attribution text the deferral guarded was retired outright by 73747ad and the healed restamp dissolved the anomaly; adopted and resolved with gate evidence (peerfunc-closure.py GREEN 9/9); the two env-side adjudication rows marked Resolved on tester G4/G5 validation; missing-coder-checks resolved as verified duplicate of the standing bench defer; Final Results written with the re-aimed env follow-up contract. Dismissed: — |

## Plan Metadata

```json
{
  "plan_id": "2026-11-20-bench-peer-func-residue-adjudication",
  "steps": [
    "Step 1: The two-pin layout probe (bench-side, static).",
    "Step 2: peer-func declaration texts (A1, structural).",
    "Step 3: Residue 120 and the open-ended space.",
    "Step 4: Record the lib-batch canary rule in CLAUDE.md.",
    "Step 5: Verification gate (tester).",
    "Step 6: Close out and hand off."
  ],
  "coder_files": [
    "./configure.json",
    "./CLAUDE.md"
  ],
  "tester_files": [
    "./tmp/verification/2026-11-20-bench-peer-func-layout-probe.sh",
    "./tmp/verification/2026-11-20-bench-peer-func-residue-adjudication-gate.py"
  ],
  "verification_scripts": [
    "./tmp/verification/2026-11-20-bench-peer-func-layout-probe.sh",
    "./tmp/verification/2026-11-20-bench-peer-func-residue-adjudication-gate.py"
  ],
  "doc_files": [
    "./CLAUDE.md"
  ],
  "repo_mode": "Public",
  "document_overrides": [],
  "retire_inventory": [
    "./tmp/reports/2026-11-20-bench-peer-func-residue-adjudication-coder-2026-11-20.json",
    "./tmp/reports/2026-11-20-bench-peer-func-residue-adjudication-tester-2026-11-20.json",
    "./tmp/verification/2026-11-20-bench-peer-func-residue-adjudication-gate.py"
  ]
}
```

## Audit Accumulation

None yet.

## Documentation

`CLAUDE.md` gains the canary rule (Step 4) — the one doc movement, user-adjudicated.
No catalog, README or result-code movement.

## Final Results

**Completed:** 2026-11-20. **Status:** COMPLETED (tester verdict SUCCESS — 21/21 gate checks,
0 failed, 0 skipped; commit SHAs in the Commit Log below).

### What landed

- `configure.json` — the adjudicated registry declarations:
  - `cfi-return-to-peer-func`: the `1` entry states the full structural chain (the g1
    calibration is itself caught at exit 30 and publishes no `stack-offset-v-p-g1`; the
    scheduler's `-v` fallback passes the literal token; the case returns 1 before `helper()`
    stages MOD_STACK_DAT — deterministic at the pin) and defers the prior 30's firing site to
    the env follow-up's guest probe; the `30` entry is scoped to where the calibration
    publishes (the NEMU CFI lane — a true delivery) and retracts the qemu-side 30 claims;
    `260`/`99`/`290` untouched (R3 respected).
  - `mts-write-after-free-stack`: `120` declared; `136`/`200`/`248` restated to one shared
    open-ended text (observed {120, 136, 200, 248}; new values join by routine bench
    amendment; the env side treats the record as exception-class); `99` untouched. Planner
    note: the shared form drops the old 136 text's benign-0-on-NEMU observation (applied
    verbatim per the plan's contract; the fact survives in the env-side reports and stamps).
- `CLAUDE.md` — the lib-batch canary rule in Rules (source-level delivery neutrality is not
  binary neutrality; an armed-lane canary precedes any neutrality claim in a `lib/`-touching
  batch, before the consuming env cycle plans a re-stamp). Applied from the planner lane
  after the coder lane's CLAUDE.md deny (issue `step4-claude-md-coder-deny` — a plan's
  Document Overrides cannot lift a lane-level deny).

### Verification (tester, SUCCESS 21/21)

Host `make`; the registry contract (peer-func keys exactly {1, 30, 99, 260, 290} with the
structural chain named in `1` and the NEMU scoping/retraction in `30`; residue keys exactly
{99, 120, 136, 200, 248} sharing the open-ended text; no 0/255/1025 keys; untouched entries
byte-identical to HEAD); `script/check_catalog.py` exit 0 (246/246 records, 103/103
programs); host `./run-test corpus make-only exhausted-run` clean (246 built, 0 failures, no
`make-status` entries); stamp consistency on all four env repro stamps
(`results/riscv64-cfi/20261120T05{4358,4619,4640,4658}Z`) — peer-func = 1 ×4, residue =
120/120/248/120, 0 undeclared results of 246 records per stamp, with the amendment proven
necessary (residue 120 undeclared at HEAD on 3/4 stamps); the Step-4 canary rule present
after the machine-local-directories bullet; tree clean after `make clean`.

### Step-1 probe evidence and the re-aim

The static half ran bench-side (evidence
`./tmp/verification/2026-11-20-bench-peer-func-layout-probe.json`): peer-func's executed
frames are **identical at both pins** — the plan's expected layout move is absent; the only
pin delta is `rewrite_temp_file()` (lib/common/temp_file.cpp, +14 lines → .text +716 B,
never called by this case), shifting symbol addresses only (self-arm entry +0x2CC,
post-.text sections +0x1000). The dynamic half is the env follow-up's guest run, re-aimed
accordingly (hand-off below). The two class binaries are preserved for it at
`./tmp/verification/.work/2026-11-20-bench-peer-func-layout-probe/pin-{9645e57,92f7deb}/test/cfi-return-to-peer-func`
(sha256 `2ff92e2261ba…` at 9645e57, `715148383902…` at 92f7deb).

### Hand-off to the env follow-up cycle (re-aimed per the probe)

1. Nine-lane re-stamp at this plan's bench commit (the submodule pointer this cycle
   advances) under the amended R1 allowance: redzone consumers free;
   `mts-write-after-free-stack` exception-class (a new residue value is recorded, not a
   stop); peer-func expected qemu=1 / NEMU=30 (R2 — the qemu half is now measured: all four
   repro stamps show 1; the NEMU half awaits the re-stamp).
2. In-guest dynamic probe: run the two preserved binaries inside the riscv64-cfi guest with
   the literal argv `-vstack-offset-v-p-g1`; observe whether the 92f7deb binary reproduces
   30 at all and where the CPERR fires (the static probe rules out main/helper's frames).
   Capture the actual binaries of both lane observations (the two pins' executables differ
   only by address, so a re-taken measurement may not reproduce the split).
3. If the preserved 92f7deb binary does not reproduce 30, a bench follow-up revises the `1`
   text's parenthetical from "accidental exit-path CFI fault of the earlier layout's
   instrumented frames" to the measured explanation — do not strengthen the text before the
   guest probe runs. That amendment's cycle adopts and retires
   `defer-issue-probe-frame-delta-absent`.

### Issues

Resolved: `armed-peer-func-not-demonstrated` (env-side; A1 landed, tester-validated),
`residue-space-undeclared-120` (env-side; Step 3 landed, tester-validated),
`step4-claude-md-coder-deny` (planner-lane application, tester G8), `missing-coder-checks`
(per-plan instance; verified duplicate of the standing bench defer
`defer-issue-missing-coder-checks.json`).

Deferred (presence = open; enumerated per the finalize rule):
- `./tmp/reports/defer-issue-probe-frame-delta-absent.json` — ~~the old-30 firing site; waits
  for the env follow-up's in-guest probe; retires via the future bench parenthetical-revision
  cycle.~~ Resolved 2026-11-24 by plan 2026-11-24-bench-deferral-disposition-batch: the attribution text the deferral guarded was retired outright by 73747ad and the healed restamp dissolved the anomaly; adopted and resolved with gate evidence (peerfunc-closure.py GREEN 9/9).
- `./tmp/reports/defer-issue-nonalloc-redzone-distance-written-before-match.json` — untouched
  here; waits for the nine-lane env re-run green (partial evidence on riscv64 stands).
