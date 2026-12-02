#ifndef AOC_2026_UTIL_TEST_UTILS_H
#define AOC_2026_UTIL_TEST_UTILS_H

#include "mstd/include/mstd_test.h"

void simple_pretest (mstd_test test, void *env, mstd_test_params params);
void simple_posttest (mstd_test test, void *env, mstd_test_params params);

#endif // AOC_2026_UTIL_TEST_UTILS_H

#ifdef AOC_2026_UTIL_TEST_UTILS_IMPL

void
simple_pretest (mstd_test test, void *env, mstd_test_params params)
{
    MSTD_MACRO_UNUSED_VAR (env);
    MSTD_MACRO_UNUSED_VAR (params);
    printf ("Running test %s \n", test.name);
}

void
simple_posttest (mstd_test test, void *env, mstd_test_params params)
{
    MSTD_MACRO_UNUSED_VAR (test);
    MSTD_MACRO_UNUSED_VAR (env);
    MSTD_MACRO_UNUSED_VAR (params);
}

#endif // AOC_2026_UTIL_TEST_UTILS_IMPL
