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

enum TileKind
{
    TILE_KIND_GROUND = '.',
    TILE_KIND_TREE = '#',
};

void
verify_map_shape (mstd_view *lines, size_t count)
{
    CHECK_NONNULL (lines);
    CHECK_NEQ (0, count);

    size_t map_width = lines[0].count;
    for (size_t i = 1; i < count; ++i)
        {
            MSTD_MACRO_UNUSED_VAR (i);
            mstd_view line = lines[i];
            CHECK_EQ (map_width, mstd_view_len (line));
            for (size_t j = 0; j < map_width; ++j)
                {
                    char cur = *(const char *)mstd_view_at (line, j);
                    assert (cur == TILE_KIND_TREE || cur == TILE_KIND_GROUND);
                }
        }
}

// (x1,y)   (x2,y)
//       # #
//
//       # #
int
check_aligned_square (mstd_view *lines, size_t count, size_t y, size_t x1,
                      size_t x2)
{
    CHECK_NONNULL (lines);
    assert (y < count);
    assert (x1 < x2);
    assert (*(const char *)mstd_view_at (lines[y], x1) == TILE_KIND_TREE);
    assert (*(const char *)mstd_view_at (lines[y], x2) == TILE_KIND_TREE);

    size_t length = x2 - x1 + 1;

    if (length > count - y)
        {
            return 0;
        }

    mstd_view bottom_line = lines[y + length - 1];
    if (*(const char *)mstd_view_at (bottom_line, x1) == TILE_KIND_TREE
        && *(const char *)mstd_view_at (bottom_line, x2) == TILE_KIND_TREE)
        {
            return 1;
        }

    return 0;
}

// (x1,y1)
//       #  (x2,y2)
//         #
//      #
//        #
int
is_square (mstd_view *lines, size_t count, size_t x1, size_t y1, size_t x2,
           size_t y2)
{
    // printf ("x1 = %zu\n", x1);
    // printf ("y1 = %zu\n", y1);
    // printf ("x2 = %zu\n", x2);
    // printf ("y2 = %zu\n", y2);
    CHECK_NONNULL (lines);
    assert (y1 < count);
    assert (y2 < count);
    assert (x1 < mstd_view_len (lines[y1]));
    assert (x2 < mstd_view_len (lines[y2]));
    assert (*(const char *)mstd_view_at (lines[y1], x1) == TILE_KIND_TREE);
    assert (*(const char *)mstd_view_at (lines[y2], x2) == TILE_KIND_TREE);
    assert (x1 < x2);
    assert (y2 >= y1);

    size_t dx = x2 - x1;
    size_t dy = y2 - y1;

    // check that the rest of the points are feasible
    if (dy > x1)
        {
            return 0;
        }
    if (y2 + dx >= count)
        {
            return 0;
        }

    assert (x1 >= dy);
    size_t x3 = x1 - dy;
    assert (y1 + dx < count);
    size_t y3 = y1 + dx;

    assert (x2 >= dy);
    size_t x4 = x2 - dy;
    assert (y2 + dx < count);
    size_t y4 = y2 + dx;

    // printf ("x3 = %zu\n", x3);
    // printf ("y3 = %zu\n", y3);
    // printf ("x4 = %zu\n", x4);
    // printf ("y4 = %zu\n", y4);
    if ((*(const char *)mstd_view_at (lines[y3], x3) == TILE_KIND_TREE)
        && (*(const char *)mstd_view_at (lines[y4], x4) == TILE_KIND_TREE))
        {
            return 1;
        }

    return 0;
}

mstd_arr (mstd_arr (size_t)) scan_forest (mstd_view *lines, size_t count)
{
    mstd_arr (mstd_arr (size_t)) forest
        = mstd_arr_new (mstd_arr (size_t), stdlib_alloc ());

    CHECK_NONNULL (forest);
    forest = mstd_arr_fit_at_least (forest, count);
    CHECK_NONNULL (forest);

    for (size_t row = 0; row < count; ++row)
        {
            const mstd_view line = lines[row];
            const size_t line_len = mstd_view_len (line);

            mstd_arr (size_t) trees = mstd_arr_new (size_t, stdlib_alloc ());
            CHECK_NONNULL (trees);
            trees = mstd_arr_fit_at_least (trees, line_len);
            CHECK_NONNULL (trees);

            for (size_t col = 0; col < line_len; ++col)
                {
                    if (*(const char *)mstd_view_at (line, col)
                        == TILE_KIND_TREE)
                        {
                            mstd_arr_push (trees, col);
                        }
                }
            mstd_arr_push (forest, trees);
        }

    return forest;
}

// Non-mutating
int
part_1 (mstd_view *lines, size_t count)
{
    CHECK_NONNULL (lines);
    CHECK_NEQ (0, count);

    verify_map_shape (lines, count);

    int square_count = 0;

    mstd_arr (mstd_arr (size_t)) forest = NULL;
    MSTD_MACRO_SCOPE (forest = scan_forest (lines, count),
                      mstd_arr_delete (forest))
    {
        CHECK_NONNULL (forest);
        const size_t forest_len = mstd_arr_len (forest);
        for (size_t y1 = 0; y1 < forest_len - 1; ++y1)
            {
                mstd_arr (size_t) y1_trees = forest[y1];
                CHECK_NONNULL (y1_trees);
                const size_t y1_trees_count = mstd_arr_len (y1_trees);
                for (size_t x1_idx = 0; x1_idx < y1_trees_count; ++x1_idx)
                    {
                        const size_t x1 = y1_trees[x1_idx];
                        for (size_t x2_idx = x1_idx + 1;
                             x2_idx < y1_trees_count; ++x2_idx)
                            {
                                const size_t x2 = y1_trees[x2_idx];
                                if (is_square (lines, count, x1, y1, x2, y1))
                                    {
                                        ++square_count;
                                    }
                            }
                    }
            }
        for (size_t i = 0; i < forest_len; ++i)
            {
                mstd_arr_delete (forest[i]);
            }
    }

    return square_count;
}

