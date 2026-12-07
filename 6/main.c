#include <limits.h>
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

// Both parts can be reimplemented to work in linear time using this idea:
// We can move perpendicularly to the edge if we advance two adjadecent rows
// For part 1:
// 1/ Calculate the side size by iterating the graph edge corner to corner
// 2/ Advance perpendicularly to any side from center up to size / 2
// For part 2:
// 1/ Remember which nodes belong to which side
// 2/ From each known point cast rays to the sides of the square
// 3/ These projections give x and y coords
// 4/ Perform same affine transformation

// I implemented it using Dijkstra because coming up with these solutions
// took me an entire sunday and i just want to finish this task
// It is ugly
// It is slow
// It works
// Except for when x1 == x2, division by zero occurs in c1 and c3 :)

// If we want to keep code change to a minimum, here, dijkstra can be replaced
// with simple BFS, since all vertices are same length.

enum
{
    PIVOT_CORNER = 0,
    CORNER_NEIGHBOUR_COUNT = 2,
    EDGE_NEIGHBOUR_COUNT = 3,
    MAX_NEIGHBOUR_COUNT = 4,
    MAX_CORNER_COUNT = 4,
};

enum
{
    DELIM_DASH = '-',
    DELIM_COMMA = ',',
};

struct Coord
{
    unsigned id;
    unsigned x;
    unsigned y;
};
typedef struct Coord Coord;

struct GraphNode
{
    unsigned id;
    unsigned visit_tag;
    short neighbour_count;
    unsigned neighbours[MAX_NEIGHBOUR_COUNT];
};
typedef struct GraphNode GraphNode;

mstd_arr (GraphNode)
    extend_graph_if_needed (mstd_arr (GraphNode) g, unsigned id)
{
    // expand the graph
    size_t cur_graph_len = mstd_arr_len (g);
    if (id >= cur_graph_len)
        {
            g = mstd_arr_fit (g, id - cur_graph_len + 1);
            CHECK_NONNULL (g);
            for (size_t i = cur_graph_len; i <= id; ++i)
                {
                    GraphNode new_node = {
                        .id = i,
                        .visit_tag = UINT_MAX,
                        .neighbour_count = 0,
                        .neighbours = { 0 },
                    };
                    mstd_arr_push (g, new_node);
                }
        }
    return g;
}

mstd_arr (GraphNode) parse_graph (const mstd_view *lines, size_t count)
{
    CHECK_NONNULL (lines);
    CHECK_NEQ (0, count);

    mstd_arr (GraphNode) graph = mstd_arr_new (GraphNode, stdlib_alloc ());
    CHECK_NONNULL (graph);
    graph = mstd_arr_fit (graph, count);
    CHECK_NONNULL (graph);

    for (const mstd_view *l = lines; l < lines + count; ++l)
        {
            const mstd_view line = *l;

            const char *start = mstd_view_front (line);
            const char *end = start + mstd_view_len (line);

            const char *cur = start;
            size_t number_len = 0;

            unsigned begin_id = parse_unsigned (cur, end, &number_len);
            CHECK_NEQ (0, number_len);
            cur += number_len;

            graph = extend_graph_if_needed (graph, begin_id);

            // technically incorrect, accepts a-b-c-d, but makes code smaller
            while (cur < end && (*cur == DELIM_COMMA || *cur == DELIM_DASH))
                {
                    cur++;
                    unsigned end_id = parse_unsigned (cur, end, &number_len);
                    CHECK_NEQ (0, number_len);
                    cur += number_len;

                    graph = extend_graph_if_needed (graph, end_id);

                    GraphNode *cur_node = graph + begin_id;
                    CHECK_NEQ (cur_node->neighbour_count, MAX_NEIGHBOUR_COUNT);
                    cur_node->neighbours[cur_node->neighbour_count++] = end_id;

                    GraphNode *end_node = graph + end_id;
                    CHECK_NEQ (end_node->neighbour_count, MAX_NEIGHBOUR_COUNT);
                    end_node->neighbours[end_node->neighbour_count++]
                        = begin_id;
                }
        }

    return graph;
}

