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

int
part_1 (mstd_view *lines, size_t lines_count)
{
    MSTD_MACRO_UNUSED_VAR (lines);
    MSTD_MACRO_UNUSED_VAR (lines_count);

    return 0;
}

int
part_2 (void)
{
    return 0;
}

static void
test_part_1 (const char fname_in[], const char fname_out[])
{
    int actual;
    mstd_arr (char) chbuf = NULL;
    MSTD_MACRO_SCOPE (chbuf = read_char_buffer (fname_in),
                      mstd_arr_delete (chbuf))
    {
        CHECK_NONNULL (chbuf);

        mstd_arr (mstd_view) lbuf = NULL;
        MSTD_MACRO_SCOPE (lbuf = to_lines_buffer (chbuf, mstd_arr_len (chbuf)),
                          mstd_arr_delete (lbuf))
        {
            CHECK_NONNULL (lbuf);

            actual = part_1 (lbuf, mstd_arr_len (lbuf));
        }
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
    MSTD_MACRO_UNUSED_VAR (fname_in);
    MSTD_MACRO_UNUSED_VAR (fname_out);
    int actual = part_2 ();

    int expected = 0;

    MSTD_TEST_ASSERT_EQ (actual, expected);
}

MSTD_TEST (part_1_input_1)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "4/test/part_1/in1.txt";
    const char fname_out[] = "4/test/part_1/out1.txt";

    MSTD_MACRO_UNUSED_VAR (fname_in);
    MSTD_MACRO_UNUSED_VAR (fname_out);

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_2_input_1)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "4/test/part_2/in1.txt";
    const char fname_out[] = "4/test/part_2/out1.txt";

    MSTD_MACRO_UNUSED_VAR (fname_in);
    MSTD_MACRO_UNUSED_VAR (fname_out);

    test_part_2 (fname_in, fname_out);
}

MSTD_TEST_SUITE (tests, part_1_input_1, part_2_input_1);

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
    mstd_arr (char) chbuf = NULL;
    const char fname_in[] = "3/input/in.txt";
    MSTD_MACRO_SCOPE (chbuf = read_char_buffer (fname_in),
                      mstd_arr_delete (chbuf))
    {
        CHECK_NONNULL (chbuf);

        mstd_arr (mstd_view) lbuf = NULL;
        MSTD_MACRO_SCOPE (lbuf = to_lines_buffer (chbuf, mstd_arr_len (chbuf)),
                          mstd_arr_delete (lbuf))
        {
            CHECK_NONNULL (lbuf);

            res_part_1 = part_1 (lbuf, mstd_arr_len (lbuf));
            res_part_2 = part_2 ();
        }
    }

    // CHECK_EQ (FIXME:, res_part_1);
    // CHECK_EQ (FIXME:, res_part_2);

    printf ("%d\n", res_part_1);
    printf ("%d\n", res_part_2);
}