// Non-mutating
int
part_2 (mstd_view *lines, size_t count)
{

    CHECK_NONNULL (lines);
    CHECK_NEQ (0, count);

    verify_map_shape (lines, count);

    int square_count = 0;

    mstd_arr (mstd_arr (size_t)) forest = NULL;
    MSTD_MACRO_SCOPE (forest = scan_forest (lines, count),
                      mstd_arr_delete (forest))
    {
        CHECK_NONNULL (forest);
        const size_t forest_len = mstd_arr_len (forest);
        for (size_t y1 = 0; y1 < forest_len - 1; ++y1)
            {
                mstd_arr (size_t) y1_trees = forest[y1];
                CHECK_NONNULL (y1_trees);
                size_t y1_trees_count = mstd_arr_len (y1_trees);
                for (size_t x1_idx = 0; x1_idx < y1_trees_count; ++x1_idx)
                    {
                        size_t x1 = y1_trees[x1_idx];
                        for (size_t y2 = y1; y2 < forest_len - 1; ++y2)
                            {
                                mstd_arr (size_t) y2_trees = forest[y2];
                                CHECK_NONNULL (y2_trees);
                                size_t y2_trees_count
                                    = mstd_arr_len (y2_trees);
                                for (size_t x2_idx = 0;
                                     x2_idx < y2_trees_count; ++x2_idx)
                                    {
                                        size_t x2 = y2_trees[x2_idx];
                                        if (x1 >= x2)
                                            {
                                                continue;
                                            }
                                        if (is_square (lines, count, x1, y1,
                                                       x2, y2))
                                            {
                                                ++square_count;
                                            }
                                    }
                            }
                    }
            }

        for (size_t i = 0; i < forest_len; ++i)
            {
                mstd_arr_delete (forest[i]);
            }
    }

    return square_count;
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
            actual = part_2 (lbuf, mstd_arr_len (lbuf));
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

MSTD_TEST (part_2_input_1)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "/home/kostr2010/aoc-2026/3/test/part_2/in1.txt";
    const char fname_out[] = "/home/kostr2010/aoc-2026/3/test/part_2/out1.txt";

    test_part_2 (fname_in, fname_out);
}

MSTD_TEST (part_2_input_2)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "/home/kostr2010/aoc-2026/3/test/part_2/in2.txt";
    const char fname_out[] = "/home/kostr2010/aoc-2026/3/test/part_2/out2.txt";

    test_part_2 (fname_in, fname_out);
}

MSTD_TEST (part_2_input_3)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "/home/kostr2010/aoc-2026/3/test/part_2/in3.txt";
    const char fname_out[] = "/home/kostr2010/aoc-2026/3/test/part_2/out3.txt";

    test_part_2 (fname_in, fname_out);
}

MSTD_TEST (part_2_input_4)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "/home/kostr2010/aoc-2026/3/test/part_2/in4.txt";
    const char fname_out[] = "/home/kostr2010/aoc-2026/3/test/part_2/out4.txt";

    test_part_2 (fname_in, fname_out);
}

MSTD_TEST (part_2_input_5)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "/home/kostr2010/aoc-2026/3/test/part_2/in5.txt";
    const char fname_out[] = "/home/kostr2010/aoc-2026/3/test/part_2/out5.txt";

    test_part_2 (fname_in, fname_out);
}

MSTD_TEST (part_2_input_6)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "/home/kostr2010/aoc-2026/3/test/part_2/in6.txt";
    const char fname_out[] = "/home/kostr2010/aoc-2026/3/test/part_2/out6.txt";

    test_part_2 (fname_in, fname_out);
}

MSTD_TEST (part_2_input_7)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "/home/kostr2010/aoc-2026/3/test/part_2/in7.txt";
    const char fname_out[] = "/home/kostr2010/aoc-2026/3/test/part_2/out7.txt";

    test_part_2 (fname_in, fname_out);
}

MSTD_TEST (part_2_input_8)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "/home/kostr2010/aoc-2026/3/test/part_2/in8.txt";
    const char fname_out[] = "/home/kostr2010/aoc-2026/3/test/part_2/out8.txt";

    test_part_2 (fname_in, fname_out);
}

MSTD_TEST_SUITE (tests, part_1_input_1, part_1_input_2, part_1_input_3,
                 part_1_input_4, part_1_input_5, part_1_input_6,
                 part_1_input_7, part_1_input_8, part_1_input_9,
                 part_1_input_10, part_2_input_1, part_2_input_2,
                 part_2_input_3, part_2_input_4, part_2_input_5,
                 part_2_input_6, part_2_input_7, part_2_input_8);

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
    const char fname_in[] = "/home/kostr2010/aoc-2026/3/input/in.txt";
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
            res_part_2 = part_2 (lbuf, mstd_arr_len (lbuf));
        }
    }

    CHECK_EQ (371, res_part_1);
    CHECK_EQ (1907, res_part_2);

    printf ("%d\n", res_part_1);
    printf ("%d\n", res_part_2);
}
