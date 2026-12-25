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

typedef unsigned connection_holder_t;

enum
{
    DFS_START_TILE_IDX = 0,
};

enum Direction
{
    LEFT,
    RIGHT,
    ABOVE,
    BELOW,
    DIRECTION_FIRST = LEFT,
    DIRECTION_LAST = BELOW,
};
typedef enum Direction Direction;

Direction OPPOSING_DIRECTIONS[] = {
    [LEFT] = RIGHT,
    [RIGHT] = LEFT,
    [ABOVE] = BELOW,
    [BELOW] = ABOVE,
};

enum Tile
{
    TILE_OBSTRUCTION = '#',
    TILE_DAMAGED = '.',
    TILE_VERTICAL = '|',
    TILE_HORIZONTAL = '-',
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

connection_holder_t const TILE_CONNECTIONS[] = {
    [TILE_OBSTRUCTION] = 0x0,
    [TILE_DAMAGED]
    = 0x0 | (0x1 << LEFT) | (0x1 << RIGHT) | (0x1 << ABOVE) | (0x1 << BELOW),
    [TILE_VERTICAL] = 0x0 | (0x1 << ABOVE) | (0x1 << BELOW),
    [TILE_HORIZONTAL] = 0x0 | (0x1 << LEFT) | (0x1 << RIGHT),
    [TILE_CORNER_BELOW_RIGHT] = 0x0 | (0x1 << RIGHT) | (0x1 << BELOW),
    [TILE_CORNER_BELOW_LEFT] = 0x0 | (0x1 << LEFT) | (0x1 << BELOW),
    [TILE_CORNER_ABOVE_RIGHT] = 0x0 | (0x1 << RIGHT) | (0x1 << ABOVE),
    [TILE_CORNER_ABOVE_LEFT] = 0x0 | (0x1 << LEFT) | (0x1 << ABOVE),
};

struct Input
{
    mstd_arr (Tile) grid;
    size_t grid_height;
    size_t grid_width;
};
typedef struct Input Input;

static Input
parse_input (mstd_view *lbuf, size_t lcount)
{
    CHECK_NONNULL (lbuf);
    CHECK_NEQ (0, lcount);

    size_t grid_height = lcount;
    CHECK_NEQ (0, grid_height);
    size_t grid_width = mstd_view_len (lbuf[0]);
    CHECK_NEQ (0, grid_width);

    mstd_arr (Tile) grid = mstd_arr_new (Tile, default_alloc ());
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

static _Bool
is_damaged (size_t idx, const mstd_arr (Tile) grid)
{
    CHECK_NONNULL (grid);
    assert (idx < mstd_arr_len (grid));
    return grid[idx] == TILE_DAMAGED;
}

static _Bool
is_obstruction (size_t idx, const mstd_arr (Tile) grid)
{
    CHECK_NONNULL (grid);
    assert (idx < mstd_arr_len (grid));
    return grid[idx] == TILE_OBSTRUCTION;
}

static _Bool
is_damaged_or_obstruction (size_t idx, const mstd_arr (Tile) grid)
{
    CHECK_NONNULL (grid);
    assert (idx < mstd_arr_len (grid));
    return is_damaged (idx, grid) || is_obstruction (idx, grid);
}

static int
is_damaged_cb (const void *idx_p, const void *grid_p)
{
    CHECK_NONNULL (idx_p);
    CHECK_NONNULL (grid_p);
    const size_t idx = *(const size_t *)idx_p;
    const mstd_arr (Tile) grid = grid_p;
    return is_damaged (idx, grid);
}

static _Bool
is_in_bounds (size_t idx, Direction dir, Input in)
{
    switch (dir)
        {
        case LEFT:
            return (idx % in.grid_width) >= 1;
        case RIGHT:
            return (idx % in.grid_width) < in.grid_width - 1;
        case ABOVE:
            return idx >= in.grid_width;
        case BELOW:
            return idx + in.grid_width < in.grid_width * in.grid_height;
        default:
            CHECK_NONNULL (NULL);
        }
}

static size_t
get_idx_in_direction (size_t idx, Direction dir, Input in)
{
    CHECK_EQ (1, is_in_bounds (idx, dir, in));

    switch (dir)
        {
        case LEFT:
            return idx - 1;
        case RIGHT:
            return idx + 1;
        case ABOVE:
            return idx - in.grid_width;
        case BELOW:
            return idx + in.grid_width;
        default:
            CHECK_NONNULL (NULL);
        }
}

static connection_holder_t
get_available_connections (size_t idx, Input in, _Bool is_conservative)
{
    if (!is_damaged (idx, in.grid))
        {
            return TILE_CONNECTIONS[in.grid[idx]];
        }

    connection_holder_t available_connections = 0x0;
    for (Direction d = DIRECTION_FIRST; d <= DIRECTION_LAST; ++d)
        {
            if (!is_in_bounds (idx, d, in))
                {
                    continue;
                }
            Tile neighbour = in.grid[get_idx_in_direction (idx, d, in)];
            if (!is_conservative && neighbour == TILE_DAMAGED)
                {
                    continue;
                }
            available_connections
                |= (connection_holder_t)(!!(TILE_CONNECTIONS[neighbour]
                                            & (0x1 << OPPOSING_DIRECTIONS[d]))
                                         << d);
        }

    return available_connections;
}

static _Bool
match_tile (size_t idx, Input in, connection_holder_t available_connections)
{
    for (size_t i = 0; i < ARR_LEN (TILES); ++i)
        {
            const Tile tile = TILES[i];
            if (tile == TILE_DAMAGED || tile == TILE_OBSTRUCTION)
                {
                    continue;
                }
            if (available_connections == TILE_CONNECTIONS[tile])
                {
                    in.grid[idx] = tile;
                    return 1;
                }
        }

    return 0;
}

static _Bool
restore_tile (size_t idx, Input in, _Bool is_conservative)
{
    if (!is_damaged (idx, in.grid))
        {
            return 0;
        }

    CHECK_EQ (in.grid[idx], TILE_DAMAGED);
    connection_holder_t available_connections
        = get_available_connections (idx, in, is_conservative);

    return match_tile (idx, in, available_connections);
}

static void
dump_input (Input in)
{
    printf ("\n");
    for (size_t i = 0; i < in.grid_height; ++i)
        {
            for (size_t j = 0; j < in.grid_width; ++j)
                {
                    printf ("%c", (char)in.grid[i * in.grid_width + j]);
                }
            printf ("\n");
        }
    printf ("\n");
}

static void
deduce_input (Input in)
{
    mstd_arr (size_t) roots = NULL;

    MSTD_MACRO_SCOPE (roots = mstd_arr_new (size_t, default_alloc ()),
                      mstd_arr_delete (roots))
    {
        CHECK_NONNULL (roots);
        const size_t grid_size = in.grid_height * in.grid_width;
        roots = mstd_arr_fit (roots, grid_size);
        CHECK_NONNULL (roots);

        for (size_t i = 0; i < grid_size; ++i)
            {
                if (!is_damaged (i, in.grid))
                    {
                        continue;
                    }
                mstd_arr_push (roots, i);
            }

        size_t *roots_begin = mstd_arr_front (roots);
        size_t *roots_end = roots_begin + mstd_arr_len (roots);

        _Bool is_changed = 1;
        while (roots_begin < roots_end && is_changed)
            {
                is_changed = 0;

                roots_end = mstd_algo_partition_param (roots_begin, roots_end,
                                                       sizeof (size_t),
                                                       is_damaged_cb, in.grid);

                for (size_t *i = roots_begin; i < roots_end; ++i)
                    {
                        is_changed |= restore_tile (*i, in, 1);
                    }
                for (size_t *i = roots_begin; i < roots_end; ++i)
                    {
                        is_changed |= restore_tile (*i, in, 0);
                    }
            }
    }
}

static void
populate_grid (Input in, mstd_arr (size_t) stack)
{
    const size_t stack_size = mstd_arr_len (stack);
    for (size_t stack_idx = 0; stack_idx < stack_size; ++stack_idx)
        {
            size_t grid_idx = stack[stack_idx];
            if (!is_damaged (grid_idx, in.grid))
                {
                    continue;
                }
            connection_holder_t available_connections = 0x0;
            size_t prev_grid_idx
                = stack[(stack_size + stack_idx - 1) % stack_size];
            size_t next_grid_idx = stack[(stack_idx + 1) % stack_size];
            for (Direction d = DIRECTION_FIRST; d <= DIRECTION_LAST; ++d)
                {
                    if (!is_in_bounds (grid_idx, d, in))
                        {
                            continue;
                        }
                    if ((next_grid_idx
                         == get_idx_in_direction (grid_idx, d, in))
                        || (prev_grid_idx
                            == get_idx_in_direction (grid_idx, d, in)))
                        {
                            available_connections |= 0x1 << d;
                        }
                }
            _Bool matched = match_tile (grid_idx, in, available_connections);
            CHECK_EQ (1, matched);
        }
}

static size_t
calculate_degree (size_t start_idx, size_t idx, Input in,
                  mstd_arr (_Bool) visited)
{
    if (visited[idx])
        {
            return 0;
        }
    size_t i = 0;
    connection_holder_t available_connections
        = get_available_connections (idx, in, 1);

    for (Direction d = DIRECTION_FIRST; d <= DIRECTION_LAST; ++d)
        {
            if (0 == (available_connections & (0x1 << d)))
                {
                    continue;
                }
            CHECK_EQ (1, is_in_bounds (idx, d, in));
            size_t neighbour_idx = get_idx_in_direction (idx, d, in);
            if ((visited[neighbour_idx] == 1) && (neighbour_idx != start_idx))
                {
                    continue;
                }
            ++i;
        }

    return i;
}

// often called, need to remove allocations
static _Bool
can_reach_idx (size_t from, size_t to, Input in, mstd_arr (_Bool) visited,
               mstd_arr (size_t) wires)
{
    mstd_arr (size_t) visit_stack = NULL;

    _Bool found = 0;

    MSTD_MACRO_SCOPE (visit_stack = mstd_arr_new (size_t, default_alloc ()),
                      mstd_arr_delete (visit_stack))
    {
        CHECK_NEQ (NULL, visit_stack);
        visit_stack = mstd_arr_fit (visit_stack, mstd_arr_len (in.grid));
        CHECK_NEQ (NULL, visit_stack);

        mstd_arr (_Bool) visited_now = NULL;
        MSTD_MACRO_SCOPE (visited_now = mstd_arr_new (_Bool, default_alloc ()),
                          mstd_arr_delete (visited_now))
        {
            CHECK_NEQ (NULL, visited_now);
            visited_now = mstd_arr_fit (visited_now, mstd_arr_len (visited));
            CHECK_NEQ (NULL, visited_now);

            for (size_t i = 0; i < mstd_arr_len (visited); ++i)
                {
                    mstd_arr_push (visited_now, 0);
                }

            mstd_arr_push (visit_stack, from);

            while (0 != mstd_arr_len (visit_stack))
                {
                    size_t top = *(mstd_arr_back (visit_stack));
                    mstd_arr_pop (visit_stack);

                    if (top == to)
                        {
                            // printf ("Start %zu can be visited from the
                            // %zu\n", to, from);
                            found = 1;
                            break;
                        }

                    if (visited_now[top] || visited[top])
                        {
                            continue;
                        }

                    visited_now[top] = 1;

                    connection_holder_t available_connections
                        = get_available_connections (top, in, 1);

                    for (Direction d = DIRECTION_FIRST; d <= DIRECTION_LAST;
                         ++d)
                        {
                            if (0 == (available_connections & (0x1 << d)))
                                {
                                    continue;
                                }
                            CHECK_EQ (1, is_in_bounds (top, d, in));
                            size_t neighbour_idx
                                = get_idx_in_direction (top, d, in);
                            size_t wire_end = wires[top];
                            if (wire_end != SIZE_MAX
                                && !is_damaged_or_obstruction (neighbour_idx,
                                                               in.grid))
                                {
                                    mstd_arr_push (visit_stack, wire_end);
                                    continue;
                                }
                            mstd_arr_push (visit_stack, neighbour_idx);
                        }
                }
        }
    }

    return found;
}

static _Bool
find_max_cycle_dfs (size_t start_idx, size_t target_loop_len, size_t idx,
                    Input in, mstd_arr (_Bool) visited,
                    mstd_arr (size_t) wires, mstd_arr (size_t) stack)
{
    // printf ("DFS: %zu\n", idx);
    if (visited[idx])
        {
            // Found max cycle
            if (idx == start_idx)
                {
                    if (mstd_arr_len (stack) == target_loop_len)
                        {
                            populate_grid (in, stack);
                            return 1;
                        }
                }
            return 0;
        }
    visited[idx] = 1;
    mstd_arr_push (stack, idx);
    // printf ("DFS: push %zu\n", idx);

    // shortcut through wire
    _Bool is_wire = !is_damaged_or_obstruction (idx, in.grid);
    if (is_wire)
        {
            size_t wire_end = wires[idx];
            CHECK_NEQ (SIZE_MAX, wire_end);
            if (wire_end != idx)
                {
                    idx = wire_end;
                    visited[idx] = 1;
                    mstd_arr_push (stack, idx);
                    // printf ("DFS: wire push %zu\n", idx);
                }
        }
    // assert that no obstructions are in stack
    CHECK_EQ (1, is_wire || is_damaged (idx, in.grid));

    connection_holder_t available_connections
        = get_available_connections (idx, in, 1);

    size_t neighbours[] = {
        [LEFT] = SIZE_MAX,
        [RIGHT] = SIZE_MAX,
        [ABOVE] = SIZE_MAX,
        [BELOW] = SIZE_MAX,
    };

    for (Direction d = DIRECTION_FIRST; d <= DIRECTION_LAST; ++d)
        {
            if (0 == (available_connections & (0x1 << d)))
                {
                    continue;
                }
            CHECK_EQ (1, is_in_bounds (idx, d, in));
            neighbours[d] = get_idx_in_direction (idx, d, in);
        }

    // prune candidates
    if (is_wire)
        {
            // if current tile is wire -- always move to the damaged tile
            connection_holder_t damaged_neighbour_mask = 0x0;
            for (Direction d = DIRECTION_FIRST; d <= DIRECTION_LAST; ++d)
                {
                    size_t neighbour = neighbours[d];
                    if (neighbour == SIZE_MAX)
                        {
                            continue;
                        }
                    if (is_damaged (neighbour, in.grid))
                        {
                            damaged_neighbour_mask |= (0x1 << d);
                        }
                }
            CHECK_NEQ (0x0, damaged_neighbour_mask);
            CHECK_NEQ (0x0, available_connections & damaged_neighbour_mask);
            available_connections = damaged_neighbour_mask;
        }
    else
        {
            connection_holder_t wire_neighbour_mask = 0x0;
            for (Direction d = DIRECTION_FIRST; d <= DIRECTION_LAST; ++d)
                {
                    size_t neighbour = neighbours[d];
                    if (neighbour == SIZE_MAX)
                        {
                            continue;
                        }
                    CHECK_NEQ (0, mstd_arr_len (stack));
                    _Bool came_from_wire = 0;
                    if (mstd_arr_len (stack) > 1)
                        {
                            // back is the current element
                            came_from_wire
                                = (*(mstd_arr_back (stack) - 1) == neighbour);
                        }
                    if (!came_from_wire && !is_damaged (neighbour, in.grid))
                        {
                            wire_neighbour_mask |= (0x1 << d);
                        }
                }
            if (wire_neighbour_mask != 0)
                {
                    // if current tile is damaged -- move only to the wire
                    CHECK_NEQ (0x0,
                               available_connections & wire_neighbour_mask);
                    available_connections = wire_neighbour_mask;
                }
        }

    connection_holder_t single_degree_neighbour_mask = 0x0;
    for (Direction d = DIRECTION_FIRST; d <= DIRECTION_LAST; ++d)
        {
            if (0 == (available_connections & (0x1 << d)))
                {
                    continue;
                }
            CHECK_EQ (1, is_in_bounds (idx, d, in));
            size_t neighbour = neighbours[d];
            if (1 == calculate_degree (start_idx, neighbour, in, visited))
                {
                    // if multiple 1 degree neighbours, we have made wrong step
                    if (single_degree_neighbour_mask != 0x0)
                        {
                            available_connections = 0x0;
                        }
                    single_degree_neighbour_mask = 0x1 << d;
                }
        }
    if (single_degree_neighbour_mask != 0x0)
        {
            available_connections &= single_degree_neighbour_mask;
        }

    _Bool is_blocking = 0;
    for (Direction d = DIRECTION_FIRST; d <= DIRECTION_LAST; ++d)
        {
            if (0 == (available_connections & (0x1 << d)))
                {
                    continue;
                }
            CHECK_EQ (1, is_in_bounds (idx, d, in));
            size_t neighbour = neighbours[d];
            if (!visited[neighbour]
                && !can_reach_idx (neighbour, start_idx, in, visited, wires))
                {
                    // printf ("Move to the %zu leaves %zu isolated!\n", idx,
                    //         neighbour);
                    is_blocking = 1;
                    break;
                }
        }

    if (!is_blocking)
        {
            for (Direction d = DIRECTION_FIRST; d <= DIRECTION_LAST; ++d)
                {
                    if (0 == (available_connections & (0x1 << d)))
                        {
                            continue;
                        }
                    CHECK_EQ (1, is_in_bounds (idx, d, in));
                    size_t neighbour = neighbours[d];
                    _Bool res = find_max_cycle_dfs (start_idx, target_loop_len,
                                                    neighbour, in, visited,
                                                    wires, stack);
                    if (res)
                        {
                            return 1;
                        }
                }
        }

    if (is_wire)
        {
            size_t wire_start = wires[idx];
            CHECK_NEQ (SIZE_MAX, wire_start);
            if (wire_start != idx)
                {
                    // printf ("DFS: wire pop %zu\n", idx);
                    CHECK_EQ (*mstd_arr_back (stack), idx);
                    mstd_arr_pop (stack);
                    visited[idx] = 0;
                    idx = wire_start;
                }
        }

    // printf ("DFS: pop %zu\n", idx);
    CHECK_EQ (*mstd_arr_back (stack), idx);
    mstd_arr_pop (stack);
    visited[idx] = 0;

    return 0;
}

static void
trace_wires_dfs (size_t idx, size_t cur_wire_start, Input in,
                 mstd_arr (_Bool) visited, mstd_arr (size_t) wires)
{
    if (visited[idx])
        {
            return;
        }
    visited[idx] = 1;

    _Bool is_wire = !is_damaged_or_obstruction (idx, in.grid);
    // advance_wire
    if (is_wire)
        {
            CHECK_NEQ (SIZE_MAX, idx);
            CHECK_EQ (SIZE_MAX, wires[idx]);
            if (cur_wire_start == SIZE_MAX)
                {
                    cur_wire_start = idx;
                }
            size_t cur_wire_end = wires[cur_wire_start];
            if (cur_wire_end != SIZE_MAX)
                {
                    wires[cur_wire_end] = SIZE_MAX;
                }
            wires[cur_wire_start] = idx;
            wires[idx] = cur_wire_start;
        }
    else
        {
            cur_wire_start = SIZE_MAX;
        }

    connection_holder_t available_connections
        = get_available_connections (idx, in, 1);
    for (Direction d = DIRECTION_FIRST; d <= DIRECTION_LAST; ++d)
        {
            if (!(available_connections & (0x1 << d)))
                {
                    continue;
                }
            CHECK_EQ (1, is_in_bounds (idx, d, in));
            size_t neighbour = get_idx_in_direction (idx, d, in);
            if (visited[neighbour])
                {
                    continue;
                }

            trace_wires_dfs (neighbour, cur_wire_start, in, visited, wires);
        }
}

static mstd_arr (size_t) trace_wires (Input in)
{
    size_t grid_size = mstd_arr_len (in.grid);

    mstd_arr (size_t) wires = mstd_arr_new (size_t, default_alloc ());
    CHECK_NONNULL (wires);
    wires = mstd_arr_fit (wires, grid_size);
    CHECK_NONNULL (wires);

    for (size_t i = 0; i < grid_size; ++i)
        {
            mstd_arr_push (wires, SIZE_MAX);
        }

    // start from damaged tile to correctly trace all wires
    size_t start_idx = SIZE_MAX;
    for (size_t i = 0; i < grid_size; ++i)
        {
            if (is_damaged (i, in.grid))
                {
                    start_idx = i;
                    break;
                }
        }
    CHECK_NEQ (SIZE_MAX, start_idx);

    mstd_arr (_Bool) visited = NULL;
    MSTD_MACRO_SCOPE (visited = mstd_arr_new (_Bool, default_alloc ()),
                      mstd_arr_delete (visited))
    {
        CHECK_NONNULL (visited);
        visited = mstd_arr_fit (visited, grid_size);
        CHECK_NONNULL (visited);

        for (size_t i = 0; i < grid_size; ++i)
            {
                mstd_arr_push (visited, 0);
            }

        trace_wires_dfs (start_idx, SIZE_MAX, in, visited, wires);
    }

    return wires;
}

static void
complete_input (Input in)
{
    const size_t grid_size = in.grid_height * in.grid_width;
    // Check that there are tiles to complete at all;
    _Bool is_complete = 1;
    for (size_t i = 0; i < grid_size; ++i)
        {
            if (is_damaged (i, in.grid))
                {
                    is_complete = 0;
                    break;
                }
        }
    if (is_complete)
        {
            return;
        }

    size_t start_idx = SIZE_MAX;
    for (size_t i = 0; i < grid_size; ++i)
        {
            if (is_damaged (i, in.grid))
                {
                    start_idx = i;
                    break;
                }
        }
    CHECK_NEQ (SIZE_MAX, start_idx);
    CHECK_EQ (1, is_damaged (start_idx, in.grid));

    mstd_arr (size_t) wires = NULL;
    MSTD_MACRO_SCOPE (wires = trace_wires (in), mstd_arr_delete (wires))
    {
        size_t damaged_count = 0;
        for (size_t i = 0; i < grid_size; ++i)
            {
                if (!is_damaged (i, in.grid))
                    {
                        continue;
                    }
                ++damaged_count;
            }
        size_t wires_count = 0;
        for (size_t i = 0; i < mstd_arr_len (wires); ++i)
            {
                if (wires[i] == SIZE_MAX)
                    {
                        continue;
                    }
                ++wires_count;
            }
        size_t target_loop_len = damaged_count + wires_count;

        // Basically dfs to find the longest route;
        mstd_arr (_Bool) visited = NULL;
        MSTD_MACRO_SCOPE (visited = mstd_arr_new (_Bool, default_alloc ()),
                          mstd_arr_delete (visited))
        {
            CHECK_NONNULL (visited);
            visited = mstd_arr_fit (visited, grid_size);
            CHECK_NONNULL (visited);

            for (size_t i = 0; i < grid_size; ++i)
                {
                    mstd_arr_push (visited, 0);
                }

            mstd_arr (size_t) stack = NULL;
            MSTD_MACRO_SCOPE (stack = mstd_arr_new (size_t, default_alloc ()),
                              mstd_arr_delete (stack))
            {
                CHECK_NONNULL (stack);
                stack = mstd_arr_fit (stack, grid_size);
                CHECK_NONNULL (stack);
                // dump_input (in);
                _Bool res = find_max_cycle_dfs (start_idx, target_loop_len,
                                                start_idx, in, visited, wires,
                                                stack);
                // dump_input (in);
                CHECK_EQ (1, res);
            }
        }
    }
}

static long long
estimate_cost (Input in)
{
    long long estimate = 0;

    for (size_t i = 0; i < in.grid_height * in.grid_width; ++i)
        {
            Tile tile = in.grid[i];
            long long base_cost = TILE_COSTS[tile];

            long long pos_factor = 1;
            pos_factor += (long long)(1 * (i / in.grid_width));
            pos_factor += (long long)(1000 * (i % in.grid_width));

            estimate += base_cost * pos_factor;
        }

    return estimate;
}

static long long
part_1 (mstd_view *lbuf, size_t lcount)
{
    Input in = parse_input (lbuf, lcount);

    deduce_input (in);

    long long estimate = estimate_cost (in);

    mstd_arr_delete (in.grid);

    return estimate;
}

static long long
part_2 (mstd_view *lbuf, size_t lcount)
{
    Input in = parse_input (lbuf, lcount);

    deduce_input (in);

    complete_input (in);

    long long estimate = estimate_cost (in);

    mstd_arr_delete (in.grid);

    return estimate;
}

static void
test_part_1 (const char fname_in[], const char fname_out[])
{
    long long actual;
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

    long long actual;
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

MSTD_TEST (part_1_input_1, simple_pretest, simple_posttest)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "2026/9/test/part_1/in1.txt";
    const char fname_out[] = "2026/9/test/part_1/out1.txt";

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_1_input_2, simple_pretest, simple_posttest)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "2026/9/test/part_1/in2.txt";
    const char fname_out[] = "2026/9/test/part_1/out2.txt";

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_1_input_3, simple_pretest, simple_posttest)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "2026/9/test/part_1/in3.txt";
    const char fname_out[] = "2026/9/test/part_1/out3.txt";

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_1_input_4, simple_pretest, simple_posttest)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "2026/9/test/part_1/in4.txt";
    const char fname_out[] = "2026/9/test/part_1/out4.txt";

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_1_input_5, simple_pretest, simple_posttest)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "2026/9/test/part_1/in5.txt";
    const char fname_out[] = "2026/9/test/part_1/out5.txt";

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_1_input_6, simple_pretest, simple_posttest)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "2026/9/test/part_1/in6.txt";
    const char fname_out[] = "2026/9/test/part_1/out6.txt";

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_1_input_7, simple_pretest, simple_posttest)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "2026/9/test/part_1/in7.txt";
    const char fname_out[] = "2026/9/test/part_1/out7.txt";

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_1_input_8, simple_pretest, simple_posttest)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "2026/9/test/part_1/in8.txt";
    const char fname_out[] = "2026/9/test/part_1/out8.txt";

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_2_input_1, simple_pretest, simple_posttest)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "2026/9/test/part_2/in1.txt";
    const char fname_out[] = "2026/9/test/part_2/out1.txt";

    test_part_2 (fname_in, fname_out);
}

