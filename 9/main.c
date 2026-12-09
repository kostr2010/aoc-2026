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

enum
{
    IDX_LEFT,
    IDX_RIGHT,
    IDX_ABOVE,
    IDX_BELOW,
};

enum Tile
{
    TILE_OBSTRUCTION = '#',
    TILE_DAMAGED = '.',
    TILE_VERTICAL = '-',
    TILE_HORIZONTAL = '|',
    TILE_CORNER_BELOW_RIGHT = 'F',
    TILE_CORNER_BELOW_LEFT = '7',
    TILE_CORNER_ABOVE_RIGHT = 'L',
    TILE_CORNER_ABOVE_LEFT = 'J',
};
typedef enum Tile Tile;

Tile const TILES[] = {
    TILE_OBSTRUCTION,        TILE_DAMAGED,
    TILE_VERTICAL,           TILE_HORIZONTAL,
    TILE_CORNER_BELOW_RIGHT, TILE_CORNER_BELOW_LEFT,
    TILE_CORNER_ABOVE_RIGHT, TILE_CORNER_ABOVE_LEFT,
};

int const TILE_COSTS[] = {
    [TILE_OBSTRUCTION] = 0,
    [TILE_DAMAGED] = 0,
    [TILE_VERTICAL] = 2,
    [TILE_HORIZONTAL] = 3,
    [TILE_CORNER_BELOW_RIGHT] = 5,
    [TILE_CORNER_BELOW_LEFT] = 7,
    [TILE_CORNER_ABOVE_RIGHT] = 11,
    [TILE_CORNER_ABOVE_LEFT] = 13,
};

unsigned const TILE_CONNECTIONS[] = {
    [TILE_OBSTRUCTION] = 0x0,
    [TILE_DAMAGED] = 0x0 | (0x1 << IDX_LEFT) | (0x1 << IDX_RIGHT)
                     | (0x1 << IDX_ABOVE) | (0x1 << IDX_BELOW),
    [TILE_VERTICAL] = 0x0 | (0x1 << IDX_ABOVE) | (0x1 << IDX_BELOW),
    [TILE_HORIZONTAL] = 0x0 | (0x1 << IDX_LEFT) | (0x1 << IDX_RIGHT),
    [TILE_CORNER_BELOW_RIGHT] = 0x0 | (0x1 << IDX_RIGHT) | (0x1 << IDX_BELOW),
    [TILE_CORNER_BELOW_LEFT] = 0x0 | (0x1 << IDX_LEFT) | (0x1 << IDX_BELOW),
    [TILE_CORNER_ABOVE_RIGHT] = 0x0 | (0x1 << IDX_RIGHT) | (0x1 << IDX_ABOVE),
    [TILE_CORNER_ABOVE_LEFT] = 0x0 | (0x1 << IDX_LEFT) | (0x1 << IDX_ABOVE),
};

struct Input
{
    mstd_arr (Tile) grid;
    size_t grid_height;
    size_t grid_width;
};
typedef struct Input Input;

Input
parse_input (mstd_view *lbuf, size_t lcount)
{
    CHECK_NONNULL (lbuf);
    CHECK_NEQ (0, lcount);

    size_t grid_height = lcount;
    CHECK_NEQ (0, grid_height);
    size_t grid_width = mstd_view_len (lbuf[0]);
    CHECK_NEQ (0, grid_width);

    mstd_arr (Tile) grid = mstd_arr_new (Tile, stdlib_alloc ());
    CHECK_NONNULL (grid);
    grid = mstd_arr_fit (grid, grid_height * grid_width);
    CHECK_NONNULL (grid);

    for (size_t row = 0; row < lcount; ++row)
        {
            mstd_view line = lbuf[row];

            size_t line_len = mstd_view_len (line);
            CHECK_EQ (line_len, grid_width);

            for (size_t col = 0; col < line_len; ++col)
                {
                    Tile cur_tile = *(const char *)mstd_view_at (line, col);
                    mstd_arr_push (grid, cur_tile);
                    CHECK_EQ (grid[row * line_len + col], cur_tile);
                }
        }

    CHECK_EQ (mstd_arr_len (grid), grid_height * grid_width);

    return (Input){
        .grid = grid,
        .grid_height = grid_height,
        .grid_width = grid_width,
    };
}

_Bool
is_damaged (size_t idx, const mstd_arr (Tile) grid)
{
    CHECK_NONNULL (grid);
    assert (idx < mstd_arr_len ((mstd_arr (Tile))grid));
    return grid[idx] == TILE_DAMAGED;
}

int
is_damaged_cb (const void *idx_p, const void *grid_p)
{
    CHECK_NONNULL (idx_p);
    CHECK_NONNULL (grid_p);
    const size_t idx = *(const size_t *)idx_p;
    const mstd_arr (Tile) grid = grid_p;
    return is_damaged (idx, grid);
}

