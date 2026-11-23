# Plan: Bench scheduler safety batch — bound argv_conv, initialise read-cross-segment's tc

**Project:** cpu-sec-bench (the `benchmark/` submodule of cpu-sec-test-env)
**Plan ID:** 2026-11-23-bench-scheduler-safety-batch
**Created:** 2026-11-23

## Issue Log

| Issue | Status | Found | Resolved | Resolved By |
|-------|--------|-------|----------|-------------|
| [argv-conv-bounds](../../tmp/reports/defer-issue-argv-conv-bounds.json) | Resolved | 2026-10-18 | 2026-11-23 | Step 1 — bounds check landed (guards before each pool copy: index `i >= 32`, length `>= 256`, named `Parse abnormality` fail-fast, exit 1). The deferral's numbers were stale exactly as this plan noted (pool `[32][256]` since `a09f570`); G2 proved the boundary: a 255-byte argument and a 32-item vector succeed, a 256-byte argument and a 33-item vector reject with the named message and exit exactly 1. Retires at close via user hand-off. |
| [read-cross-segment-uninitialised-tc](../../tmp/reports/defer-issue-read-cross-segment-uninitialised-tc.json) | Resolved | 2026-11-20 | 2026-11-23 | Step 2 — `tc = '?'` landed in the house sentinel form (the `rv = 1` precedent's shape, comment verbatim); the case rebuild no longer emits the `-Wmaybe-uninitialized` naming `tc`. Retires at close via user hand-off. |

## Guidance for Coder

- This is a **runner-only** change: `scheduler/run-test.cpp` is not a link input of
  any case binary, so the lib-touch canary rule does not fire — neutrality is
  structural. The behavioural evidence is the consuming env cycle's nine-lane
  re-stamp (plan `2026-11-23-env-bench-scheduler-restamp-and-script-hardening.md`),
  which asserts every lane's recorded codes byte-identical. State that as the
  hand-off, not as a result.
- Match the tree's style; the registry, test sources, `lib/` and `Makefile` are
  untouched. JSON byte-identical (nothing in `configure.json` moves).
- No result-code contract change: the reject path fails the scheduler outright
  (fail-fast, its existing "Parse abnormality" style) — it mints no exit code.

1. **Step 1:** Bound `argv_conv` (`scheduler/run-test.cpp:540-546`).
   - The pool is `char arg_pool[32][256]` (line 36, comment: "the maximal is 32
     256-byte long arguments") and `char * gargv[33]`. Before each `strcpy`:
     reject when `i >= 32` (pool/gargv index exhaustion — `gargv` needs the NULL
     terminator slot, so `i` must stay `<= 31` to write `gargv[i] = NULL` at
     line 545 safely) or when the string is `>= 256` bytes (`strlen`), failing
     with a named, self-explanatory message on stderr and a non-zero exit — the
     scheduler's existing fail-fast form (cf. the "Parse abnormality" aborts),
     e.g. `Parse abnormality: argument N exceeds the scheduler's 32x256 argv pool`.
   - In-range behavior must be byte-identical: the checks are pure preconditions;
     no reformatting of the surrounding lines beyond the added guards.
   **Files to modify:**
   - `scheduler/run-test.cpp`
2. **Step 2:** Initialise `tc` (`mss/read-cross-segment.cpp:24`).
   - `char tc;` → `char tc = '?';` with the sibling sentinel comment, matching the
     `rv` fix's house form (`int rv = 1; // no branch ran: an out-of-range
     selector is not demonstrated` — same file, line ~44): e.g.
     `char tc = '?'; // no des_type branch ran: an out-of-range selector is not demonstrated`.
   - Scope note (do not widen): with `tc` initialised, an out-of-range `des_type`
     still yields `pdes == NULL` and a garbage `distance` downstream — the same
     accepted residual the `rv` fix carries; shipped selectors are all in range
     (the tester's gate asserts this). Do not redesign the selector handling.
   **Files to modify:**
   - `mss/read-cross-segment.cpp`

## Guidance for Tester

- **G1 — in-range neutrality (the load-bearing gate):** in a scratch bench copy
  under `tmp/verification/` (the pin-scratch pattern of the 2026-11-20 peer-func
  probe), apply the diff and run the scheduler natively over a representative
  record subset (x86_64, `fast-run` over a handful of records spanning set-var,
  `-v` consumers and range records); assert the recorded codes equal the current
  x86_64 stamp's codes for the same records (`results/x86_64/20261120T112333Z` in
  the env tree — snapshot it into scratch first, keeping the round offline-safe).
- **G2 — rejection proof:** in the same scratch, inject a synthetic record whose
  expanded arguments exceed the pool (one argument ≥ 256 bytes, and a second case
  with > 32 arguments); assert the scheduler fails with the named message and
  non-zero exit, never a crash (no SIGSEGV — the whole point).
- **G3 — tc gate:** every shipped `read-cross-segment` record's arguments stay in
  the handled selector ranges (all three axes 0–3) across the full registry; and
  the initialised-constant form matches the house sentinel comment style.
- **G4 — diff scope:** `git diff --stat` names `scheduler/run-test.cpp` and
  `mss/read-cross-segment.cpp` only; no registry, lib, Makefile or doc change;
  `script/check_catalog.py` exit 0.
- **G5 — no canary needed, stated:** the diff names no `lib/` file and no case
  link input; record that check explicitly (the bench CLAUDE.md canary rule's
  trigger does not fire).
- `make clean` before leaving the tree if anything was built.

## Summary

Two scheduler-level defects, both latent, both with precise filed fixes:

1. **`argv-conv-bounds`** — `argv_conv()` copies the command and every argument
   into the fixed `arg_pool[32][256]` pool with unchecked `strcpy`: no bound on
   argument count (>31 leaves no NULL slot) or length (≥256 overflows the slot).
   Unreachable from the shipped registry (short literals and integers), but the
   pool has already been widened once by hand (`64 → 256` at `a09f570`, corpus
   mode) — the mechanism that forces the next overflow is live. The scheduler is
   the most-shared binary in the workspace: every lane executes it over an
   adversarial-by-design corpus. Fix: precondition checks + named fail-fast
   reject; in-range behavior untouched.
2. **`read-cross-segment-uninitialised-tc`** — `char tc;` is set only by the
   `des_type` switch; an out-of-range selector leaves stack garbage flowing into
   `read_by_index`. Fix: initialise in the house sentinel style (the file's own
   `rv = 1` precedent), scope unchanged.

The consuming env cycle (`2026-11-23-env-bench-scheduler-restamp-and-script-hardening.md`)
bumps the pin and re-stamps all nine lanes — the byte-identical-codes assertion
there is this batch's behavioural evidence. Precedent: `9645e57`'s sentinel batch
(same file, same defect class, same gate shape).

## Repo Mode

Private. Commit messages carry no tooling attribution; no plan/tmp artifacts
staged. Single consolidated commit at close per the standing doctrine.

## Document Overrides

None required: no record or program change (catalog untouched), no result-code
contract change (the reject path mints no code; it aborts), no `lib/` change.
Optional one-liner if the bench planner deems it due: `doc/architecture.html`'s
scheduler step 2 (argument expansion) gains the pool bound — a keep-in-sync
judgment, not a hook.

## Risks

- The rejection bound numbers: assert against **256** (the current pool), not the
  deferral's stale 64 — G2 must exercise the real boundary (a 255-byte argument
  succeeds, a 256-byte one rejects; 32 arguments succeed, 33 reject).
- The scratch native run (G1) must not leak into the real bench worktree:
  scratch copy only, `make clean` after, and the real tree stays clean for the
  env cycle's deploy preflight.

## Proposed Changes

- `scheduler/run-test.cpp` — argv pool bounds + named reject (Step 1).
- `mss/read-cross-segment.cpp` — `tc` initialisation in the house style (Step 2).

## Guidance for Planner

- Authored by the researcher session 2026-11-23 from the filed deferrals, a live
  read of `argv_conv` (the pool is `[32][256]` today — `a09f570` widened it after
  the deferral's 64-byte wording) and `read-cross-segment.cpp`'s selector flow,
  and the `9645e57` sentinel precedent.
- Runs as the bench repo's cycle: this draft lives env-side at
  `cpu-sec-test-env/tmp/plans/2026-11-23-bench-scheduler-safety-batch.md`; copy it
  into `benchmark/tmp/plans/` before launching the bench planner.
- The successor env plan (`2026-11-23-env-bench-scheduler-restamp-and-script-hardening.md`,
  same pass) consumes this cycle's commit: its pin bump, the twelve hardening
  items of `defer-issue-lane-script-hardening-batch`, and the nine-lane re-stamp
  that carries this batch's behavioural evidence. Sequence: this plan lands first.

## History

| Date | Event | Detail |
|------|-------|--------|
| 2026-11-23 | Drafted v1 | Researcher session, from the filed deferrals + live code reads + the a09f570 widening provenance |
| 2026-11-23 | Coder+tester round | Both steps applied in one session (combined round; reports filed separately). G1: 246/246 recorded codes byte-identical to the x86_64 stamp `20261120T112333Z` in the pin-scratch native exhausted-run (jitter-class record matched at 0). G2: all four pool-excess proofs green (boundary successes 255 B / 32 items; rejects 256 B / 33 items, exit exactly 1, named message, no recording). G3: all 24 shipped cross-segment invocations carry literal selector triples in 0–3; sentinel lines verbatim; the deferral's `-Wmaybe-uninitialized` on `tc` gone; scheduler builds warning-clean. G4: diff names the two planned files only; `check_catalog.py` exit 0. G5: no `lib/` file; one plan-text erratum recorded (G5's "no case link input" vs Step 2's own-binary link-input status — see the tester report). Scratch `make clean`ed; real tree artifact-free. Awaiting commit hand-off. |

## Plan Metadata

```json
{
  "plan_id": "2026-11-23-bench-scheduler-safety-batch",
  "target_repo": "cpu-sec-bench (benchmark submodule of cpu-sec-test-env)",
  "drafted_in": "cpu-sec-test-env/tmp/plans/2026-11-23-bench-scheduler-safety-batch.md",
  "created": "2026-11-23",
  "status": "implemented-gates-green-awaiting-commit",
  "steps": 2,
  "files_to_modify": ["scheduler/run-test.cpp", "mss/read-cross-segment.cpp"],
  "deferrals_closed": ["argv-conv-bounds", "read-cross-segment-uninitialised-tc"],
  "successor": "2026-11-23-env-bench-scheduler-restamp-and-script-hardening (pin bump + script hardening + nine-lane re-stamp)",
  "canary": "not required (no lib/link-input change); the re-stamp is the behavioural evidence",
  "free_mode_assessment": "Operable — every step is in-tree (bench scratch copies, make, native run-test, python3); no network, no MCP"
}
```
