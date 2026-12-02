#include <ctype.h>
#include <stddef.h>

#include "util/macros.h"

#include "mstd/include/mstd_macro.h"

#define AOC_2026_UTIL_FILE_READERS_IMPL
#include "util/file_readers.h"

#define AOC_2026_UTIL_CUSTOM_ALLOCATORS_IMPL
#include "util/custom_allocators.h"

#define MSTD_ALGO_IMPL
#include "mstd/include/mstd_algo.h"

#define MSTD_TEST_IMPL
#include "mstd/include/mstd_test.h"

#define MSTD_ARR_IMPL
#include "mstd/include/mstd_arr.h"

#define MSTD_SPAN_IMPL
#include "mstd/include/mstd_span.h"

enum Waypoint
{
    WAYPOINT_R = 'r',
    WAYPOINT_O = 'o',
    WAYPOINT_Y = 'y',
    WAYPOINT_G = 'g',
    WAYPOINT_B = 'b',
    WAYPOINT_V = 'v',
};
typedef enum Waypoint Waypoint;

static const Waypoint WAYPOINT_PATTERN[] = { WAYPOINT_R, WAYPOINT_O,
                                             WAYPOINT_Y, WAYPOINT_G,
                                             WAYPOINT_B, WAYPOINT_V };

// Non-mutating
int
solution_1_part_1 (char *begin, size_t count)
{
    CHECK_NONNULL (begin);
    CHECK_NEQ (0, count);

    int distance = 0;
    size_t from_pattern_idx = 0;

    for (char *i = begin; i < begin + count; ++i)
        {
            CHECK_NONNULL (i);
            Waypoint cur = *i;
            do
                {
                    ++distance;
                    ++from_pattern_idx;
                    from_pattern_idx %= ARR_LEN (WAYPOINT_PATTERN);
                }
            while (cur != WAYPOINT_PATTERN[from_pattern_idx]);
        }

    return distance;
}

// Non-mutating
int
solution_1_part_2 (char *begin, size_t count)
{
    CHECK_NONNULL (begin);
    CHECK_NEQ (0, count);

    // hash map substitute
    size_t WAYPOINT_COUNTERS[] = {
        [WAYPOINT_R] = 0, [WAYPOINT_O] = 0, [WAYPOINT_Y] = 0,
        [WAYPOINT_G] = 0, [WAYPOINT_B] = 0, [WAYPOINT_V] = 0,
    };

    for (char *i = begin; i < begin + count; ++i)
        {
            CHECK_NONNULL (i);
            Waypoint cur = *i;

            ++WAYPOINT_COUNTERS[cur];
        }

    int distance = 0;

    size_t cur_pattern_idx = 0;
    int candidate_found = 1;
    while (candidate_found)
        {
            candidate_found = 0;
            for (size_t i = 0; i < ARR_LEN (WAYPOINT_PATTERN); ++i)
                {
                    size_t candidate_distance = ARR_LEN (WAYPOINT_PATTERN) - i;
                    size_t candidate_pattern_idx
                        = (cur_pattern_idx + candidate_distance)
                          % ARR_LEN (WAYPOINT_PATTERN);

                    size_t candidate_count = WAYPOINT_COUNTERS
                        [WAYPOINT_PATTERN[candidate_pattern_idx]];

                    if (candidate_count == 0)
                        {
                            continue;
                        }

                    candidate_found = 1;

                    if (cur_pattern_idx == candidate_pattern_idx)
                        {
                            distance += candidate_distance * candidate_count;
                            candidate_count = 0;
                        }
                    else
                        {
                            distance += candidate_distance;
                            --candidate_count;
                        }
                    cur_pattern_idx = candidate_pattern_idx;
                    WAYPOINT_COUNTERS[WAYPOINT_PATTERN[candidate_pattern_idx]]
                        = candidate_count;
                    break;
                }
        }

    return distance;
}

static void
test_solution_1_part_1 (const char *fname_in, const char *fname_out)
{
    mstd_arr (char) command_seq_buf = NULL;
    int actual;
    MSTD_MACRO_SCOPE (command_seq_buf = read_char_buffer (fname_in),
                      mstd_arr_delete (command_seq_buf))
    {
        size_t command_seq_len = mstd_arr_len (command_seq_buf);
        mstd_span sp = mstd_span_new (char, command_seq_buf, command_seq_len);
        while (!isalpha (*(char *)mstd_span_front (sp)))
            {
                sp = mstd_span_remove_first_n (sp, 1);
            }
        while (!isalpha (*(char *)mstd_span_back (sp)))
            {
                sp = mstd_span_remove_last_n (sp, 1);
            }
        actual = solution_1_part_1 ((char *)mstd_span_front (sp),
                                    mstd_span_len (sp));
    }

    mstd_arr (int) expected_buf = NULL;
    int expected;
    MSTD_MACRO_SCOPE (expected_buf = read_int_buffer (fname_out),
                      mstd_arr_delete (expected_buf))
    {
        MSTD_TEST_ASSERT_EQ (1, mstd_arr_len (expected_buf));
        expected = expected_buf[0];
    }

    MSTD_TEST_ASSERT_EQ (actual, expected);
}

MSTD_TEST (solution_1_part_1_input_1)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char *fname_in = "/home/kostr2010/aoc-2026/2/test/part_1/in1.txt";
    const char *fname_out = "/home/kostr2010/aoc-2026/2/test/part_1/out1.txt";

    test_solution_1_part_1 (fname_in, fname_out);
}

