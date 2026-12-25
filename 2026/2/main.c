#include <ctype.h>
#include <stddef.h>

#include "util/macros.h"

#define AOC_2026_UTIL_FILE_READERS_IMPL
#include "util/file_readers.h"

#define AOC_2026_UTIL_CUSTOM_ALLOCATORS_IMPL
#include "util/custom_allocators.h"

#define AOC_2026_UTIL_TEST_UTILS_IMPL
#include "util/test_utils.h"

#define AOC_2026_UTIL_STRING_VIEW_IMPL
#include "util/string_view.h"

#define MSTD_IMPL
#include "mstd/include/mstd.h"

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
static int
part_1 (const char *begin, size_t count)
{
    CHECK_NONNULL (begin);
    CHECK_NEQ (0, count);

    int distance = 0;
    size_t from_pattern_idx = 0;

    for (const char *i = begin; i < begin + count; ++i)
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
static int
part_2 (const char *begin, size_t count)
{
    CHECK_NONNULL (begin);
    CHECK_NEQ (0, count);

    // hash map substitute
    size_t WAYPOINT_COUNTERS[] = {
        [WAYPOINT_R] = 0, [WAYPOINT_O] = 0, [WAYPOINT_Y] = 0,
        [WAYPOINT_G] = 0, [WAYPOINT_B] = 0, [WAYPOINT_V] = 0,
    };

    for (const char *i = begin; i < begin + count; ++i)
        {
            CHECK_NONNULL (i);
            Waypoint cur = *i;

            ++WAYPOINT_COUNTERS[cur];
        }

    size_t distance = 0;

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

    return (int)distance;
}

static void
test_part_1 (const char fname_in[], const char fname_out[])
{
    int actual;
    mstd_arr (char) command_seq_buf = NULL;
    MSTD_MACRO_SCOPE (command_seq_buf = read_char_buffer (fname_in),
                      mstd_arr_delete (command_seq_buf))
    {
        size_t command_seq_len = mstd_arr_len (command_seq_buf);
        mstd_view vw = mstd_view_new (char, command_seq_buf, command_seq_len);
        vw = trim_view (vw);
        actual
            = part_1 ((const char *)mstd_view_front (vw), mstd_view_len (vw));
    }

    int expected;
    mstd_arr (int) expected_buf = NULL;
    MSTD_MACRO_SCOPE (expected_buf = read_int_buffer (fname_out),
                      mstd_arr_delete (expected_buf))
    {
        MSTD_TEST_ASSERT_EQ (1, mstd_arr_len (expected_buf));
        expected = expected_buf[0];
    }

    MSTD_TEST_ASSERT_EQ (actual, expected);
}

static void
test_part_2 (const char fname_in[], const char fname_out[])
{
    int actual;
    mstd_arr (char) command_seq_buf = NULL;
    MSTD_MACRO_SCOPE (command_seq_buf = read_char_buffer (fname_in),
                      mstd_arr_delete (command_seq_buf))
    {
        size_t command_seq_len = mstd_arr_len (command_seq_buf);
        mstd_view vw = mstd_view_new (char, command_seq_buf, command_seq_len);
        vw = trim_view (vw);
        actual = part_2 (mstd_view_front (vw), mstd_view_len (vw));
    }

    int expected;
    mstd_arr (int) expected_buf = NULL;
    MSTD_MACRO_SCOPE (expected_buf = read_int_buffer (fname_out),
                      mstd_arr_delete (expected_buf))
    {
        MSTD_TEST_ASSERT_EQ (1, mstd_arr_len (expected_buf));
        expected = expected_buf[0];
    }

    MSTD_TEST_ASSERT_EQ (actual, expected);
}

MSTD_TEST (part_1_input_1, simple_pretest, simple_posttest)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "2026/2/test/part_1/in1.txt";
    const char fname_out[] = "2026/2/test/part_1/out1.txt";

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_1_input_2, simple_pretest, simple_posttest)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "2026/2/test/part_1/in2.txt";
    const char fname_out[] = "2026/2/test/part_1/out2.txt";

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_1_input_3, simple_pretest, simple_posttest)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "2026/2/test/part_1/in3.txt";
    const char fname_out[] = "2026/2/test/part_1/out3.txt";

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_1_input_4, simple_pretest, simple_posttest)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "2026/2/test/part_1/in4.txt";
    const char fname_out[] = "2026/2/test/part_1/out4.txt";

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_2_input_1, simple_pretest, simple_posttest)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "2026/2/test/part_2/in1.txt";
    const char fname_out[] = "2026/2/test/part_2/out1.txt";

    test_part_2 (fname_in, fname_out);
}

MSTD_TEST (part_2_input_2, simple_pretest, simple_posttest)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "2026/2/test/part_2/in2.txt";
    const char fname_out[] = "2026/2/test/part_2/out2.txt";

    test_part_2 (fname_in, fname_out);
}

MSTD_TEST (part_2_input_3, simple_pretest, simple_posttest)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "2026/2/test/part_2/in3.txt";
    const char fname_out[] = "2026/2/test/part_2/out3.txt";

    test_part_2 (fname_in, fname_out);
}

MSTD_TEST (part_2_input_4, simple_pretest, simple_posttest)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "2026/2/test/part_2/in4.txt";
    const char fname_out[] = "2026/2/test/part_2/out4.txt";

    test_part_2 (fname_in, fname_out);
}

MSTD_TEST_SUITE (day2, simple_presuite, simple_postsuite, part_1_input_1,
                 part_1_input_2, part_1_input_3, part_1_input_4,
                 part_2_input_1, part_2_input_2, part_2_input_3,
                 part_2_input_4);

int
main (void)
{
    SimpleEnv env = { 0 };
    if (0 != mstd_test_suite_run (day2, &env, MSTD_TEST_PARAMS_NONE))
        {
            return EXIT_FAILURE;
        }

    int res_part_1;
    int res_part_2;
    mstd_arr (char) command_seq_buf = NULL;
    const char fname_in[] = "2026/2/input/in.txt";
    MSTD_MACRO_SCOPE (command_seq_buf = read_char_buffer (fname_in),
                      mstd_arr_delete (command_seq_buf))
    {
        size_t command_seq_len = mstd_arr_len (command_seq_buf);
        mstd_view vw = mstd_view_new (char, command_seq_buf, command_seq_len);
        vw = trim_view (vw);
        res_part_1 = part_1 (mstd_view_front (vw), mstd_view_len (vw));
        res_part_2 = part_2 (mstd_view_front (vw), mstd_view_len (vw));
    }

    printf ("%d\n", res_part_1);
    printf ("%d\n", res_part_2);

    CHECK_EQ (res_part_1, 3625);
    CHECK_EQ (res_part_2, 6007);
}