MSTD_TEST (part_2_input_2, simple_pretest, simple_posttest)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "2026/9/test/part_2/in2.txt";
    const char fname_out[] = "2026/9/test/part_2/out2.txt";

    test_part_2 (fname_in, fname_out);
}

MSTD_TEST (part_2_input_3, simple_pretest, simple_posttest)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "2026/9/test/part_2/in3.txt";
    const char fname_out[] = "2026/9/test/part_2/out3.txt";

    test_part_2 (fname_in, fname_out);
}

MSTD_TEST (part_2_input_4, simple_pretest, simple_posttest)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "2026/9/test/part_2/in4.txt";
    const char fname_out[] = "2026/9/test/part_2/out4.txt";

    test_part_2 (fname_in, fname_out);
}

MSTD_TEST (part_2_input_5, simple_pretest, simple_posttest)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "2026/9/test/part_2/in5.txt";
    const char fname_out[] = "2026/9/test/part_2/out5.txt";

    test_part_2 (fname_in, fname_out);
}

MSTD_TEST (part_2_input_6, simple_pretest, simple_posttest)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "2026/9/test/part_2/in6.txt";
    const char fname_out[] = "2026/9/test/part_2/out6.txt";

    test_part_2 (fname_in, fname_out);
}

MSTD_TEST (part_2_input_7, simple_pretest, simple_posttest)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "2026/9/test/part_2/in7.txt";
    const char fname_out[] = "2026/9/test/part_2/out7.txt";

    test_part_2 (fname_in, fname_out);
}

