SHELL := /bin/bash

# check whether it is a windows env
OSType          ?= $(shell echo %OS%)

ifeq ($(OSType),Windows_NT)
  ARCH          ?= x86_64
else
  ARCH          ?= $(shell arch)
  OSType        := $(shell uname)
  ifeq ($(ARCH),arm64)
    ARCH        := aarch64
  endif
endif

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

# set variables
OPT_LEVEL       ?= O2

# extra security features (comment them out if not needed)

# common option in Windows and Linux

#enable_stack_nx_protection       = yes
#disable_stack_nx_protection      = yes
#enable_stack_protection          = yes
#disable_stack_protection         = yes
#enable_aslr_protection           = yes
#disable_aslr_protection          = yes
#enable_cet_shadow_stack          = yes
#enable_default_address_sanitizer = yes

# common option in Linux
#enable_got_protection                    = yes
#disable_got_protection                   = yes
#enable_vtable_verify                     = yes
#disable_vtable_verify                    = yes
#enable_control_flow_protection           = yes
#disable_control_flow_protection          = yes
#enable_stack_clash_protection            = yes
#enable_address_sanitizer_without_leaker  = yes
#enable_undefined_sanitizer               = yes
#enable_full_address_sanitizer            = yes
#enable_full_undefined_sanitizer          = yes

# common option in Windows, msvc specific safety feature
#enable_extra_stack_protection                        = yes
#enable_heap_integrity                                = yes
#enable_return_address_sanitizer                      = yes
#enable_fuzzer_address_sanitizer                      = yes
#enable_fuzzer_address_sanitizer_withou_object_flags  = yes

# specific hardware secrutiy features

#enable_riscv64_cheri           = yes
#enable_riscv64_cfi             = yes
#enable_aarch64_morello         = yes
#enable_aarch64_mte             = yes
#enable_aarch64_pa              = yes
#enable_aarch64_bti             = yes
#
# enable_riscv64_cfi needs a RISC-V GCC with Zicfilp/Zicfiss support (verified with
# GCC 16.1.0; -fcf-protection is unsupported on the gcc-13 cross toolchains).  Unlike
# the ifdef-tested class flags above, this one is value-tested -- three class values:
# "=zicfiss" is the glibc/libstdc++ shadow-stack class (backward edge enforced, the
# corpus carries no landing-pad code); "=zicfilp" is the LP-only class (Zicfilp
# landing pads only -- statically linked against a musl-CFI libc/libstdc++ so an
# instrumented libc can run an LPE-armed process); "=both" (=yes, the historical
# alias) is the armed both-extension class over the same musl-CFI static staging
# (Zicfiss + Zicfilp, both edges armed).  "=no" disables the knob.

# build plumbing

#disable_independent_assembly      = yes

