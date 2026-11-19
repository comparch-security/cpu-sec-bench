# Plan: Fix the Zicfiss self-arm lock argument (RISC-V takes no status mask)
**Project:** cpu-sec-bench (the benchmark submodule of cpu-sec-test-env)
**Plan ID:** 2026-11-18-bench-cfi-self-arm-lock-arg
**Created:** 2026-11-18

## Issue Log

| Issue | Status | Found | Resolved | Resolved By |
|-------|--------|-------|----------|-------------|
| [cfi-self-arm-lock-arg](../../defer-issue-cfi-self-arm-lock-arg.json) (filed by the env cycle `2026-11-17-env-riscv64-cfi-lanes`, tester round 4) | Resolved | 2026-11-18 | 2026-11-18 | this cycle — fix delivered and statically verified (see ## Final Results); the deferral report stays Open env-side until the armed observation |
| 2026-11-19-bench-cfi-registry-armed-observations cross-reference — Resist scope creep into the R5 residue (undeclared 30s) — that is a separate bench amendment after the armed observation exists. | Resolved | 2026-11-19 | 2026-11-19 | plan 2026-11-19-bench-cfi-registry-armed-observations — this plan is that separate bench amendment: the armed observation exists (round-7 stamps at 182652b) and the 25 armed-class observations, including the calibrator 30s and the undeclared qemu family, are now declared from it. |

## Guidance for Coder

- One source file changes: `lib/posix/signal.cpp`. The blob is a file-scope `asm(...)`
  at lines 246-293; the fix is one instruction and the comment block above it. Nothing
  else in the tree references `PR_LOCK_SHADOW_STACK_STATUS`.
- Keep the blob's structure exactly: `lpad 0` → enable (75, flags 1) → lock (76) →
  disarm canary (75, flags 0, must return negative) → `ssrdp` readback → `ret`, with the
  single fail label `1:` doing `exit_group(20)`. Only the lock's `a1` value and the
  mask-semantics prose change.
- Do not touch the registry (`configure.json`), the scheduler, or any doc: no record is
  added, removed, renamed or re-declared by this cycle, so the bench's doc-sync rules
  have nothing to bind.
- The behavioural proof of arming cannot happen in this repo (it needs the armed kernel
  from the env repo); this cycle's evidence is build + disassembly + the diff. State
  that plainly in the session report rather than implying a run happened.
- Run `make clean` before leaving the tree (the repo's own rule).

## Guidance for Tester

- The real gate is static and mechanical: build one class case for riscv64 with the
  GCC 16 toolchain and the class flag, then disassemble the arm entry and assert the
  instruction sequence. No armed kernel exists in this repo; a "run" claim would be
  false evidence.
- Build directly (no env-repo machinery needed); `<G16>` below is the workspace GCC
  16.1.0 prefix `/home/wsong83/proj/xiangshan/riscv/bin/riscv64-unknown-linux-gnu-`
  (the env repo's `RISCV64_GNU_PREFIX` pin):
  `make -B -C <bench-root> test/cfi-code-injection ARCH=riscv64 CXX=<G16>g++ ASM=<G16>as OBJDUMP=<G16>objdump enable_riscv64_cfi=yes`
  — then locate `cfi_self_arm_entry` in the binary.
- Assert all of: `li a1, 0` at the lock ecall (exactly one `ecall` whose preceding
  `li a0, 76`); the enable ecall still carries `li a1, 1`; the canary ecall still
  carries `li a0, 75, li a1, 0` and branches to fail on a **non-negative** return; the
  `ssrdp` read and the `exit_group(20)` fail path are intact; `.init_array` still holds
  exactly one pointer entry to `cfi_self_arm_entry`.
- Also assert absence of regressions elsewhere: `grep -rn 'PR_LOCK_SHADOW_STACK\|li a1, -1' lib/ scheduler/` shows no other mask consumer (the only expected hit is the
  fixed site's history), and the whole corpus still builds under the class
  (`./run-test corpus make-only exhausted-run` with the class flag and ARCH=riscv64 —
  the runner's own corpus mode in the tree, cleaned up afterwards).
- Hand-off note for the env cycle: after this lands, the env plan
  `2026-11-17-env-riscv64-cfi-lanes` resumes by bumping `BENCH_COMMIT` and re-running
  both CFI variants; the `ssrdp` canary becomes reachable for the first time there. The
  tester records this as the expected next gate, not as something this cycle proves.

## Summary

The bench's self-arm blob (bench `d9cc4cd`, `lib/posix/signal.cpp:265-273`) locks the
shadow-stack status with `prctl(PR_LOCK_SHADOW_STACK_STATUS=76, -1)` — a status-bit
mask per its own comment ("a1 = -1 locks all of them, a1 = 0 locks nothing"). The
RISC-V kernel ABI has no mask:

- **Kernel, v7.3.4 `arch/riscv/kernel/usercfi.c:432-443`** —
  `arch_lock_shadow_stack_status(task, arg)` returns `-EINVAL` unless `arg == 0` (and
  the shadow stack is enabled on the task); the lock is all-or-nothing.
- **Generic dispatch, v7.3.4 `kernel/sys.c:2877-2880`** — `arg2` is passed through
  verbatim; only nonzero `arg3..5` are rejected (the blob zeroes those).
- **The canary stays valid after the fix** — `arch_set_shadow_stack_status:390-392`
  returns `-EINVAL` when the status is locked, so the blob's `prctl(75, 0)` canary still
  sees a negative return and its "bgez → fail" arm keeps its meaning.

Consequence, measured on the env repo's own stamps (read directly 2026-11-18):
`results/riscv64-cfi/20261117T231648Z` and
`results/riscv64-nemu-cfi/{20261117T173120Z,20261117T232137Z}` each hold **246
records and every record's result is 20** (the blob's `RT_CODE_LIBFAIL` fail path)
with variable run-times proving the test bodies did run — arming fails at startup, so
there is no armed observation and none of the 16 declared-30 rows can deliver.

Fix: `li a1, -1` → `li a1, 0` at the lock step, and replace the mask-semantics comment
with the RISC-V truth (arg must be 0; the lock freezes every status bit; the canary's
validity rests on `arch_set_shadow_stack_status` refusing a locked status). No registry,
scheduler or doc change.

## Repo Mode

Public (detected at commit time: `plans/` and `.claude/settings.json` are tracked in this
repository, and the bench's own CLAUDE.md says active plans are archived to the tracked
`plans/` directory by `/update-and-commit`).

## Document Overrides

None.

## Risks

- **R1 — the next gate is unproven here.** With the lock fixed, the blob's two
  downstream checks (`ssrdp` non-zero, canary negative return) are exercised for the
  first time on the env lanes. If either fails there, the fix was necessary but not
  sufficient; this cycle must not present static evidence as proof of arming.
- **R2 — the two variants share the blob.** The qemu and NEMU CFI lanes both consume
  this file, so a bad edit regresses both; the disassembly battery runs on a class-built
  binary, not on trust.
- **R3 — pin discipline.** The env repo stays at `BENCH_COMMIT=d9cc4cd` until its own
  resume cycle bumps to this commit (with `git -C benchmark status --short` empty). This
  cycle never edits anything outside this repository.

## Proposed Changes

1. **Step 1:** Fix the lock argument and the comment in the self-arm blob.
   - `lib/posix/signal.cpp`: at the lock step (`:265-273`) change `"li a1, -1\n\t"` to
     `"li a1, 0\n\t"`; update its inline comment (`// lock: PR_LOCK_SHADOW_STACK_STATUS
     with the all-bits mask`) to state that RISC-V's lock takes `arg = 0` and freezes
     every status bit.
   - Rewrite the mask paragraph in the block comment (`:236-239`): replace "The
     PR_LOCK_SHADOW_STACK_STATUS argument is a bitmask of status bits to freeze, not a
     flag: a1 = -1 locks all of them (a1 = 0 locks nothing)" with the RISC-V
     semantics — `arg` must be 0 (any other value is `-EINVAL`; there is no mask on this
     ABI), the lock is all-or-nothing, and the canary's meaning is that a locked status
     refuses modification with a negative return.
   - Everything else in the blob is untouched (enable flags 1, canary, `ssrdp`, fail
     path, `.init_array` entry, `lpad 0`).
   **Files to modify:**
   - `./lib/posix/signal.cpp`

2. **Step 2:** Build-and-disassemble verification (coder `(auto)` check, tester battery).
   - Build one class case for riscv64 with the GCC 16 toolchain and
     `enable_riscv64_cfi=yes` (direct `make -B test/cfi-code-injection ARCH=riscv64
     CXX/ASM/OBJDUMP=<gcc16 pins>`), then `objdump -d` the binary and assert the
     sequence at `cfi_self_arm_entry`: `li a0, 76` followed by `li a1, 0` before its
     `ecall`; `li a1, 1` before the enable `ecall`; the canary's `li a1, 0` + non-
     negative-return fail branch; the `ssrdp` read; `exit_group(20)` at the fail label;
     exactly one `.init_array` pointer to the entry.
   - `grep` the tree for any other `PR_LOCK_SHADOW_STACK` / mask consumer: none may
     remain.
   - Corpus regression: `./run-test corpus make-only exhausted-run` with `ARCH=riscv64`
     and the class flag in a clean tree; the run must exit 0 with no `make-status`
     entries; `make clean` afterwards.
   **Files to modify:**
   - `./tmp/verification/2026-11-18-bench-cfi-self-arm-lock-arg-static.py`
   - `./tmp/verification/2026-11-18-bench-cfi-self-arm-lock-arg-corpus.sh`

3. **Step 3:** Close out the deferral and hand the resume to the env cycle.
   - Record the new bench commit sha and the verification evidence in the plan's Final
     Results; the env repo's `tmp/reports/defer-issue-cfi-self-arm-lock-arg.json`
     (status Open) is retired by the env cycle that consumes this commit — this cycle
     records that the fix is delivered, not that the deferral is closed (the closure
     needs the armed observation).
   - Note the expected next gate for the env resume: `BENCH_COMMIT` bump to this commit,
     re-deploy/run both CFI variants, `ssrdp`/canary now reachable, declared-30 expected
     on the 16 rows.
   **Files to modify:**
   - `./tmp/plans/2026-11-18-bench-cfi-self-arm-lock-arg.md`

## Guidance for Planner

- This plan was authored by the researcher session that independently re-verified the
  deferral at three levels (bench source, 7.3.4 kernel source fetched from the tag, and
  the env repo's own result stamps). The evidence is in the Summary; the fix is one
  instruction plus prose.
- The cycle is source-only: no registry row, no doc page, no scheduler change. Resist
  scope creep into the R5 residue (undeclared 30s) — that is a separate bench amendment
  after the armed observation exists.
- The plan file lives in the env repo's `tmp/plans/` because the authoring session's
  write scope is there; copy it into this repo's `tmp/plans/` before launching the
  planner.

## History

| Date | Event | Outcome |
|------|-------|---------|
| 2026-11-18 | Plan drafted (researcher session; independent verification: bench `lib/posix/signal.cpp:236-273`, kernel v7.3.4 `arch/riscv/kernel/usercfi.c:432-443` + `kernel/sys.c:2877-2880`, env stamps 246×20 on both CFI lanes) | — |
| 2026-11-18 | Operated: lock argument fixed (`li a1, -1` → `li a1, 0`) and the mask comment rewritten; class build + 19-check static battery + 246-record corpus make-only regression all green | Implementation and static verification complete; commit pending |

## Plan Metadata

```json
{
  "plan_id": "2026-11-18-bench-cfi-self-arm-lock-arg",
  "steps": [
    "Step 1: Fix the lock argument and the comment in the self-arm blob.",
    "Step 2: Build-and-disassemble verification (coder (auto) check, tester battery).",
    "Step 3: Close out the deferral and hand the resume to the env cycle."
  ],
  "coder_files": [
    "./lib/posix/signal.cpp"
  ],
  "tester_files": [
    "./tmp/verification/2026-11-18-bench-cfi-self-arm-lock-arg-static.py",
    "./tmp/verification/2026-11-18-bench-cfi-self-arm-lock-arg-corpus.sh"
  ],
  "verification_scripts": [
    "./tmp/verification/2026-11-18-bench-cfi-self-arm-lock-arg-static.py",
    "./tmp/verification/2026-11-18-bench-cfi-self-arm-lock-arg-corpus.sh"
  ],
  "doc_files": [],
  "repo_mode": "Private",
  "document_overrides": []
}
```

## Audit Accumulation

None yet.

## Documentation

No doc change is required: no record is added, removed, renamed or re-declared
(`configure.json` untouched), and no bench doc states the lock's argument semantics
(checked: `grep` over `doc/`, `README.md`, `CLAUDE.md`, `INTERNAL.md` has no hit).
The archived cycle-2 plan (`plans/2026-11-17-bench-riscv64-cfi-self-arm.md`) is the
historical record of the superseded design and is not edited.

## Final Results

**Status:** COMPLETED 2026-11-18 — implementation and static verification; commit landed
by this cycle's `/update-and-commit`. The behavioural gate (the armed observation) belongs
to the env resume cycle.

### Change

- `lib/posix/signal.cpp`: the self-arm blob's lock step now passes `li a1, 0` instead of
  `li a1, -1` (the RISC-V prctl interface has no status-bit mask — any other argument is
  `-EINVAL`, and the lock freezes every status bit all-or-nothing), and the block comment
  that stated the mask semantics was rewritten to the RISC-V truth (arg must be 0; a
  locked status refuses modification, which is what gives the canary its meaning).
  Nothing else in the blob changed: `lpad 0` → enable (75, flags 1) → lock (76) → disarm
  canary (75, flags 0, `bgez` → fail) → `ssrdp` readback → `ret`, one fail label doing
  `exit_group(20)`, one `.init_array` pointer. No registry, scheduler or doc change.

### Evidence (bench tree, 2026-11-18)

- **Class build:** `make -B test/cfi-code-injection ARCH=riscv64 CXX/ASM/OBJDUMP=<GCC
  16.1.0, /home/wsong83/proj/xiangshan/riscv/bin/riscv64-unknown-linux-gnu-*>
  enable_riscv64_cfi=yes` — rc 0.
- **Static battery** — `tmp/verification/2026-11-18-bench-cfi-self-arm-lock-arg-static.py`
  (log: `…-static.log`): 19/19 PASS. Disassembly of `cfi_self_arm_entry`: `lpad` first;
  exactly four `ecall`s; enable `prctl(75, a1=1)`; **lock `prctl(76, a1=0)`**; canary
  `prctl(75, a1=0)` with `bgez` → fail; all three failure branches share one label;
  `ssrdp` guarded by `beqz`; `ret`; fail = `li a7,94; li a0,20; ecall`. `.init_array`
  (24 bytes) holds exactly one `R_RISCV_RELATIVE` pointer to `cfi_self_arm_entry`. No
  `li a1, -1` remains in `lib/`/`scheduler/`; `PR_LOCK_SHADOW_STACK_STATUS` appears only
  in `lib/posix/signal.cpp`.
- **Corpus regression** — `tmp/verification/2026-11-18-bench-cfi-self-arm-lock-arg-corpus.sh`
  (log: `…-corpus.log`): host scheduler built x86-64 with `CSB_TARGET_ARCH=riscv64`, then
  `./run-test corpus make-only exhausted-run` with `ARCH=riscv64 enable_riscv64_cfi=yes`
  in the environment — rc 0, 246/246 records built and keyed-snapshotted, 0 `make-status`
  entries in `results.json`, tree cleaned afterwards.

### Not proven here

Behavioural arming cannot be measured in this repository — it needs the env lane's armed
guest. With the lock fixed, the blob's two downstream checks (`ssrdp` non-zero, canary
negative return) are exercised for the first time by the env resume cycle
`2026-11-17-env-riscv64-cfi-lanes`: bump `BENCH_COMMIT` to this commit, re-deploy and
re-run both CFI variants; the 16 declared-30 rows are expected to deliver 30. The
env-side `defer-issue-cfi-self-arm-lock-arg.json` stays Open until that observation
exists. This cycle's evidence is build + disassembly + diff, not a run.

### Commit

Pending `/update-and-commit`. Tree state: one modified file, `lib/posix/signal.cpp`
(+5/−5).
