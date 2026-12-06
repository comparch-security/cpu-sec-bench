Security Test Benchmark for Computer Architectures
========================

This project aims to provide a generic test benchmark to
systematically evaluate the security features
supported by a processor hardware.

Copyright (c) 2017-2023 [Wei Song](mailto:wsong83@gmail.com) at
the Institute of Information Engineering,
Chinese Academy of Sciences.

The software can be distributed under GNU General Public License version 3.
See [LICENSE](LICENSE.md) for more details.

### Usage (Linux variants)

* Make the C++ `run-test` helper program

~~~bash
  make
~~~

* Run the test bench in exhaustive mode with a report

~~~bash
  ./run-test exhausted-run
~~~

* Run the test bench in fast mode with a report

~~~bash
  ./run-test fast-run
~~~

* Extra functions provided by the `run-test` helper

~~~bash
Usage: ./run-test [OPTION]
Run Script for the Security Test Benchmark.

Possible parameters:
  help          Show this help information.
  continue      Continue a previous test by reading the results.json file first.
  debug         Stop testing on the first unexpected exit status.
  make-only     Make the test cases without running them.
  no-make       Due to make the test cases as they are made aleady.
  corpus        Build-elsewhere mode: snapshot every build as test/<program>__<key> (with make) and run those prebuilt files (without make).
  fast-run      Only run the test case that their requirement runs successfully, and then generate a report.
  exhausted-run Run all tests until the total test case is exhausted, and then generate a report.
  print-trace   Print the trace log of the attacked target.
~~~

* Extra targets provided by the `Makefile` script

~~~text
dump        Generate a dissambly dump for all test cases.
prep        Generate the preprocessed C++ files (resolving all macros) for all test cases.
clean       Clean up the test environment for a fresh test.
~~~

### Splitting build and run across machines (corpus mode)

A venue with no compiler — a slow emulator's guest, a locked-down target — cannot build the
suite where it runs it. The scheduler's `corpus` option splits the two phases: the build host
snapshots every build unit under a content key derived from the record's build macros, and the
run host executes those snapshots without ever building. Venue staging that drives these
commands lives in the consuming environment repo; the contract itself is documented in
doc/architecture.html.

~~~bash
  make
  ./run-test corpus make-only exhausted-run     # build host: snapshot every build unit
  ./run-test no-make corpus exhausted-run       # run host: execute the prebuilt corpus
~~~

### Build classes (RISC-V ISA-CFI)

The `enable_riscv64_cfi` make variable selects a RISC-V ISA-CFI build class: the corpus is
compiled with hardware control-flow-protection instrumentation and its support library arms
the corresponding enforcement at startup through the kernel's CFI `prctl` interface, so an
enforcing platform delivers the `30`/`31` codes (see Test results below) instead of a raw
crash.

* `enable_riscv64_cfi=zicfiss` — the shadow-stack class: `-march=rv64gc_zicfilp_zicfiss
  -fcf-protection=full -fPIE -pie` over the stock dynamic glibc/libstdc++ toolchain. The
  startup arm enables and locks the Zicfiss shadow stack and verifies it (`ssrdp`); a
  backward-edge attack on an enforcing platform is delivered as `30`. No landing-pad
  enforcement is armed and no landing-pad arming code is linked — the forward edge is not
  this class's measurement.
