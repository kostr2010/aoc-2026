#ifndef AOC_2026_UTIL_TEST_UTILS_H
#define AOC_2026_UTIL_TEST_UTILS_H

#include <sys/time.h>

#include "mstd/include/mstd_test.h"

void simple_presuite (mstd_test_suite test, void *env);
void simple_postsuite (mstd_test_suite test, void *env);

void simple_pretest (mstd_test test, void *env);
void simple_posttest (mstd_test test, void *env);

#endif // AOC_2026_UTIL_TEST_UTILS_H

#ifdef AOC_2026_UTIL_TEST_UTILS_IMPL

struct SimpleEnv
{
    struct timeval suite_tik;
    struct timeval suite_tok;
    struct timeval test_tik;
    struct timeval test_tok;
};
typedef struct SimpleEnv SimpleEnv;

void
simple_presuite (mstd_test_suite suite, void *env)
{
    gettimeofday (&(((SimpleEnv *)env)->suite_tik), NULL);
    printf ("[SUITE] %s\n", suite.name);
}

void
simple_postsuite (mstd_test_suite suite, void *env)
{
    MSTD_MACRO_UNUSED_VAR (suite);

    gettimeofday (&(((SimpleEnv *)env)->suite_tok), NULL);
    long usec_d = ((SimpleEnv *)env)->suite_tok.tv_usec
                  - ((SimpleEnv *)env)->suite_tik.tv_usec;
    printf ("[SUITE] %s elapsed %ld.%03ldms\n", suite.name, usec_d / 1000,
            usec_d % 1000);
    ((SimpleEnv *)env)->suite_tik = (struct timeval){ 0 };
    ((SimpleEnv *)env)->suite_tok = (struct timeval){ 0 };
}

void
simple_pretest (mstd_test test, void *env)
{
    gettimeofday (&(((SimpleEnv *)env)->test_tik), NULL);
    printf ("\t[TEST] %s\n", test.name);
}

void
simple_posttest (mstd_test test, void *env)
{
    MSTD_MACRO_UNUSED_VAR (test);

    gettimeofday (&(((SimpleEnv *)env)->test_tok), NULL);
    long usec_d = ((SimpleEnv *)env)->test_tok.tv_usec
                  - ((SimpleEnv *)env)->test_tik.tv_usec;
    printf ("\t[TEST] %s elapsed %ld.%03ldms\n", test.name, usec_d / 1000,
            usec_d % 1000);
    ((SimpleEnv *)env)->test_tik = (struct timeval){ 0 };
    ((SimpleEnv *)env)->test_tok = (struct timeval){ 0 };
}

#endif // AOC_2026_UTIL_TEST_UTILS_IMPL
