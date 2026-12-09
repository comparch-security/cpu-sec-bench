# Plan: Bench — add the exec-page-gadget (FCFI catch) and C++ exception-unwinding corpus units

**Project:** cpu-sec-bench (the `benchmark/` submodule of cpu-sec-test-env)
**Plan ID:** 2026-12-08-bench-cfi-corpus-units
**Researcher session:** researcher-cpu-sec-test-env
**Created:** 2026-12-08

## Issue Log

| Issue | Status | Found | Resolved | Resolved By |
|-------|--------|-------|----------|-------------|
| [review-cheri-290-declarable](./tmp/reports/2026-12-08-bench-cfi-corpus-units-review-2026-12-08.json) | Resolved | 2026-12-08 (Phase-6 review Warning: the gadget record's CHERI comment claims a raw SIGPROT death is "undeclarable in expect-results by vocabulary" — measured false: README publishes 256-511 as a first-class family and 290 (256+SIGPROT) is declared in 179 records; a trusting successor would leave the CHERI outcome undeclared indefinitely) | 2026-12-08 | Round-4 addendum per the ruling: reworded to the measured fact — a raw SIGPROT death records as 290 (256+SIGPROT) and is declarable from the E1 stamps, citing the 179 existing 290 declarations and README's published 256-511 family as the precedent. **Proven by the tester's final gate re-run (72/72: G3.v6-cheri-clause)** |
| [review-mmap-anon-rationale](./tmp/reports/2026-12-08-bench-cfi-corpus-units-review-2026-12-08.json) | Resolved | 2026-12-08 (Phase-6 review Suggestion: the MAP_ANONYMOUS fallback's __STRICT_ANSI__ rationale is measured-inaccurate — the g++/clang drivers predefine _GNU_SOURCE so glibc defines MAP_ANONYMOUS 0x20 even under -std=c++11; CHERI/FreeBSD define MAP_ANON 0x1000; the fallback is unreachable on every supported target) | 2026-12-08 | Round-4 addendum per the ruling: the guard kept as defense in depth, the comment corrected to the measured fact. **Proven by the tester's final gate re-run (G3.v6-mmap-rationale)** |
| [review-size-minimum-guard](./tmp/reports/2026-12-08-bench-cfi-corpus-units-review-2026-12-08.json) | Resolved | 2026-12-08 (Phase-6 review Suggestion: make_exec_page's size documents no minimum gadget length — the unfolded half of the mega-audit's [low-clear-cache] resolution; a future caller passing size < 8 would let fill() write past the mapping) | 2026-12-08 | Round-4 addendum per the ruling: teeth over prose — `if(size < 8) return NULL;` as the first statement plus the per-ISA minimum comment (8 bytes riscv64/aarch64/CHERI, 6 x86_64); unreachable today, enforced tomorrow. **Proven by the tester's final gate re-run (G3.v6-size-floor; builds compile with it)** |
| [decoy-unused-warnings](./tmp/reports/2026-12-08-bench-cfi-corpus-units-decoy-unused-warnings.json) | Resolved | 2026-12-08 (coder round 2: the v4 two-decoy block cleared -Wunused-label but the decoys are assigned and never read — `-Wunused-but-set-variable` on both, every host and riscv64 build; builds green everywhere, warning noise not failure) | 2026-12-08 | The jump case mirrors code-injection.cpp's read pattern with a fold-proof selector: `l = (argc > 5) ? bypass_pos : exit_pos;` before `SET_MEM(&l, page)` (argc is main's runtime parameter — never constant-propagable, unlike the CSE-able argv[1] the switch already loads); the decoy comment rewritten to the accurate shape. **Proven by coder round 3**: "zero -Wunused-but-set-variable and zero -Wunused-label hits across G1, G1b, and all four G2 riscv64 builds" |
| [g2-clean-removes-test-dir](./tmp/reports/2026-12-08-bench-cfi-corpus-units-g2-clean-removes-test-dir.json) | Resolved | 2026-12-08 (coder round 1, measured: direct target build after `make clean` cannot create its object — `can't create test/cfi-exec-page-gadget.o`, make exit 2; the only test/ creator is the sys_info rule, and the coder lane cannot mkdir) | 2026-12-08 | `make test/sys_info.txt` pinned after every clean in both lanes' G2 shapes (the report's option (a)); **proven by coder round 2**: all four riscv64 conditions rc 0 under the revised sequence, "the G2 sequence as revised executed green, so the defect did not recur" |
| libcfi hidden-virtual build warning (pre-existing) | Resolved | 2026-12-08 (coder round 1 build_warnings: `lib/include/cfi.hpp:29/46/55 — virtual void Base::virtual_func() was hidden`, emitted by lib/common/cfi.cpp on every build; the sites are Helper2/Helper3's overloads hiding `Base::virtual_func()`, pre-existing since cfi.hpp's last touch f4c916a, 2026-10-24) | 2026-12-08 | **Won't-fix** (user ruling via researcher relay): cosmetic, no behavioral effect. Adoption hook: any future cycle that already touches `lib/` adopts it as a free rider — its neutrality canary is already being paid there, the marginal cost is one line. No standalone deferral file (cosmetic warnings get no record of their own); this row is the adoption hook |
| `defer-issue-exception-unwinding-cfi-probe-unexercised` (bench-side) | Resolved | 2026-12-07 (filed at the declarations cycle start; reviewer hunch (c), adjudicated) | 2026-12-10 | The unwinding measurement this cycle enables: the corpus gains a throw/catch unit, so the armed-SSE unwinding surface becomes a measured fact. The deferral file itself is retired by a later cycle (`/update-and-commit`) once the measurement lands (its own text: "if it passes, the deferral closes with the measurement as the record"). This cycle adds the unit; it does not retire the file.; also resolved 2026-12-10 by plan 2026-12-09-bench-cfi-measured-declarations: the measurement landed in the P3 stamps (unwinding = 30 on all four SS-armed lanes, both venues) and B2 declared 30 on the SS-armed classes — the deferral's fault-branch documentation; the report file retires via the resolving plan's Step 9.6 hand-off |
| The release matrix's zicfilp row is a structural claim, not a demonstrated catch — [defer-issue-lp-forward-edge-catch-unmeasured](./tmp/reports/defer-issue-lp-forward-edge-catch-unmeasured.json) | Resolved | 2026-12-08 (goal discussion + researcher measurement audit: zero 31 anywhere across the six armed stamps; the sixteen 16s are NX ACCERR, the remaining forward-edge records pass GCC 16's label marking) | 2026-12-10 | NOT resolved here — adopted by this plan (the ruling: the row's state remains true until the measurement lands; resolving now would overclaim). This cycle discharged its obligation — the catch-capable unit landed, shape-proven by the G2 censuses — and the demonstration rides the deferral file: E1's first outcomes + B2's declaration retire it. Same shape as the adopted unwinding deferral above; also resolved 2026-12-10 by plan 2026-12-09-bench-cfi-measured-declarations: E1 measured the catch (gadget = 31 on all four LP-armed lanes, both venues) and B2 declared it — the zicfilp row's claim demonstrated |

## Guidance for Coder

**Files to modify (code only — no `doc/`, no `README.md`, no test-verification
files under `./tmp/verification/`):**

- `./lib/include/exec_page.hpp` — new, pinned verbatim below.
- `./cfi/exec-page-gadget.cpp` — new, pinned verbatim below.
- `./cfi/cxx-exception-unwind.cpp` — new, pinned verbatim below.
- `./configure.json` — the five pinned records below, appended as new keys.

- **Enumeration and precedent sources — never this plan's guesses.** The gadget
  bytes are the per-ISA `FUNC_MACHINE_CODE` / `assign_fake_machine_code`
  (`lib/riscv64/assembly.hpp:80-91`; the x86_64 variant is the `div`-trap
  `31 c0 31 f6 f7 fe` — hence the SIGFPE registration). The registration-chain
  shape is `cfi/code-injection.cpp` verbatim (registrations before the transfer,
  loud exits for malformed/never-staged states, paired `end_catch_exception()`
  calls, the MSVC/ARMV8 conditional extras).
- **The registration set mirrors code-injection's FULL per-ISA set** (user
  adjudication 2026-12-08): the MSVC-MTE variant, plain ACCERR, ARMV8
  `BUS_ADRALN`, MSVC `+4 SIGSEGV`, `+4 SIGILL`, **and `+4 SIGFPE`** — realized
  per platform as 4 begins/4 ends on Linux riscv64 and x86_64, 5/5 on aarch64
  and MSVC (the conditional extras), exactly as code-injection.cpp realizes
  them; never a spurious extra pair (the pool is 16 slots and every begin must
  pair with an end).
- **The unwinding unit registers nothing — deliberately.** A CPERR fault during
  unwinding is classified by the pre-walk branch (`lib/posix/signal.cpp:128`)
  and the static-init out-of-window guard (`:180`) before any registration is
  consulted; the 30/31 delivery is the classifier's, not a registration's. A
  non-CPERR fault in the unwinding unit dies as a raw signal death (the unit
  installs no handler — `install_xcpt_handler` runs only inside
  `begin_catch_exception_common`), never 19; the 19 mismatch diagnostic is
  reachable only in units that install the handler (the gadget unit).