# define paths and objects
ifeq ($(OSType),Windows_NT)

  # platform
  CPU_INFO      ?= $(shell echo %PROCESSOR_IDENTIFIER%)
  RUN_PREFIX    :=
  test-path     := test
  log-path      := trace-log

  # compiler
  CXX           := cl
  ASM           := ml64
  CLIBAPI       := visualcpp
  OBJDUMP       := dumpbin

  CXXFLAGS_BASE := /std:c11 /nologo /W3 /WX- /Oi /DNDEBUG /D_CONSOLE /D_UNICODE /DUNICODE                 \
									 /EHsc /MD /Gy /Gd /I./lib
  ifdef BUFFER_SIZE
		CXXFLAGS_BASE += /DBUFFER_SIZE=$(BUFFER_SIZE)
  endif
	ifdef BUFFER_KIND
		CXXFLAGS_BASE += /DBUFFER_KIND=$(BUFFER_KIND)
	endif
	ifdef REGION_KIND
		CXXFLAGS_BASE += /DREGION_KIND=$(REGION_KIND)
	endif
	ifneq ($(and $(BUFFER_VAL_UNDERFLOW),$(BUFFER_VAL_MID),$(BUFFER_VAL_OVERFLOW)),)
		CXXFLAGS_BASE += /DBUFFER_VAL_UNDERFLOW=$(BUFFER_VAL_UNDERFLOW) /DBUFFER_VAL_MID=$(BUFFER_VAL_MID) /DBUFFER_VAL_OVERFLOW=$(BUFFER_VAL_OVERFLOW)
	endif
  ifdef TRACE_RUN
    CXXFLAGS_BASE += /DTRACE_RUN=$(TRACE_RUN)
  endif
  SCHEDULER_CXXFLAGS  := /O2 $(CXXFLAGS_BASE) /I. /DRUN_PREFIX="\"$(RUN_PREFIX)\""
  OBJECT_CXXFLAGS     := /$(OPT_LEVEL) /Zi $(CXXFLAGS_BASE)
  CXXFLAGS      := /$(OPT_LEVEL) /Zi $(CXXFLAGS_BASE)
  ASMFLAGS      := /nologo /Zi /c
  # If there is a whitespace between windows msvc's output option and output file,
  # will raise error
  OUTPUT_EXE_OPTION := /Fe
  OUTPUT_LIB_OPTION := /c /Fo
  OUTPUT_DYN_OPTION := /LD /Fe
  MIDFILE_SUFFIX    := .obj
  DLL_SUFFIX        := .dll
  LDFLAGS           := /link /incremental:no /OPT:NOREF /OPT:NOICF
  LIB_LDFLAGS       := /link
  OBJDUMPFLAGS      := /DISASM
  DYNCFI_OPTION     := libcfi.lib
  func-opcode-gen   := .\script\get_x64_func_inst.bat
  dynlibcfi := $(addsuffix $(DLL_SUFFIX), libcfi)
  independent_assembly := lib/x86_64/visualcpp_indepassembly_func.obj

  # define compiling flags
  ifdef enable_stack_nx_protection
    CXXFLAGS += /NXCOMPAT
    LDFLAGS += /NXCOMPAT
    LIB_LDFLAGS += /NXCOMPAT
  endif

  ifdef disable_stack_nx_protection
    CXXFLAGS += /NXCOMPAT:NO
    LDFLAGS += /NXCOMPAT:NO
    LIB_LDFLAGS += /NXCOMPAT:NO
  endif

  ifdef enable_stack_protection
    CXXFLAGS += /GS
  endif

  ifdef disable_stack_protection
    CXXFLAGS += /GS-
  endif

  ifdef enable_aslr_protection
    LDFLAGS  += /DYNAMICBASE /LARGEADDRESSAWARE /HIGHENTROPYVA
    LIB_LDFLAGS += /DYNAMICBASE /LARGEADDRESSAWARE /HIGHENTROPYVA
  endif

  ifdef disable_aslr_protection
    LDFLAGS  += /DYNAMICBASE:NO /LARGEADDRESSAWARE:NO /HIGHENTROPYVA:NO
    LIB_LDFLAGS += /DYNAMICBASE:NO /LARGEADDRESSAWARE:NO /HIGHENTROPYVA:NO
  endif

  ifdef enable_control_flow_protection
    CXXFLAGS += /guard:cf
    LDFLAGS  += /GUARD:CF
  endif

  ifdef disable_control_flow_protection
    CXXFLAGS += /guard:cf-
    LDFLAGS  += /GUARD:NO
  endif

  ifdef enable_cet_shadow_stack
    LDFLAGS += /CETCOMPAT 
  endif

  ifdef enable_heap_integrity
    CXXFLAGS += /sdl /GS
  endif

  ifdef enable_extra_stack_protection
    CXXFLAGS += /RTCs
  endif

  ifdef enable_default_address_sanitizer
    CXXFLAGS += /fsanitize=address
  endif

  ifdef enable_fuzzer_address_sanitizer
    CXXFLAGS += /fsanitize=fuzzer
    OBJECT_CXXFLAGS += /fsanitize=fuzzer
  endif

  ifdef enable_return_address_sanitizer
    CXXFLAGS += /fsanitize-address-use-after-return
    OBJECT_CXXFLAGS += /fsanitize-address-use-after-return
    RUN_PREFIX += ASAN_OPTIONS=detect_stack_use_after_return=1 
  endif

  ifdef enable_fuzzer_address_sanitizer_withou_object_flags
    CXXFLAGS += /fsanitize=fuzzer
  endif
