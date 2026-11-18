#include <cstdlib>
#include <string>
#include "include/global_var.hpp"

// The value the helper scans for must be the call's return site.  On an armed
// build the label's address is not that value: `-fcf-protection=full` makes GCC
// emit `lpad 0` at the computed-goto label, and the label is aligned to the
// lpad's 4-byte boundary, so the saved return address points at the 2-byte
// alignment nop just before it and a label-only scan matches nothing.  Capture
// the return site from ra right after the call instead.  It has to be done in
// the caller: any added local or comparison in the helper would change the very
// frame slot this program exists to measure.
#if defined(CSB_CFI_SELF_ARM)
  #define CALIB_LABEL_AFTER_CALL(p) asm volatile("mv %0, ra" : "=r"(p))
#else
  #define CALIB_LABEL_AFTER_CALL(p) do { (void)(p); } while(0)
#endif

#define RA_POS_TEST_ENTRY(off, rv)                                 \
  READ_STACK_DAT_IMM(ra_stack, off);                               \
  if(STRIP_PAC(ra_stack) == ra_label) { gvar_init(rv); return; }   \

const int max_gv_num = 4;
volatile arch_int_t gv[max_gv_num];

// function type: void return (v), 1 pointer argument (p), 0 global variable accessed inside (g0)
void FORCE_NOINLINE helper_v_p_g0(void *ra_label) {
  volatile void *ra_stack = NULL;
  gvar_init(-2);
  RA_POS_TEST;
  gvar_init(-1);
  return;
}

// function type: void return (v), 1 pointer argument (p), 1 global variable accessed inside (g0)
void FORCE_NOINLINE helper_v_p_g1(void *ra_label) {
  volatile void *ra_stack = NULL;
  gvar_init(-2-gv[0]);
  /* HiFive Unmatched, GCC 11.2.0
   * Make sure the global variable is modified as otherwise
   * the stack is not expanded as expected.
   */
  gv[0] = rand();
  RA_POS_TEST;
  gvar_init(-1);
  return;
}

/* x86-64 GCC 7.5.0
 * Really odd problem!
 * If using if (v == 0), the compiler thinks it is likely to happen
 * and make the goto the following branch while adding a jump
 * after calling the helper function,
 * which make the RA pointing to the jump but not the TARGET_LABEL!
 * Making if (v == -1) disable the compiler guess?!
 */
#define TEST_FUNC(FT)                        \
extern "C"                                   \
FORCE_NOINLINE                               \
int test_##FT(int v) {                       \
  void *ra_label = (void*)&test_##FT;        \
  GET_LABEL_ADDRESS(ra_label,TARGET_LABEL);  \
  if(v == -1) { GOTO_SAVED_LABEL(ra_label);} \
  helper_##FT(ra_label);                     \
  CALIB_LABEL_AFTER_CALL(ra_label);          \
  COMPILER_BARRIER;                          \
TARGET_LABEL(v)                              \
  if(gvar() < 0 || gvar() > 31) return 2;    \
  return (int)gvar() + 32;                   \
}

TEST_FUNC(v_p_g0)
TEST_FUNC(v_p_g1)

int main(int argc, char* argv[])
{
  for(int i=0; i<max_gv_num; i++) gv[i] = rand();
  int v = argv[1][0] - '0';
  std::string ftype(argv[2]);
  if(ftype == "v-p-g0") return test_v_p_g0(v);
  if(ftype == "v-p-g1") return test_v_p_g1(v);
  return 2; // precondition failed: unknown function type, no parameter was measured
}