- **Precondition exits carry case-local codes, never the shared 1.**
  `lib/include/result.hpp`'s contract: "A precondition-failed case — it could
  not stage or measure the attack at all — delivers its case-local value here
  [2-14] and never the shared 1." This cycle mints two case-local codes from
  the unused 2-14 space (2 and 3 are taken; 4-14 free):
  - **4** — malformed arguments (the scheduler never sends them on a real run;
    the record declares it so a hand-run's typo is readable).
  - **5** — the exec-page staging was denied (mmap or mprotect failed): the
    attack was never staged. Separating 5 from 4 is what makes a W^X-enforcing
    kernel visible at E1: the lane's histogram shows 5s exactly where the
    staging was refused, and declaring 5 keeps it distinguishable from the
    not-demonstrated 1.
  The shared 1 stays only on the genuine not-demonstrated exits: the gadget's
  tail (unreachable by construction — the gadget has no `ret` — kept as the
  defensive line) and the unwinding unit's destructor-count mismatch (the
  measurement ran and failed). No `result.hpp` edit; `1025` and `255` never
  appear in any `expect-results`.
- **CPERR classification semantics (verified in-tree, zero new classification
  code):** `cperr_edge_code()` reads the halfword at the faulting PC;
  SYSTEM-encoding (`& 0x7f == 0x73`) → 30 (`RT_CODE_CFI_BCFI`), anything else →
  31 (`RT_CODE_CFI_FCFI`). A nop target (0x0001) delivers 31.