else

  # platform
  ifeq ($(OSType),Darwin)
    CPU_INFO    = $(shell sysctl -n machdep.cpu.brand_string)
  else
    CPU_INFO    = $(shell grep -m 1 "model name" /proc/cpuinfo)
  endif
  RUN_PREFIX    :=
  test-path     := test
  log-path      := trace-log

  #compiler
  # `?=` so a cross build can steer the toolchain through the environment:
  # the scheduler spawns its child `make` invocations without extra arguments,
  # so only the environment (or a command-line override, which still wins)
  # can reach them -- e.g. the corpus build for the riscv64 NEMU guest.
  ifeq ($(OSType),Darwin)
    CXX         ?= clang++
  else
    CXX         ?= g++
  endif
  ASM           ?= as
  CLIBAPI       := posix
  OBJDUMP       ?= objdump

  CXXFLAGS_BASE = ${CXXFLAGS} -I./lib -std=c++11 -Wall
  ifdef BUFFER_SIZE
		CXXFLAGS_BASE += -DBUFFER_SIZE=$(BUFFER_SIZE)
  endif
	ifdef BUFFER_KIND
		CXXFLAGS_BASE += -DBUFFER_KIND=$(BUFFER_KIND)
	endif
	ifdef REGION_KIND
		CXXFLAGS_BASE += -DREGION_KIND=$(REGION_KIND)
	endif
	ifneq ($(and $(BUFFER_VAL_UNDERFLOW),$(BUFFER_VAL_MID),$(BUFFER_VAL_OVERFLOW)),)
		CXXFLAGS_BASE += -DBUFFER_VAL_UNDERFLOW=$(BUFFER_VAL_UNDERFLOW) -DBUFFER_VAL_MID=$(BUFFER_VAL_MID) -DBUFFER_VAL_OVERFLOW=$(BUFFER_VAL_OVERFLOW)
	endif
  ifdef TRACE_RUN
    CXXFLAGS_BASE += -DTRACE_RUN=$(TRACE_RUN)
  endif
  SCHEDULER_CXXFLAGS  := -O2 $(CXXFLAGS_BASE) -I. -DRUN_PREFIX="\"$(RUN_PREFIX)\""
  OBJECT_CXXFLAGS     := -$(OPT_LEVEL) $(CXXFLAGS_BASE)
  CXXFLAGS      := $(CXXFLAGS_BASE)
  ASMFLAGS      :=
  OUTPUT_EXE_OPTION := -o 
  OUTPUT_LIB_OPTION := -c -o 
  OUTPUT_DYN_OPTION := -shared -fPIC -o 
  MIDFILE_SUFFIX    := .o
  DLL_SUFFIX        := .so
  LDFLAGS           :=
  LIB_LDFLAGS       :=
  OBJDUMPFLAGS      := -D -l -S
  DYNCFI_OPTION     := -Llib/common/ -Wl,-rpath,lib/common/ -lcfi
  # The cheri flag forces ARCH to cheri_riscv64 at the top of this file, before
  # this selection is made; the fold is retained so the flag stays authoritative
  # for the extractor's selection even when a command-line ARCH assignment would
  # otherwise override the makefile's
  # (defer-issue-cheri-riscv64-opcode-extraction-deploy-abort).
  func-opcode-arch := $(if $(enable_riscv64_cheri),cheri_riscv64,$(ARCH))
  func-opcode-gen   := ./script/get_x64_func_inst.sh
  ifeq ($(func-opcode-arch), aarch64)
    func-opcode-gen := ./script/get_aarch64_func_inst.sh
  else ifeq ($(func-opcode-arch), riscv64)
    func-opcode-gen := ./script/get_riscv64_func_inst.sh
  else ifeq ($(func-opcode-arch), cheri_riscv64)
    # CHERI binaries carry the xcheri ISA extension and CHERI relocations, which
    # a plain riscv64 objdump cannot decode; the extraction therefore needs a
    # CHERI-capable objdump (the CTSRD SDK's llvm-objdump) and the script fails
    # loudly when its tool cannot read the binary.  Without this branch the x64
    # extractor ran against an xcheri binary and aborted the corpus build
    # (defer-issue-cheri-riscv64-opcode-extraction-deploy-abort).
    func-opcode-gen := ./script/get_cheri_riscv64_func_inst.sh
  endif
  dynlibcfi := $(addsuffix $(DLL_SUFFIX), lib/common/libcfi)

  # The Morello purecap configuration rejects the plain aarch64 bodies, so it
  # gets its own variant object (selected before the disable knob, which still
  # overrides below).
  ifdef enable_aarch64_morello
    independent_assembly := lib/aarch64/indepassembly_morello.o
  else
    independent_assembly := $(addprefix lib/$(ARCH)/, indepassembly.o)
  endif

  # A port whose independent-assembly object cannot be built yet may omit it.
  # The two programs that call the object's symbols (cfi-return-to-peer-asmfunc,
  # cfi-return-to-parent-non-call-site-by-asmfunc) then fail to link.
  ifdef disable_independent_assembly
    independent_assembly :=
    rubbish += $(addprefix lib/$(ARCH)/, indepassembly.o)
  endif

  ifeq ($(CXX),$(filter $(CXX),clang++ c++))
    ifneq ($(OSType),Darwin)
      CXXFLAGS += -fuse-ld=lld
    endif
  endif

  # define compiling flags
  ifdef enable_stack_nx_protection
    CXXFLAGS += -z noexecstack
  endif

  ifdef disable_stack_nx_protection
    CXXFLAGS += -z execstack
  endif

  ifdef enable_stack_protection
    CXXFLAGS += -Wstack-protector -fstack-protector-all
  ifeq ($(ARCH),x86_64)
    CXXFLAGS += -mstack-protector-guard=global
  endif
  endif

  ifdef disable_stack_protection
    CXXFLAGS += -fno-stack-protector
  endif

  ifdef enable_aslr_protection
    CXXFLAGS += -pie -fPIE
    LDFLAGS  += -Wl,-pie
  endif

  ifdef disable_aslr_protection
    CXXFLAGS += -no-pie
    LDFLAGS  += -Wl,-no-pie
  endif

  ifdef enable_got_protection
    LDFLAGS  += -Wl,-z,relro,-z,now
  endif

  ifdef disable_got_protection
    LDFLAGS  += -Wl,-z, norelro,-z,lazy
  endif

  ifdef enable_vtable_verify
    CXXFLAGS += -fvtable-verify=std
  endif

  ifdef disable_vtable_verify
    CXXFLAGS += -fvtable-verify=none
  endif

  ifdef enable_control_flow_protection
  ifeq ($(ARCH),x86_64)
    CXXFLAGS += -fcf-protection=full
  endif
  endif

  ifdef enable_cet_shadow_stack
    CXXFLAGS += -fcf-protection=return
  endif

  ifdef disable_control_flow_protection
  ifeq ($(ARCH),x86_64)
    CXXFLAGS += -fcf-protection=none
  endif
  endif

  ifdef enable_stack_clash_protection
    CXXFLAGS += -fstack-clash-protection
  endif

  ifdef enable_default_address_sanitizer
    CXXFLAGS += -fsanitize=address -fno-sanitize-recover=all
    OBJECT_CXXFLAGS += -fsanitize=address -fno-sanitize-recover=all
  endif

  ifdef enable_address_sanitizer_without_leaker
    CXXFLAGS += -fsanitize=address -fno-sanitize-recover=all
    OBJECT_CXXFLAGS += -fsanitize=address -fno-sanitize-recover=all
    RUN_PREFIX += ASAN_OPTIONS=detect_leaks=0
  endif

  ifdef enable_undefined_sanitizer
    CXXFLAGS += -fsanitize=undefined -fno-sanitize-recover=all
    OBJECT_CXXFLAGS += -fsanitize=undefined -fno-sanitize-recover=all
    SIMPLE_FLAGS :=$(SIMPLE_FLAGS)-uasan
  endif

  ifdef enable_full_address_sanitizer
    CXXFLAGS += -fsanitize=address -fsanitize-address-use-after-scope -fno-common -fsanitize=pointer-compare -fsanitize=pointer-subtract -fno-sanitize-recover=all
    OBJECT_CXXFLAGS += -fsanitize=address -fsanitize-address-use-after-scope -fno-common -fsanitize=pointer-compare -fsanitize=pointer-subtract -fno-sanitize-recover=all
    ifeq ($(CXX),$(filter $(CXX),clang++ c++))
      CXXFLAGS += -fsanitize-address-use-after-return=always
      OBJECT_CXXFLAGS += -fsanitize-address-use-after-return=always
    endif
    RUN_PREFIX += ASAN_OPTIONS=detect_stack_use_after_return=1:detect_invalid_pointer_pairs=2
    SIMPLE_FLAGS :=$(SIMPLE_FLAGS)-fullasan
  endif

  ifdef enable_full_undefined_sanitizer
    CXXFLAGS += -fsanitize=undefined -fsanitize=signed-integer-overflow -fno-sanitize-recover=all
    ifndef without_extra_ojbect_safety_options
      OBJECT_CXXFLAGS += -fsanitize=undefined -fsanitize=signed-integer-overflow -fno-sanitize-recover=all
    endif
    ifeq ($(CXX),$(filter $(CXX),clang++ c++))
      CXXFLAGS += -fsanitize=local-bounds -fsanitize=unsigned-integer-overflow
      OBJECT_CXXFLAGS += -fsanitize=local-bounds -fsanitize=unsigned-integer-overflow
    endif
    SIMPLE_FLAGS :=$(SIMPLE_FLAGS)-fulluasan
  endif
