#include <ctype.h>
#include <stddef.h>
#include <string.h>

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

enum LocationKind
{
    LOCATION_EXACT,
    LOCATION_RELATIVE,
    LOCATION_BETWEEN,
};
typedef enum LocationKind LocationKind;

struct Coordinates
{
    int x;
    int y;
};
typedef struct Coordinates Coordinates;

struct Location;

struct PayloadLocationRelative
{
    mstd_view desc;
    Coordinates offset;
};
typedef struct PayloadLocationRelative PayloadLocationRelative;

struct PayloadLocationMidpoint
{
    mstd_view desc_l;
    mstd_view desc_r;
};
typedef struct PayloadLocationMidpoint PayloadLocationMidpoint;

struct Location
{
    mstd_view desc;
    LocationKind kind;
    _Bool is_resolved;
    Coordinates coords;
    union
    {
        PayloadLocationRelative rel;
        PayloadLocationMidpoint mid;
    };
};
typedef struct Location Location;

static _Bool
is_loc_desc (char c)
{
    return c >= 'A' && c <= 'Z';
}

static int
mstd_view_cmp (const void *l, const void *r)
{
    CHECK_NONNULL (l);
    CHECK_NONNULL (r);

    mstd_view vw_l = *(const mstd_view *)l;
    mstd_view vw_r = *(const mstd_view *)r;

    size_t vw_l_len = mstd_view_len (vw_l);
    size_t vw_r_len = mstd_view_len (vw_r);

    for (size_t i = 0; i < vw_r_len && i < vw_l_len; ++i)
        {
            char c_l = *(const char *)mstd_view_at (vw_l, i);
            char c_r = *(const char *)mstd_view_at (vw_r, i);

            if (c_l != c_r)
                {
                    return c_l < c_r;
                }
        }

    return vw_l_len < vw_r_len;
}

static int
location_cmp (const void *l, const void *r)
{
    CHECK_NONNULL (l);
    CHECK_NONNULL (r);

    const Location *loc_l = l;
    const Location *loc_r = r;

    return mstd_view_cmp (&(loc_l->desc), &(loc_r->desc));
}

static const char *
skip_space (const char *ptr, const char *end)
{
    CHECK_NONNULL (ptr);
    CHECK_NONNULL (end);

    while (ptr < end && isspace (*ptr))
        {
            ++ptr;
        }

    return ptr;
}

static mstd_view
parse_descriptor (const char *start, const char *end, size_t *count)
{
    CHECK_NONNULL (start);
    CHECK_NONNULL (end);
    assert (start <= end);

    const char *ptr = start;
    while (ptr < end && is_loc_desc (*ptr))
        {
            ++ptr;
        }

    assert (ptr <= end);

    size_t desc_len = (size_t)(ptr - start);
    if (count != NULL)
        {
            *count = desc_len;
        }

    return mstd_view_new (char, start, desc_len);
}

static Coordinates
parse_coordinates (const char *start, const char *end, size_t *count)
{
    CHECK_NONNULL (start);
    CHECK_NONNULL (end);

    size_t coord_len = 0;

    assert (start + coord_len < end);

    size_t x_len = 0;
    int x = parse_int (start + coord_len, end, &x_len);
    CHECK_NEQ (0, x_len);
    coord_len += x_len;

    assert (start + coord_len < end);

#define SEPARATOR_COMMA ','
    CHECK_EQ (*(start + coord_len), SEPARATOR_COMMA);
#undef SEPARATOR_COMMA
    ++coord_len;

    assert (start + coord_len < end);

    size_t y_len = 0;
    int y = parse_int (start + coord_len, end, &y_len);
    CHECK_NEQ (0, y_len);
    coord_len += y_len;

    assert (start + coord_len <= end);

    if (count != NULL)
        {
            *count = coord_len;
        }

    return (Coordinates){ .x = x, .y = y };
}

