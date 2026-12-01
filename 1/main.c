#include <assert.h>
#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define AOC_2026_UTIL_CUSTOM_ALLOCATORS_IMPL
#include "util/custom_allocators.h"

#include "mstd/include/mstd_macro.h"

#define MSTD_ALGO_IMPL
#include "mstd/include/mstd_algo.h"

#define MSTD_ARR_IMPL
#include "mstd/include/mstd_arr.h"

#define MSTD_TEST_IMPL
#include "mstd/include/mstd_test.h"

#define N_MOST_COMMON 3
#define N_LEAST_COMMON 3

#define CHECK_EQ(l, r) assert ((l) == (r))
#define CHECK_NEQ(l, r) assert ((l) != (r))
#define CHECK_NONNULL(v) CHECK_NEQ (NULL, (v))

struct Result
{
    int part_1;
    int part_2;
};
typedef struct Result Result;

static int
ID_cmp (const void *l, const void *r)
{
    return *(int *)l < *(int *)r;
}

// Mutating
// O(count * log(count)) time
// O(1) space
static Result
solution_1 (int *begin, size_t count)
{
    if (count < N_MOST_COMMON || count < N_LEAST_COMMON)
        {
            return (Result){ .part_1 = 0, .part_2 = 0 };
        }

    size_t idx_min = 0;
    int most_common_values[N_MOST_COMMON] = { 0 };
    size_t most_common_counts[N_MOST_COMMON] = { 0 };
    for (size_t i = 0; i < N_MOST_COMMON; ++i)
        {
            most_common_counts[i] = 0;
        }

    size_t idx_max = 0;
    int least_common_values[N_LEAST_COMMON] = { 0 };
    size_t least_common_counts[N_LEAST_COMMON] = { 0 };
    for (size_t i = 0; i < N_LEAST_COMMON; ++i)
        {
            least_common_counts[i] = SIZE_MAX;
        }

    void *end = begin + count;

    mstd_algo_qsort (begin, end, sizeof (int), ID_cmp);

    while (begin != end)
        {
            int needle = *begin;
            size_t needle_count = 0;
            int *iter = NULL;
            for (iter = begin; (!ID_cmp (iter, begin) && !ID_cmp (begin, iter))
                               && iter != end;
                 ++iter)
                {
                    ++needle_count;
                }

            if (needle_count > most_common_counts[idx_min])
                {
                    most_common_values[idx_min] = needle;
                    most_common_counts[idx_min] = needle_count;
                    for (size_t i = 0; i < N_MOST_COMMON; ++i)
                        {
                            if (most_common_counts[i]
                                < most_common_counts[idx_min])
                                {
                                    idx_min = i;
                                }
                        }
                }

            if (needle_count < least_common_counts[idx_max])
                {
                    least_common_values[idx_max] = needle;
                    least_common_counts[idx_max] = needle_count;
                    for (size_t i = 0; i < N_LEAST_COMMON; ++i)
                        {
                            if (least_common_counts[i]
                                > least_common_counts[idx_max])
                                {
                                    idx_max = i;
                                }
                        }
                }

            begin = iter;
        }

    int result_part_1 = most_common_values[0];
    for (size_t i = 1; i < N_MOST_COMMON; ++i)
        {
            result_part_1 *= most_common_values[i];
        }

    int result_part_2 = least_common_values[0];
    for (size_t i = 1; i < N_LEAST_COMMON; ++i)
        {
            result_part_2 *= least_common_values[i];
        }

    return (Result){ .part_1 = result_part_1, .part_2 = result_part_2 };
}

// Non-mutating
// O(count^2) time
// O(1) space
Result
solution_2 (int *begin, size_t count)
{
#define WINDOW_SIZE 100
    MSTD_MACRO_UNUSED_VAR (begin);
    MSTD_MACRO_UNUSED_VAR (count);
    return (Result){ .part_1 = 0, .part_2 = 0 };
#undef WINDOW_SIZE
}

static int *
parse_input (const char *fname)
{
    CHECK_NONNULL (fname);
    FILE *ifile = fopen (fname, "r");
    CHECK_NONNULL (ifile);

    CHECK_NEQ (-1, fseek (ifile, 0L, SEEK_SET));
    CHECK_NEQ (-1, fseek (ifile, 0L, SEEK_END));
    long fsize = ftell (ifile);
    assert (fsize > 0);
    CHECK_NEQ (-1, fseek (ifile, 0L, SEEK_SET));

    char *buffer = (char *)malloc (fsize * sizeof (char));
    CHECK_NONNULL (buffer);

    size_t count = fread (buffer, sizeof (char), fsize, ifile);
    CHECK_EQ (fsize, (long)count);

    int is_composing_number = 0;
    char *cur_number_start = NULL;
    mstd_alloc alloc = get_stdlib_allocator ();
    int *ids = mstd_arr_new (int, alloc);
    for (char *ptr = buffer; ptr < buffer + fsize; ptr++)
        {
            char c = *ptr;
            if (isspace (c))
                {
                    if (is_composing_number)
                        {
                            is_composing_number = 0;
                            ids = mstd_arr_fit_at_least (ids, 1);
                            int cur_number_multiplier = 1;
                            for (int i = 1; i < ptr - cur_number_start; ++i)
                                {
                                    cur_number_multiplier *= 10;
                                }
                            int cur_number = 0;
                            for (char *i = cur_number_start; i < ptr; ++i)
                                {
                                    cur_number
                                        += (*i - '0') * cur_number_multiplier;
                                    cur_number_multiplier /= 10;
                                }
                            mstd_arr_push (ids, cur_number);
                        }
                    continue;
                }
            assert (isdigit (c));
            if (is_composing_number == 0)
                {
                    is_composing_number = 1;
                    cur_number_start = ptr;
                }
        }
    CHECK_EQ (0, is_composing_number);

    return ids;
}

