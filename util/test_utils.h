#ifndef AOC_2026_UTIL_TEST_UTILS_H
#define AOC_2026_UTIL_TEST_UTILS_H

#include <sys/time.h>

#include "mstd/include/mstd_test.h"

void simple_pretest (mstd_test test, void *env, mstd_test_params params);
void simple_posttest (mstd_test test, void *env, mstd_test_params params);

#endif // AOC_2026_UTIL_TEST_UTILS_H

#ifdef AOC_2026_UTIL_TEST_UTILS_IMPL

struct SimpleEnv
{
    struct timeval tik;
    struct timeval tok;
};
typedef struct SimpleEnv SimpleEnv;

void
simple_pretest (mstd_test test, void *env, mstd_test_params params)
{
    MSTD_MACRO_UNUSED_VAR (params);
    gettimeofday (&(((SimpleEnv *)env)->tik), NULL);
    printf ("[TEST] %s start\n", test.name);
}

void
simple_posttest (mstd_test test, void *env, mstd_test_params params)
{
    MSTD_MACRO_UNUSED_VAR (test);
    MSTD_MACRO_UNUSED_VAR (params);
    gettimeofday (&(((SimpleEnv *)env)->tok), NULL);
    long usec_d
        = ((SimpleEnv *)env)->tok.tv_usec - ((SimpleEnv *)env)->tik.tv_usec;
    printf ("  [SUCCESS] elapsed %ld.%03ldms\n", usec_d / 1000, usec_d % 1000);
    ((SimpleEnv *)env)->tik = (struct timeval){ 0 };
    ((SimpleEnv *)env)->tok = (struct timeval){ 0 };
}

#endif // AOC_2026_UTIL_TEST_UTILS_IMPL
