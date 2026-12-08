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