_Bool
is_invalid (GraphNode *gn)
{
    return gn->neighbour_count == 0 || gn->neighbour_count == 1;
}

_Bool
is_corner (GraphNode *gn)
{
    return gn->neighbour_count == CORNER_NEIGHBOUR_COUNT;
}

_Bool
is_edge (GraphNode *gn)
{
    return is_corner (gn) || gn->neighbour_count == EDGE_NEIGHBOUR_COUNT;
}

// hack to "capture" dist array in dijkstra comparator
static size_t *DIST_PROXY = NULL;

int
dijkstra_cmp (const void *l, const void *r)
{
    CHECK_NONNULL (DIST_PROXY);
    return DIST_PROXY[(*(const GraphNode **)l)->id]
           < DIST_PROXY[(*(const GraphNode **)r)->id];
}

mstd_arr (size_t) dijkstra (GraphNode *source)
{
    CHECK_NONNULL (source);
    GraphNode *g = (source - source->id);
    size_t graph_len = mstd_arr_len (g);

    mstd_arr (size_t) dist = mstd_arr_new (size_t, stdlib_alloc ());
    CHECK_NONNULL (dist);
    dist = mstd_arr_fit (dist, graph_len);
    CHECK_NONNULL (dist);

    for (size_t i = 0; i < graph_len; ++i)
        {
            mstd_arr_push (dist, SIZE_MAX);
        }
    dist[source->id] = 0;

    unsigned tag = source->id;
    mstd_arr (GraphNode *) q = NULL;
    MSTD_MACRO_SCOPE (q = mstd_arr_new (GraphNode *, stdlib_alloc ()),
                      mstd_arr_delete (q))
    {
        CHECK_NONNULL (q);

        for (size_t i = 0; i < graph_len; ++i)
            {
                if (is_invalid (g + i))
                    {
                        continue;
                    }
                q = mstd_arr_fit (q, 1);
                CHECK_NONNULL (q);
                mstd_arr_push (q, g + i);
            }

        size_t q_start = 0;
        size_t q_end = mstd_arr_len (q);
        while (q_end > q_start)
            {
                // make sure that the start of the q is the smallest distance
                MSTD_MACRO_SCOPE (DIST_PROXY = dist, DIST_PROXY = NULL)
                {
                    mstd_algo_qsort (q + q_start, q + q_end,
                                     sizeof (GraphNode *), dijkstra_cmp);
                }

                GraphNode *cur = q[q_start];
                // if true, then cur is disconnected
                CHECK_NEQ (dist[cur->id], SIZE_MAX);

                for (short i = 0; i < cur->neighbour_count; ++i)
                    {
                        GraphNode *n = g + cur->neighbours[i];
                        if (n->visit_tag == tag)
                            {
                                continue;
                            }
                        size_t dist_trhough_cur = dist[cur->id] + 1;
                        if (dist_trhough_cur < dist[n->id])
                            {
                                dist[n->id] = dist_trhough_cur;
                            }
                    }

                // remove the cur from the unvisited set
                cur->visit_tag = tag;
                ++q_start;
            }
    }

    return dist;
}