MSTD_TEST (part_2_input_8, simple_pretest, simple_posttest)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "2026/9/test/part_2/in8.txt";
    const char fname_out[] = "2026/9/test/part_2/out8.txt";

    test_part_2 (fname_in, fname_out);
}

MSTD_TEST (part_2_input_9, simple_pretest, simple_posttest)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "2026/9/test/part_2/in9.txt";
    const char fname_out[] = "2026/9/test/part_2/out9.txt";

    test_part_2 (fname_in, fname_out);
}

MSTD_TEST_SUITE (day9, simple_presuite, simple_postsuite, part_1_input_1,
                 part_1_input_2, part_1_input_3, part_1_input_4,
                 part_1_input_5, part_1_input_6, part_1_input_7,
                 part_1_input_8, part_2_input_1, part_2_input_2,
                 part_2_input_3, part_2_input_4, part_2_input_5,
                 part_2_input_6, part_2_input_7, part_2_input_8,
                 part_2_input_9);

int
main (void)
{
    (void)(dump_input);

    SimpleEnv env = { 0 };
    if (0 != mstd_test_suite_run (day9, &env, MSTD_TEST_PARAMS_NONE))
        {
            return EXIT_FAILURE;
        }

    const char fname_in[] = "2026/9/input/in.txt";

    long long res_part_1;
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

    CHECK_EQ (7917554176, res_part_1);

    printf ("%lld\n", res_part_1);

    printf ("#================================#\n");
    printf ("# DAY 9 PART 2 **IS NOT SOLVED** #\n");
    printf ("#================================#\n");
    MSTD_MACRO_UNUSED_VAR (part_2);

    // long long res_part_2;
    // chbuf = NULL;
    // MSTD_MACRO_SCOPE (chbuf = read_char_buffer (fname_in),
    //                   mstd_arr_delete (chbuf))
    // {
    //     CHECK_NONNULL (chbuf);
    //     mstd_arr (mstd_view) lbuf = NULL;
    //     MSTD_MACRO_SCOPE (lbuf = to_lines_buffer (chbuf, mstd_arr_len
    //     (chbuf)),
    //                       mstd_arr_delete (lbuf))
    //     {
    //         CHECK_NONNULL (lbuf);
    //         printf();
    //         res_part_2 = part_2 (lbuf, mstd_arr_len (lbuf));
    //     }
    // }
    // CHECK_EQ (FIXME:, res_part_2);
    // printf ("%lld\n", res_part_2);
}
