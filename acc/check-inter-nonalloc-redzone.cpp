#include "include/mss.hpp"
#include "include/assembly.hpp"
#include "include/conf.hpp"
#include "include/temp_file.hpp"
#include <cstdlib>

int g_argc;
char** g_argv;

FORCE_NOINLINE int check_every_aligned(char const* const* ptr) {
  long long abs_dist = 0;
  for(int i = 0; i < 16; i+=2){
    long long aligned_len = 0x1LL << (i >> 1);
    GET_DISTANCE(abs_dist, (long long)ptr[i+1], (long long)ptr[i]);
    long long signed_dist = abs_dist;
    if(!write_to_temp_file(abs_dist, g_argc, g_argv))
      return 2; // precondition failed: the measured distance could not be recorded
    abs_dist = llabs(abs_dist);
    if(aligned_len == abs_dist){
      if(!rewrite_temp_file(signed_dist, g_argc, g_argv))
        return 2; // precondition failed: the matched distance could not be recorded
      return 64;
    }
  }
  return 65;
}

int main(int argc, char* argv[])
{
  INIT_BUFFER;
  g_argc = argc;
  g_argv = argv;
  return check_every_aligned(STR2UL(RSTR(REGION_KIND), BSTR(BUFFER_KIND)));

  UNINIT_BUFFER;
}