mstd_arr (size_t) bfs (GraphNode *source)
{
    CHECK_NONNULL (source);
    GraphNode *g = (source - source->id);
    size_t graph_len = mstd_arr_len (g);

    mstd_arr (size_t) dist = mstd_arr_new (size_t, stdlib_alloc ());
    CHECK_NONNULL (dist);
    dist = mstd_arr_fit (dist, graph_len);
    CHECK_NONNULL (dist);

    for (size_t i = 0; i < graph_len; ++i)
        {
            mstd_arr_push (dist, SIZE_MAX);
        }
    dist[source->id] = 0;

    unsigned tag = source->id;
    mstd_arr (GraphNode *) q = NULL;
    MSTD_MACRO_SCOPE (q = mstd_arr_new (GraphNode *, stdlib_alloc ()),
                      mstd_arr_delete (q))
    {
        CHECK_NONNULL (q);

        size_t q_start = 0;
        size_t q_end = q_start;

        q = mstd_arr_fit (q, 1);
        CHECK_NONNULL (q);
        mstd_arr_push (q, source);
        ++q_end;
        source->visit_tag = tag;

        while (q_end > q_start)
            {
                GraphNode *cur = q[q_start];

                // if true, then cur is disconnected
                CHECK_NEQ (dist[cur->id], SIZE_MAX);

                for (short i = 0; i < cur->neighbour_count; ++i)
                    {
                        GraphNode *n = g + cur->neighbours[i];
                        if (n->visit_tag == tag)
                            {
                                continue;
                            }
                        n->visit_tag = tag;
                        CHECK_EQ (dist[n->id], SIZE_MAX);
                        dist[n->id] = dist[cur->id] + 1;

                        q = mstd_arr_fit (q, 1);
                        CHECK_NONNULL (q);
                        mstd_arr_push (q, n);
                        ++q_end;
                    }
                // remove the cur from the queue
                ++q_start;
            }
    }

    return dist;
}

mstd_arr (size_t) oppos_corner_dists (size_t *dists, size_t count, size_t h)
{
    CHECK_NONNULL (dists);
    CHECK_NEQ (0, count);
    CHECK_NEQ (0, h);

    mstd_arr (size_t) oppos_dists = mstd_arr_new (size_t, stdlib_alloc ());
    CHECK_NONNULL (oppos_dists);
    oppos_dists = mstd_arr_fit (oppos_dists, count);
    CHECK_NONNULL (oppos_dists);

    for (size_t i = 0; i < count; ++i)
        {
            size_t dist = dists[i];
            if (dist == SIZE_MAX)
                {
                    mstd_arr_push (oppos_dists, SIZE_MAX);
                }
            else
                {
                    mstd_arr_push (oppos_dists, 2 * h - dist);
                }
        }
    CHECK_EQ (mstd_arr_len (dists), mstd_arr_len (oppos_dists));

    return oppos_dists;
}

unsigned
part_1 (const mstd_view *lbuf, size_t count)
{
    unsigned res = 0;

    mstd_arr (GraphNode) graph = NULL;
    MSTD_MACRO_SCOPE (graph = parse_graph (lbuf, count),
                      mstd_arr_delete (graph))
    {
        CHECK_NONNULL (graph);

        GraphNode *corners[MAX_CORNER_COUNT] = { 0 };
        size_t corner_count = 0;

        for (size_t i = 0; i < mstd_arr_len (graph); ++i)
            {
                GraphNode *cur = graph + i;
                if (is_invalid (cur))
                    {
                        continue;
                    }
                if (is_corner (cur))
                    {
                        corners[corner_count++] = cur;
                    }
            }
        // must be exactly 4 corners
        CHECK_EQ (corner_count, MAX_CORNER_COUNT);

        // calculate distance to each point from pivot corner
        mstd_arr (size_t) dists[MAX_CORNER_COUNT] = { 0 };

        MSTD_MACRO_SCOPE (dists[PIVOT_CORNER]
                          = bfs /*dijkstra*/ (corners[PIVOT_CORNER]),
                          mstd_arr_delete (dists[PIVOT_CORNER]))
        {
            CHECK_NONNULL (dists[PIVOT_CORNER]);

            // find out the len of the square side
            size_t h = SIZE_MAX;
            // select adjadecent corner
            size_t aux_corner = SIZE_MAX;
            for (size_t i = 0; i < MAX_CORNER_COUNT; ++i)
                {
                    if (i == PIVOT_CORNER)
                        {
                            continue;
                        }
                    size_t dist = dists[PIVOT_CORNER][corners[i]->id];
                    if (dist < h)
                        {
                            h = dist;
                            aux_corner = i;
                        }
                }

            CHECK_NEQ (SIZE_MAX, h);
            CHECK_NEQ (SIZE_MAX, aux_corner);

            MSTD_MACRO_SCOPE (dists[aux_corner]
                              = bfs /*dijkstra*/ (corners[aux_corner]),
                              mstd_arr_delete (dists[aux_corner]))
            {
                CHECK_NONNULL (dists[aux_corner]);

                // dist from center to adjadecent corners should be equal to h
                for (size_t i = 0; i < mstd_arr_len (graph); ++i)
                    {
                        GraphNode *cur = graph + i;
                        if (is_invalid (cur))
                            {
                                continue;
                            }

                        if (dists[aux_corner][cur->id] == h
                            && dists[PIVOT_CORNER][cur->id] == h)
                            {
                                res = cur->id;
                                break;
                            }
                    }
            }
        }
    }

    return res;
}

