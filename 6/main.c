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

enum
{
    MAX_NEIGHBOUR_COUNT = 4,
};

enum
{
    DELIM_DASH = '-',
    DELIM_COMMA = ',',
};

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
is_corner (GraphNode *gn, unsigned gen)
{
    if (gen == 0)
        {
            return gn->neighbour_count == 2;
        }
    CHECK_NEQ (gen, 0);
    CHECK_EQ (gn->neighbour_count, MAX_NEIGHBOUR_COUNT);

    unsigned prev_gen = gen - 1;
    for (short i = 0; i < gn->neighbour_count; ++i)
        {
            GraphNode *n = gn - gn->id + gn->neighbours[i];
            if (n->visit_tag != prev_gen && n->visit_tag != gen)
                {
                    return 0;
                }
        }

    return 1;
}

_Bool
is_edge (GraphNode *gn, unsigned gen)
{
    if (gen == 0)
        {
            return gn->neighbour_count < MAX_NEIGHBOUR_COUNT;
        }

    if (gn->visit_tag != UINT_MAX)
        {
            return gn->visit_tag == gen;
        }

    unsigned prev_gen = gen - 1;
    for (short i = 0; i < gn->neighbour_count; ++i)
        {
            GraphNode *n = gn - gn->id + gn->neighbours[i];
            if (n->visit_tag == prev_gen)
                {
                    return 1;
                }
        }

    return 0;
}

void
mark_edge (GraphNode *gn, unsigned gen)
{
    CHECK_EQ (1, is_edge (gn, gen));

    mstd_arr (GraphNode *) q = mstd_arr_new (GraphNode *, stdlib_alloc ());
    q = mstd_arr_fit (q, 1);
    CHECK_NONNULL (q);
    mstd_arr_push (q, gn);
    gn->visit_tag = gen;

    size_t perimeter = 0;
    size_t q_start = 0;
    size_t q_end = 1;
    while (q_end > q_start)
        {
            GraphNode *cur = q[q_start];
            ++q_start;
            perimeter++;
            printf ("gen: %d id: %d\n", gen, cur->id);
            // for (short i = 0; i < cur->neighbour_count; ++i)
            //     {
            //         printf ("n:%d\n", cur->neighbours[i]);
            //     }
            CHECK_EQ (1, is_edge (cur, gen));

            for (short i = 0; i < cur->neighbour_count; ++i)
                {
                    GraphNode *n = cur - cur->id + cur->neighbours[i];
                    if (n->visit_tag <= gen)
                        {
                            // printf ("%d rej, tag(%d) <= gen(%d)\n", n->id,
                            //         n->visit_tag, gen);
                            continue;
                        }
                    if (!is_edge (n, gen))
                        {
                            // printf ("%d rej, not edge\n", n->id);
                            continue;
                        }
                    n->visit_tag = gen;
                    q = mstd_arr_fit (q, 1);
                    CHECK_NONNULL (q);
                    mstd_arr_push (q, n);
                    ++q_end;
                }
        }
    CHECK_EQ (1, is_edge (gn, gen));

    printf ("gen: %d P: %zu\n", gen, perimeter);

    mstd_arr_delete (q);
}

GraphNode *
inner_edge (GraphNode *gn, unsigned gen)
{
    CHECK_EQ (1, is_edge (gn, gen));

    GraphNode *neighbour = NULL;
    for (short i = 0; i < gn->neighbour_count; ++i)
        {
            GraphNode *n = gn - gn->id + gn->neighbours[i];
            if (n->visit_tag > gen)
                {
                    return n;
                }
            if (n->visit_tag == gen)
                {
                    neighbour = n;
                }
        }
    // edge case for when the edge is a single node
    if (neighbour == NULL)
        {
            return NULL;
        }
    CHECK_EQ (1, is_corner (gn, gen));
    // workaround for corners -- take the next element of the edge
    for (short i = 0; i < neighbour->neighbour_count; ++i)
        {
            GraphNode *n
                = neighbour - neighbour->id + neighbour->neighbours[i];
            if (n->visit_tag > gen)
                {
                    return n;
                }
        }

    return NULL;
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

        unsigned gen = 0;
        GraphNode *edge = NULL;
        for (size_t i = 0; i < mstd_arr_len (graph); ++i)
            {
                GraphNode *cur = graph + i;
                if (is_invalid (cur))
                    {
                        continue;
                    }
                if (is_edge (cur, gen))
                    {
                        edge = cur;
                        break;
                    }
            }
        CHECK_NONNULL (edge);

        do
            {
                printf ("gen: %d id: %d (#neighbours %d)\n", gen, edge->id,
                        edge->neighbour_count);
                res = edge->id;
                mark_edge (edge, gen);
                edge = inner_edge (edge, gen);
                ++gen;
            }
        while (edge != NULL);
    }

    return res;
}

unsigned
part_2 (void)
{
    return 0;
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
    MSTD_MACRO_UNUSED_VAR (fname_in);
    MSTD_MACRO_UNUSED_VAR (fname_out);
    unsigned actual = part_2 ();

    unsigned expected = 0;

    MSTD_TEST_ASSERT_EQ (actual, expected);
}

MSTD_TEST (part_1_input_1)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "6/test/part_1/in1.txt";
    const char fname_out[] = "6/test/part_1/out1.txt";

    MSTD_MACRO_UNUSED_VAR (fname_in);
    MSTD_MACRO_UNUSED_VAR (fname_out);

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_2_input_1)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "6/test/part_2/in1.txt";
    const char fname_out[] = "6/test/part_2/out1.txt";

    MSTD_MACRO_UNUSED_VAR (fname_in);
    MSTD_MACRO_UNUSED_VAR (fname_out);

    test_part_2 (fname_in, fname_out);
}

MSTD_TEST_SUITE (tests, part_1_input_1, part_2_input_1);

int
main ()
{
    // if (0
    //     != mstd_test_suite_run (tests, NULL, MSTD_TEST_PARAMS_NONE,
    //                             simple_pretest, simple_posttest))
    //     {
    //         return EXIT_FAILURE;
    //     }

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

    unsigned res_part_2;

    res_part_2 = part_2 ();

    // CHECK_EQ (FIXME:, res_part_1);
    // CHECK_EQ (FIXME:, res_part_2);

    printf ("%d\n", res_part_1);
    printf ("%d\n", res_part_2);
}