static void
dump_location (Location loc)
{
    switch (loc.kind)
        {
        case LOCATION_EXACT:
            printf ("%.*s (%d) is at %d,%d\n", (int)loc.desc.count,
                    (const char *)loc.desc.data, loc.is_resolved, loc.coords.x,
                    loc.coords.y);
            break;
        case LOCATION_RELATIVE:
            printf ("%.*s (%d-%d,%d) is %d,%d from %.*s\n",
                    (int)loc.desc.count, (const char *)loc.desc.data,
                    loc.is_resolved, loc.coords.x, loc.coords.y,
                    loc.rel.offset.x, loc.rel.offset.y,
                    (int)loc.rel.desc.count, (const char *)loc.rel.desc.data);
            break;
        case LOCATION_BETWEEN:
            printf (
                "%.*s (%d-%d,%d) is between %.*s and %.*s\n",
                (int)loc.desc.count, (const char *)loc.desc.data,
                loc.is_resolved, loc.coords.x, loc.coords.y,
                (int)loc.mid.desc_l.count, (const char *)loc.mid.desc_l.data,
                (int)loc.mid.desc_r.count, (const char *)loc.mid.desc_r.data);
            break;
        default:
            CHECK_NONNULL (NULL);
        }
}

static mstd_arr (Location) parse_locations (mstd_view *lbuf, size_t lcount)
{
    mstd_arr (Location) locations = mstd_arr_new (Location, default_alloc ());
    CHECK_NONNULL (locations);

    for (size_t l = 0; l < lcount; ++l)
        {
            locations = mstd_arr_fit (locations, 1);
            CHECK_NONNULL (locations);

            mstd_view line = lbuf[l];

            const char *line_start = mstd_view_front (line);
            const char *line_end = line_start + mstd_view_len (line);
            const char *ptr = line_start;

            size_t desc_len = 0;
            mstd_view desc = parse_descriptor (ptr, line_end, &desc_len);
            CHECK_NEQ (desc_len, 0);
            ptr += desc_len;

            ptr = skip_space (ptr, line_end);

#define SEPARATOR_IS "is"
            for (size_t i = 0; i < ARR_LEN (SEPARATOR_IS) - 1; ++i)
                {
                    CHECK_EQ (*(ptr + i), SEPARATOR_IS[i]);
                }
            ptr += ARR_LEN (SEPARATOR_IS) - 1;
#undef SEPARATOR_IS

            ptr = skip_space (ptr, line_end);

#define SEPARATOR_AT "at"
            _Bool is_exact = 1;
            for (size_t i = 0; i < ARR_LEN (SEPARATOR_AT) - 1; ++i)
                {
                    if (*(ptr + i) != SEPARATOR_AT[i])
                        {
                            is_exact = 0;
                            break;
                        }
                }
            if (is_exact)
                {
                    ptr += ARR_LEN (SEPARATOR_AT) - 1;
                    ptr = skip_space (ptr, line_end);

                    size_t coord_len = 0;
                    Coordinates coords
                        = parse_coordinates (ptr, line_end, &coord_len);
                    CHECK_NEQ (0, coord_len);
                    ptr += coord_len;

                    Location loc = { .desc = desc,
                                     .kind = LOCATION_EXACT,
                                     .is_resolved = 1,
                                     .coords = coords };
                    mstd_arr_push (locations, loc);

                    continue;
                }
#undef SEPARATOR_AT

#define SEPARATOR_BETWEEN "between"
            _Bool is_between = 1;
            for (size_t i = 0; i < ARR_LEN (SEPARATOR_BETWEEN) - 1; ++i)
                {
                    if (*(ptr + i) != SEPARATOR_BETWEEN[i])
                        {
                            is_between = 0;
                            break;
                        }
                }
            if (is_between)
                {
                    ptr += ARR_LEN (SEPARATOR_BETWEEN) - 1;
                    ptr = skip_space (ptr, line_end);

                    size_t desc_l_len = 0;
                    mstd_view desc_l
                        = parse_descriptor (ptr, line_end, &desc_l_len);
                    CHECK_NEQ (desc_l_len, 0);
                    ptr += desc_l_len;

                    ptr = skip_space (ptr, line_end);

#define SEPARATOR_AND "and"
                    for (size_t i = 0; i < ARR_LEN (SEPARATOR_AND) - 1; ++i)
                        {
                            CHECK_EQ (*(ptr + i), SEPARATOR_AND[i]);
                        }
                    ptr += ARR_LEN (SEPARATOR_AND) - 1;
#undef SEPARATOR_END

                    ptr = skip_space (ptr, line_end);

                    size_t desc_r_len = 0;
                    mstd_view desc_r
                        = parse_descriptor (ptr, line_end, &desc_r_len);
                    CHECK_NEQ (desc_r_len, 0);
                    ptr += desc_r_len;

                    Location loc
                        = { .desc = desc,
                            .kind = LOCATION_BETWEEN,
                            .is_resolved = 0,
                            .mid = { .desc_l = desc_l, .desc_r = desc_r } };
                    mstd_arr_push (locations, loc);

                    continue;
                }
#undef SEPARATOR_BETWEEN

            size_t coords_rel_len = 0;
            Coordinates coords_rel
                = parse_coordinates (ptr, line_end, &coords_rel_len);
            CHECK_NEQ (0, coords_rel_len);
            ptr += coords_rel_len;

            ptr = skip_space (ptr, line_end);

#define SEPARATOR_FROM "from"
            for (size_t i = 0; i < ARR_LEN (SEPARATOR_FROM) - 1; ++i)
                {
                    CHECK_EQ (*(ptr + i), SEPARATOR_FROM[i]);
                }
            ptr += ARR_LEN (SEPARATOR_FROM) - 1;
#undef SEPARATOR_FROM

            ptr = skip_space (ptr, line_end);

            size_t desc_rel_len = 0;
            mstd_view desc_rel
                = parse_descriptor (ptr, line_end, &desc_rel_len);
            CHECK_NEQ (desc_rel_len, 0);
            ptr += desc_rel_len;

            Location loc
                = { .desc = desc,
                    .kind = LOCATION_RELATIVE,
                    .is_resolved = 0,
                    .rel = { .desc = desc_rel, .offset = coords_rel } };
            mstd_arr_push (locations, loc);
        }

    // To be able to quickly find needed location in the array
    mstd_algo_qsort (locations, locations + mstd_arr_len (locations),
                     sizeof (Location), location_cmp);

    return locations;
}