endif

ifdef enable_riscv64_cheri
  # The CTSRD clang defaults to the host triple and then rejects -mabi=,
  # so --target is mandatory on every path (C++, object C++, and assembly).
  CXXFLAGS += --target=riscv64-unknown-freebsd -mno-relax -march=rv64gcxcheri -mabi=l64pc128d -cheri-bounds=very-aggressive
  SCHEDULER_CXXFLAGS += -mno-relax
  OBJECT_CXXFLAGS += --target=riscv64-unknown-freebsd -mno-relax -march=rv64gcxcheri -mabi=l64pc128d -cheri-bounds=very-aggressive
  ASMFLAGS += --target=riscv64-unknown-freebsd -march=rv64gcxcheri -mabi=l64pc128d
endif

ifdef enable_aarch64_morello
  # The Morello clang defaults to the host triple and then rejects -mabi=,
  # so --target is mandatory on every path (C++, object C++, and assembly).
  CXXFLAGS += --target=aarch64-unknown-freebsd -march=morello -mabi=purecap -cheri-bounds=very-aggressive
  OBJECT_CXXFLAGS += --target=aarch64-unknown-freebsd -march=morello -mabi=purecap -cheri-bounds=very-aggressive
  ASMFLAGS += --target=aarch64-unknown-freebsd -march=morello -mabi=purecap
endif

ifdef enable_aarch64_mte
  CXXFLAGS := $(CXXFLAGS) -march=armv8.5-a+memtag -fsanitize=hwaddress
  OBJECT_CXXFLAGS += -march=armv8.5-a+memtag -fsanitize=hwaddress
endif

ifdef enable_aarch64_pa
  CXXFLAGS := $(CXXFLAGS) -march=armv8.3-a+pauth -mbranch-protection=pac-ret
  OBJECT_CXXFLAGS += -march=armv8.3-a+pauth -mbranch-protection=pac-ret
endif

ifdef enable_aarch64_bti
  CXXFLAGS := $(CXXFLAGS) -march=armv8.5-a -mbranch-protection=bti
  OBJECT_CXXFLAGS += -march=armv8.5-a -mbranch-protection=bti
endif

# RISC-V ISA control-flow integrity (Zicfilp landing pads + Zicfiss shadow stack).
# Opt-in like the aarch64 hardware classes; the scheduler stays uninstrumented, so the
# flags reach only the case builds.  The ARCH is pinned to riscv64 (plain riscv64 has no
# -march, so the full march below is a clean override), and the conflicting class flags
# are rejected rather than silently clobbered.  The class self-arms the Zicfiss shadow
# stack at startup; that requires a CFI-capable kernel/firmware and exits 20 where it
# cannot arm.
ifeq ($(enable_riscv64_cfi),zicfiss)
  ifeq ($(enable_riscv64_cheri),yes)
    $(error enable_riscv64_cfi=zicfiss conflicts with enable_riscv64_cheri=yes: the CHERI target and -march cannot carry Zicfilp/Zicfiss)
  endif
  ifeq ($(enable_cet_shadow_stack),yes)
    $(error enable_riscv64_cfi=zicfiss conflicts with enable_cet_shadow_stack=yes: the CET flag has no arch gate and would override -fcf-protection=full)
  endif
  ifneq ($(ARCH),riscv64)
    $(error enable_riscv64_cfi=zicfiss requires ARCH=riscv64, not ARCH=$(ARCH))
  endif
  CXXFLAGS := $(CXXFLAGS) -march=rv64gc_zicfilp_zicfiss -fcf-protection=full -DCSB_CFI_SELF_ARM -fPIE -pie
  OBJECT_CXXFLAGS += -march=rv64gc_zicfilp_zicfiss -fcf-protection=full -DCSB_CFI_SELF_ARM -fPIE
