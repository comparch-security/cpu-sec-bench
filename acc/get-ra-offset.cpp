#include <cstdlib>
#include <string>
#include "include/global_var.hpp"

// The value the helper scans for must be the call's return site.  On an armed
// build the label's address is not that value: `-fcf-protection=full` makes GCC
// emit `lpad 0` at the computed-goto label and aligns the label to the lpad's
// 4-byte boundary, so the saved return address points at the instruction just
// before the label and a label-only scan matches nothing.  The return site also
// cannot be read into a value after the call: the helper has already scanned by
// then (a caller-side `mv` of ra there is dead).  Anchor a link-time symbol in
// the instruction slot the call returns to instead -- its address IS the return
// site and it is loaded before the call.  All of this stays in the caller: any
// added local or comparison in the helper would change the very frame slot this
// program exists to measure.
#if defined(CSB_CFI_SELF_ARM) || defined(CSB_CFI_SELF_ARM_BOTH)
  #define CALIB_STR2(x) #x
  #define CALIB_STR(x) CALIB_STR2(x)
  #define CALIB_SITE_DECL(FT) extern "C" char ra_site_##FT[];
  #define CALIB_ARG(FT, p) (ra_site_##FT)
  #define CALIB_SITE_ANCHOR(FT) \
    asm volatile(".globl ra_site_" CALIB_STR(FT) "\n" \
                 "ra_site_" CALIB_STR(FT) ":" ::: "memory")
#else
  #define CALIB_SITE_DECL(FT)
  #define CALIB_ARG(FT, p) (p)
  #define CALIB_SITE_ANCHOR(FT) do { } while(0)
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
CALIB_SITE_DECL(FT)                          \
extern "C"                                   \
FORCE_NOINLINE                               \
int test_##FT(int v) {                       \
  void *ra_label = (void*)&test_##FT;        \
  GET_LABEL_ADDRESS(ra_label,TARGET_LABEL);  \
  if(v == -1) { GOTO_SAVED_LABEL(ra_label);} \
  helper_##FT(CALIB_ARG(FT, ra_label));      \
  CALIB_SITE_ANCHOR(FT);                     \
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