static Location *
get_first_recipe (Location *locations, size_t locations_count, mstd_view desc)
{
    Location mock = { .desc = desc };
    Location *first_recipe
        = mstd_algo_lower_bound (locations, locations + locations_count,
                                 sizeof (Location), location_cmp, &mock);
    CHECK_NONNULL (first_recipe);
    CHECK_NEQ (first_recipe, locations + locations_count);
    CHECK_EQ (
        0, strncmp (first_recipe->desc.data, mock.desc.data, mock.desc.count));
    return first_recipe;
}

static Location *
get_next_recipe (Location *locations, size_t locations_count, mstd_view desc)
{
    Location mock = { .desc = desc };
    Location *last_recipe
        = mstd_algo_upper_bound (locations, locations + locations_count,
                                 sizeof (Location), location_cmp, &mock);
    CHECK_NONNULL (last_recipe);
    CHECK_EQ (0, strncmp ((last_recipe - 1)->desc.data, mock.desc.data,
                          mock.desc.count));
    return last_recipe;
}

static mstd_view *
find_in_eval_stack (mstd_view *stack, size_t stack_len, mstd_view desc)
{
    for (size_t i = 0; i < stack_len; ++i)
        {
            mstd_view d = stack[i];
            if (!mstd_view_cmp (&desc, &d) && !mstd_view_cmp (&d, &desc))
                {
                    return stack + i;
                }
        }
    return NULL;
}