struct TestEnv
{
    const char *test_fname;
    const char *expected_fname;
};
typedef struct TestEnv TestEnv;

MSTD_TEST (solution_1_test_input)
{
    TestEnv *tenv = (TestEnv *)env;

    Result expected;
    int *input = NULL;
    MSTD_MACRO_SCOPE (input = parse_input (tenv->expected_fname),
                      mstd_arr_delete (input))
    {
        MSTD_TEST_ASSERT_NONNULL (input);
        size_t id_count = mstd_arr_len (input);
        MSTD_TEST_ASSERT_EQ (2, id_count);
        expected = (Result){ .part_1 = input[0], .part_2 = input[1] };
    }

    Result actual;
    MSTD_MACRO_SCOPE (input = parse_input (tenv->test_fname),
                      mstd_arr_delete (input))
    {
        MSTD_TEST_ASSERT_NONNULL (input);
        size_t id_count = mstd_arr_len (input);
        actual = solution_1 (input, id_count);
    }

    MSTD_TEST_ASSERT_EQ (actual.part_1, expected.part_1);
    MSTD_TEST_ASSERT_EQ (actual.part_2, expected.part_2);
}

MSTD_TEST (solution_2_test_input)
{
    TestEnv *tenv = (TestEnv *)env;

    Result expected;
    int *input = NULL;
    MSTD_MACRO_SCOPE (input = parse_input (tenv->expected_fname),
                      mstd_arr_delete (input))
    {
        MSTD_TEST_ASSERT_NONNULL (input);
        size_t id_count = mstd_arr_len (input);
        MSTD_TEST_ASSERT_EQ (2, id_count);
        expected = (Result){ .part_1 = input[0], .part_2 = input[1] };
    }

    Result actual;
    MSTD_MACRO_SCOPE (input = parse_input (tenv->test_fname),
                      mstd_arr_delete (input))
    {
        MSTD_TEST_ASSERT_NONNULL (input);
        size_t id_count = mstd_arr_len (input);
        actual = solution_2 (input, id_count);
    }

    MSTD_TEST_ASSERT_EQ (actual.part_1, expected.part_1);
    MSTD_TEST_ASSERT_EQ (actual.part_2, expected.part_2);
}

MSTD_TEST_SUITE (tests, solution_1_test_input /*, solution_2_test_input*/);

static void
pretest (mstd_test test, void *env, mstd_test_params params)
{
    MSTD_MACRO_UNUSED_VAR (env);
    MSTD_MACRO_UNUSED_VAR (params);
    printf ("Running test %s \n", test.name);
}

static void
posttest (mstd_test test, void *env, mstd_test_params params)
{
    MSTD_MACRO_UNUSED_VAR (env);
    MSTD_MACRO_UNUSED_VAR (params);
    printf ("Finished test %s \n", test.name);
}

int
main (void)
{
    TestEnv tenv
        = { .test_fname = "/home/kostr2010/aoc-2026/1/test/in.txt",
            .expected_fname = "/home/kostr2010/aoc-2026/1/test/out.txt" };
    mstd_test_suite_run (tests, &tenv, MSTD_TEST_PARAMS_NONE, pretest,
                         posttest);

    const char *input_fname = "/home/kostr2010/aoc-2026/1/input/in.txt";

    int *input = NULL;

    Result res_solution_1;
    MSTD_MACRO_SCOPE (input = parse_input (input_fname),
                      mstd_arr_delete (input))
    {
        CHECK_NONNULL (input);
        size_t id_count = mstd_arr_len (input);
        res_solution_1 = solution_1 (input, id_count);
    }

    Result res_solution_2;
    MSTD_MACRO_SCOPE (input = parse_input (input_fname),
                      mstd_arr_delete (input))
    {
        CHECK_NONNULL (input);
        size_t id_count = mstd_arr_len (input);
        res_solution_2 = solution_2 (input, id_count);
    }

    MSTD_MACRO_UNUSED_VAR (res_solution_2);
    // CHECK_EQ (res_solution_1.part_1, res_solution_2.part_1);
    // CHECK_EQ (res_solution_1.part_2, res_solution_2.part_2);

    printf ("%d\n%d\n", res_solution_1.part_1, res_solution_1.part_2);

    return EXIT_SUCCESS;
}
