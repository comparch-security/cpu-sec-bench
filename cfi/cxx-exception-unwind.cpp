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
