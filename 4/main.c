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

enum BarcodeColor
{
    BARCODE_COLOR_R = 'r',
    BARCODE_COLOR_O = 'o',
    BARCODE_COLOR_Y = 'y',
    BARCODE_COLOR_G = 'g',
    BARCODE_COLOR_B = 'b',
    BARCODE_COLOR_V = 'v',
    BARCODE_COLOR_UNKNOWN = '?',
};
typedef enum BarcodeColor BarcodeColor;

unsigned
is_valid_barcode (mstd_view line)
{
    for (size_t i = 0; i < mstd_view_len (line); ++i)
        {
            const char c = *(const char *)mstd_view_at (line, i);
            switch (c)
                {
                case BARCODE_COLOR_R:
                case BARCODE_COLOR_O:
                case BARCODE_COLOR_Y:
                case BARCODE_COLOR_G:
                case BARCODE_COLOR_B:
                case BARCODE_COLOR_V:
                case BARCODE_COLOR_UNKNOWN:
                    continue;
                default:
                    return 0;
                }
        }

    return 1;
}

unsigned
is_valid_period (mstd_view line, size_t t)
{
    size_t line_len = mstd_view_len (line);

    if (t >= line_len)
        {
            return 1;
        }

    for (size_t seq_start = 0; seq_start < t; ++seq_start)
        {
            BarcodeColor start = *(const char *)mstd_view_at (line, seq_start);
            for (size_t i = seq_start + t; i < line_len; i += t)
                {
                    BarcodeColor cur = *(const char *)mstd_view_at (line, i);
                    if (cur == BARCODE_COLOR_UNKNOWN)
                        {
                            continue;
                        }
                    if (start == BARCODE_COLOR_UNKNOWN)
                        {
                            start = cur;
                            continue;
                        }
                    if (start != cur)
                        {
                            return 0;
                        }
                }
        }

    return 1;
}

unsigned
part_1 (mstd_view *lines, size_t lines_count)
{
    MSTD_MACRO_UNUSED_VAR (lines);
    MSTD_MACRO_UNUSED_VAR (lines_count);

    unsigned sum = 0;
    for (size_t i = 0; i < lines_count; ++i)
        {
            mstd_view line = lines[i];
            CHECK_NEQ (0, is_valid_barcode (line));

            size_t line_len = mstd_view_len (line);
            size_t t;
            for (t = 1; t < line_len; ++t)
                {
                    if (is_valid_period (line, t))
                        {
                            break;
                        }
                }
            sum += t;
        }

    return sum;
}

unsigned
part_2 (mstd_view line)
{
    size_t line_len = mstd_view_len (line);
    for (size_t t = 1; t < line_len; ++t)
        {
            if (is_valid_period (line, t))
                {
                    return t;
                }
        }

    return line_len;
}

static void
test_part_1 (const char fname_in[], const char fname_out[])
{
    unsigned actual;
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

    unsigned expected;
    mstd_arr (unsigned) expected_buf = NULL;
    MSTD_MACRO_SCOPE (expected_buf = read_unsigned_buffer (fname_out),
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
    unsigned actual;
    mstd_arr (char) skipbuf = NULL;
    MSTD_MACRO_SCOPE (skipbuf = read_char_buffer_with_skip (fname_in, '\n'),
                      mstd_arr_delete (skipbuf))
    {
        CHECK_NONNULL (skipbuf);

        mstd_view vw = mstd_view_new (char, skipbuf, mstd_arr_len (skipbuf));

        actual = part_2 (vw);
    }

    unsigned expected;
    mstd_arr (unsigned) expected_buf = NULL;
    MSTD_MACRO_SCOPE (expected_buf = read_unsigned_buffer (fname_out),
                      mstd_arr_delete (expected_buf))
    {
        MSTD_TEST_ASSERT_EQ (1, mstd_arr_len (expected_buf));
        expected = expected_buf[0];
    }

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

    const char fname_in[] = "4/input/in.txt";

    unsigned res_part_1;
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

            res_part_1 = part_1 (lbuf, mstd_arr_len (lbuf));
        }
    }

    CHECK_EQ (7960, res_part_1);
    printf ("%d\n", res_part_1);

    unsigned res_part_2;
    mstd_arr (char) skipbuf = NULL;
    MSTD_MACRO_SCOPE (skipbuf = read_char_buffer_with_skip (fname_in, '\n'),
                      mstd_arr_delete (skipbuf))
    {
        CHECK_NONNULL (skipbuf);

        mstd_view vw = mstd_view_new (char, skipbuf, mstd_arr_len (skipbuf));

        res_part_2 = part_2 (vw);
    }

    CHECK_EQ (1681, res_part_2);
    printf ("%d\n", res_part_2);
}