Coord
part_2 (const mstd_view *lbuf, size_t lcount, const Coord *coords,
        size_t ccount, size_t target)
{
    Coord res = { .x = 0, .y = 0 };

    mstd_arr (GraphNode) graph = NULL;
    MSTD_MACRO_SCOPE (graph = parse_graph (lbuf, lcount),
                      mstd_arr_delete (graph))
    {
        CHECK_NONNULL (graph);

        GraphNode *corners[MAX_CORNER_COUNT] = { 0 };
        size_t corner_count = 0;

        for (size_t i = 0; i < mstd_arr_len (graph); ++i)
            {
                GraphNode *cur = graph + i;
                if (is_invalid (cur))
                    {
                        continue;
                    }
                if (is_corner (cur))
                    {
                        corners[corner_count++] = cur;
                    }
            }
        // must be exactly 4 corners
        CHECK_EQ (corner_count, MAX_CORNER_COUNT);

        // calculate distance to each point from pivot corner
        mstd_arr (size_t) dists[MAX_CORNER_COUNT] = { 0 };

        MSTD_MACRO_SCOPE (dists[PIVOT_CORNER]
                          = bfs /*dijkstra*/ (corners[PIVOT_CORNER]),
                          mstd_arr_delete (dists[PIVOT_CORNER]))
        {
            CHECK_NONNULL (dists[PIVOT_CORNER]);

            // find out the len of the square side
            size_t h = SIZE_MAX;
            // select adjadecent corner
            size_t aux_corner = SIZE_MAX;
            for (size_t i = 0; i < MAX_CORNER_COUNT; ++i)
                {
                    if (i == PIVOT_CORNER)
                        {
                            continue;
                        }
                    size_t dist = dists[PIVOT_CORNER][corners[i]->id];
                    if (dist < h)
                        {
                            h = dist;
                            aux_corner = i;
                        }
                }

            CHECK_NEQ (SIZE_MAX, h);
            CHECK_NEQ (SIZE_MAX, aux_corner);

            MSTD_MACRO_SCOPE (dists[aux_corner]
                              = bfs /*dijkstra*/ (corners[aux_corner]),
                              mstd_arr_delete (dists[aux_corner]))
            {
                CHECK_NONNULL (dists[aux_corner]);

                CHECK_EQ (3, ccount);

                // Very bad-ugly solution to the linear systems
                // (1) -- (x,y) from the distances from adjadecent corners l, r
                //
                // | l = x + y      ->  | x = (l - r + h) / 2
                // | r = h - x + y  ->  | y = (l + r - h) / 2
                //
                // (2) -- affine transform reversed for 3 known points
                // | x_ = c1 * x + c2 * y + b1
                // | y_ = c3 * x + c4 * y + b2

                // 0
                int l0 = dists[PIVOT_CORNER][coords[0].id];
                int r0 = dists[aux_corner][coords[0].id];
                int x0 = (l0 - r0 + h) / 2;
                int y0 = (l0 + r0 - h) / 2;
                int x0_ = coords[0].x;
                int y0_ = coords[0].y;

                // 1
                int l1 = dists[PIVOT_CORNER][coords[1].id];
                int r1 = dists[aux_corner][coords[1].id];
                int x1 = (l1 - r1 + h) / 2;
                int y1 = (l1 + r1 - h) / 2;
                int x1_ = coords[1].x;
                int y1_ = coords[1].y;

                // 2
                int l2 = dists[PIVOT_CORNER][coords[2].id];
                int r2 = dists[aux_corner][coords[2].id];
                int x2 = (l2 - r2 + h) / 2;
                int y2 = (l2 + r2 - h) / 2;
                int x2_ = coords[2].x;
                int y2_ = coords[2].y;

                int c2 = ((x2_ - x0_) * (x1 - x0) - (x2 - x0) * (x1_ - x0_))
                         / ((y2 - y0) * (x1 - x0) - (y1 - y0) * (x2 - x0));
                int c4 = ((y2_ - y0_) * (x1 - x0) - (x2 - x0) * (y1_ - y0_))
                         / ((y2 - y0) * (x1 - x0) - (y1 - y0) * (x2 - x0));
                int c1 = ((x1_ - x0_) - c2 * (y1 - y0)) / (x1 - x0);
                int c3 = ((y1_ - y0_) - c4 * (y1 - y0)) / (x1 - x0);
                int b1 = x0_ - c1 * x0 - c2 * y0;
                int b2 = y0_ - c3 * x0 - c4 * y0;

                int l = dists[PIVOT_CORNER][target];
                int r = dists[aux_corner][target];
                int x = (l - r + h) / 2;
                int y = (l + r - h) / 2;

                res.id = target;
                res.x = c1 * x + c2 * y + b1;
                res.y = c3 * x + c4 * y + b2;
            }
        }
    }

    return res;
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
test_part_2 (const char fname_in[], const char fname_out[],
             const Coord *coords, size_t ccount, size_t target)
{
    Coord actual;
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
            actual
                = part_2 (lbuf, mstd_arr_len (lbuf), coords, ccount, target);
        }
    }

    Coord expected;
    mstd_arr (unsigned) expected_buf = NULL;
    MSTD_MACRO_SCOPE (expected_buf = read_unsigned_buffer (fname_out),
                      mstd_arr_delete (expected_buf))
    {
        MSTD_TEST_ASSERT_EQ (2, mstd_arr_len (expected_buf));
        expected = (Coord){ .x = expected_buf[0], .y = expected_buf[1] };
    }

    printf ("(%d,%d) vs (%d,%d)\n", actual.x, actual.y, expected.x,
            expected.y);
    MSTD_TEST_ASSERT_EQ (actual.x, expected.x);
    MSTD_TEST_ASSERT_EQ (actual.y, expected.y);
}

