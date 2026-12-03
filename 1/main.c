#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "util/macros.h"

#include "mstd/include/mstd_macro.h"

#define AOC_2026_UTIL_FILE_READERS_IMPL
#include "util/file_readers.h"

#define AOC_2026_UTIL_CUSTOM_ALLOCATORS_IMPL
#include "util/custom_allocators.h"

#define AOC_2026_UTIL_TEST_UTILS_IMPL
#include "util/test_utils.h"

#define MSTD_ALGO_IMPL
#include "mstd/include/mstd_algo.h"

#define MSTD_ARR_IMPL
#include "mstd/include/mstd_arr.h"

#define MSTD_TEST_IMPL
#include "mstd/include/mstd_test.h"

#define MSTD_VIEW_IMPL
#include "mstd/include/mstd_view.h"

#define N_MOST_COMMON 3
#define N_LEAST_COMMON 3

// Possible mutating solution:
// qsort the list and iterate it, accumulating the frequencies
// O(count * log(count)) time;

// Globals to be able to use them in comparator
mstd_arr (int) FREQ_MAP_KEYS = NULL;
mstd_arr (size_t) FREQ_MAP_VALUES = NULL;
mstd_arr (size_t) FREQ_MAP_ORDER = NULL;

int
freq_map_order_cmp (const void *l, const void *r)
{
    size_t freq_l = FREQ_MAP_VALUES[*(size_t *)l];
    size_t freq_r = FREQ_MAP_VALUES[*(size_t *)r];
    return freq_l < freq_r;
}

static void
reset_freq_map ()
{
    if (NULL != FREQ_MAP_KEYS)
        {
            mstd_arr_delete (FREQ_MAP_KEYS);
            FREQ_MAP_KEYS = NULL;
        }
    if (NULL != FREQ_MAP_VALUES)
        {
            mstd_arr_delete (FREQ_MAP_VALUES);
            FREQ_MAP_VALUES = NULL;
        }
    if (NULL != FREQ_MAP_ORDER)
        {
            mstd_arr_delete (FREQ_MAP_ORDER);
            FREQ_MAP_ORDER = NULL;
        }
}

static void
populate_freq_map (int *begin, size_t count)
{
    CHECK_NULL (FREQ_MAP_KEYS);
    FREQ_MAP_KEYS = mstd_arr_new (int, stdlib_alloc ());
    CHECK_NONNULL (FREQ_MAP_KEYS);

    CHECK_NULL (FREQ_MAP_VALUES);
    FREQ_MAP_VALUES = mstd_arr_new (size_t, stdlib_alloc ());
    CHECK_NONNULL (FREQ_MAP_VALUES);

    CHECK_NULL (FREQ_MAP_ORDER);
    FREQ_MAP_ORDER = mstd_arr_new (size_t, stdlib_alloc ());
    CHECK_NONNULL (FREQ_MAP_ORDER);

    int *end = begin + count;
    for (int *i = begin; i < end; ++i)
        {
            CHECK_NONNULL (i);
            int value = *i;
            size_t freq_map_idx = SIZE_MAX;
            for (size_t j = 0; j < mstd_arr_len (FREQ_MAP_KEYS); ++j)
                {
                    if (FREQ_MAP_KEYS[j] == value)
                        {
                            freq_map_idx = j;
                            break;
                        }
                }
            if (freq_map_idx == SIZE_MAX)
                {
                    freq_map_idx = mstd_arr_len (FREQ_MAP_KEYS);
                    FREQ_MAP_KEYS = mstd_arr_fit_at_least (FREQ_MAP_KEYS, 1);
                    mstd_arr_push (FREQ_MAP_KEYS, value);
                    FREQ_MAP_VALUES
                        = mstd_arr_fit_at_least (FREQ_MAP_VALUES, 1);
                    mstd_arr_push (FREQ_MAP_VALUES, 0);
                    FREQ_MAP_ORDER = mstd_arr_fit_at_least (FREQ_MAP_ORDER, 1);
                    mstd_arr_push (FREQ_MAP_ORDER, freq_map_idx);
                }
            FREQ_MAP_VALUES[freq_map_idx] += 1;
        }

    CHECK_EQ (mstd_arr_len (FREQ_MAP_ORDER), mstd_arr_len (FREQ_MAP_VALUES));
    CHECK_EQ (mstd_arr_len (FREQ_MAP_ORDER), mstd_arr_len (FREQ_MAP_KEYS));

    mstd_algo_qsort (
        FREQ_MAP_ORDER, FREQ_MAP_ORDER + mstd_arr_len (FREQ_MAP_ORDER),
        mstd_arr_get_header (FREQ_MAP_ORDER)->elem_size, freq_map_order_cmp);
}

