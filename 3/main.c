#include <ctype.h>
#include <stddef.h>

#include "util/macros.h"

#include "mstd/include/mstd_macro.h"

#define AOC_2026_UTIL_FILE_READERS_IMPL
#include "util/file_readers.h"

#define AOC_2026_UTIL_CUSTOM_ALLOCATORS_IMPL
#include "util/custom_allocators.h"

#define AOC_2026_UTIL_TEST_UTILS_IMPL
#include "util/test_utils.h"

#define AOC_2026_UTIL_STRING_VIEW_IMPL
#include "util/string_view.h"

#define MSTD_ALGO_IMPL
#include "mstd/include/mstd_algo.h"

#define MSTD_TEST_IMPL
#include "mstd/include/mstd_test.h"

#define MSTD_ARR_IMPL
#include "mstd/include/mstd_arr.h"

#define MSTD_VIEW_IMPL
#include "mstd/include/mstd_view.h"

// Non-mutating
int
part_1 (const char *begin, size_t count)
{
    CHECK_NONNULL (begin);
    CHECK_NEQ (0, count);

    return 0;
}

// Non-mutating
int
part_2 (const char *begin, size_t count)
{
    CHECK_NONNULL (begin);
    CHECK_NEQ (0, count);

    return 0;
}

static void
test_part_1 (const char fname_in[], const char fname_out[])
{
    int actual;
    mstd_arr (char) map_buf = NULL;
    MSTD_MACRO_SCOPE (map_buf = read_char_buffer (fname_in),
                      mstd_arr_delete (map_buf))
    {
        size_t map_len = mstd_arr_len (map_buf);
        mstd_view vw = mstd_view_new (char, map_buf, map_len);
        vw = trim_view (vw);
        actual = part_1 (mstd_view_front (vw), mstd_view_len (vw));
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

// static void
// test_part_2 (const char fname_in[], const char fname_out[])
// {
//     int actual;
//     mstd_arr (char) map_buf = NULL;
//     MSTD_MACRO_SCOPE (map_buf = read_char_buffer (fname_in),
//                       mstd_arr_delete (map_buf))
//     {
//         size_t map_len = mstd_arr_len (map_buf);
//         mstd_view vw = mstd_view_new (char, map_buf,
//         map_len); vw = trim_view (vw); actual = part_2 ((char
//         *)mstd_view_front (vw), mstd_view_len (vw));
//     }

//     int expected;
//     mstd_arr (int) expected_buf = NULL;
//     MSTD_MACRO_SCOPE (expected_buf = read_int_buffer (fname_out),
//                       mstd_arr_delete (expected_buf))
//     {
//         MSTD_TEST_ASSERT_EQ (1, mstd_arr_len (expected_buf));
//         expected = expected_buf[0];
//     }

//     MSTD_TEST_ASSERT_EQ (actual, expected);
// }

MSTD_TEST (part_1_input_1)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "/home/kostr2010/aoc-2026/3/test/part_1/in1.txt";
    const char fname_out[] = "/home/kostr2010/aoc-2026/3/test/part_1/out1.txt";

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_1_input_2)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "/home/kostr2010/aoc-2026/3/test/part_1/in2.txt";
    const char fname_out[] = "/home/kostr2010/aoc-2026/3/test/part_1/out2.txt";

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_1_input_3)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "/home/kostr2010/aoc-2026/3/test/part_1/in3.txt";
    const char fname_out[] = "/home/kostr2010/aoc-2026/3/test/part_1/out3.txt";

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_1_input_4)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "/home/kostr2010/aoc-2026/3/test/part_1/in4.txt";
    const char fname_out[] = "/home/kostr2010/aoc-2026/3/test/part_1/out4.txt";

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_1_input_5)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "/home/kostr2010/aoc-2026/3/test/part_1/in5.txt";
    const char fname_out[] = "/home/kostr2010/aoc-2026/3/test/part_1/out5.txt";

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_1_input_6)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "/home/kostr2010/aoc-2026/3/test/part_1/in6.txt";
    const char fname_out[] = "/home/kostr2010/aoc-2026/3/test/part_1/out6.txt";

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_1_input_7)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "/home/kostr2010/aoc-2026/3/test/part_1/in7.txt";
    const char fname_out[] = "/home/kostr2010/aoc-2026/3/test/part_1/out7.txt";

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_1_input_8)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "/home/kostr2010/aoc-2026/3/test/part_1/in8.txt";
    const char fname_out[] = "/home/kostr2010/aoc-2026/3/test/part_1/out8.txt";

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_1_input_9)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "/home/kostr2010/aoc-2026/3/test/part_1/in9.txt";
    const char fname_out[] = "/home/kostr2010/aoc-2026/3/test/part_1/out9.txt";

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_1_input_10)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "/home/kostr2010/aoc-2026/3/test/part_1/in10.txt";
    const char fname_out[]
        = "/home/kostr2010/aoc-2026/3/test/part_1/out10.txt";

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST_SUITE (tests, part_1_input_1, part_1_input_2, part_1_input_3,
                 part_1_input_4, part_1_input_5, part_1_input_6,
                 part_1_input_7, part_1_input_8, part_1_input_9,
                 part_1_input_10);

int
main ()
{
    if (0
        != mstd_test_suite_run (tests, NULL, MSTD_TEST_PARAMS_NONE,
                                simple_pretest, simple_posttest))
        {
            return EXIT_FAILURE;
        }

    int res_part_1;
    int res_part_2;
    mstd_arr (char) command_seq_buf = NULL;
    const char fname_in[] = "/home/kostr2010/aoc-2026/3/input/in.txt";
    MSTD_MACRO_SCOPE (command_seq_buf = read_char_buffer (fname_in),
                      mstd_arr_delete (command_seq_buf))
    {
        size_t command_seq_len = mstd_arr_len (command_seq_buf);
        mstd_view vw = mstd_view_new (char, command_seq_buf, command_seq_len);
        vw = trim_view (vw);
        res_part_1 = part_1 ((char *)mstd_view_front (vw), mstd_view_len (vw));
        res_part_2 = part_2 ((char *)mstd_view_front (vw), mstd_view_len (vw));
    }

    printf ("%d\n", res_part_1);
    printf ("%d\n", res_part_2);
}