static Coordinates
solve (Location *locations, size_t locations_count, Location *expr)
{
    CHECK_NONNULL (locations);
    CHECK_NEQ (0, locations_count);
    CHECK_NONNULL (expr);

    Coordinates res = { 0 };

    mstd_arr (mstd_view) eval_stack = NULL;
    MSTD_MACRO_SCOPE (eval_stack = mstd_arr_new (mstd_view, default_alloc ()),
                      mstd_arr_delete (eval_stack))
    {
        CHECK_NONNULL (eval_stack);
        eval_stack = mstd_arr_fit (eval_stack, locations_count);
        CHECK_NONNULL (eval_stack);

        mstd_arr_push (eval_stack, expr->desc);

#define STACK_MAX_SIZE 10000
        while (mstd_arr_len (eval_stack) != 0)
            {
                if (mstd_arr_len (eval_stack) >= STACK_MAX_SIZE)
                    {
                        CHECK_NONNULL (NULL);
                    }
                mstd_view top = *(mstd_arr_back (eval_stack));
                Location *top_first
                    = get_first_recipe (locations, locations_count, top);
                Location *top_last
                    = get_next_recipe (locations, locations_count, top);

                _Bool is_resolved = 0;
                Coordinates coords = { 0 };
                for (Location *loc = top_first; loc < top_last; ++loc)
                    {
                        if (loc->is_resolved)
                            {
                                // DEBUG
                                if (is_resolved)
                                    {
                                        CHECK_EQ (coords.x, loc->coords.x);
                                        CHECK_EQ (coords.y, loc->coords.y);
                                    }
                                is_resolved = 1;
                                coords = loc->coords;
                            }
                    }
                if (is_resolved)
                    {
                        for (Location *loc = top_first; loc < top_last; ++loc)
                            {

                                loc->is_resolved = 1;
                                loc->coords = coords;
                            }
                        mstd_arr_pop (eval_stack);
                        continue;
                    }

                for (Location *loc = top_first; loc < top_last; ++loc)
                    {
                        _Bool pushed_to_stack_or_resolved = 0;
                        switch (loc->kind)
                            {
                            case LOCATION_RELATIVE:
                                {
                                    if (NULL
                                        != find_in_eval_stack (
                                            eval_stack,
                                            mstd_arr_len (eval_stack),
                                            loc->rel.desc))
                                        {
                                            break;
                                        }
                                    Location *rel = get_first_recipe (
                                        locations, locations_count,
                                        loc->rel.desc);
                                    if (!rel->is_resolved)
                                        {
                                            eval_stack
                                                = mstd_arr_fit (eval_stack, 1);
                                            mstd_arr_push (eval_stack,
                                                           loc->rel.desc);
                                            pushed_to_stack_or_resolved = 1;
                                            break;
                                        }
                                    loc->is_resolved = 1;
                                    loc->coords.x
                                        = rel->coords.x + loc->rel.offset.x;
                                    loc->coords.y
                                        = rel->coords.y + loc->rel.offset.y;
                                    pushed_to_stack_or_resolved = 1;
                                };
                                break;
                            case LOCATION_BETWEEN:
                                {
                                    if (NULL
                                        != find_in_eval_stack (
                                            eval_stack,
                                            mstd_arr_len (eval_stack),
                                            loc->mid.desc_r))
                                        {
                                            break;
                                        }

                                    Location *r = get_first_recipe (
                                        locations, locations_count,
                                        loc->mid.desc_r);
                                    if (!r->is_resolved)
                                        {
                                            eval_stack
                                                = mstd_arr_fit (eval_stack, 1);
                                            mstd_arr_push (eval_stack,
                                                           loc->mid.desc_r);
                                            pushed_to_stack_or_resolved = 1;
                                            break;
                                        }

                                    Location *l = get_first_recipe (
                                        locations, locations_count,
                                        loc->mid.desc_l);
                                    if (!l->is_resolved)
                                        {
                                            eval_stack
                                                = mstd_arr_fit (eval_stack, 1);
                                            mstd_arr_push (eval_stack,
                                                           loc->mid.desc_l);
                                            pushed_to_stack_or_resolved = 1;
                                            break;
                                        }

                                    loc->is_resolved = 1;
                                    loc->coords.x
                                        = (l->coords.x + r->coords.x) / 2;
                                    loc->coords.y
                                        = (l->coords.y + r->coords.y) / 2;
                                };
                                break;
                            default:
                                CHECK_NONNULL (NULL);
                            }
                        if (pushed_to_stack_or_resolved)
                            {
                                break;
                            }
                    }
            }
#undef STACK_MAX_SIZE

        res = expr->coords;
    }

    return res;
}

