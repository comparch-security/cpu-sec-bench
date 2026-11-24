# Plan: Bench deferral disposition batch — resolve or disposition the seven open defer-issue reports

**Plan ID:** 2026-11-24-bench-deferral-disposition-batch
**Created:** 2026-11-24

## Issue Log

Rows ordered newest-first (latest issues at top). New issues are prepended; resolved issues stay in place with updated status.

| Issue | Status | Found | Resolved | Resolved By |
|-------|--------|-------|----------|-------------|
| [plan-text-stale-gate-counts](./tmp/reports/2026-11-24-bench-deferral-disposition-batch-plan-text-stale-gate-counts.json) | Resolved | 2026-11-24 | 2026-11-24 | planner — plan-text fix in this revision (Proposed Changes Step 1 verify line now 25/25 / RED 16/25; Plan Metadata steps[1] now "four-line"); deterministic grep check |
| [step2-line-count-wording](./tmp/reports/2026-11-24-bench-deferral-disposition-batch-step2-line-count-wording.json) | Resolved | 2026-11-24 | 2026-11-24 | planner — plan-text fix in this revision ("five-line" → "four-line" in Proposed Changes Step 2; the guidance's anchor was already correct); deterministic read check |
| [probe-frame-delta-absent](./tmp/reports/defer-issue-probe-frame-delta-absent.json) | Resolved | 2026-11-20 | 2026-11-24 | planner — resolved by intervening work (73747ad retired the attribution outright; healed restamp dissolved the anomaly); evidence gate `./tmp/verification/2026-11-24-bench-deferral-disposition-batch-peerfunc-closure.py` GREEN 9/9 |
| [missing-coder-checks](./tmp/reports/defer-issue-missing-coder-checks.json) | Won't fix | 2026-11-20 | — | planner — user-confirmed won't-fix 2026-11-24 (AskUserQuestion): the referenced plan 2026-11-20-bench-correctness-deferrals-batch is terminal, its round already ran equivalent mechanical checks, the tagging rule is standing planner doctrine; this plan's `/update-and-commit` hand-off retires the report |
| [cheri-evidence-unavailable](./tmp/reports/defer-issue-cheri-evidence-unavailable.json) | Resolved | 2026-10-25 | 2026-11-24 | tester — Step 2's skip-row retirement confirmed GREEN 9/9 incl. check_catalog rc 0 (report [tester-2026-11-24](./tmp/reports/2026-11-24-bench-deferral-disposition-batch-tester-2026-11-24.json)); Step 3's SDK legs ran GREEN 9/9 pre-round (planner Evidence) |
| [internal-md-drift](./tmp/reports/defer-issue-internal-md-drift.json) | Resolved | 2026-10-24 | 2026-11-24 | planner — Step 6's frozen-record header landed (note-only +10-line diff, harness-approved per the user's adjudication); the deferral's alternative disposition (frozen-record header) is exactly what shipped |
| [nonalloc-redzone-distance-written-before-match](./tmp/reports/defer-issue-nonalloc-redzone-distance-written-before-match.json) | Resolved | 2026-10-23 | 2026-11-24 | planner — resolved by intervening work (9645e57's overwrite-on-match); evidence gate `./tmp/verification/2026-11-24-bench-deferral-disposition-batch-redzone-resolution.py` GREEN 16/16 incl. the synthetic i>0-match the deferral thought needed a lane |
| [makefile-arch-parse-order-residual](./tmp/reports/defer-issue-makefile-arch-parse-order-residual.json) | Resolved | 2026-10-19 | 2026-11-24 | tester — Step 1's hoist confirmed on the post-change tree: gate GREEN 25/25 with all nine defect assertions flipped, lane-form regressions byte-identical, incremental no--B lane-cheri dry-run names only lib/cheri_riscv64/indepassembly.* (report [tester-2026-11-24](./tmp/reports/2026-11-24-bench-deferral-disposition-batch-tester-2026-11-24.json)) |

Not adopted (stays standalone on disk, presence = open): `windows-msvc-objdump-passthrough-verification` — user adjudicated "keep deferred" 2026-11-24 (no Windows/MSVC host exists in this workspace; a future Windows run or an explicit drop decision retires it).

## Guidance for Coder

**Files to modify:** `Makefile`, `configure.json`. Nothing else — no docs, no test files.

**Step-by-step with verification:** each step above has coder checks tagged `(auto)` or `(scripted)`. The coder self-verifies `(auto)` checks and runs the provided script for `(scripted)` checks. Tester owns the behavioral checks. See coder Prime Directive 4.

1. **Step 1** — exact edits, four anchors (A–D):
   - Anchor A: insert immediately after the ARCH-default `endif` that closes the `ifeq ($(OSType),Windows_NT)` block (the file's 14th line; the block ends `ARCH ?= $(shell arch)` / arm64→aarch64 normalization):
     ```make
     # Flag-selected targets resolve ARCH before any ARCH-dependent variable or
     # conditional is evaluated.  Previously the forcing sat further down this
     # file, and a flag-only invocation kept the host ARCH in independent_assembly,
     # rubbish and the x86_64-gated option blocks
     # (defer-issue-makefile-arch-parse-order-residual).
     ifdef enable_riscv64_cheri
       ARCH := cheri_riscv64
     endif
     ifdef enable_aarch64_morello
       ARCH := aarch64
     endif
     ```
   - Anchor B: in the late `ifdef enable_riscv64_cheri` block (currently `ARCH := cheri_riscv64` followed by the CTSRD `--target` comment), delete only the `  ARCH := cheri_riscv64` line; keep every flag addition line (CXXFLAGS / SCHEDULER_CXXFLAGS / OBJECT_CXXFLAGS / ASMFLAGS) unchanged.
   - Anchor C: in the late `ifdef enable_aarch64_morello` block, delete only the `  ARCH        := aarch64` line; keep the `--target` comment and every flag addition line unchanged.
   - Anchor D (comment only): the block above `func-opcode-arch` currently reads "forces ARCH to cheri_riscv64 further down this file, after this selection has already been made; fold the flag in so the extractor follows the ARCH the build actually uses". Reword to state the forcing now happens at the top of the file and the fold is retained so the cheri flag stays authoritative for the extractor's selection even when a command-line ARCH assignment would otherwise override the makefile's. Do not change the `func-opcode-arch :=` line itself.
   → coder verify (scripted): `python3 tmp/verification/2026-11-24-bench-deferral-disposition-batch-step1.py` exits 0 — 25/25. RED calibration on the pre-change tree (2026-11-24, unedited script): 16/25, with exactly these nine FAILs: flag-only cheri object path, flag-only cheri asm path, flag-only cheri no-x86_64-composition, cheri+stack-protection guard flag, morello+stack-protection guard flag, cheri+cfp `-fcf-protection=full`, cheri+cfp-off `-fcf-protection=none`, flag-only morello extractor-is-aarch64-script, flag-only morello extractor-not-x64-script. The 16 PASSes include the three byte-identical regression baselines (`tmp/verification/2026-11-24-bench-deferral-disposition-batch-baselines/{plain,lane-cheri,lane-morello}.txt`, captured pre-change) and three stability assertions on the `rubbish` clean composition under `disable_independent_assembly` — those pass both ways because `rubbish` is recursively expanded (`+=` only), so the deferral's `rubbish` item was never live-broken; they pin that fact.
   → tester verify: re-run the same script on the post-change tree and report GREEN; additionally run `make -n ARCH=cheri_riscv64 enable_riscv64_cheri=yes test/cfi-return-to-peer-asmfunc` (no `-B`) and confirm the incremental dry-run names `lib/cheri_riscv64/indepassembly.*` and no `lib/x86_64/indepassembly` (both assertions, not just the first).

2. **Step 2** — retire the falsified skip row on `acc-get-frame-size` (its reason, "GET_SP_LOC is undeclared against the pinned CHERI sysroot", has been false since the 2026-10-25 cycle added `GET_SP_LOC` at `lib/cheri_riscv64/assembly.hpp:107`; Step 3's leg A proves the calibration compiles against that sysroot — the full link remains the CHERI lane's own evidence). Exact edit at `configure.json:6184-6187` — delete these four lines (line 6183's `},` after `set-var` already terminates that block correctly once they are gone):
   ```json
        "skip": [
            "cheri_riscv64"
        ],
        "skip-reason": "build fails on cheri_riscv64: GET_SP_LOC is undeclared against the pinned CHERI sysroot",
   ```
   The record becomes `{"set-var": ..., "expect-results": {}}` — nothing else in the record or any other record changes. The empty `expect-results` is the verified choice: code 290 is platform-emitted (FreeBSD `SIGPROT` on capability faults, observed by the scheduler as `256+WTERMSIG`, `scheduler/run-test.cpp:529`), and this calibration program has no wild-access fault path by construction — do not declare an unobserved 290 now (that is the defect-era pattern 73747ad retired); the step2 gate pins `keys ⊆ {"290"}` so a future lane-observed declaration can land without a RED gate.
   → coder verify (scripted): `python3 tmp/verification/2026-11-24-bench-deferral-disposition-batch-step2.py` exits 0 — 9/9. RED calibration pre-change (2026-11-24, unedited script): 6/9, with exactly three FAILs (no-skip-key, no-skip-reason, skip-key-count-2). The script also asserts `script/check_catalog.py` exits 0 — the catalog page carries no skip text (grep "cheri" on the page: 0 hits), so the row removal is catalog-neutral.
   → tester verify: re-run the same script post-change and report GREEN.

## Guidance for Tester

**Tests to create:**
- **Permanent:** none — this plan changes build composition and a registry row; the five plan-authored scripts under `./tmp/verification/` are the checks, and none belongs in a permanent suite.
- **Temporary:** none of your own required. Your work is to re-run the two coder gates (Steps 1–2) on the post-change tree, plus the Step 1 incremental dry-run spot-check above, and record results in your session report.

**Verification scripts to create:** none of your own — re-run the plan-authored `./tmp/verification/2026-11-24-bench-deferral-disposition-batch-step1.py` and `./tmp/verification/2026-11-24-bench-deferral-disposition-batch-step2.py` as the tester-verify legs of Steps 1–2 (the three evidence gates of Steps 3–5 are planner-owned Evidence, not tester scope).

**Tests to investigate for retirement:**
- Planner candidates: none — no test files are touched by this plan. **No test obsolescence identified.**
- Tester may identify additional candidates during test work.

**Retirement procedure:** not applicable (no candidates).

## Summary

Seven standalone `defer-issue-*.json` reports are open in this repo; the user asked to resolve them. Verified state and dispositions (all four forks decided by the user on 2026-11-24):

1. **makefile-arch-parse-order-residual — fix.** With the forcing at `Makefile:398`/`:409`, a flag-only invocation keeps the host ARCH in `independent_assembly` (`:274`, a `:=` immediate expansion), the three x86_64-gated option blocks (`:302`, `:338`, `:348`) and the extractor fold's `$(ARCH)` read (`:251`): on this x86_64 host, `make enable_riscv64_cheri=yes` alone composes `lib/x86_64/indepassembly.*` into a CHERI build, attaches `-mstack-protector-guard=global` / `-fcf-protection=full|none` to the CTSRD clang line, and selects the x64 opcode extractor for the morello flag-only form. The deferral's `rubbish` item (`:282`) was never live-broken — `rubbish` is recursively expanded (`+=` only), so its `$(ARCH)` reads at recipe time (the step1 gate's stability assertions pin this). Step 1 hoists both `ARCH :=` forcings above the first consumer; a command-line `ARCH=` assignment still overrides the hoisted makefile assignment (standard make precedence), which is exactly why the env lanes' explicit `ARCH=` form is unaffected and remains the pinned composition. `enable_riscv64_cfi` needs no hoist (it errors on ARCH mismatch rather than forcing). The hoist also silently fixes the unlisted flag-only-morello extractor defect; both extractor selections are gated.
2. **cheri-evidence-unavailable — resolve bench-side (user: "resolve now via SDK").** The deferral's "toolchain the benchmark session cannot reach" premise is outdated: the env CTSRD SDK is on this machine and already allowlisted (`Bash(../build/cheri/output/*)`, `Bash(llvm-objdump*)`) — the original denial was the coder session's Read-tool scope, not the Bash path. Both missing legs ran GREEN during plan authoring: leg A compiles `acc/get-frame-size.cpp` against the pinned purecap sysroot (rc 0; the mutated-header teeth control reproduces the deferral's original `undeclared identifier 'GET_SP_LOC'` failure), leg B compiles `cfi/call-mid-func.cpp` to an object whose SDK-objdump disassembly shows helper's in-block call before `li a0, 0`, matching the plain riscv64 form. The skip row whose reason those legs falsify is retired in Step 2. Alternative rejected: keeping the deferral for the successor cheri lane cycle (user's first answer, reversed when the corrected allowlist premise was surfaced).
3. **nonalloc-redzone-distance-written-before-match — resolved by intervening work (9645e57).** `check_every_aligned` now appends every iteration and calls `rewrite_temp_file(signed_dist)` (truncating) inside the match branch, so the scheduler's first-integer read is the matched pair's distance at any i. The evidence gate synthesizes the i>0 match host-side with a crafted pointer table through the real case TU: real tree → exit 64, first integer 2 (matched); wrong variant with the rewrite call removed → exit 64, first integer 5 (the i=0 distance — the deferral's bug, reproduced as teeth). The live record run reproduces the deferral's recorded host evidence (exit 64, file `-1`, data region). The "lane evidence" the deferral named as its acceptance is thereby supplied without a lane.
4. **probe-frame-delta-absent — resolved by intervening work (73747ad + the healed restamp).** The deferral demanded the unsupported "earlier layout's instrumented frames" parenthetical be revised only after a guest probe; the registry realignment retired the text outright (zero occurrences remain; both entries reworded to the class-standard truths, pinned in the gate) and the qemu-11.1.3 restamp made the declared 30 deliver record-identically on both armed lanes, dissolving the anomaly the parenthetical explained. The gate pins the current texts and 73747ad's diff lines.
5. **internal-md-drift — header note (user: "header note via my edit").** The file stays as written; a frozen-record header at the top declares `configure.json` authoritative and points at `script/check_catalog.py` for on-demand totals. Alternative rejected: full re-derivation (48 count mentions would re-stamp numbers the workspace doctrine says docs must not maintain) and won't-fix (the user chose an edit over a frozen-in-silence disposition).
6. **missing-coder-checks — won't-fix (user-confirmed).** Terminal plan, nothing in the repo to fix; the tagging rule is standing doctrine.
7. **windows-msvc-objdump-passthrough-verification — kept deferred (user).** Not adopted; the report stays on disk.

Out of scope: any env-side work (CHERI lane bring-up, env re-stamps — none are invalidated: the retained CHERI lane stamps all predate the current pin and are excluded from the pin-uniform comparison by design; no CHERI stamp records the current bench pin, so nothing needs re-stamping), the bench-side `enable_riscv64_cfi` parse path (already correct), INTERNAL.md content beyond the header note, and the MSVC verification.

## Repo Mode

Public

*Detected at plan creation. Determines: plan archival path, commit-message content, staged files.*

## Document Overrides

| Document | Rule Overridden | Reason |
|----------|----------------|--------|
| CLAUDE.md (Subagents) | "INTERNAL.md is outside the planner's Write/Edit allowlist, so its drift cannot be corrected by a planning session; a fix needs to be planned explicitly" | Step 6 has the planner edit INTERNAL.md in-session — the explicitly planned fix this note anticipates, authorized by the user's 2026-11-24 adjudication (the harness approval prompt is the permission grant; no settings change) |

## Risks

| Risk | Impact | Mitigation |
|------|--------|------------|
| The hoist changes what flag-only invocations build (indepassembly objects, x86_64-only flags, morello extractor) | Intended fix for flag-only forms; a wrong hoist could also change the lane forms | Byte-identical regression baselines for plain + both lane forms gate the hoist (Step 1 script, unedited) |
| The skip-row removal changes the cheri lanes' staged corpus composition | A corpus-key delta would normally hard-refuse stamp comparison | The retained CHERI lane stamps (8 cheri_riscv64 + 8 aarch64-morello under `../results/`) all predate the current pin and are excluded from the pin-uniform comparison by design (env README); none records the current bench pin, so nothing is re-stamped. Impact set at the env's next CHERI pin bump: `acc-get-frame-size` moves from skip to build+run and publishes `frame-size` (variables.json gains it), and under the lanes' exhausted-run the require gate does not fire (`scheduler/run-test.cpp:332` — `!exhausted_run`; this is why the 2026-10-24 stamp shows `cfi-return-without-call` = 1 beside its 1025 prerequisite), so `cfi-return-without-call` then consumes the real `-vframe-size` instead of the literal-token fallback and its recorded outcome may change. The env cycle should name both records; env README's skip-row sentence is the env cycle's own doc touch. |
| The Step 6 edit touches a file outside the planner allowlist | Edit could be declined at the approval prompt | User adjudicated the path 2026-11-24; if declined, the row stays Fix Planned and the plan does not finalize that item |

## Proposed Changes

Each step includes verification checks tagged with confidence (see Prime Directive 4).
`(auto)` = mechanical, coder self-verifies. `(scripted)` = deterministic multi-step, coder runs provided script.
Every step must have at least one verification check executable by its owner (coder steps: coder checks; tester steps: tester verify; planner steps: Evidence).
Steps MUST use this numbered-list format exactly. The `### Step N:` heading format is deprecated and must not be used.

1. **Step 1:** Hoist the two ARCH forcings in `Makefile` above the first ARCH consumer (anchors A–D in Guidance for Coder)
   → coder verify (scripted): `python3 tmp/verification/2026-11-24-bench-deferral-disposition-batch-step1.py` exits 0 (25/25; RED baseline 16/25 recorded 2026-11-24 with the nine defect FAILs enumerated in Guidance for Coder)
   → tester verify: re-run the gate GREEN on the post-change tree + incremental (`-n`, no `-B`) lane-cheri dry-run names only `lib/cheri_riscv64/indepassembly.*`

2. **Step 2:** Delete the `skip` / `skip-reason` pair from the `acc-get-frame-size` record in `configure.json` (exact four-line edit pinned in Guidance for Coder)
   → coder verify (scripted): `python3 tmp/verification/2026-11-24-bench-deferral-disposition-batch-step2.py` exits 0 (9/9; RED baseline 6/9 recorded 2026-11-24)
   → tester verify: re-run the gate GREEN post-change

3. **Step 3:** CHERI evidence legs (planner-owned resolution evidence for cheri-evidence-unavailable, executed with the user's "resolve now via SDK" adjudication)
   → Evidence: `python3 tmp/verification/2026-11-24-bench-deferral-disposition-batch-cheri-evidence.py` exits 0 — GREEN 9/9 on 2026-11-24 (SDK/sysroot presence guard; leg A calibration compile rc 0 + mutated-header teeth reproducing `undeclared identifier 'GET_SP_LOC'`; leg B landing-block disassembly with the in-block call before `li a0, 0` and the plain-riscv64 comparison shape); artifacts under `tmp/verification/2026-11-24-bench-deferral-disposition-batch-cheri-evidence.work/`

4. **Step 4:** Redzone resolution evidence (planner-owned adoption evidence for nonalloc-redzone-distance-written-before-match)
   → Evidence: `python3 tmp/verification/2026-11-24-bench-deferral-disposition-batch-redzone-resolution.py` exits 0 — GREEN 16/16 on 2026-11-24 (structural five; matcher fails the embedded pre-fix snippet; synthetic i>0 harness: real tree exit 64 / first integer 2, wrong variant exit 64 / first integer 5; live record exit 64 / file `-1` matching the deferral's recorded host evidence); artifacts under `tmp/verification/2026-11-24-bench-deferral-disposition-batch-redzone.work/`

5. **Step 5:** Peer-func registry-closure evidence (planner-owned adoption evidence for probe-frame-delta-absent)
   → Evidence: `python3 tmp/verification/2026-11-24-bench-deferral-disposition-batch-peerfunc-closure.py` exits 0 — GREEN 9/9 on 2026-11-24 (current 30/1 texts pinned and matching; attribution family absent from the registry; 73747ad's configure.json diff removes both attribution lines)

6. **Step 6:** Add the frozen-record header note to `INTERNAL.md` (planner edits; harness approval prompt is the user's grant)
   → Evidence: insert immediately after line 1 (`# The Internals of the test bench`), touching nothing else; `git diff -- INTERNAL.md` shows only the note block; the note text:
   ```markdown
   > **Status: historical record (frozen 2026-11-24).** This narrative is kept as
   > written and is not maintained: the case counts and per-section totals below
   > reflect the suite at its writing time and drift as the registry evolves, and
   > some case names predate the current category prefixes (for example
   > `read-cross-page-index` is now `mss-read-cross-page-index-stack`). The
   > authoritative record set is `configure.json`; current totals derive on
   > demand via `script/check_catalog.py`. Listing 1's narrative predates the
   > current shared-constant delivery of the return-to-wrong-call-site result
   > (see `lib/include/result.hpp` for the result-code vocabulary).
   ```

7. **Step 7:** Record the dispositions and sync the docs (planner-owned)
   → Evidence: the Issue Log rows above carry the six dispositions with their evidence links; `windows-msvc-objdump-passthrough-verification` is absent from the table (not adopted). Report retirement — all six adopted reports retire through **this plan's** `/update-and-commit` (Step 9.6 for the Resolved rows; the won't-fix disposition's retirement rides the same File-Deletion hand-off act), by these exact basenames: `defer-issue-probe-frame-delta-absent.json`, `defer-issue-missing-coder-checks.json`, `defer-issue-cheri-evidence-unavailable.json`, `defer-issue-internal-md-drift.json`, `defer-issue-nonalloc-redzone-distance-written-before-match.json`, `defer-issue-makefile-arch-parse-order-residual.json`, plus this plan's own resolved plan-scoped report `2026-11-24-bench-deferral-disposition-batch-step2-line-count-wording.json` (build the 9.6 batch by hand from this list — row-citation matching finds nothing in this repo's style). Doc sync, four surfaces:
   - CLAUDE.md's INTERNAL.md Documentation bullet gains one sentence stating the file carries its own frozen-record header (2026-11-24).
   - CLAUDE.md's `configure.json` record-fields paragraph drops `acc-get-frame-size` from the shipped-rows enumeration ("declares a row for `mss-write-by-stack-pointer` on `cheri_riscv64` and for `cfi-call-mid-func` on `aarch64-morello`") — Step 2 makes the current three-row sentence false.
   - doc/architecture.html's `skip` field-table row drops `acc-get-frame-size` from the same enumeration (keep `mss-write-by-stack-pointer` on `cheri_riscv64`, `cfi-call-mid-func` on `aarch64-morello`).
   - doc/porting.html's purecap-build guidance sentence ("passes `ARCH=cheri_riscv64` on the `make` line, because the independent-assembly object is selected from `ARCH` before the switch forces it") loses its falsified "because" clause — post-hoist the forcing precedes the selection; restate the explicit `ARCH=` as belt-and-braces and the way to pin against a conflicting environment value.
   The sweep greps: `grep -rn "acc-get-frame-size" doc/ README.md CLAUDE.md` → after the edits, hits only in doc/test-catalog.html's record/program cells (the program stays in the suite); `grep -rn "GET_SP_LOC is undeclared" doc/ README.md CLAUDE.md` → 0 hits; `grep -rn "before the switch forces it" doc/` → 0 hits.

## Guidance for Planner

Documentation tasks you will execute yourself (not the coder):

- **Files to modify:**
  - `./INTERNAL.md` (Step 6 — the header note; per-edit harness approval)
  - `./CLAUDE.md` (Step 7 — the INTERNAL.md bullet sentence AND the `configure.json` record-fields paragraph's skip-row enumeration)
  - `./doc/architecture.html` (Step 7 — the `skip` field-table row's enumeration)
  - `./doc/porting.html` (Step 7 — the purecap-build guidance sentence's falsified "because" clause)
- **`.claude/mega-audit-files.json`:** no changes — this plan adds no declared audit locations.
- **When:** Step 6 after the coder round completes (so the note lands on the final tree); Step 7 at Phase 6 documentation reconciliation, before `## Final Results`.
- **What to sync:** CLAUDE.md's INTERNAL.md bullet (append the frozen-record-header sentence; the existing drift examples stay true — the header declares the freeze, it does not remove the drift); CLAUDE.md's `configure.json` record-fields paragraph and doc/architecture.html's `skip` field row (drop `acc-get-frame-size` from the shipped-rows enumeration — the mega-audit's five High findings in one cluster); doc/porting.html's causal sentence (the hoist inverts its "selected from ARCH before the switch forces it" rationale). Verified non-targets (2026-11-24, after the mega-audit corrections): `README.md` and `doc/test-catalog.html` — the sweep grep `grep -rn "acc-get-frame-size" doc/ README.md CLAUDE.md` may hit only the catalog's record/program cells, which must stay (the program remains in the suite).

## History

| Date | Event | Conclusion | Dismissed |
|------|-------|------------|-----------|
| 2026-11-24 | Initial plan | Seven open deferrals verified against the tree; user adjudicated all four forks (CHERI: resolve now via SDK — re-asked after the allowlist premise was corrected; INTERNAL.md: header note via planner edit; MSVC: keep deferred; coder-checks: won't-fix); five gates authored and calibrated (step1 RED, step2 RED 6/9, three evidence gates GREEN) | — |
| 2026-11-24 | Spec revision (/update-plan) | Post-coder revision: [step2-line-count-wording](./tmp/reports/2026-11-24-bench-deferral-disposition-batch-step2-line-count-wording.json) fixed in plan text ("five-line" → "four-line" in Proposed Changes Step 2 — the only edit; Guidance for Coder's anchor was already correct, the coder took no deviation, both gates GREEN, report at [coder-2026-11-24](./tmp/reports/2026-11-24-bench-deferral-disposition-batch-coder-2026-11-24.json)) | — |
| 2026-11-24 | Spec revision (/update-plan) | Post-tester revision: [plan-text-stale-gate-counts](./tmp/reports/2026-11-24-bench-deferral-disposition-batch-plan-text-stale-gate-counts.json) fixed (Step 1 verify line → 25/25 / RED 16/25; Plan Metadata steps[1] → "four-line"); Issue Log flipped — makefile-arch-parse-order-residual and cheri-evidence-unavailable Resolved by tester ([SUCCESS, 40/40](./tmp/reports/2026-11-24-bench-deferral-disposition-batch-tester-2026-11-24.json)), internal-md-drift Resolved by planner (Step 6 landed); Immediate Actions removed (zero directives remain) | — |
| 2026-11-24 | Review | Verdict: issues found — non-blocking, ready to commit ([report](./tmp/reports/2026-11-24-bench-deferral-disposition-batch-review-2026-11-24.json)); 0 Critical / 0 Warning / 1 Suggestion; all six handed-over obligations adjudicated from source (290 reachability REFUTED — get-frame-size is integer-only, the sibling's 290 comes from READ_STACK_DAT_IMM capability ops; anchor placement confirmed after the ARCH-default endif; ifdef forcings confirmed pre-existing, merely moved) | [anchorA-comment-tense](./tmp/reports/2026-11-24-bench-deferral-disposition-batch-review-2026-11-24.json) (Suggestion, Readability — fixed pre-commit: the hoisted comment now reads "Previously the forcing sat further down this file", plan Anchor A pinned text updated to match, step1 gate re-run GREEN 25/25) |
| 2026-11-24 | Mega-audit ([report](./tmp/reports/2026-11-24-bench-deferral-disposition-batch-mega-audit-2026-11-24.json)) | 5 High / 13 Medium / 25 Low; fixed: the Step 2 line anchor (6184-6187, four lines), the falsified skip-row enumerations in CLAUDE.md's record-fields paragraph + doc/architecture.html's skip row, the hoist-inverted porting.html rationale (all three now Step 7 sync targets with a broadened sweep), the stamps premise and impact set in Risks (prior-pin stamps excluded by design; exhausted-run's require-gate bypass; both affected records named), the tester_files metadata sync, the report-retirement batch naming, the {290} reachability analysis and gate relaxation, the rubbish deferred-expansion stability assertions, and the SDK/env-scrub/docstring/anchor-precision gate hardening; gates recalibrated post-edit on the still-pre-change tree (step1 16/25 RED with the nine defect FAILs; step2 6/9; evidence gates 9/9, 16/16, 9/9); 0 High remain, no re-audit | [cmd-line-arch-precedence](./tmp/reports/2026-11-24-bench-deferral-disposition-batch-mega-audit-2026-11-24.json) [baseline-same-host-by-design](./tmp/reports/2026-11-24-bench-deferral-disposition-batch-mega-audit-2026-11-24.json) [make-clean-n-runs-nothing](./tmp/reports/2026-11-24-bench-deferral-disposition-batch-mega-audit-2026-11-24.json) [redzone-live-leg-prints-value](./tmp/reports/2026-11-24-bench-deferral-disposition-batch-mega-audit-2026-11-24.json) [fix-planned-rows-pending-ok](./tmp/reports/2026-11-24-bench-deferral-disposition-batch-mega-audit-2026-11-24.json) [bench-commit-bump-env-side](./tmp/reports/2026-11-24-bench-deferral-disposition-batch-mega-audit-2026-11-24.json) [redzone-gate-writes-then-cleans](./tmp/reports/2026-11-24-bench-deferral-disposition-batch-mega-audit-2026-11-24.json) |

## Plan Metadata

```json
{
  "plan_id": "2026-11-24-bench-deferral-disposition-batch",
  "steps": [
    "Step 1: Hoist the two ARCH forcings in Makefile above the first ARCH consumer (anchors A–D in Guidance for Coder)",
    "Step 2: Delete the skip / skip-reason pair from the acc-get-frame-size record in configure.json (exact four-line edit pinned in Guidance for Coder)",
    "Step 3: CHERI evidence legs (planner-owned resolution evidence for cheri-evidence-unavailable, executed with the user's \"resolve now via SDK\" adjudication)",
    "Step 4: Redzone resolution evidence (planner-owned adoption evidence for nonalloc-redzone-distance-written-before-match)",
    "Step 5: Peer-func registry-closure evidence (planner-owned adoption evidence for probe-frame-delta-absent)",
    "Step 6: Add the frozen-record header note to INTERNAL.md (planner edits; harness approval prompt is the user's grant)",
    "Step 7: Record the dispositions and sync the docs (planner-owned)"
  ],
  "coder_files": ["Makefile", "configure.json"],
  "tester_files": ["./tmp/verification/2026-11-24-bench-deferral-disposition-batch-step1.py", "./tmp/verification/2026-11-24-bench-deferral-disposition-batch-step2.py"],
  "doc_files": ["./INTERNAL.md", "./CLAUDE.md", "./doc/architecture.html", "./doc/porting.html"],
  "verification_scripts": [
    "./tmp/verification/2026-11-24-bench-deferral-disposition-batch-step1.py",
    "./tmp/verification/2026-11-24-bench-deferral-disposition-batch-step2.py",
    "./tmp/verification/2026-11-24-bench-deferral-disposition-batch-cheri-evidence.py",
    "./tmp/verification/2026-11-24-bench-deferral-disposition-batch-redzone-resolution.py",
    "./tmp/verification/2026-11-24-bench-deferral-disposition-batch-peerfunc-closure.py"
  ],
  "retire_inventory": [
    "./tmp/verification/2026-11-24-bench-deferral-disposition-batch-step1.py",
    "./tmp/verification/2026-11-24-bench-deferral-disposition-batch-step2.py",
    "./tmp/verification/2026-11-24-bench-deferral-disposition-batch-cheri-evidence.py",
    "./tmp/verification/2026-11-24-bench-deferral-disposition-batch-redzone-resolution.py",
    "./tmp/verification/2026-11-24-bench-deferral-disposition-batch-peerfunc-closure.py",
    "./tmp/verification/2026-11-24-bench-deferral-disposition-batch-baselines/",
    "./tmp/verification/2026-11-24-bench-deferral-disposition-batch-cheri-evidence.work/",
    "./tmp/verification/2026-11-24-bench-deferral-disposition-batch-redzone.work/",
    "./tmp/verification/probe-cheri-sdk/",
    "./tmp/reports/2026-11-24-bench-deferral-disposition-batch-mega-audit-2026-11-24.json",
    "./tmp/reports/2026-11-24-bench-deferral-disposition-batch-coder-2026-11-24.json",
    "./tmp/reports/2026-11-24-bench-deferral-disposition-batch-tester-2026-11-24.json",
    "./tmp/reports/2026-11-24-bench-deferral-disposition-batch-review-2026-11-24.json"
  ],
  "repo_mode": "Public",
  "document_overrides": [
    "CLAUDE.md (Subagents): INTERNAL.md is outside the planner's Write/Edit allowlist (Reason: Step 6 is the explicitly planned fix the note anticipates, authorized by the user's 2026-11-24 adjudication; the harness approval prompt is the permission grant)"
  ]
}
```

## Audit Accumulation

*Counters reset when mega-audit runs. Used by Phase 5 entry trigger.*

| Counter | Value | Last Updated |
|---------|-------|--------------|
| issues_resolved_since_audit | 5 | 2026-11-24 |
| steps_changed_since_audit | 2 | 2026-11-24 |
| files_changed_since_audit | 0 | 2026-11-24 |

## Documentation

- [README.md](README.md) — user-facing overview; no changes this plan (no pin, lane or usage change).
- [INTERNAL.md](INTERNAL.md) — receives the frozen-record header (Step 6); its content stays as written.
- [doc/architecture.html](doc/architecture.html) — Step 7: the `skip` field-table row drops `acc-get-frame-size` from the shipped-rows enumeration (keep-in-sync with `configure.json`).
- [doc/porting.html](doc/porting.html) — Step 7: the purecap-build guidance sentence loses the hoist-falsified "because" clause; the ARCH-values and selection-table wording survives verbatim.
- [doc/test-catalog.html](doc/test-catalog.html) — unchanged record/program set; `script/check_catalog.py` gated in Step 2.
- [CLAUDE.md](CLAUDE.md) — Step 7: one sentence on the INTERNAL.md bullet + the record-fields paragraph's skip-row enumeration.

## Final Results

**Status: COMPLETED — 2026-11-24.** All seven steps implemented, tested, and reviewed.

**Implemented** (diff: 6 tracked files, +36/−17):

1. **Step 1 — Makefile ARCH-forcing hoist** (defer-issue-makefile-arch-parse-order-residual, Resolved): both `ARCH :=` forcings hoisted above the first ARCH consumer (anchor A after the ARCH-default endif at line 14; the late blocks keep their flag additions, anchors B/C; the func-opcode-arch comment reworded, anchor D). Gate: step1.py GREEN 25/25 from RED 16/25 — all nine defect assertions flipped, lane/plain regressions byte-identical to the pre-change baselines, the `enable_riscv64_cfi` ARCH gate preserved, the rubbish deferred-expansion stability pinned. The hoist also fixes the unlisted flag-only-morello x64-extractor defect.
2. **Step 2 — falsified skip row retired** (configure.json:6184-6187, four lines; part of defer-issue-cheri-evidence-unavailable, Resolved): `acc-get-frame-size` loses its `skip`/`skip-reason` pair; the record is `{set-var, expect-results:{}}`; 246 records unchanged, 2 skip rows remain; check_catalog.py rc 0. No unobserved 290 declared (the 73747ad doctrine; reviewer-adjudicated integer-only source).
3. **Step 3 — CHERI evidence legs** (planner Evidence, GREEN 9/9 post-change): the deferral's two missing legs ran bench-side with the env CTSRD SDK — the calibration compiles against the pinned purecap sysroot (teeth: the mutated header reproduces the deferral's original `GET_SP_LOC` undeclared failure), and the landing-block object disassembles with the in-block call before `li a0, 0`, matching the plain riscv64 form.
4. **Step 4 — redzone resolution evidence** (planner Evidence, GREEN 16/16 post-change): 9645e57's overwrite-on-match proven structurally and behaviorally — the synthetic i>0 harness drives the real case TU (crafted table: exit 64, first integer 2 = the matched pair; the wrong variant reproduces the deferral's bug: first integer 5 = the i=0 distance); the live record run reproduces the deferral's recorded host evidence (exit 64, `-1`, data region).
5. **Step 5 — peer-func registry closure evidence** (planner Evidence, GREEN 9/9 post-change): the "earlier layout"/"instrumented frames" attribution is absent from the registry; peer-func's 30/1 texts are the pinned class-standard truths; 73747ad's diff removes both attribution lines.
6. **Step 6 — INTERNAL.md frozen-record header** (defer-issue-internal-md-drift, Resolved): the 10-line note landed after the H1 (harness-approved per the user's 2026-11-24 adjudication); the file stays as written, `configure.json` declared authoritative.
7. **Step 7 — dispositions + doc sync**: all four doc surfaces synced (CLAUDE.md INTERNAL.md bullet + record-fields enumeration, doc/architecture.html skip row, doc/porting.html causal sentence); sweep greps green (record name only in catalog cells; falsified reason and clause at 0 hits).

**Test results:** coder round exit 0 (both gates GREEN at first post-change run; `make` rc 0; tree artifact-free). Tester round exit 0 — **SUCCESS, 40/40 checks** (step1 25/25, step2 9/9, incremental no-`-B` lane-cheri dry-run 2/2, scheduler build smoke 1/1, sweep greps 3/3). Evidence gates re-run GREEN on the post-change tree by the planner (9/9, 16/16, 9/9).

**Review:** [2026-11-24 review](./tmp/reports/2026-11-24-bench-deferral-disposition-batch-review-2026-11-24.json) — 0 Critical, 0 Warning, 1 Suggestion (fixed pre-commit, see the Review History row); all six handed-over mega-audit obligations adjudicated from source. Ready to commit.

**Known caveats:**
- The peerfunc closure gate's git-history legs depend on `73747ad` remaining reachable; a shallow clone or history rewrite would red them for environmental reasons (not a registry-state failure).
- The CHERI evidence legs exercise the env's SDK binaries under `../build/cheri/output/` (outside this repo; allowlisted via `Bash(../build/cheri/output/*)`). The gate's plan-text Summary citation of `Bash(llvm-objdump*)` is imprecise — the gate uses the SDK's `riscv64cheri-objdump` under the first pattern (reviewer-confirmed cosmetic).
- The Windows branch of the hoisted forcings is untested by construction (no MSVC host in this workspace; behavior identical to the old late blocks per the reviewer).

**Deferred issues** (enumerated per policy — presence on disk = open):
- **`missing-coder-checks`** — Won't fix, user-confirmed 2026-11-24 (AskUserQuestion). The referenced plan 2026-11-20-bench-correctness-deferrals-batch is terminal; its round self-ran the equivalent mechanical checks; the tagging rule is standing planner doctrine. Report retires via this plan's `/update-and-commit` hand-off.
- **`windows-msvc-objdump-passthrough-verification`** — **not adopted** by this plan (user adjudicated "keep deferred" 2026-11-24). Stays standalone on disk; a future Windows run or an explicit drop decision retires it.

**Successor obligations (env-side, next CHERI pin bump — recorded, not actionable here):** bump `BENCH_COMMIT`; name both affected records (`acc-get-frame-size` moves skip → build+run and publishes `frame-size`; `cfi-return-without-call` then consumes the real `-vframe-size` — exhausted-run's require-gate bypass, `run-test.cpp:332`); touch env README's skip-row sentence; the retained CHERI stamps stay excluded from the pin-uniform comparison by design, nothing re-stamps.

## Cross-References to Prior Plans

| Prior Plan | Deferred Issue | Resolution |
|------------|---------------|------------|
| 2026-11-20-bench-peer-func-residue-adjudication | probe-frame-delta-absent | This plan adopts the row (Issue Log) and resolves it: the attribution text the deferral guarded was retired outright by 73747ad and the healed restamp dissolved the anomaly; evidence gate peerfunc-closure.py GREEN 9/9 |
| 2026-11-20-bench-correctness-deferrals-batch | missing-coder-checks | This plan adopts the row and disposes it as user-confirmed won't-fix (terminal plan; the tagging rule is standing doctrine); the report retires via this plan's `/update-and-commit` hand-off |