_Bool
restore_cell (size_t idx, Input in)
{
    if (!is_damaged (idx, in.grid))
        {
            return 0;
        }

    CHECK_EQ (in.grid[idx], TILE_DAMAGED);

    Tile tile_above = (idx < in.grid_width) ? TILE_OBSTRUCTION
                                            : in.grid[idx - in.grid_width];
    Tile tile_below = (idx + in.grid_width >= in.grid_width * in.grid_height)
                          ? TILE_OBSTRUCTION
                          : in.grid[idx + in.grid_width];
    Tile tile_left
        = ((idx % in.grid_width) < 1) ? TILE_OBSTRUCTION : in.grid[idx - 1];
    Tile tile_right = ((idx % in.grid_width) == in.grid_width - 1)
                          ? TILE_OBSTRUCTION
                          : in.grid[idx + 1];

    printf ("Cell %zu (%c); above:%c; below:%c; left:%c; right:%c\n", idx,
            in.grid[idx], tile_above, tile_below, tile_left, tile_right);

    unsigned cur_connections
        = 0x0
          | (!!(TILE_CONNECTIONS[tile_above] & 0x1 << IDX_BELOW)) << IDX_ABOVE
          | (!!(TILE_CONNECTIONS[tile_below] & 0x1 << IDX_ABOVE)) << IDX_BELOW
          | (!!(TILE_CONNECTIONS[tile_left] & 0x1 << IDX_RIGHT)) << IDX_LEFT
          | (!!(TILE_CONNECTIONS[tile_right] & 0x1 << IDX_LEFT)) << IDX_RIGHT;

    for (size_t i = 0; i < ARR_LEN (TILES); ++i)
        {
            const Tile tile = TILES[i];
            if (cur_connections == TILE_CONNECTIONS[tile])
                {
                    printf ("changed %zu from %c to %c\n", idx, in.grid[idx],
                            tile);
                    in.grid[idx] = tile;
                    return 1;
                }
        }

    return 0;
}

void
restore_input (Input in)
{
    mstd_arr (size_t) roots = NULL;

    MSTD_MACRO_SCOPE (roots = mstd_arr_new (size_t, stdlib_alloc ()),
                      mstd_arr_delete (roots))
    {
        CHECK_NONNULL (roots);
        const size_t grid_size = in.grid_height * in.grid_width;
        roots = mstd_arr_fit (roots, grid_size);
        CHECK_NONNULL (roots);

        for (size_t i = 0; i < grid_size; ++i)
            {
                mstd_arr_push (roots, i);
            }

        size_t *roots_begin = mstd_arr_front (roots);
        size_t *roots_end = roots_begin + grid_size;

        _Bool is_changed = 0;

        do
            {
                is_changed = 0;

                roots_end = mstd_algo_partition_param (roots_begin, roots_end,
                                                       sizeof (size_t),
                                                       is_damaged_cb, in.grid);

                for (size_t *i = roots_begin; i < roots_end; ++i)
                    {
                        is_changed |= restore_cell (*roots_begin, in);
                    }
            }
        while (roots_begin < roots_end && is_changed);
    }
}

long
estimate_input (Input in)
{
    long estimate = 0;

    for (size_t i = 0; i < in.grid_height * in.grid_width; ++i)
        {
            Tile tile = in.grid[i];
            long base_cost = TILE_COSTS[tile];

            long pos_factor = 1;
            pos_factor += 1 * i / in.grid_width;
            pos_factor += 1000 * i % in.grid_width;

            estimate += base_cost * pos_factor;
        }

    return estimate;
}

long
part_1 (mstd_view *lbuf, size_t lcount)
{
    Input in = parse_input (lbuf, lcount);

    restore_input (in);

    long estimate = estimate_input (in);

    mstd_arr_delete (in.grid);

    return estimate;
}

int
part_2 (void)
{
    return 0;
}

static void
test_part_1 (const char fname_in[], const char fname_out[])
{
    long actual;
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

    const char fname_in[] = "9/test/part_1/in1.txt";
    const char fname_out[] = "9/test/part_1/out1.txt";

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_1_input_2)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "9/test/part_1/in2.txt";
    const char fname_out[] = "9/test/part_1/out2.txt";

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_1_input_3)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "9/test/part_1/in3.txt";
    const char fname_out[] = "9/test/part_1/out3.txt";

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_1_input_4)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "9/test/part_1/in4.txt";
    const char fname_out[] = "9/test/part_1/out4.txt";

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_1_input_5)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "9/test/part_1/in5.txt";
    const char fname_out[] = "9/test/part_1/out5.txt";

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_1_input_6)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "9/test/part_1/in6.txt";
    const char fname_out[] = "9/test/part_1/out6.txt";

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_1_input_7)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "9/test/part_1/in7.txt";
    const char fname_out[] = "9/test/part_1/out7.txt";

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_1_input_8)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "9/test/part_1/in8.txt";
    const char fname_out[] = "9/test/part_1/out8.txt";

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_2_input_1)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "9/test/part_2/in1.txt";
    const char fname_out[] = "9/test/part_2/out1.txt";

    test_part_2 (fname_in, fname_out);
}

MSTD_TEST_SUITE (tests, part_1_input_1, part_1_input_2, part_1_input_3,
                 part_1_input_4, part_1_input_5, part_1_input_6,
                 part_1_input_7, part_1_input_8, part_2_input_1);

int
main ()
{
    if (0
        != mstd_test_suite_run (tests, NULL, MSTD_TEST_PARAMS_NONE,
                                simple_pretest, simple_posttest))
        {
            return EXIT_FAILURE;
        }

    const char fname_in[] = "9/input/in.txt";

    long res_part_1;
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

    // CHECK_EQ (FIXME:, res_part_1);

    printf ("%ld\n", res_part_1);

    int res_part_2;

    res_part_2 = part_2 ();

    // CHECK_EQ (FIXME:, res_part_1);

    printf ("%d\n", res_part_2);
}