static Coordinates
part_1 (mstd_view *lbuf, size_t lcount)
{
    CHECK_NONNULL (lbuf);
    CHECK_NEQ (0, lcount);

    Coordinates res = { 0 };

    mstd_arr (Location) locations = NULL;
    MSTD_MACRO_SCOPE (locations = parse_locations (lbuf, lcount),
                      mstd_arr_delete (locations))
    {
        CHECK_NONNULL (locations);

        const size_t locations_count = mstd_arr_len (locations);

#define DESC_SHOVEL "SHOVEL"
        Location shovel_mock = { .desc = { .count = ARR_LEN (DESC_SHOVEL) - 1,
                                           .data = DESC_SHOVEL,
                                           .elem_size = sizeof (char) } };
#undef DESC_SHOVEL

        Location *shovel = mstd_algo_lower_bound (
            locations, locations + locations_count, sizeof (Location),
            location_cmp, &shovel_mock);

        CHECK_NONNULL (shovel);
        CHECK_NEQ (shovel, locations + locations_count);
        CHECK_EQ (0, strncmp (shovel->desc.data, shovel_mock.desc.data,
                              shovel_mock.desc.count));

        res = solve (locations, locations_count, shovel);
    }

    return res;
}

static Coordinates
part_2 (mstd_view *lbuf, size_t lcount)
{

    CHECK_NONNULL (lbuf);
    CHECK_NEQ (0, lcount);

    Coordinates res = { 0 };

    mstd_arr (Location) locations = NULL;
    MSTD_MACRO_SCOPE (locations = parse_locations (lbuf, lcount),
                      mstd_arr_delete (locations))
    {
        CHECK_NONNULL (locations);

        const size_t locations_count = mstd_arr_len (locations);

#define DESC_BARREL "X"
        Location barrel_mock = { .desc = { .count = ARR_LEN (DESC_BARREL) - 1,
                                           .data = DESC_BARREL,
                                           .elem_size = sizeof (char) } };
#undef DESC_BARREL

        Location *barrel = mstd_algo_lower_bound (
            locations, locations + locations_count, sizeof (Location),
            location_cmp, &barrel_mock);

        CHECK_NONNULL (barrel);
        CHECK_NEQ (barrel, locations + locations_count);
        CHECK_EQ (0, strncmp (barrel->desc.data, barrel_mock.desc.data,
                              barrel_mock.desc.count));

        res = solve (locations, locations_count, barrel);
    }

    return res;
}

static void
test_part_1 (const char fname_in[], const char fname_out[])
{
    Coordinates actual;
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

    Coordinates expected;
    mstd_arr (int) expected_buf = NULL;
    MSTD_MACRO_SCOPE (expected_buf = read_int_buffer (fname_out),
                      mstd_arr_delete (expected_buf))
    {
        MSTD_TEST_ASSERT_EQ (2, mstd_arr_len (expected_buf));
        expected = (Coordinates){ .x = expected_buf[0], .y = expected_buf[1] };
    }

    MSTD_TEST_ASSERT_EQ (actual.x, expected.x);
    MSTD_TEST_ASSERT_EQ (actual.y, expected.y);
}

MSTD_TEST (part_1_input_1, simple_pretest, simple_posttest)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "2026/7/test/part_1/in1.txt";
    const char fname_out[] = "2026/7/test/part_1/out1.txt";

    MSTD_MACRO_UNUSED_VAR (fname_in);
    MSTD_MACRO_UNUSED_VAR (fname_out);

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST_SUITE (day7, simple_presuite, simple_postsuite, part_1_input_1);

int
main (void)
{
    (void)(dump_location);

    SimpleEnv env = { 0 };
    if (0 != mstd_test_suite_run (day7, &env, MSTD_TEST_PARAMS_NONE))
        {
            return EXIT_FAILURE;
        }

    const char fname_in[] = "2026/7/input/in.txt";

    MSTD_MACRO_UNUSED_VAR (fname_in);

    Coordinates res_part_1;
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

    printf ("%d,%d\n", res_part_1.x, res_part_1.y);

    CHECK_EQ (19379, res_part_1.x);
    CHECK_EQ (10762, res_part_1.y);

    printf ("#================================#\n");
    printf ("# DAY 7 PART 2 **IS NOT SOLVED** #\n");
    printf ("#================================#\n");
    MSTD_MACRO_UNUSED_VAR (part_2);

    // Coordinates res_part_2;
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
    //         res_part_2 = part_2 (lbuf, mstd_arr_len (lbuf));
    //     }
    // }
    // printf ("%d,%d\n", res_part_2.x, res_part_2.y);
    // CHECK_EQ (FIXME:, res_part_2.x);
    // CHECK_EQ (FIXME:, res_part_2.y);
}