MSTD_TEST (solution_1_part_1_input_2)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char *fname_in = "/home/kostr2010/aoc-2026/2/test/part_1/in2.txt";
    const char *fname_out = "/home/kostr2010/aoc-2026/2/test/part_1/out2.txt";

    test_solution_1_part_1 (fname_in, fname_out);
}

MSTD_TEST (solution_1_part_1_input_3)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char *fname_in = "/home/kostr2010/aoc-2026/2/test/part_1/in3.txt";
    const char *fname_out = "/home/kostr2010/aoc-2026/2/test/part_1/out3.txt";

    test_solution_1_part_1 (fname_in, fname_out);
}

MSTD_TEST (solution_1_part_1_input_4)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char *fname_in = "/home/kostr2010/aoc-2026/2/test/part_1/in4.txt";
    const char *fname_out = "/home/kostr2010/aoc-2026/2/test/part_1/out4.txt";

    test_solution_1_part_1 (fname_in, fname_out);
}

static void
test_solution_1_part_2 (const char *fname_in, const char *fname_out)
{
    mstd_arr (char) command_seq_buf = NULL;
    int actual;
    MSTD_MACRO_SCOPE (command_seq_buf = read_char_buffer (fname_in),
                      mstd_arr_delete (command_seq_buf))
    {
        size_t command_seq_len = mstd_arr_len (command_seq_buf);
        mstd_span sp = mstd_span_new (char, command_seq_buf, command_seq_len);
        while (!isalpha (*(char *)mstd_span_front (sp)))
            {
                sp = mstd_span_remove_first_n (sp, 1);
            }
        while (!isalpha (*(char *)mstd_span_back (sp)))
            {
                sp = mstd_span_remove_last_n (sp, 1);
            }
        actual = solution_1_part_2 ((char *)mstd_span_front (sp),
                                    mstd_span_len (sp));
    }

    mstd_arr (int) expected_buf = NULL;
    int expected;
    MSTD_MACRO_SCOPE (expected_buf = read_int_buffer (fname_out),
                      mstd_arr_delete (expected_buf))
    {
        MSTD_TEST_ASSERT_EQ (1, mstd_arr_len (expected_buf));
        expected = expected_buf[0];
    }

    MSTD_TEST_ASSERT_EQ (actual, expected);
}

MSTD_TEST (solution_1_part_2_input_1)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char *fname_in = "/home/kostr2010/aoc-2026/2/test/part_2/in1.txt";
    const char *fname_out = "/home/kostr2010/aoc-2026/2/test/part_2/out1.txt";

    test_solution_1_part_2 (fname_in, fname_out);
}

MSTD_TEST (solution_1_part_2_input_2)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char *fname_in = "/home/kostr2010/aoc-2026/2/test/part_2/in2.txt";
    const char *fname_out = "/home/kostr2010/aoc-2026/2/test/part_2/out2.txt";

    test_solution_1_part_2 (fname_in, fname_out);
}

MSTD_TEST (solution_1_part_2_input_3)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char *fname_in = "/home/kostr2010/aoc-2026/2/test/part_2/in3.txt";
    const char *fname_out = "/home/kostr2010/aoc-2026/2/test/part_2/out3.txt";

    test_solution_1_part_2 (fname_in, fname_out);
}

MSTD_TEST (solution_1_part_2_input_4)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char *fname_in = "/home/kostr2010/aoc-2026/2/test/part_2/in4.txt";
    const char *fname_out = "/home/kostr2010/aoc-2026/2/test/part_2/out4.txt";

    test_solution_1_part_2 (fname_in, fname_out);
}

MSTD_TEST_SUITE (tests, solution_1_part_1_input_1, solution_1_part_1_input_2,
                 solution_1_part_1_input_3, solution_1_part_1_input_4,
                 solution_1_part_2_input_1, solution_1_part_2_input_2,
                 solution_1_part_2_input_3, solution_1_part_2_input_4);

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
main ()
{
    if (0
        != mstd_test_suite_run (tests, NULL, MSTD_TEST_PARAMS_NONE, pretest,
                                posttest))
        {
            return EXIT_FAILURE;
        }

    int part_1;
    int part_2;
    mstd_arr (char) command_seq_buf = NULL;
    const char *fname_in = "/home/kostr2010/aoc-2026/2/input/in.txt";
    MSTD_MACRO_SCOPE (command_seq_buf = read_char_buffer (fname_in),
                      mstd_arr_delete (command_seq_buf))
    {
        size_t command_seq_len = mstd_arr_len (command_seq_buf);
        mstd_span sp = mstd_span_new (char, command_seq_buf, command_seq_len);
        while (!isalpha (*(char *)mstd_span_front (sp)))
            {
                sp = mstd_span_remove_first_n (sp, 1);
            }
        while (!isalpha (*(char *)mstd_span_back (sp)))
            {
                sp = mstd_span_remove_last_n (sp, 1);
            }
        part_1 = solution_1_part_1 ((char *)mstd_span_front (sp),
                                    mstd_span_len (sp));
        part_2 = solution_1_part_2 ((char *)mstd_span_front (sp),
                                    mstd_span_len (sp));
    }

    printf ("%d\n", part_1);
    printf ("%d\n", part_2);
}