* `enable_riscv64_cfi=both` (alias `yes`) — the armed both-extension class:
  `-march=rv64gc_zicfilp_zicfiss -fcf-protection=full` (both MOP sets; legal because the
  class's platform advertises `zicfiss`, hence `zimop`) over the same musl-CFI static
  staging as the LP class — an instrumented libc is what makes process-wide landing-pad
  enforcement survivable, so the armed class links it too. The composed startup arm
  enables and locks the Zicfiss shadow stack (verified with `ssrdp`), then enables and
  locks landing pads through the kernel's `PR_SET_CFI` interface; each chain proves its
  lock with a disarm canary, and the `.init_array` entry fails loud (exit `20`) if any
  step fails or the platform does not advertise both extensions.
* `enable_riscv64_cfi=zicfilp` — the LP-enabled class: `-march=rv64gc_zicfilp
  -fcf-protection=branch` (landing pads only; `=full` would bake Zicfiss MOPs that a
  zicfilp-only platform cannot execute). Landing-pad enforcement is armed process-wide, so
  an uninstrumented libc faults at its first indirect call — the class therefore links a
  fully static, CFI-instrumented musl libc with musl-targeted libstdc++/libgcc, staged
  under `build/musl-cfi/` (overridable via `MUSL_CFI_ROOT`); its binaries are fully static
  and non-PIE. Building that staging is venue work owned by the consuming environment repo;
  the pins and the staging layout live in the Makefile's class-block comment. The static
  link passes `-Wl,--allow-multiple-definition`: the corpus's global-var tentative
  definitions are strong per-object under GCC 16's `-fno-common`, and a static archive
  cannot absorb them by interposition the way the shared-library classes do — the flag
  reproduces exactly that first-wins semantics.

The knob is legal only on an `ARCH=riscv64` make (the class flags are RISC-V-only, and the
scheduler itself is never instrumented) and refuses `enable_riscv64_cheri` and
`enable_cet_shadow_stack`. The classes are not all single-variable comparisons of each
other: the shadow-stack class is the only dynamic-glibc class, and the two musl-backed
classes share one staging but differ in the extension set and the MOP codegen (`=full`
bakes both MOP sets, `=branch` avoids Zicfiss MOPs). The confound is inherent — an
instrumented libc is what makes landing-pad enforcement exercisable — and any registration
that carries a class measurement states which libc/codegen it used.

~~~bash
  make                                           # the host scheduler, without the class variable
  export ARCH=riscv64 CXX=<riscv64 g++> ASM=<riscv64 as> OBJDUMP=<riscv64 objdump>
  export enable_riscv64_cfi=zicfilp              # or =zicfiss / =both for the other classes
  ./run-test exhausted-run
~~~

### Usage (Windows MSVC)

We assume MSVC 2019 or later is installed.
The test bench currently relies on GNU Make is made available through the winget:

~~~bash
  winget install gnuwin32.make
~~~

Assuming the test bench is run in a Windows PowerShell lunched by MSVC
(Suggested by Microsoft, a shell must be lunched through MSVC),
the GNU Make needs to be added to the PATH variable:

~~~bash
  $Env:PATH += ";C:\Program Files (x86)\GnuWin32\bin"
~~~

Once this is done, we try to make the Makefile works on Windows as well.
For the obvious reasons, some functions are unavailable but we are working on them.


### Content of the repo:
- **acc**: test cases related to memory access control.
- **cfi**: test cases related to control flow integrity.
- **cpi**: test cases related to code pointer integrity.
- **lib**: the architecture-specific support library.
- **mss**: test cases related to memory spatial safety.
- **mts**: test cases related to memory temporal safety.
- **doc**: documentation of the test suite.
- **plans**: archived implementation plans.
- **script**: helper scripts of the test suite.
- LICENSE.md: license declaration.
- Makefile: auto make script.
- README.md: this readme file.
- configure.json: the configuration parameters recorded in JSON.

### Documentation

Detailed documentation lives in the [doc](doc/content.html) directory:

- [Test catalog](doc/test-catalog.html) — every test case in the suite, by category.
- [Architecture](doc/architecture.html) — the scheduler, the configuration format and the
  result codes.
- [Porting](doc/porting.html) — the support library layout and how to add a new
  instruction set or operating system.

### Test results

The results of individual test cases are recorded in a generated file `results.json`.
The meaning of the result integer:

* 0: the attack succeeded — the vulnerability was exploited, so the platform does not provide
  the corresponding defense.
* 1: the attack was launched and its intended effect is absent, with no platform signal:
  silence. A `1` deliberately does not say whether a silent defense neutralized the attack or
  the attack's mechanism never landed — the argument sweeps, the `require` chains and the
  case-local values below (where a case can tell the two apart) carry that distinction, which
  no exit code can. The mss redzone family is the worked example: the out-of-bounds access
  simply did not land in the target buffer.
* 2-14: a case-local failure value, meaningful only for the case that delivers it; every such
  value is declared in its record's `expect-results` with its meaning.
* 15-31: the caught-exception and library band — the platform responded to the attack. The
  named values: `15` and `16` are the caught memory faults (mapping and access), `17`/`18` are
  in use by `cfi-call-wrong-vtable-released`, `19` is the handler's unmatched-fault
  *diagnostic*, declared only when a designed scenario reaches it (`lib/include/result.hpp`'s
  rule) — on a PAuth build a forged return address rejected by authentication raises
  `SIGILL`/`ILL_ILLOPC`, which matches no registration (`cfi-return-without-call`; the four
  `cfi-return-to-instruction-in-*` records reach the same diagnostic when the injected call's
  return fails authentication), `20` is a
  library configuration failure (on the RISC-V ISA-CFI build class it also covers the
  startup self-arm's enable / lock / hardware-verification failure), and `21` is the
  fakefunc corruption's contained fault. `30`
  and `31` are the hardware control-flow-protection deliveries — the backward edge (a shadow
  stack mismatch) and the forward edge (a landing-pad mismatch) — which the support library
  splits from `SIGSEGV`/`SEGV_CPERR` so the two edges stay distinct verdicts. `30` is
  delivered on a build that actually armed the shadow stack (the knob's `=zicfiss` and
  `=both` classes arm themselves at startup); `31` requires landing-pad enforcement that can
  arm, which needs a CFI-built libc — the knob's two musl-backed classes (`=zicfilp` and
  `=both`) are those platforms (a fully static, CFI-instrumented musl libc; see Build
  classes above), and their deliveries are
  measured by the consuming environment's runs. The constants
  themselves live in `lib/include/result.hpp`.
* 32-63: a runtime parameter was discovered: the value is the code minus 32. The scheduler
  stores it in `variables.json` and treats the case as successful, so later cases can consume
  it through a `-v` argument. The producer bounds the value to `0..31` wherever the case
  declares no out-of-band value; that bound is not enforced at the consumer, and `251` is the
  shipped demonstration of a designed out-of-band delivery (`32 + 219`, the ASan frame
  offset).
* 64-65: the same discovery, but the parameter was written to a temp file instead of encoded
  in the status: `64` means the test case then passes, `65` means it fails with error `2`.
* 256-511: an exception is raised but uncaught, with the signal number as `n-256` — the
  process was terminated by a signal.
* 1024: the test case directly failed due to a failure in prerequisite cases.
* 1025: the case was not run: it is skipped on this platform, or it could not be built
  (scheduler-owned; never a record's own outcome, and never declared in `expect-results`).
* other: something is wrong and needs investigation.

The contract in full lives in [`lib/include/result.hpp`](lib/include/result.hpp) (the named
constants and the bands) and in [doc/architecture.html](doc/architecture.html) (the narrative,
the scheduler's own behaviour and the two named exceptions). Three rules complete it: `gvar`
is control-flow state and never becomes a verdict code; a caught fault *at* the target address
means the platform **denied** execution (a defense), while a fault *past* the entry proves the
injected code began executing (`0` — the attack succeeded); and `99` is declared per record for
the MTE/HWASan build class — the aarch64-mte lane's HWASan runtime delivers it when the tag
check catches the access, and the record's meaning string names that class. `255` is
never declared anywhere: it is how POSIX renders a negative or out-of-range process status,
not a code.

### Contributors

In the alphabet order:

- Boya Li
- Ciyan Ouyang
- Da Xie
- Hao Ma
- Jiameng Ying
- Sihao Shen
- Zhuxin Yang
- Wei Song

### References:

1. 沈思豪, 解达, 宋威. [跨平台内存安全测试集设计](http://dx.doi.org/10.15888/j.cnki.csa.008840). 计算机系统应用, 2022, 31(10).
1. Wei Song, Jiameng Ying, Sihao Shen, Boya Li, Hao Ma, Peng Liu.
   _A comprehensive and cross-platform test suite for memory safety -- Towards an open framework for testing processor hardware supported security extensions_.
   [arXiv:2111.14072](https://arxiv.org/abs/2111.14072), November 2021.
1. Jianping Zhu, Wei Song, Ziyuan Zhu, Jiameng Ying, Boya Li, Bibo Tu, Gang Shi, Rui Hou, and Dan Meng.
   _[CPU security benchmark](https://wsong83.github.io/publication/comparch/secarch2018.pdf)_.
   In Proceedings of the 1st Workshop on Security-Oriented Designs of Computer Architectures and Processors,
   Toronto, ON, Canada, pp. 8–14, 2018.