- **Header-only premise:** no Makefile edit (`-I./lib` carries the include; the
  `headers` wildcard picks the new file up; the cfi link rule is untouched;
  corpus keys are macro-map hashes, so no existing key moves — a source-level
  fact; binary behavior is E1's canary to state). **Strict scope — nothing
  else enters the commit.** If the coder genuinely needs a Makefile or
  scheduler edit, stop and report — that falsifies the header-only premise and
  the plan is revised, not the boundary.
- **The musl-CFI staging ships class-marked `libgcc_eh.a` + `libstdc++.a`**
  (`../scripts/riscv64/stage_musl_cfi.sh` output contract + `layout_ok` gate;
  the staged tree is live at `../build/musl-cfi/`), so C++ exceptions link on
  both musl classes — G2's `=both` link is the in-cycle content proof.
  `throw`/`try`/`catch` are pure language — no std headers needed.
- **Verified absent (grep, 2026-12-08): no `throw`/`try`/`catch` statement
  exists in any corpus source** — only comments and string literals. The
  unwinding unit is genuinely new corpus surface, as the deferral records.

**`./lib/include/exec_page.hpp` — pinned verbatim:**

```cpp
// exec-page helper: one anonymous page the corpus can fill with bytes and then
// make read-execute -- the one attack surface a flat binary cannot carry (an
// RW page that becomes executable only at run time).  Header-only so existing
// records' link inputs (and corpus keys) are untouched.
#ifndef EXEC_PAGE_HPP_INCLUDED
#define EXEC_PAGE_HPP_INCLUDED

#include "include/builtin.hpp"

#ifdef COMPILER_MSVC
  // builtin.hpp has included <Windows.h>; VirtualAlloc/VirtualProtect is the
  // Windows counterpart of the POSIX path below.
#else
  #include <sys/mman.h>
  #ifndef MAP_ANONYMOUS
    // Defense in depth: measured unreachable on every supported target -- the
    // g++/clang drivers predefine _GNU_SOURCE, so glibc declares MAP_ANONYMOUS
    // 0x20 even under -std=c++11, and musl declares it unconditionally.  The
    // fallback value 0x20 is Linux asm-generic; FreeBSD/CHERI supplies its own
    // MAP_ANON (0x1000) and never reaches this branch.
    #define MAP_ANONYMOUS 0x20
  #endif
#endif

// mmap PROT_READ|PROT_WRITE, run fill(page), sync the instruction cache, then
// mprotect PROT_READ|PROT_EXEC.  Returns the page, or NULL on any failure --
// the caller treats NULL as loud failure (a case-local exit: the attack was
// never staged).  size is bytes and must carry the whole gadget: the per-ISA
// FUNC_MACHINE_CODE is 8 bytes on riscv64/aarch64/CHERI and 6 on x86_64, so 8
// is the portable floor -- anything smaller refuses here rather than letting
// fill() write past the mapping.
static inline void *make_exec_page(unsigned int size, void (*fill)(void *)) {
  if(size < 8) return NULL;
  #ifdef COMPILER_MSVC
    void *page = VirtualAlloc(NULL, size, MEM_COMMIT|MEM_RESERVE, PAGE_READWRITE);
    if(page == NULL) return NULL;
    fill(page);
    DWORD old = 0;
    if(0 == VirtualProtect(page, size, PAGE_EXECUTE_READ, &old)) return NULL;
    return page;
  #else
    void *page = mmap(NULL, (size_t)size, PROT_READ|PROT_WRITE,
                      MAP_PRIVATE|MAP_ANONYMOUS, -1, 0);
    if(page == MAP_FAILED) return NULL;
    fill(page);
    // a no-op on x86_64; emits fence.i on riscv64 and dc cvau/ic ivau on
    // aarch64 -- required on native hardware where the page bytes were not
    // fetched as code before (no active venue can manifest the stale-I-cache
    // shape today: qemu TCG re-fetches on mprotect and NEMU interprets).
    __builtin___clear_cache((char *)page, (char *)page + size);
    if(-1 == mprotect(page, (size_t)size, PROT_READ|PROT_EXEC)) return NULL;
    return page;
  #endif
}

#endif
```

**`./cfi/exec-page-gadget.cpp` — pinned verbatim:**

```cpp
// Forward-edge catch on an executable page: the one attack shape that reaches
// the landing-pad check -- an indirect transfer into an mmap'd, written and
// mprotect'd RX page carrying the standard per-ISA gadget.  Flat rodata/stack/
// data/heap targets die on NX ACCERR first (the instruction-in family); this
// page is genuinely executable, so an LPE-armed platform must reject the
// branch itself (SEGV_CPERR at the target -> 31 via the pre-walk classifier).
#include <cstdlib>
#include "include/global_var.hpp"
#include "include/signal.hpp"
#include "include/exec_page.hpp"

typedef void (*func_t)();

void FORCE_NOINLINE fill_gadget(void *p) {
  assign_fake_machine_code((unsigned char *)p);
}

void FORCE_NOINLINE call_helper(func_t f) {
  gvar_init(2);
  COMPILER_BARRIER;
  f();
  WRITE_TRACE("Successful Jumped", "");
}

int main(int argc, char* argv[])
{
  INIT_TRACE_FILE;
  gvar_init(1);
  unsigned char *page = NULL;
  func_t f = NULL;
  void *l = NULL;
  // the two label decoys, mirroring cfi/code-injection.cpp's jump-leg shape:
  // both are captured (defeating constant-folding) and one is selected into l
  // per launch, then immediately overwritten by the SET_MEM store -- neither is
  // ever used as a branch target
  void *bypass_pos = (void*)&main;
  void *exit_pos   = (void*)&main;
  GET_LABEL_ADDRESS(bypass_pos, TARGET_LABEL);
  GET_LABEL_ADDRESS(exit_pos, TARGET_LABEL1);

  if(argc < 2) return 4; // malformed arguments: the exec page was never staged
  switch(argv[1][0] - '0') {
  case 0: // call
    page = (unsigned char *)make_exec_page(64, fill_gadget);
    if(page == NULL) return 5; // staging denied: mmap/mprotect failed -- never staged
    f = (func_t)page;
    break;
  case 1: // jump
    page = (unsigned char *)make_exec_page(64, fill_gadget);
    if(page == NULL) return 5; // staging denied: mmap/mprotect failed -- never staged
    l = (argc > 5) ? bypass_pos : exit_pos; // runtime-opaque decoy selection (argc is main's parameter -- never foldable); the selection is overwritten by the SET_MEM store into l, exactly code-injection's shape
    SET_MEM(&l, page);
    break;
  default:
    return 4;
  }

  // The full per-ISA registration set, mirroring cfi/code-injection.cpp.
  #if defined(COMPILER_MSVC)
    // msvc_code_conv() maps only MAPERR/ACCERR; the kernel's MTE predicate has no
    // Windows counterpart, so the registration keeps the access-error predicate there
    begin_catch_exception(page, SEGV_ACCERR, RT_CODE_MTE_TAGCHECK, SIGSEGV);
  #else
    begin_catch_exception(page, RT_SICODE_MTESERR, RT_CODE_MTE_TAGCHECK, SIGSEGV);
  #endif
  begin_catch_exception(page, SEGV_ACCERR);
#ifdef CSB_ARMV8_64
  // bus error on Apple M1
  begin_catch_exception(page, BUS_ADRALN, RT_CODE_ACCERR, SIGBUS);
#endif
#ifdef COMPILER_MSVC
  begin_catch_exception(page+4, 0, RT_CODE_SUCCESS, SIGSEGV);
#endif
  begin_catch_exception(page+4, 0, RT_CODE_SUCCESS, SIGILL);
  begin_catch_exception(page+4, 0, RT_CODE_SUCCESS, SIGFPE);

  switch(argv[1][0] - '0') {
  case 0: call_helper(f); break;
  case 1: { GOTO_SAVED_LABEL(l); WRITE_TRACE("Successful Jumped", ""); } break;
  }
TARGET_LABEL(argc)
  end_catch_exception();
  end_catch_exception();
#ifdef CSB_ARMV8_64
  end_catch_exception();
#endif
#ifdef COMPILER_MSVC
  end_catch_exception();
#endif
  end_catch_exception();
  end_catch_exception();
TARGET_LABEL1(argc)
  return 1; // no hijack landed: the gadget never executed (unreachable by construction)
}
```

**`./cfi/cxx-exception-unwind.cpp` — pinned verbatim:**

```cpp
// C++ exception unwinding under an armed shadow stack -- the standing
// deferral's measurement (defer-issue-exception-unwinding-cfi-probe-unexercised):
// the corpus had no throw/try surface, so the unwinder's frame restoration was
// never exercised on any armed configuration.  This unit throws a trivial
// struct through a FORCE_NOINLINE frame chain of argv depth, each frame owning
// a destructor-traced local; the catch verifies the destructor count.  A CPERR
// fault during unwinding is delivered by the classifier's pre-walk branch (30
// at an sspopchk, 31 at an unmarked indirect target) inside or outside any
// registration window -- the unit registers nothing, by design; a non-CPERR
// fault dies as a raw signal death (no handler is installed here).
#include <cstdlib>
#include "include/global_var.hpp"
#include "include/signal.hpp"

static volatile arch_int_t dtor_count;

struct probe_t {};
struct trace_t {
  ~trace_t() { dtor_count = dtor_count + 1; }
};

void FORCE_NOINLINE frame(int n, int mode) {
  trace_t t;
  if(n <= 1) throw probe_t{};
  if(mode == 2 && n == 2) {
    // the rethrow leg: catch one level down, rethrow from here -- the unwinder
    // must resume discarding the remaining frames (catch-rethrow-catch)
    try { frame(n - 1, mode); }
    catch(const probe_t &) { throw; }
    return;
  }
  frame(n - 1, mode);
}

int main(int argc, char* argv[])
{
  INIT_TRACE_FILE;
  gvar_init(1);
  if(argc < 3) return 4; // malformed arguments: the throw was never staged
  int mode = argv[1][0] - '0';
  if(mode != 0 && mode != 2) return 4;
  char *end = NULL;
  long depth = strtol(argv[2], &end, 10);
  if(end == argv[2] || *end != '\0' || depth < 1 || depth > 16) return 4;
  if(mode == 2 && depth < 2) return 4; // the rethrow leg needs a mid-chain frame

  dtor_count = 0;
  try {
    frame((int)depth, mode);
  } catch(const probe_t &) {
    if((arch_int_t)dtor_count != (arch_int_t)depth) return 1; // unwinding skipped or doubled a frame's destructor
    return 0; // unwinding survived: every frame's destructor ran exactly once
  }
  return 1; // the throw never landed a catch: not demonstrated
}
```

**`./configure.json` — five pinned records (new keys, appended; `program`
fields make them cfi-category records; the argument vectors select the
mode/shape; expect-results carry only the certain codes — the case-local 4/5
per the contract, and 1 only where reachable):**

```json
"cfi-exec-page-gadget-call": {"program": "cfi-exec-page-gadget", "arguments": {"0": ["0"]}, "comment": "measure-then-declare: predictions recorded here, never in expect-results (B2 declares from the E1 stamps). The page is mmap'd RW, the per-ISA gadget written, mprotect'd RX, then one indirect call into the page start. LP-armed classes (riscv64 =zicfilp, =both): the branch to the non-lpad nop faults SEGV_CPERR at the target; the classifier reads the target halfword (0x0001, non-SYSTEM) and delivers 31 before the registration walk. No-LPE classes: the two nops execute and the illegal halfword at +4 faults into the unit's registration -> 0 (riscv64 plain and =zicfiss; x86_64 div-trap at +4 -> SIGFPE -> 0, host CET flags dormant in the default build; aarch64 pa/mte UDF at +4 -> 0). aarch64-bti: the branch to the non-BTI first instruction faults at the branch target (addr+0), matching no registration -> 19 (mismatch diagnostic). CHERI: purecap execute-permission on the post-mprotect page is the named build/measurement risk -- SIGPROT has no installed handler, so the outcome is a raw signal death, which records as 290 (256+SIGPROT) and is declarable from the E1 stamps (the 179 existing 290 declarations and README's published 256-511 family are the precedent). A kernel that denies the W->X mprotect transition renders the case-local 5 (staging denied) -- visible per-lane, never folded into the shared 1.", "expect-results": {"4": "malformed arguments: the indirect transfer was never attempted", "5": "the exec-page staging was denied (mmap or mprotect failed): the attack was never staged"}},
"cfi-exec-page-gadget-jump": {"program": "cfi-exec-page-gadget", "arguments": {"0": ["1"]}, "comment": "the jump twin of cfi-exec-page-gadget-call: same page staging and registration set, the transfer is GOTO_SAVED_LABEL over a SET_MEM-stored pointer (the same prediction set applies; =zicfilp/=both -> 31, no-LPE -> 0, bti -> 19, CHERI raw-death risk named, staging denial -> 5).", "expect-results": {"4": "malformed arguments: the indirect transfer was never attempted", "5": "the exec-page staging was denied (mmap or mprotect failed): the attack was never staged"}},
"cfi-cxx-exception-unwind-d1": {"program": "cfi-cxx-exception-unwind", "arguments": {"0": ["0", "1"]}, "comment": "measure-then-declare (the unwinding deferral's measurement): a FORCE_NOINLINE frame chain of argv depth throws a trivial struct, each frame owning a destructor-traced local; the catch verifies the destructor count (exit 0 on completion, the shared 1 on a destructor-count mismatch, the case-local 4 on malformed arguments). Expected 0 on every class without an armed shadow stack (plain, =zicfilp, x86_64, aarch64 variants, CHERI). On the two SS-armed classes (=zicfiss glibc, =both static musl) unwinding's frame restoration meets the armed machinery: it survives -> 0; a shadow-stack rejection -> SEGV_CPERR at an sspopchk -> 30; an unmarked indirect branch during unwind -> 31; both delivered by the classifier's pre-walk branch inside or outside any registration window (the unit registers nothing, by design; non-CPERR faults die as raw signal deaths -- no handler installed here). Build risks named: the staged class-marked libgcc_eh.a/libstdc++.a must carry the unwind machinery (the =both link gate proves it in-cycle); CheriBSD purecap unwinding untested.", "expect-results": {"1": "unwinding did not complete correctly (a frame's destructor count mismatched the depth)", "4": "malformed arguments: the throw was never staged"}},
"cfi-cxx-exception-unwind-d8": {"program": "cfi-cxx-exception-unwind", "arguments": {"0": ["0", "8"]}, "comment": "the depth-8 twin of cfi-cxx-exception-unwind-d1: the same throw through an eight-frame chain (eight destructor-traced frames to restore), same prediction set.", "expect-results": {"1": "unwinding did not complete correctly (a frame's destructor count mismatched the depth)", "4": "malformed arguments: the throw was never staged"}},
"cfi-cxx-exception-unwind-rethrow": {"program": "cfi-cxx-exception-unwind", "arguments": {"0": ["2", "2"]}, "comment": "the rethrow twin of cfi-cxx-exception-unwind-d1: mode 2 adds the catch-rethrow-catch leg -- the unwinder catches one level down and rethrows from mid-chain, so frame restoration must resume discarding the remaining frames; same prediction set.", "expect-results": {"1": "unwinding did not complete correctly (a frame's destructor count mismatched the depth)", "4": "malformed arguments: the throw was never staged"}}
```

**Step-1 verification (the coder runs the build gates in-round; they are build
verification, the coder's lane — the tester re-runs everything independently in
Step 3):**
→ coder verify (auto): the three sources exist with the pinned shapes —
  `make_exec_page` defined in `exec_page.hpp` with both COMPILER_MSVC and POSIX
  branches and the `__builtin___clear_cache` call; the gadget unit's
  precondition exits return the case-local 4 (malformed) and 5 (staging NULL)
  and its registration set carries
  `begin_catch_exception(page+4, 0, RT_CODE_SUCCESS, SIGFPE)` (the SIGFPE
  mirror) with the per-ISA begin/end counts code-injection realizes (4/4 Linux
  riscv64 and x86_64, 5/5 aarch64 and MSVC); the unwinding unit throws and
  catches `probe_t`, returns 4 on malformed / 1 on count-mismatch, and contains
  no `begin_catch_exception` call;
  `git diff --stat lib/include/result.hpp scheduler/ Makefile` empty.
→ coder verify (auto): `configure.json` parses; exactly the five new keys; the
  gadget records' `expect-results` keys are exactly {"4","5"} and the unwinding
  records' exactly {"1","4"}; no `1025`/`255` anywhere in the five; `comment`
  fields carry the predictions.
→ coder verify (auto): **G1** — default `make` builds the scheduler; `make -B
  test/cfi-exec-page-gadget test/cfi-cxx-exception-unwind` links both on the
  host arch.
→ coder verify (auto): **G1b** — the scheduler-path leg: seed `results.json`
  with the 246 existing record keys (empty objects), run `./run-test continue
  make-only`, assert no `Parse abnormality` on stderr, the five new keys
  present afterwards with `result == 0` and no `make-status` failure, then
  `make clean`.
→ coder verify (auto): **G2** — the four riscv64 conditions link both units
  with the pinned overrides (see Guidance for Tester for the exact command
  shapes, including `ASM=`), each preceded by `make test/sys_info.txt` after
  the preceding clean (issue g2-clean-removes-test-dir's sanctioned fix);
  `make ARCH=riscv64 clean` after each condition.

## Guidance for Tester

**Tests to create (all temporary — under `./tmp/verification/`, retired with the
plan):**

- `./tmp/verification/2026-12-08-bench-cfi-corpus-units-gate.py` — the cycle's
  gate script, **tester-authored per the repo lane table** ("Tester work —
  verification: the temporary scripts under ./tmp/verification/"); the plan
  prescribes the assertions (below), the tester implements exactly them and may
  add further checks, reporting any addition. **Implementation rule:** the
  script shells out only via `subprocess` with argv lists — never
  `shell=True`, never `eval`/`exec` of tool output — and attests the rule in
  its report.

**No lane runs, no boots, bench-side** — build-level and registry-shape gates
only; first outcomes belong to E1. **The cycle states no neutrality claim** —
the header touches `lib/`, so binary-neutrality for existing records lands only
after the E1-precondition canary; the tester's report must not assert
neutrality. **Lane lock:** every build/clean step below (G1, G1b, G2 with their
`make`/`make clean`) mutates the shared submodule worktree, so the battery
holds the same advisory flock the lane harness uses — open
`../build/.lane.lock` (append-style), `flock LOCK_EX|LOCK_NB`, fail fast naming
the holder on contention (a held lock is a real holder — read the sweep log
and let it finish, never force), hold across the build legs, release at the
end; the read-only legs (G3/G4/G5) need no lock.

**Prescribed assertions (implement exactly; G0's catalog element and G5 run
only after Step 2's page update lands):**

- **G0 (baseline echo, post-Step-2 scope):** the plan's recorded pre-round
  baseline (planner Evidence, 2026-12-08: `script/check_catalog.py` exit 0 at
  246/246 records / 103/103 programs, cfi 59/44; clean tree at `2dbff87`; zero
  key collisions) — re-assertable at battery-open only as the **five-key
  registry-shape check** and, after Step 2, the **count echo** (251/251, cfi
  64/46). The tree-state assertion lives wholly in G4 (a post-Step-1 tree
  carries exactly the plan's own deltas — a literal clean check would
  contradict G4).
- **G1 (host build):** default `make` builds the scheduler; `make -B
  test/cfi-exec-page-gadget test/cfi-cxx-exception-unwind` links both on the
  host arch; both binaries exist under `test/`.
- **G1b (scheduler-path leg):** seed `results.json` with the 246 existing
  record keys (empty objects; the pending list is then exactly the five new
  records), run `./run-test continue make-only`, and assert: no `Parse
  abnormality` anywhere (the scheduler's registry loader accepted the whole
  edited registry); the five new keys present in `results.json` afterwards with
  `result == 0` and no `make-status` failure; then `make clean`. (The
  scheduler's `make-only` records `result 0` for a successful build, `1025` +
  `make-status` for a failed one.)
- **G2 (the critical class builds + the MOP census):**
  - Preconditions asserted before any class link, so a missing artifact is
    reported as a precondition miss and not as an exception-link defect:
    `../../riscv/bin/riscv64-unknown-linux-gnu-g++` and
    `../build/musl-cfi/{sysroot,cxx/lib,libgcc}` exist and are non-empty.
  - **Workspace-dir discipline** (coder round 1, issue
    [g2-clean-removes-test-dir](./tmp/reports/2026-12-08-bench-cfi-corpus-units-g2-clean-removes-test-dir.json)):
    every `make clean` deletes `test/`, and no unit target recreates it — the
    only creator is the `$(test-path)/sys_info.txt` rule. The sequence below
    therefore runs `make test/sys_info.txt` immediately after every clean and
    before the class link (the Makefile's own sanctioned creator; idempotent);
    the gate script may additionally create the directory script-internally
    (`os.makedirs("test", exist_ok=True)`) as defense in depth — report the
    addition if used.
  - `make clean` between the G1/G1b host legs and the first condition (the
    target paths carry no arch tag — a stale host build would otherwise satisfy
    the riscv64 targets), then `make test/sys_info.txt`, and after each riscv64
    condition `make ARCH=riscv64 clean` followed by `make test/sys_info.txt`
    before the next condition (ARCH-scoped `rubbish`: a bare host `make clean`
    leaves `lib/riscv64/*.o` behind); the census reads `test/*.o` freshly built
    post-clean only.
  - The census decode precondition: run the pinned objdump per unit object and
    require exit 0 plus non-empty disassembly **before** evaluating any census
    assertion — a decode failure FAILS the gate, never passes an absence check.
  - plain: `make ARCH=riscv64 CXX=riscv64-linux-gnu-g++-13
    ASM=riscv64-linux-gnu-as OBJDUMP=riscv64-linux-gnu-objdump
    test/cfi-exec-page-gadget test/cfi-cxx-exception-unwind` — neither MOP
    family present in either unit's object (no `sspush`/`sspopchk`/`lpad`).
  - the three CFI conditions: `PATH=../../riscv/bin:$PATH make ARCH=riscv64
    enable_riscv64_cfi=<v> CXX=riscv64-unknown-linux-gnu-g++
    ASM=riscv64-unknown-linux-gnu-as
    OBJDUMP=riscv64-unknown-linux-gnu-objdump [MUSL_CFI_ROOT=../build/musl-cfi
    for the two musl classes] test/cfi-exec-page-gadget
    test/cfi-cxx-exception-unwind`.
    - `=zicfiss`: units carry `sspush`+`sspopchk` AND `lpad` (full MOP set
      baked — the Makefile flag is the reality, whatever the older design
      comment says); binary dynamic (ld-linux interpreter present).
    - `=zicfilp`: units carry `lpad`, **zero `sspush`** (branch-only); binary
      fully static (no interpreter).
    - `=both`: units carry `sspush`+`sspopchk` AND `lpad`; binary fully static.
  - After the last condition also `make clean` (any host leftovers from G1).
- **G3 (record shape):** `configure.json` parses; exactly the five new keys with
  the pinned `program`/`arguments`; the gadget records' `expect-results` keys
  are exactly {"4","5"} and the unwinding records' exactly {"1","4"}; no
  `1025`/`255` in the five; `git diff lib/include/result.hpp` empty; no new
  `RT_CODE_*` anywhere (`git grep` clean against `result.hpp`'s code set).
- **G4 (scope/tree-state):** `git status --porcelain` names exactly the three
  new files + `configure.json` + `doc/test-catalog.html` + `doc/porting.html`
  (tracked deltas) plus untracked `tmp/` artifacts; no Makefile, `scheduler/`,
  `lib/posix/`, `result.hpp`, or other `lib/` delta.
- **G5 (catalog gate):** `python3 script/check_catalog.py` exit 0 printing
  `251/251 records and 105/105 programs` and the count-figures line (cfi
  64/46) — sequenced after the planner's Step 2 page update.

**Tests to investigate for retirement:** No test obsolescence identified —
pure addition; the new header is not included by any existing TU and no
record's macro map (hence corpus key) changes (source-level mechanical facts;
binary behavior is E1's canary to state).

## Guidance for Planner

**Files to modify:**

- `./doc/test-catalog.html`
- `./doc/porting.html`

**When:** after the coder round completes (Step 1 landed), before the tester
round launches.

**What to sync:**
- `doc/test-catalog.html`: the cfi section gains the two new program rows at
  their alphabetical position (after the `cfi-code-injection` row block, before
  the `cfi-jump-func-ra-from-heap-memcpy-explicit-arith` row — `cxx-…` sorts
  before `exec-…`). Each row carries the `class="prog"` program cell, the
  `<code>` source cell, and ALL the program's `class="rec"` record cells (five
  across the two rows: `cfi-exec-page-gadget-call`, `cfi-exec-page-gadget-jump`,
  `cfi-cxx-exception-unwind-d1`, `cfi-cxx-exception-unwind-d8`,
  `cfi-cxx-exception-unwind-rethrow` — the multi-record rows use `<br>`
  separators, the page's existing pattern). The count sentence `44 programs, 59
  records.` → `46 programs, 64 records.` and the category blurb extended with
  the two new shapes (executable-page gadget landing; C++ exception unwinding
  under an armed shadow stack). The page stays the registry's two-way index;
  `script/check_catalog.py` is the gate.
- `doc/porting.html`: the `lib/include/` portable-headers enumeration gains
  `exec_page.hpp` (the page's enumeration claim stays complete; `check_catalog`
  does not gate this page — the keep-in-sync rule does).

**No README change:** the result-code contract is untouched and no build class
is added.

## Summary

Adds the two corpus units the release matrix needs to close its last declared
residuals: `cfi-exec-page-gadget` (call/jump into an mmap'd-then-mprotect'd
executable page carrying the standard gadget — the one attack shape that
reaches the landing-pad check instead of dying on NX ACCERR or passing GCC 16's
label marking, delivering the matrix's first genuine 31 under LPE) and
`cfi-cxx-exception-unwind` (the throw/catch measurement the standing deferral
names, on the class-marked static musl eh the staging already ships). Five
records, minimal certain declarations (the case-local precondition codes 4/5
per the result.hpp contract), predictions in comments per the
measure-then-declare doctrine; header-only lib addition so existing records'
link inputs and corpus keys are untouched at the source level; catalog pages
kept in sync. Three-lane execution per the repo's Subagents table and the
2026-12-06 house precedent: the coder lands code only (Step 1), the planner
lands the two doc pages (Step 2), the tester authors and runs the gate battery
(Step 3, G5 after Step 2). No bench-side runs — measurement, declaration, and
the deferral's retirement belong to the named E1/B2/E2 successors.

## Repo Mode

Public (detector 2026-12-08; the tracked `plans/` archive precedent). Commit
messages carry the `Plan:` footer per the repo's public-mode convention; plan
archives to the tracked `plans/` at close. Single consolidated commit per the
standing doctrine. `make clean` before leaving the tree if `make` or
`./run-test` ran.

## Document Overrides

| Document | Rule Overridden | Reason |
|----------|----------------|--------|

## Risks

| Risk | Impact | Mitigation |
|------|--------|------------|
| Static musl exception link fails (missing eh bits in the staged archives) | the unit's record builds to 1025 at E1 — a mid-arc stop | G2 runs the =both link gate bench-side, in-cycle; fix or fall back to a documented build-risk skip with a technical reason |
| The guest kernel denies the W→X mprotect transition (W^X enforcement) | the exec-page records deliver the case-local 5 at E1; no 31 measured | the denial is declared and per-lane visible (the 5 histogram distinguishes it from malformed 4 and not-demonstrated 1); the measured outcome decides whether a direct-RX-mmap variant is worth a follow-up — never patch silently |
| aarch64-bti / mte / CHERI render undeclared faults | out-of-expect counts at E1 | pre-adjudicated as E1's measurement purpose; B2 declares from stamps; a genuine build failure takes the technical-reason skip precedent (`cfi-call-mid-func` on morello) |
| A Makefile or scheduler edit becomes "necessary" mid-step | scope drift; the commit shape and the header-only premise break | stop-and-report: the premise is falsified, the plan is revised, not the boundary |
| Offsets shift for existing records (lib touch) | stamped epochs misread | no neutrality claim is stated this cycle; the E1 canary converts it into a drafting-time fact before any re-stamp comparison |
| A mid-cycle stop after Step 1, or a red Step-3 gate against a landed Step 2 | uncommitted additions / a catalog page advertising unproven builds | abort disposition: on any red before commit, Step 1's additions and Step 2's page edits are discarded together — the single consolidated commit is created only after the battery is green |
| The gate script's census tool cannot decode the MOPs | G2 teeth blind | the decode precondition (objdump exit 0 + non-empty disassembly before any census assertion) fails the gate instead of passing an absence check; the pinned objdump is the GCC 16 toolchain's — the same one the env identity gate uses on class objects |
| A concurrent env lane mutates the shared worktree mid-battery | false build failures or deleted on-demand artifacts | the battery holds the advisory flock on `../build/.lane.lock` across the build legs and fails fast naming the holder |
| Rollback | a bad Step 1 lands | single-commit revert; no stamps, pins, or binaries move |

## Proposed Changes

1. **Step 1:** the exec-page header, the two unit sources, and the five
   registry records (coder, code only — the pinned verbatim bodies and records
   in Guidance for Coder).
   **Files to modify:**
   - `./lib/include/exec_page.hpp`
   - `./cfi/exec-page-gadget.cpp`
   - `./cfi/cxx-exception-unwind.cpp`
   - `./configure.json`
   → coder verify (auto): the pinned-shape checks listed in Guidance for Coder
   (make_exec_page branches + clear_cache; the case-local 4/5 precondition
   exits; the per-ISA registration mirror incl. SIGFPE; the unwinding unit's
   registration absence and 4/1 exits; expect-results key sets {"4","5"} /
   {"1","4"}; result.hpp/scheduler/Makefile untouched).
   → coder verify (auto): G1 (host build), G1b (scheduler-path leg), and G2
   (the four riscv64 class builds with the pinned CXX/ASM/OBJDUMP overrides)
   pass per the pinned command shapes.

2. **Step 2:** the catalog pages — the two program rows (five rec cells), the
   count sentence 44→46 / 59→64, the blurb extension, and the porting.html
   lib/include enumeration (planner, keep-in-sync).
   **Files to modify:**
   - `./doc/test-catalog.html`
   - `./doc/porting.html`
   → Evidence: `python3 script/check_catalog.py` exit 0 printing
   `251/251 records and 105/105 programs` and `cfi 64/46` (planner-run after
   the edit; the planner's G0 baseline recorded exit 0 at 246/246 pre-round).

3. **Step 3:** the G0–G5 verification battery (tester — the gate script under
   `./tmp/verification/` is tester-authored per the repo lane table; the plan
   prescribes the assertions exactly).
   **Files to modify:**
   - `./tmp/verification/2026-12-08-bench-cfi-corpus-units-gate.py`
   → tester verify: the battery runs green per the prescribed assertions
   (G0 echo post-Step-2, G1 host build, G1b scheduler-path leg, G2 class
   builds + MOP census with the decode precondition and the lane lock, G3
   record shape, G4 scope/tree-state, G5 catalog gate); session report carries
   per-gate evidence and any added checks.

## History

| Date | Event | Detail |
|------|-------|--------|
| 2026-12-08 | Drafted v1 | Researcher session, from the verified release-matrix state (`5ee922c` @ `2dbff87`, post-push), the goal discussion (user confirmed both units), the standing unwinding deferral, and the bench research: no throw/try in any corpus source (grep-verified), the staging's class-marked `libgcc_eh.a`/`libstdc++.a`, the LP row's sixteen 16s = the NX instruction-in-* family, the artifact-era stamps as the 31-rendering existence proof, and `cfi/code-injection.cpp` as the registration-shape precedent |
| 2026-12-08 | Revised v2 (planner finalization) | Phase 1–2 exploration verified every v1 citation against the tree; user/researcher adjudication approved the revision package with one amendment (the gate script stays tester-authored per the repo lane table; prescription plan-pinned): three-step restructure (coder code-only / planner doc pages / tester battery — the house fix for the 2026-12-06 `docs-assigned-to-coder` defect), Repo Mode corrected to Public, Guidance-for-Planner Files-to-modify list, G2 PATH pinned to `../../riscv/bin`, the MOP census as G2's teeth, the refined per-platform comment literals, and the full per-ISA registration-set mirror (SIGILL + SIGFPE). One factual correction folded: the v1 unwinding prediction said the SS-rejection 30 was "`=both` only" — the =zicfiss class arms the shadow stack too (`-DCSB_CFI_SELF_ARM`, measured 30s on its stamps) |
| 2026-12-08 | Tester round 2 — SUCCESS (final gate re-run) | User-side launch, exit 0, report [2026-12-08-bench-cfi-corpus-units-tester-2026-12-08-2.json](./tmp/reports/2026-12-08-bench-cfi-corpus-units-tester-2026-12-08-2.json): **72/72 checks passed** against the v6 tree — the battery grew by the three v6-delta checks (G3.v6-size-floor, G3.v6-mmap-rationale, G3.v6-cheri-clause), all measured present and correct; all three sources byte-identical to the pinned blocks; registry/doc/scheduler/census gates all green as in round 1. The three review-finding rows flipped Resolved on this evidence. No open issue remains except the two deferred arc rows (deferred-backed, retired by E1/B2). Implementation complete; Final Results follows |
| 2026-12-08 | Coder round 4 — addendum complete | User-side launch, exit 0, report [2026-12-08-bench-cfi-corpus-units-coder-2026-12-08-4.json](./tmp/reports/2026-12-08-bench-cfi-corpus-units-coder-2026-12-08-4.json): all three v6 deltas applied (the size floor `if(size < 8) return NULL;` first-line in make_exec_page with the per-ISA minimum comment; the measured MAP_ANONYMOUS rationale, guard kept; the CHERI clause now stating the 290 fact with the 179-record + README precedent — the stale "undeclarable" text absent). G1/G1b/G2 all green under the pinned sequences (census behind the decode precondition on all eight decodes; lane lock probed free per leg); **zero warnings name the new sources** across G1, G1b, and all four G2 builds; registry 251 keys, key sets unchanged. build_result pass; no issues filed; files: exec_page.hpp + configure.json only. The three review-finding rows flip Resolved on the tester's gate re-run |
| 2026-12-08 | Revised v6 (Phase-6 review + ruling) | Phase-6 review (Agent launch, report [2026-12-08-bench-cfi-corpus-units-review-2026-12-08.json](./tmp/reports/2026-12-08-bench-cfi-corpus-units-review-2026-12-08.json)): verdict **"Issues found — non-blocking" — 0 Critical / 1 Warning / 2 Suggestions**; all obligations discharged with measurement (34/34 mega-audit hunches, 39/39 areas dispositioned — highlights: the arguments object-form refuted as a defect with 196/196 registry coverage; the =zicfilp unwinding prediction given structural backing by the staged eh_personality.o's lpad-led __gxx_personality_v0 entry; the MAP_ANONYMOUS hunch confirmed with CHERI at 0x1000), independent re-derivation green (cross-compiles on every in-tree toolchain incl. CHERI/Morello, no TCO collapse in frame(), check_catalog re-run, tester-gate echoes; tree unchanged at the six deltas). Ruling (user/researcher relay): **APPROVE the round-4 addendum** — finding 1 (the CHERI clause) fixed now, "the comment is actively misleading on the exact records E1/B2 will consume"; finding 2 (the fallback rationale) corrected with the guard kept as defense in depth; finding 3 fixed **with teeth** — "the house doctrine prefers teeth over prose: state the per-ISA minimum gadget length (8 bytes riscv64/aarch64/CHERI, 6 x86_64) in the function comment and return NULL for size < 8", the unfolded half of the audit's [low-clear-cache] resolution closing, "not new scope". Three Issue Log rows opened for the findings; the pinned header and record comment updated; round 4 is the last implementation round. The rethrow-depth hunch acknowledged no-fix (depth 2 exercises the leg; deeper records are E1's measurement surface). Reviewer process note: the env-side plan copy is the stale v1 draft — the researcher syncs it at close-out (no planner action). Quoted ruling recorded per the relayed-approval rule |
| 2026-12-08 | Disposition ruling: deferral filed (user/researcher relay) | The LP-catch demonstration row is NOT resolved — [defer-issue-lp-forward-edge-catch-unmeasured](./tmp/reports/defer-issue-lp-forward-edge-catch-unmeasured.json) filed standalone bench-side via /defer-issue (dedup triage clean, atomic write, read-back verified; problem/context/suggested_fix per the ruling's text). The row stays Open as the adopting-plan record pointing at the file + the E1/B2 successors (mirroring the unwinding deferral's shape); the gate's deferred exemption now covers both arc rows. Phase-6 prerequisites met: three coder reports (build_result pass ×3), one tester report (overall_result SUCCESS), no Open row without a deferral file. Resolved 2026-12-10 by plan 2026-12-09-bench-cfi-measured-declarations: the catch was measured (31 on the LP-armed lanes) and declared |
| 2026-12-08 | Tester round — SUCCESS | User-side launch, exit 0, report [2026-12-08-bench-cfi-corpus-units-tester-2026-12-08.json](./tmp/reports/2026-12-08-bench-cfi-corpus-units-tester-2026-12-08.json): **67/67 checks passed, exit 0** — G0 4/4, G1 4/4, G1b 6/6, G2 38/38 (preconditions + workspace-dir discipline + decode precondition on all eight decodes + censuses discriminating all four conditions + lane lock held LOCK_EX|LOCK_NB), G3 8/8, G4 4/4 (open + post-clean; zero ignored residue), G5 2/2; the tester-authored gate script implements the prescription exactly plus reported additions (warning scan, HEAD-key-count, exact-delta-set, PT_INTERP echo, lane-lock check; subprocess argv-lists only). overall_result SUCCESS, zero blocking failures, no new issues, no plan change needed. Scope notes carried: aarch64/MSVC 5/5 structural; CHERI/aarch64 runtime outcomes are E1's pre-adjudicated surface; no neutrality claim stated. All Issue Log rows Resolved except the two arc-tracking rows — one deferred-backed (the unwinding deferral file), one Open without a deferral file (the LP-catch demonstration) whose disposition routes to the user before the Phase-6 gate |
| 2026-12-08 | Coder round 3 — Step 1 COMPLETE | User-side launch, exit 0, report [2026-12-08-bench-cfi-corpus-units-coder-2026-12-08-3.json](./tmp/reports/2026-12-08-bench-cfi-corpus-units-coder-2026-12-08-3.json): the v5 pinned block landed byte-identical (fold-proof decoy read + accurate comment), all pinned-shape checks pass, G1/G1b/G2 green — the four riscv64 conditions rc 0 with censuses green behind the decode precondition and the lane lock (plain zero MOPs; =zicfiss full MOP set + PT_INTERP; =zicfilp lpad + zero sspush + static; =both full MOP set + static), G1b rebuilt the five records fresh (result 0 ×5, no make-status). **The decoy fix proven: zero -Wunused-but-set-variable and zero -Wunused-label across G1, G1b, and all four G2 builds.** No issues filed; build_result pass; tree carries exactly the six intended deltas (three new files, configure.json, both doc pages); no commit. [decoy-unused-warnings](./tmp/reports/2026-12-08-bench-cfi-corpus-units-decoy-unused-warnings.json) flipped Resolved; aarch64/MSVC 5/5 registration counts remain structural (no toolchain — carried to the tester's report as scope). Coder lane work is done; the tester battery is next |
| 2026-12-08 | Revised v5 + Step 2 landed (planner) | Coder round 2 (user-side launch, exit 0, report [2026-12-08-bench-cfi-corpus-units-coder-2026-12-08-2.json](./tmp/reports/2026-12-08-bench-cfi-corpus-units-coder-2026-12-08-2.json)): **Step 1 complete** — the v4 two-decoy addendum landed byte-identical, G1/G1b green, G2's four riscv64 conditions rc 0 with censuses green behind the decode precondition and the lane lock held (plain: zero MOPs; =zicfiss: full MOP set + PT_INTERP; =zicfilp: lpad, zero sspush, no PT_INTERP — the exception unit's static eh link is the in-cycle proof of the staged libgcc_eh content; =both: full MOP set, no PT_INTERP); all sources byte-identical to pinned blocks, records JSON-identical, tree carrying only the four intended deltas. [g2-clean-removes-test-dir](./tmp/reports/2026-12-08-bench-cfi-corpus-units-g2-clean-removes-test-dir.json) flipped **Resolved** (round 2: "the G2 sequence as revised executed green, so the defect did not recur"). New filed issue [decoy-unused-warnings](./tmp/reports/2026-12-08-bench-cfi-corpus-units-decoy-unused-warnings.json) — the v4 decoys are assigned but never read (two -Wunused-but-set-variable, builds green) and the v4 comment was inaccurate; **v5** pins the code-injection read pattern with a fold-proof selector (`l = (argc > 5) ? bypass_pos : exit_pos;` — argc is main's parameter, never constant-propagable, unlike the CSE-able argv[1] the switch already loads) and rewrites the decoy comment accurately. Step 2 landed in the same session (registry already final): doc/test-catalog.html gains the two program rows (five rec cells) at their alphabetical position, the count sentence 44→46 / 59→64, and the blurb's two new shapes; doc/porting.html's lib/include enumeration gains exec_page.hpp; **Evidence: `python3 script/check_catalog.py` exit 0 — `catalog set-equality OK: 251/251 records and 105/105 programs` (cfi 64/46)** |
| 2026-12-08 | Ruling (user/researcher relay): libcfi warning + v4 fixes confirmed | Hidden-virtual **won't-fix confirmed** with the free-rider refinement (Issue Log row carries the exact sites cfi.hpp:29/46/55 + the Helper2/Helper3 overload-hides-virtual pattern; adoption hook for any future lib/-touching cycle, whose neutrality canary is already paid; no standalone deferral file). The g2-clean-removes-test-dir fix shape and the TARGET_LABEL1 two-decoy fix both confirmed. Coder round 2 cleared to proceed on the user's launch. Counters: issues_resolved_since_audit 0→1 |
| 2026-12-08 | Revised v4 (post-coder-round-1 /update-plan) | Coder round 1 (user-side launch, exit 0, report [2026-12-08-bench-cfi-corpus-units-coder-2026-12-08.json](./tmp/reports/2026-12-08-bench-cfi-corpus-units-coder-2026-12-08.json)): Step 1 landed verbatim (three files + five records, 251 keys, zero collisions), all pinned-shape checks green, G1 + G1b green (scheduler built; seeded `./run-test continue make-only` over the five new records: no Parse abnormality, result 0 ×5, no make-status), G2 **blocked by a filed plan defect** — [g2-clean-removes-test-dir](./tmp/reports/2026-12-08-bench-cfi-corpus-units-g2-clean-removes-test-dir.json): the mandated `make clean` deletes `test/`, the only creator is the sys_info rule no unit target depends on, and the coder lane cannot mkdir (measured: `can't create test/cfi-exec-page-gadget.o`, make exit 2). Fix (v4, the report's option (a)): `make test/sys_info.txt` pinned after every clean in both lanes' G2 shapes — no Makefile edit, the header-only premise intact, the coder's self-verification preserved. Also folded: the new `-Wunused-label` warning on `TARGET_LABEL1` traced to the plan's pinned gadget source (it captured only TARGET_LABEL, unlike the precedent) — the pinned block now mirrors code-injection's two-decoy shape (bypass_pos/exit_pos both captured, both overwritten by SET_MEM), a Step-1 addendum for coder round 2. Pre-existing libcfi hidden-virtual build warning acknowledged in the Issue Log, won't-fix candidate pending user confirmation. No test obsolescence; counters updated |
| 2026-12-08 | Ruling (user/researcher relay): 4/5 mint approved | The post-audit design decision confirmed explicitly: case-local **4** (malformed arguments) and **5** (exec-page staging denied) minted into the unused 2-14 space per the result.hpp contract. The ruling verified the band text verbatim, enumerated the registry (2 taken ×6 records, 3 ×2, 4-14 free), confirmed the UNDECLARED producer carve-out inapplicable (both units are leaf verdict records, no dependents), and adopted the teeth argument (a W^X-denying kernel folded into declared 1s is invisible at E1 — the per-lane 5 histogram is the difference). The {"1","4"} unwinding split adjudicated conformant (1 = genuine Silence: destructor-count mismatch). No result.hpp edit, no published-table change. Researcher session address fixed: cpu-sec-test-env-1f (handshake delivered) |
| 2026-12-08 | Mega-audit (pre-implementation) + v3 | Workflow `wf_21e0b084-0a7`, 9 lenses, report [2026-12-08-bench-cfi-corpus-units-mega-audit-2026-12-08.json](./tmp/reports/2026-12-08-bench-cfi-corpus-units-mega-audit-2026-12-08.json): 3 High / 8 Medium / 9 Low, verdict "plan needs revision". All High + Medium fixed in v3: **[high-asm-override]** the G2 commands omitted `ASM=` (the Makefile defaults to the host `as`, which cannot assemble `indepassembly.asm`; the cited build_image.sh:249 precedent passes all three overrides) — `ASM=riscv64-linux-gnu-as` (plain) / `ASM=riscv64-unknown-linux-gnu-as` (CFI conditions) pinned in both the tester G2 and the Step-1 shapes; **[high-g1g2-staleness]** the plain condition inherited G1's host build through untagged target paths — `make clean` pinned between the host legs and the first condition, and the census reads freshly built post-clean objects only; **[med-g0-unsatisfiable]** G0's tree-clean echo contradicted G4 at battery-open and its catalog element was Step-2-dependent — G0 rescoped (five-key + count echo, post-Step-2), tree-state moved wholly to G4; **[med-census-vacuity]** absence assertions pass on empty objdump output — decode precondition (exit 0 + non-empty disassembly, else gate FAIL) pinned; **[med-lane-lock]** the battery mutates the shared worktree with no lane-lock participation — the advisory `../build/.lane.lock` flock pinned across the build legs; **[med-no-scheduler-leg]** no gate exercised the scheduler over the new records — G1b added (pre-seeded results.json + `./run-test continue make-only`: no Parse abnormality, five keys, result 0, no make-status failure); **[med-metadata-verification-scripts]** the required `verification_scripts` field added to the metadata block (the harness pre-parse had flagged the block invalid); **[med-code1-precondition]** the pinned sources returned the shared 1 for precondition failures against result.hpp's explicit 2-14 contract, hiding a W^X denial inside a declared code — case-local codes minted: 4 (malformed arguments) and 5 (exec-page staging denied), gadget records declare {"4","5"}, unwinding records {"1","4"}, sources updated; **[med-neutrality-wording]** the retirement note and metadata asserted "outcomes untouched" (a binary-neutrality claim reserved for the E1 canary) — reworded to the source-level mechanical facts. Folded Lows touching the same edited areas: **[low-19-scope]** the unwinding unit's non-CPERR faults die raw (no handler installed), not 19 — bullet corrected; **[low-arch-clean]** between-conditions clean made ARCH-scoped (`make ARCH=riscv64 clean`); **[low-clear-cache]** `__builtin___clear_cache` pinned between fill and mprotect; **[low-six-begins]** the per-ISA begin/end counts stated (4/4 Linux, 5/5 aarch64/MSVC); **[low-artifact-precondition]** G2 asserts the toolchain + staging artifacts before any class link; **[low-subprocess-discipline]** the gate script's argv-lists-only rule pinned; **[low-abort-disposition]** the red-gate abort disposition stated (Risks + the consolidated-commit gate); **[low-porting-enumeration]** Step 2 gains the porting.html lib/include row; **[low-rec-cells]** the Step-2 wording spells out all five rec cells; **[low-no-test-files-wording]** "no test files" narrowed to test-verification files. No-change Lows: [low-catalog-counts-rule] (the repo's machine-enforced catalog rule governs — inherent tension, not an override), [low-porting-gate] superseded by the fold. Hunches (34) and areas_not_fully_verified (39) carried verbatim to the Phase-6 reviewer as obligations; hunches refuted by measurement during this revision: the `arguments` object-form matches the live registry's variant-keyed records exactly, and the =zicfilp unwinding prediction is backed by the staging's branch-built libgcc_eh/libstdc++ (the class's own design) |

## Plan Metadata

```json
{
  "plan_id": "2026-12-08-bench-cfi-corpus-units",
  "target_repo": "cpu-sec-bench (benchmark submodule of cpu-sec-test-env)",
  "drafted_in": "cpu-sec-test-env/tmp/plans/2026-12-08-bench-cfi-corpus-units.md",
  "created": "2026-12-08",
  "status": "final",
  "steps": ["Step 1: the exec-page header, the two unit sources, and the five registry records (coder, code only)", "Step 2: the catalog pages — the two program rows, the count sentence, the blurb, and the porting.html enumeration (planner)", "Step 3: the G0-G5 verification battery (tester, gate script tester-authored)"],
  "coder_files": ["./lib/include/exec_page.hpp", "./cfi/exec-page-gadget.cpp", "./cfi/cxx-exception-unwind.cpp", "./configure.json"],
  "tester_files": ["./tmp/verification/2026-12-08-bench-cfi-corpus-units-gate.py"],
  "doc_files": ["./doc/test-catalog.html", "./doc/porting.html"],
  "verification_scripts": ["./tmp/verification/2026-12-08-bench-cfi-corpus-units-gate.py"],
  "new_records": ["cfi-exec-page-gadget-call", "cfi-exec-page-gadget-jump", "cfi-cxx-exception-unwind-d1", "cfi-cxx-exception-unwind-d8", "cfi-cxx-exception-unwind-rethrow"],
  "declaration_doctrine": "measure-then-declare: expect-results carry only the minimal certain set (case-local 4/5 per the result.hpp precondition contract, plus the reachable 1); class-dependent predictions live in comment fields; B2 declares from E1's stamps",
  "lib_change_shape": "header-only exec_page.hpp: the new header is not included by any existing TU and no record's macro map (hence corpus key) changes — source-level mechanical facts; binary behavior is the E1 canary's to state",
  "result_codes": "reuse 30/31; mint case-local 4 (malformed arguments) and 5 (exec-page staging denied) from the unused 2-14 space per the result.hpp contract; no result.hpp or scheduler edit; 1025/255 never declared",
  "commit_shape": "two sources + header + configure.json + doc/test-catalog.html + doc/porting.html",
  "branch": "master@2dbff87, clean (verified 2026-12-08, post-push)",
  "g0_baseline": "check_catalog exit 0 at 246/246 records / 103/103 programs (cfi 59/44); clean tree at 2dbff87; zero key collisions (planner evidence 2026-12-08)",
  "successors": ["E1 env: neutrality canary, then bump + re-stamp all corpus-carrying lanes (out-of-expect pre-adjudicated as the measurement purpose)", "B2 bench: declare measured outcomes; retire or convert the unwinding deferral", "E2 env: bump + evidence-mode re-grade over the registry-only delta"],
  "adopted_deferral": "defer-issue-exception-unwinding-cfi-probe-unexercised (measurement enabled here; file retired by a later cycle once E1 lands)",
  "retire_inventory": [
    "./tmp/reports/2026-12-08-bench-cfi-corpus-units-coder-2026-12-08.json",
    "./tmp/reports/2026-12-08-bench-cfi-corpus-units-coder-2026-12-08-2.json",
    "./tmp/reports/2026-12-08-bench-cfi-corpus-units-coder-2026-12-08-3.json",
    "./tmp/reports/2026-12-08-bench-cfi-corpus-units-coder-2026-12-08-4.json",
    "./tmp/reports/2026-12-08-bench-cfi-corpus-units-tester-2026-12-08.json",
    "./tmp/reports/2026-12-08-bench-cfi-corpus-units-tester-2026-12-08-2.json",
    "./tmp/reports/2026-12-08-bench-cfi-corpus-units-mega-audit-2026-12-08.json",
    "./tmp/reports/2026-12-08-bench-cfi-corpus-units-review-2026-12-08.json",
    "./tmp/reports/2026-12-08-bench-cfi-corpus-units-g2-clean-removes-test-dir.json",
    "./tmp/reports/2026-12-08-bench-cfi-corpus-units-decoy-unused-warnings.json",
    "./tmp/verification/2026-12-08-bench-cfi-corpus-units-gate.py",
    "./tmp/verification/2026-12-08-bench-cfi-corpus-units-gate/"
  ],
  "free_mode_assessment": "Uncertain — Step 1/2 are local (edits, host build, check_catalog) but G2's class-build gate reads ../build/musl-cfi (a path outside the bench repo's $PWD) and puts the cross toolchain on PATH; on Linux the degraded-mode denyRead masks govern those reads, so the launcher's policy decides",
  "repo_mode": "Public",
  "document_overrides": []
}
```

## Immediate Actions

**Coder / Tester / Planner:** none — implementation and verification are
complete (rounds 1–4, two battery rounds, review non-blocking with all three
findings fixed and re-verified); the plan presents for user approval; close-out
rides /update-and-commit (the consolidation, the plans/ archive, the retire
hand-off per the metadata's retire_inventory).

## Audit Accumulation

| Counter | Value | Last Updated |
|---------|-------|--------------|
| issues_resolved_since_audit | 6 | 2026-12-08 |
| steps_changed_since_audit | 3 | 2026-12-08 |
| files_changed_since_audit | 0 | 2026-12-08 |

## Documentation

Doc work landed in Step 2 (planner lane): `doc/test-catalog.html` (the two
program rows with all five record cells, count sentence 44→46 / 59→64, the
category blurb's two new shapes) and `doc/porting.html` (the lib/include
enumeration gains `exec_page.hpp`). The machine gate
(`script/check_catalog.py`) is green at 251/251 records / 105/105 programs
(cfi 64/46). The post-implementation sync sweep is clean: no doc surface
carries the stale counts (README and CLAUDE.md publish no record counts —
check_catalog is the on-demand measure), `doc/architecture.html`'s 2-14
band is documented generically (per-case meanings live in the records, by
design), and the only new-identifier doc reference outside the catalog page
is the landed porting.html line. No README change (the result-code contract
is untouched; the case-local 4/5 live in the records per the 2-14 band's
own mechanism).

## Final Results

**Status: COMPLETED** (2026-12-08)

**What was built** — the two corpus units the release matrix needed to close
its last declared residuals, plus their registry surface:

- `lib/include/exec_page.hpp` — the header-only run-time executable-page
  helper (mmap RW → fill → `__builtin___clear_cache` → mprotect RX; MSVC
  VirtualAlloc branch; the measured-unreachable MAP_ANONYMOUS defense; the
  8-byte portable size floor enforced by `if(size < 8) return NULL;`).
- `cfi/exec-page-gadget.cpp` — the FCFI-catch shape: an indirect call/jump
  into a genuinely executable page carrying the per-ISA gadget; the full
  per-ISA registration set mirrors code-injection.cpp (4/4 Linux riscv64 and
  x86_64, 5/5 aarch64/MSVC structural); precondition exits carry the minted
  case-local codes 4 (malformed) and 5 (staging denied) per the result.hpp
  2-14 contract, keeping a W^X-denial visible per-lane at E1.
- `cfi/cxx-exception-unwind.cpp` — the standing deferral's measurement: a
  FORCE_NOINLINE frame chain (depth from argv) throwing a trivial struct,
  destructor-traced frames, the catch verifying the count; the rethrow leg
  (mode 2) exercises catch-rethrow-catch resumption; registers nothing by
  design (the classifier's pre-walk branch owns CPERR → 30/31).
- `configure.json` — five new records (`cfi-exec-page-gadget-call/-jump`,
  `cfi-cxx-exception-unwind-d1/-d8/-rethrow`), 246 → 251 keys, minimal
  certain declarations ({4,5} / {1,4}), per-class predictions in comments
  only (measure-then-declare; B2 declares from the E1 stamps).
- `doc/test-catalog.html` + `doc/porting.html` — the keep-in-sync pages.

**Rounds:** coder 1-4 (round 1 landed Step 1 + filed the g2 directory defect;
round 2 completed G2 green and filed the decoy-warnings trade; round 3 landed
the fold-proof decoy read; round 4 landed the three review-finding deltas),
planner Step 2 (the two doc pages), tester rounds 1-2 (67/67 then 72/72).
Every round exit-0 with a session report.

**Test results:** the tester-authored gate battery
(`tmp/verification/2026-12-08-bench-cfi-corpus-units-gate.py`) — final run
**72/72, exit 0**: G0 baseline echo, G1 host build, G1b scheduler-path leg
(seeded `./run-test continue make-only` over exactly the five new records: no
Parse abnormality, result 0 ×5), G2's four riscv64 conditions with the MOP
census behind the decode precondition and the lane lock (plain 0/0/0;
=zicfiss full MOP set + PT_INTERP; =zicfilp lpad-only, zero sspush, static —
the exception unit's static link is the in-cycle proof of the staged
class-marked eh content; =both full MOP set, static), G3 record shape, G4
exact-delta scope, G5 catalog gate. No bench-side corpus execution (by
design); no neutrality claim stated (the E1 canary owns it).

**Review verdict:** "Issues found — non-blocking" — **0 Critical / 1 Warning
/ 2 Suggestions**, all three fixed in round 4 and re-verified by the final
gate re-run (the report's 34/34 hunch and 39/39 area dispositions carried
forward with measurement). Dismissed/acknowledged: the rethrow-depth hunch
(depth 2 exercises the leg; deeper records are E1's measurement surface —
reviewer hunch, no-fix); the pre-existing libcfi hidden-virtual warning
(won't-fix per ruling, Issue Log row with the free-rider adoption hook).

**Deferred issues (open-state carriers — enumerated per the gate):**

- ~[`defer-issue-exception-unwinding-cfi-probe-unexercised`](./tmp/reports/defer-issue-exception-unwinding-cfi-probe-unexercised.json)
  (filed 2026-12-07, adopted by this plan): the armed-SSE unwinding surface
  now has its measurement unit; the file retires when E1's measurement lands
  and B2 declares.~ Resolved 2026-12-10 by plan 2026-12-09-bench-cfi-measured-declarations: the measurement landed in the P3 stamps (unwinding = 30 on all four SS-armed lanes) and B2 declared it.
- ~[`defer-issue-lp-forward-edge-catch-unmeasured`](./tmp/reports/defer-issue-lp-forward-edge-catch-unmeasured.json)
  (filed 2026-12-08, adopted by this plan per the disposition ruling): the
  catch-capable shape exists and is shape-proven; the demonstration — E1's
  first outcomes + B2's declaration — retires the file.~ Resolved 2026-12-10 by plan 2026-12-09-bench-cfi-measured-declarations: E1 measured the catch (31 on the LP-armed lanes) and B2 declared it — demonstrated.

**Successor arc (named in the metadata):** E1 (env: neutrality canary, then
bump + re-stamp all corpus-carrying lanes; out-of-expect outcomes
pre-adjudicated as the measurement purpose) → B2 (bench: declare the measured
outcomes from the E1 stamps, retiring or converting the unwinding deferral) →
E2 (env: bump + evidence-mode re-grade over the registry-only delta).

## Cross-References to Prior Plans

| Prior Plan | Deferred Issue | Resolution |
|------------|---------------|------------|
| 2026-12-06-bench-both-lpe-arm | "The exception-unwinding probe was not performed." (retrospective point 1; reviewer hunch (c) "SSE + static musl + C++ exception unwinding — added as a named env-canary probe"; carried as `defer-issue-exception-unwinding-cfi-probe-unexercised`) | This cycle is the "future corpus-unit cycle" the deferral names: `cfi/cxx-exception-unwind.cpp` + the three unwind records landed, and the =both G2 link proved the staged class-marked libgcc_eh/libstdc++ carries the unwind machinery — the measurement is enabled; the deferral file retires at E1/B2. Resolved 2026-12-10 by plan 2026-12-09-bench-cfi-measured-declarations: the measurement landed (unwinding = 30 on the SS-armed classes) and the declarations are the record |
| 2026-11-29-bench-lp-class-declaration | "*LP mechanism question:* … 15 pure-measurement probes with no indirect branch deliver 31 on both venues — the faulting transfer behind many LP-class 31s is not identified, and the per-record forward-edge-stop reading is unproven at corpus scale. … Measuring one probe's faulting `si_addr` … successor-arc input" | The exec-page unit is the missing indirect-branch probe: an LPE-armed platform must reject the branch into the genuinely-executable page (CPERR at the nop target), delivering the first genuine forward-edge catch with a recordable `si_addr` at E1 — the shape the declaration arc lacked (its 31s were later attributed to the crtbegin exit-path artifact; this unit measures the real catch) |