// Non-mutating
// O(count^2) performance because no map :(
// And I can't be bothered to write one
static int
part_1 (int *begin, size_t count)
{
    int result = 1;

    MSTD_MACRO_SCOPE (populate_freq_map (begin, count), reset_freq_map ())
    {
        assert (N_LEAST_COMMON < mstd_arr_len (FREQ_MAP_ORDER));

        for (size_t i = 0; i < N_MOST_COMMON; ++i)
            {
                size_t freq_map_idx = mstd_arr_len (FREQ_MAP_ORDER) - 1 - i;
                result *= FREQ_MAP_KEYS[FREQ_MAP_ORDER[freq_map_idx]];
            }
    }

    return result;
}

// Non-mutating
// O(count^2) performance because no map :(
// And I can't be bothered to write one
int
part_2 (int *begin, size_t count)
{
    int result = 1;

    MSTD_MACRO_SCOPE (populate_freq_map (begin, count), reset_freq_map ())
    {
        assert (N_LEAST_COMMON < mstd_arr_len (FREQ_MAP_ORDER));

        for (size_t i = 0; i < N_LEAST_COMMON; ++i)
            {
                result *= FREQ_MAP_KEYS[FREQ_MAP_ORDER[i]];
            }
    }

    return result;
}

MSTD_TEST (part_1_input_1)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "/home/kostr2010/aoc-2026/1/test/part_1/in.txt";
    const char fname_out[] = "/home/kostr2010/aoc-2026/1/test/part_1/out.txt";

    int expected;
    mstd_arr (int) expected_buf = NULL;
    MSTD_MACRO_SCOPE (expected_buf = read_int_buffer (fname_out),
                      mstd_arr_delete (expected_buf))
    {
        MSTD_TEST_ASSERT_NONNULL (expected_buf);
        size_t id_count = mstd_arr_len (expected_buf);
        MSTD_TEST_ASSERT_EQ (1, id_count);
        expected = expected_buf[0];
    }

    int actual;
    mstd_arr (int) input_buf = NULL;
    MSTD_MACRO_SCOPE (input_buf = read_int_buffer (fname_in),
                      mstd_arr_delete (input_buf))
    {
        MSTD_TEST_ASSERT_NONNULL (input_buf);
        size_t id_count = mstd_arr_len (input_buf);
        actual = part_1 (input_buf, id_count);
    }

    MSTD_TEST_ASSERT_EQ (actual, expected);
}

MSTD_TEST (part_2_input_1)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "/home/kostr2010/aoc-2026/1/test/part_2/in.txt";
    const char fname_out[] = "/home/kostr2010/aoc-2026/1/test/part_2/out.txt";

    int expected;
    mstd_arr (int) expected_buf = NULL;
    MSTD_MACRO_SCOPE (expected_buf = read_int_buffer (fname_out),
                      mstd_arr_delete (expected_buf))
    {
        MSTD_TEST_ASSERT_NONNULL (expected_buf);
        size_t id_count = mstd_arr_len (expected_buf);
        MSTD_TEST_ASSERT_EQ (1, id_count);
        expected = expected_buf[0];
    }

    int actual;
    mstd_arr (int) input_buf = NULL;
    MSTD_MACRO_SCOPE (input_buf = read_int_buffer (fname_in),
                      mstd_arr_delete (input_buf))
    {
        MSTD_TEST_ASSERT_NONNULL (input_buf);
        size_t id_count = mstd_arr_len (input_buf);
        actual = part_2 (input_buf, id_count);
    }

    MSTD_TEST_ASSERT_EQ (actual, expected);
}

MSTD_TEST_SUITE (tests, part_1_input_1, part_2_input_1);

int
main (void)
{
    if (0
        != mstd_test_suite_run (tests, NULL, MSTD_TEST_PARAMS_NONE,
                                simple_pretest, simple_posttest))
        {
            return EXIT_FAILURE;
        }

    const char *input_fname = "/home/kostr2010/aoc-2026/1/input/in.txt";

    int res_part_1;
    mstd_arr (int) input_part_1 = NULL;
    MSTD_MACRO_SCOPE (input_part_1 = read_int_buffer (input_fname),
                      mstd_arr_delete (input_part_1))
    {
        CHECK_NONNULL (input_part_1);
        size_t id_count = mstd_arr_len (input_part_1);
        res_part_1 = part_1 (input_part_1, id_count);
    }

    int res_part_2;
    mstd_arr (int) input_part_2 = NULL;
    MSTD_MACRO_SCOPE (input_part_2 = read_int_buffer (input_fname),
                      mstd_arr_delete (input_part_2))
    {
        CHECK_NONNULL (input_part_2);
        size_t id_count = mstd_arr_len (input_part_2);
        res_part_2 = part_2 (input_part_2, id_count);
    }

    printf ("%d\n", res_part_1);
    printf ("%d\n", res_part_2);

    CHECK_EQ (res_part_1, 36376469);
    CHECK_EQ (res_part_2, 284762202);

    return EXIT_SUCCESS;
}