endif

# The musl-based CFI classes (the zicfilp-only LP class and the armed both-extension
# class).  LPE is process-wide at arm time, so an uninstrumented libc faults at its
# first indirect call; these classes therefore build and link against ONE shared musl
# libc and libstdc++ staging built -fcf-protection=branch -- the env's
# stage_musl_cfi.sh four-artifact recipe, cached under build/musl-cfi/ and
# invalidated wholesale by any pin move (the house artifact model: tracked pins +
# shas here, the build cache untracked there).  The staging is branch-built
# (lpad-only, SSE-safe under the armed shadow stack) and shared by both classes; a
# -fcf-protection=full staging would bake Zicfiss sspush MOPs that need zimop on a
# zicfilp-only platform and break the LP class.  The build is fully static and
# non-PIE (the measured probe profile); only the armed class's CORPUS TUs compile
# -fcf-protection=full (both MOP sets; its platform advertises zicfiss, hence zimop)
# -- the staged libc stays branch-built for both classes.  Pins:
# musl 1.2.6 from https://musl.libc.org/releases/musl-1.2.6.tar.gz
# (sha256 d585fd3b613c66151fc3249e8ed44f77020cb5e6c1e635a616d3f9f82460512a);
# CVE dispositions: CVE-2026-40200 is 32-bit-only (N/A on riscv64), CVE-2026-6042 is
# an iconv DoS the corpus cannot reach, CVE-2025-26519 is fixed in 1.2.6.  The GCC
# source is the pinned toolchain's own tree (BASE-VER must equal the cross g++'s
# reported version); the binutils shim and the musl libgcc/libstdc++ come from that
# toolchain.  MUSL_CFI_ROOT is make/env overridable so the consuming venue can point
# it at its staged location; the layout is the gate script's output contract:
# sysroot/, cxx/{include,include-target,lib}, and libgcc/ carrying the lib64/lp64d
# copies of libgcc.a + libgcc_eh.a so the -B multilib-relative search hits the musl
# archives before the stock glibc ones -- AND crtbegin.o/crtend.o built under the
# class flags, so the -B startfile search hits the MARKED CRT before the driver's own
# uninstrumented glibc crtbegin.  With the stock crtbegin linked, its lpad-less
# __do_global_dtors_aux is an .fini_array entry and musl's __libc_exit_fini jalrs it
# after LPE arms: every armed process CPERRs at exit (measured 2026-12-04).  The
# staging census must therefore assert, corpus-wide, that every .init_array and
# .fini_array entry target carries an lpad entry instruction.
ifeq ($(enable_riscv64_cfi),zicfilp)
  ifeq ($(enable_riscv64_cheri),yes)
    $(error enable_riscv64_cfi=zicfilp conflicts with enable_riscv64_cheri=yes: the CHERI target and -march cannot carry Zicfilp)
  endif
  ifeq ($(enable_cet_shadow_stack),yes)
    $(error enable_riscv64_cfi=zicfilp conflicts with enable_cet_shadow_stack=yes: the CET flag has no arch gate and would override -fcf-protection=branch)
  endif
  ifneq ($(ARCH),riscv64)
    $(error enable_riscv64_cfi=zicfilp requires ARCH=riscv64, not ARCH=$(ARCH))
  endif
  MUSL_CFI_ROOT ?= build/musl-cfi
  CXXFLAGS := $(CXXFLAGS) -march=rv64gc_zicfilp -fcf-protection=branch -DCSB_CFI_SELF_ARM_LP --sysroot=$(MUSL_CFI_ROOT)/sysroot -nostdinc++ -I$(MUSL_CFI_ROOT)/cxx/include -I$(MUSL_CFI_ROOT)/cxx/include-target -static -L$(MUSL_CFI_ROOT)/cxx/lib -B$(MUSL_CFI_ROOT)/libgcc -Wl,--allow-multiple-definition
  OBJECT_CXXFLAGS += -march=rv64gc_zicfilp -fcf-protection=branch -DCSB_CFI_SELF_ARM_LP --sysroot=$(MUSL_CFI_ROOT)/sysroot -nostdinc++ -I$(MUSL_CFI_ROOT)/cxx/include -I$(MUSL_CFI_ROOT)/cxx/include-target
  # The link-only --allow-multiple-definition above is the interposition translation for
  # the static archive: lib/include/cfi.hpp:24's unconditional `cfi_offset` tentative and
  # builtin.hpp:26's `ra_addr` are strong per-TU definitions under GCC 16 -fno-common, and
  # the shared-lib classes absorb the duplicate by ELF interposition, which a static
  # archive cannot.  The case object precedes the archive in every link rule, so first-wins
  # resolves each symbol to the case's own definition -- exactly the shared classes'
  # interposition semantics.  (GCC 16 silently ignores -fcommon, measured, so that route is
  # unavailable; the extern-in-header alternative is a lib/ source change outside this plan.)
  # Static libcfi: no shared-lib closure (self-contained, fully static binaries).
  dynlibcfi := lib/common/libcfi.a
  DYNCFI_OPTION := lib/common/libcfi.a