MSTD_TEST (part_1_input_1)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "6/test/part_1/in1.txt";
    const char fname_out[] = "6/test/part_1/out1.txt";

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_2_input_1)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "6/test/part_2/in1.txt";
    const char fname_out[] = "6/test/part_2/out1.txt";

    Coord coords[] = {
        { .id = 1, .x = 11, .y = 20 },
        { .id = 2, .x = 10, .y = 22 },
        { .id = 3, .x = 12, .y = 20 },
    };

    test_part_2 (fname_in, fname_out, coords, ARR_LEN (coords), 7);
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

    (void)tests;

    const char fname_in[] = "6/input/in.txt";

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

    CHECK_EQ (1555, res_part_1);

    printf ("%d\n", res_part_1);

    Coord res_part_2;
    chbuf = NULL;
    MSTD_MACRO_SCOPE (chbuf = read_char_buffer (fname_in),
                      mstd_arr_delete (chbuf))
    {
        CHECK_NONNULL (chbuf);

        mstd_arr (mstd_view) lbuf = NULL;
        MSTD_MACRO_SCOPE (lbuf = to_lines_buffer (chbuf, mstd_arr_len (chbuf)),
                          mstd_arr_delete (lbuf))
        {
            CHECK_NONNULL (lbuf);
            Coord coords[] = {
                { .id = 1, .x = 47, .y = 30 },
                { .id = 2, .x = 29, .y = 59 },
                { .id = 3, .x = 56, .y = 35 },
            };
            res_part_2 = part_2 (lbuf, mstd_arr_len (lbuf), coords,
                                 ARR_LEN (coords), 2026);
        }
    }

    CHECK_EQ (30, res_part_2.x);
    CHECK_EQ (50, res_part_2.y);

    printf ("%d,%d\n", res_part_2.x, res_part_2.y);
}