endif
# The armed both-extension class ("=yes", the historical name, is its alias).  Same
# musl-CFI static staging as the LP-only class above (an instrumented libc is required
# for any LPE-armed process), but with the armed class's arch and codegen identity:
# -fcf-protection=full bakes BOTH MOP sets (Zicfiss sspush/sspopchk and Zicfilp lpad).
# Legal here because the class's platform advertises zicfiss as well as zicfilp, so
# zimop is available -- unlike the zicfilp-only class, which must avoid Zicfiss MOPs.
# The composed CSB_CFI_SELF_ARM_BOTH blob arms the shadow stack and then the landing
# pads; the static-archive interposition translation is the same
# -Wl,--allow-multiple-definition as the LP class.
ifneq ($(filter yes both,$(enable_riscv64_cfi)),)
  ifeq ($(enable_riscv64_cheri),yes)
    $(error enable_riscv64_cfi=both(=yes) conflicts with enable_riscv64_cheri=yes: the CHERI target and -march cannot carry Zicfilp/Zicfiss)
  endif
  ifeq ($(enable_cet_shadow_stack),yes)
    $(error enable_riscv64_cfi=both(=yes) conflicts with enable_cet_shadow_stack=yes: the CET flag has no arch gate and would override -fcf-protection=full)
  endif
  ifneq ($(ARCH),riscv64)
    $(error enable_riscv64_cfi=both(=yes) requires ARCH=riscv64, not ARCH=$(ARCH))
  endif
  MUSL_CFI_ROOT ?= build/musl-cfi
  CXXFLAGS := $(CXXFLAGS) -march=rv64gc_zicfilp_zicfiss -fcf-protection=full -DCSB_CFI_SELF_ARM_BOTH --sysroot=$(MUSL_CFI_ROOT)/sysroot -nostdinc++ -I$(MUSL_CFI_ROOT)/cxx/include -I$(MUSL_CFI_ROOT)/cxx/include-target -static -L$(MUSL_CFI_ROOT)/cxx/lib -B$(MUSL_CFI_ROOT)/libgcc -Wl,--allow-multiple-definition
  OBJECT_CXXFLAGS += -march=rv64gc_zicfilp_zicfiss -fcf-protection=full -DCSB_CFI_SELF_ARM_BOTH --sysroot=$(MUSL_CFI_ROOT)/sysroot -nostdinc++ -I$(MUSL_CFI_ROOT)/cxx/include -I$(MUSL_CFI_ROOT)/cxx/include-target
  # Same static-archive interposition translation as the LP class above; the case
  # object precedes the archive in every link rule, so first-wins resolves each symbol
  # to the case's own definition.  Static libcfi: self-contained, fully static.
  dynlibcfi := lib/common/libcfi.a
  DYNCFI_OPTION := lib/common/libcfi.a
endif
# Unconditional: a non-LP `make clean` must also remove a stale LP-mode archive
# (and its intermediate object), or the env lanes' submodule-clean post-assert
# flags them as untracked dirt.
rubbish += lib/common/libcfi.a lib/common/cfi_lp$(MIDFILE_SUFFIX)

CSB_TARGET_ARCH = $(ARCH)
ifdef enable_aarch64_morello
  CSB_TARGET_ARCH = aarch64-morello
endif
SCHEDULER_CXXFLAGS += -DCSB_TARGET_ARCH="\"$(CSB_TARGET_ARCH)\""

# define cases
mss-path  = mss
mss-cpps  = $(wildcard $(mss-path)/*.cpp)
mss-obj   = $(addsuffix $(MIDFILE_SUFFIX),$(addprefix $(test-path)/mss-, $(basename $(notdir $(mss-cpps)))))
mss-tests = $(addprefix $(test-path)/mss-, $(basename $(notdir $(mss-cpps))))
mss-cpps-prep = $(addsuffix .prep, $(mss-cpps))

mts-path  = mts
mts-cpps  = $(wildcard $(mts-path)/*.cpp)
mts-obj   = $(addsuffix $(MIDFILE_SUFFIX), $(addprefix $(test-path)/mts-, $(basename $(notdir $(mts-cpps)))))
mts-tests = $(addprefix $(test-path)/mts-, $(basename $(notdir $(mts-cpps))))
mts-cpps-prep = $(addsuffix .prep, $(mts-cpps))

acc-path  = acc
acc-cpps  = $(wildcard $(acc-path)/*.cpp)
acc-obj   = $(addsuffix $(MIDFILE_SUFFIX), $(addprefix $(test-path)/acc-, $(basename $(notdir $(acc-cpps)))))
acc-tests = $(addprefix $(test-path)/acc-, $(basename $(notdir $(acc-cpps))))
acc-cpps-prep = $(addsuffix .prep, $(acc-cpps))

cpi-path  = cpi
cpi-cpps  = $(wildcard $(cpi-path)/*.cpp)
cpi-obj   = $(addsuffix $(MIDFILE_SUFFIX), $(addprefix $(test-path)/cpi-, $(basename $(notdir $(cpi-cpps)))))
cpi-tests = $(addprefix $(test-path)/cpi-, $(basename $(notdir $(cpi-cpps))))
cpi-cpps-prep = $(addsuffix .prep, $(cpi-cpps))

cfi-path  = cfi
cfi-cpps  = $(wildcard $(cfi-path)/*.cpp)
cfi-obj   = $(addsuffix $(MIDFILE_SUFFIX), $(addprefix $(test-path)/cfi-, $(basename $(notdir $(cfi-cpps)))))
cfi-tests = $(addprefix $(test-path)/cfi-, $(basename $(notdir $(cfi-cpps))))
cfi-cpps-prep = $(addsuffix .prep, $(cfi-cpps))

sec-tests := $(mss-tests) $(mts-tests) $(acc-tests) $(cpi-tests) $(cfi-tests)
sec-tests-dump = $(addsuffix .dump, $(sec-tests))
sec-tests-prep := $(mss-cpps-prep) $(mts-cpps-prep) $(acc-cpps-prep) $(cpi-cpps-prep) $(cfi-cpps-prep)

headers := $(wildcard lib/include/*.hpp) $(wildcard lib/$(ARCH)/*.hpp) $(wildcard lib/$(CLIBAPI)/*.hpp)

extra_objects := lib/common/global_var lib/common/temp_file $(addprefix lib/$(ARCH)/, assembly) $(addprefix lib/$(CLIBAPI)/, signal)
extra_objects := $(addsuffix $(MIDFILE_SUFFIX), $(extra_objects))

libmss := $(addsuffix $(MIDFILE_SUFFIX), lib/common/mss)

all: run-test
.PHONY: all

run-test: scheduler/run-test.cpp lib/common/temp_file.cpp lib/include/temp_file.hpp scheduler/json.hpp $(test-path)/sys_info.txt
	$(CXX) $(SCHEDULER_CXXFLAGS) $< lib/common/temp_file.cpp  $(OUTPUT_EXE_OPTION)$@

ifeq ($(OSType),Windows_NT)

$(test-path)/sys_info.txt:
	-mkdir $(test-path)
	-mkdir $(log-path)
	echo "CPU: & System : " > $(test-path)/sys_info.txt
	systeminfo | findstr /C:"Windows" /C:"Intel" >> $(test-path)/sys_info.txt
	echo "Compiler : " >> $(test-path)/sys_info.txt
	echo "VSCMD_VER=" %VSCMD_VER% " UCRTVersion=" %UCRTVersion% " VCToolsVersion=" %VCToolsVersion% >> $(test-path)/sys_info.txt
	Reg Query "HKLM\SOFTWARE\WOW6432Node\Microsoft\Microsoft SDKs\Windows\v10.0" >> $(test-path)/sys_info.txt
	echo "Flags : " >> $(test-path)/sys_info.txt
	echo "OBJECT_CXXFLAGS = " $(OBJECT_CXXFLAGS) >> $(test-path)/sys_info.txt
	echo "CXXFLAGS = " $(CXXFLAGS) >> $(test-path)/sys_info.txt
	echo "LDFLAGS = " $(LDFLAGS) >> $(test-path)/sys_info.txt

rubbish += run-test.exe

else

$(test-path)/sys_info.txt:
	-mkdir -p $(test-path)
	-mkdir -p $(log-path)
	echo "CPU: $(CPU_INFO)" > $(test-path)/sys_info.txt
	echo "System : " >> $(test-path)/sys_info.txt
	uname -srp >> $(test-path)/sys_info.txt
	echo "Compiler : " >> $(test-path)/sys_info.txt
	$(CXX) --version >> $(test-path)/sys_info.txt
	echo "LIBC : " >> $(test-path)/sys_info.txt
	$(OBJDUMP) --version >> $(test-path)/sys_info.txt
	echo "Flags : " >> $(test-path)/sys_info.txt
	echo "OBJECT_CXXFLAGS = " $(OBJECT_CXXFLAGS) >> $(test-path)/sys_info.txt
	echo "CXXFLAGS = " $(CXXFLAGS) >> $(test-path)/sys_info.txt
	echo "LDFLAGS = " $(LDFLAGS) >> $(test-path)/sys_info.txt

rubbish += run-test

endif


ifneq ($(filter zicfilp yes both,$(enable_riscv64_cfi)),)
# Static libcfi for the musl-based classes: compile under the class flags, then
# archive -- no shared-lib closure, so every such binary is fully self-contained.
$(dynlibcfi): lib/common/cfi.cpp  lib/include/cfi.hpp
	$(CXX) $(OBJECT_CXXFLAGS) -c $< -o lib/common/cfi_lp$(MIDFILE_SUFFIX)
	ar rcs $@ lib/common/cfi_lp$(MIDFILE_SUFFIX)
else
$(dynlibcfi): lib/common/cfi.cpp  lib/include/cfi.hpp
	$(CXX) $(OBJECT_CXXFLAGS) $< $(OUTPUT_DYN_OPTION)$@ $(LIB_LDFLAGS)
endif

cfi_base := $(basename $(dynlibcfi))
rubbish += $(cfi_base).so $(cfi_base).dll $(cfi_base).pdb $(cfi_base).obj $(cfi_base).lib $(cfi_base).ilk $(cfi_base).exp lib/common/cfi.obj

$(extra_objects): %$(MIDFILE_SUFFIX) : %.cpp $(headers)
	$(CXX) $(OBJECT_CXXFLAGS) $< $(OUTPUT_LIB_OPTION)$@ $(LIB_LDFLAGS)

rubbish += $(extra_objects)

$(independent_assembly): %$(MIDFILE_SUFFIX) : %.asm
	$(ASM) $(OUTPUT_LIB_OPTION)$@ $(ASMFLAGS) $^ $(LIB_LDFLAGS)

rubbish += $(independent_assembly)

$(libmss): %$(MIDFILE_SUFFIX) : %.cpp lib/include/mss.hpp
	$(CXX) $(OBJECT_CXXFLAGS) -c $< $(OUTPUT_LIB_OPTION)$@ $(LIB_LDFLAGS)

rubbish += $(libmss)

$(mss-obj): $(test-path)/mss-%$(MIDFILE_SUFFIX):$(mss-path)/%.cpp
	$(CXX) $(OBJECT_CXXFLAGS) $< $(OUTPUT_LIB_OPTION)$@ $(LIB_LDFLAGS)

$(mss-tests): %:%$(MIDFILE_SUFFIX) $(extra_objects) $(libmss) $(independent_assembly)
	$(CXX) $(CXXFLAGS) $< $(extra_objects) $(independent_assembly) $(libmss) $(OUTPUT_EXE_OPTION)$@ $(LDFLAGS)

$(mss-cpps-prep): %.prep:%
	$(CXX) -E $(CXXFLAGS) $< > $@

$(mts-obj): $(test-path)/mts-%$(MIDFILE_SUFFIX):$(mts-path)/%.cpp
	$(CXX) $(OBJECT_CXXFLAGS) $< $(OUTPUT_LIB_OPTION)$@ $(LIB_LDFLAGS)

$(mts-tests): %:%$(MIDFILE_SUFFIX) $(extra_objects) $(libmss) $(independent_assembly)
	$(CXX) $(CXXFLAGS) $< $(extra_objects) $(independent_assembly) $(libmss) $(OUTPUT_EXE_OPTION)$@ $(LDFLAGS)

$(mts-cpps-prep): %.prep:%
	$(CXX) -E $(CXXFLAGS) $< > $@

$(acc-obj): $(test-path)/acc-%$(MIDFILE_SUFFIX):$(acc-path)/%.cpp
	$(CXX) $(OBJECT_CXXFLAGS) $< $(OUTPUT_LIB_OPTION)$@ $(LIB_LDFLAGS)

$(acc-tests): %:%$(MIDFILE_SUFFIX) $(extra_objects) $(independent_assembly)
	$(CXX) $(CXXFLAGS) $< $(extra_objects) $(independent_assembly) $(OUTPUT_EXE_OPTION)$@ $(LDFLAGS)

# The extraction runs the platform's objdump, passed in through the published
# OBJDUMP knob (the env lanes set it on the command line): a bare `objdump` used
# to be resolved through PATH and picked the x86_64 objdump on the aarch64 lanes
# (defer-issue-aarch64-func-opcode-extraction-host-objdump).
$(test-path)/acc-read-func-func-opcode.tmp: $(func-opcode-gen) $(test-path)/acc-read-func
ifeq ($(OSType),Windows_NT)
	set "OBJDUMP=$(OBJDUMP)" && $< $(test-path)\acc-read-func.exe helper 8 $(test-path)\acc-read-func-func-opcode.tmp
else
	OBJDUMP="$(OBJDUMP)" $^ helper 8 $@
endif

$(test-path)/acc-read-func.gen: %.gen:% $(test-path)/acc-read-func-func-opcode.tmp
ifeq ($(OSType), Windows_NT)
	copy /Y $(test-path)\acc-read-func.exe $(test-path)\acc-read-func.gen
else
	cp $< $@
endif

$(acc-cpps-prep): %.prep:%
	$(CXX) -E $(CXXFLAGS) $< > $@

$(cpi-obj): $(test-path)/cpi-%$(MIDFILE_SUFFIX):$(cpi-path)/%.cpp
	$(CXX) $(OBJECT_CXXFLAGS) $< $(OUTPUT_LIB_OPTION)$@ $(LIB_LDFLAGS)

$(cpi-tests): %:%$(MIDFILE_SUFFIX) $(extra_objects) $(dynlibcfi) $(independent_assembly)
	$(CXX) $(CXXFLAGS) $< $(extra_objects) $(independent_assembly) $(DYNCFI_OPTION) $(OUTPUT_EXE_OPTION)$@  $(LDFLAGS)

$(cpi-cpps-prep): %.prep:%
	$(CXX) -E $(CXXFLAGS) $< > $@

$(cfi-obj): $(test-path)/cfi-%$(MIDFILE_SUFFIX):$(cfi-path)/%.cpp
	$(CXX) $(OBJECT_CXXFLAGS) $< $(OUTPUT_LIB_OPTION)$@ $(LIB_LDFLAGS)

$(cfi-tests): %:%$(MIDFILE_SUFFIX) $(extra_objects) $(dynlibcfi) $(independent_assembly)
	$(CXX) $(CXXFLAGS) $< $(extra_objects) $(independent_assembly) $(DYNCFI_OPTION) $(OUTPUT_EXE_OPTION)$@ $(LDFLAGS)

$(cfi-cpps-prep): %.prep:%
	$(CXX) -E $(CXXFLAGS) $< > $@

rubbish += results.json results.dat variables.json

dump: $(sec-tests-dump)
$(sec-tests-dump): %.dump:%
	$(OBJDUMP) $(OBJDUMPFLAGS) $< > $@

prep: $(sec-tests-prep)

ifeq ($(OSType),Windows_NT)

# cmd can not identify "/", so use powershell remove-item
# powershell remove-item separates diff items by comma not whitespace

rubbish:= $(subst /,\,$(rubbish))
clean:
	-del /Q $(rubbish) $(test-path) $(log-path) *.tmp *.ilk *.pdb *.obj *.exe *.dump *.dll *.lib *.exp

else

clean:
	-rm -rf $(rubbish) $(test-path) $(log-path) *.tmp > /dev/null 2>&1

endif

.PHONY: clean run dump prep
