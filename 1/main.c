#include <assert.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

#define AOC_2026_UTIL_CUSTOM_ALLOCATORS_IMPL
#include "util/custom_allocators.h"

#include "mstd/include/mstd_macro.h"

#define MSTD_ALGO_IMPL
#include "mstd/include/mstd_algo.h"

#define MSTD_ARR_IMPL
#include "mstd/include/mstd_arr.h"

#define N_MOST_COMMON 3

#define CHECK_EQ(l, r) assert ((l) == (r))
#define CHECK_NEQ(l, r) assert ((l) != (r))
#define CHECK_NONNULL(v) CHECK_NEQ (NULL, (v))

static int
ID_cmp (const void *l, const void *r)
{

    return *(int *)l < *(int *)r;
}

// Mutating
static int
solution_1 (int *begin, size_t count)
{
    if (count < N_MOST_COMMON)
        {
            return 0;
        }

    size_t idx_min = 0;
    int values[N_MOST_COMMON] = { 0 };
    size_t counts[N_MOST_COMMON] = { 0 };

    void *end = begin + count;

    mstd_algo_qsort (begin, end, sizeof (int), ID_cmp);

    while (begin != end)
        {
            int needle = *begin;
            size_t needle_count = 0;
            int *iter = NULL;
            for (iter = begin; (!ID_cmp (iter, begin) && !ID_cmp (begin, iter))
                               && iter != end;
                 (++needle_count, ++iter))
                {
                }

            if (needle_count > counts[idx_min])
                {
                    values[idx_min] = needle;
                    counts[idx_min] = needle_count;
                    for (size_t i = 0; i < N_MOST_COMMON; ++i)
                        {
                            if (counts[i] < counts[idx_min])
                                {
                                    idx_min = i;
                                }
                        }
                }

            begin = iter;
        }

    int result = values[0];
    for (size_t i = 1; i < N_MOST_COMMON; ++i)
        {
            result *= values[i];
        }

    return result;
}

static int *
parse_input (const char *fname)
{
    CHECK_NONNULL (fname);
    FILE *ifile = fopen (fname, "r");
    CHECK_NONNULL (ifile);

    CHECK_NEQ (-1, fseek (ifile, 0L, SEEK_SET));
    CHECK_NEQ (-1, fseek (ifile, 0L, SEEK_END));
    long fsize = ftell (ifile);
    assert (fsize > 0);
    CHECK_NEQ (-1, fseek (ifile, 0L, SEEK_SET));

    char *buffer = (char *)malloc (fsize * sizeof (char));
    CHECK_NONNULL (buffer);

    size_t count = fread (buffer, sizeof (char), fsize, ifile);
    CHECK_EQ (fsize, count);

    int is_composing_number = 0;
    int cur_power = 0;
    int cur_number = 0;
    int *ids = mstd_arr_new (int, get_malloc_allocator ());
    for (char *ptr = buffer + fsize - 1; ptr >= buffer; ptr--)
        {
            char c = *ptr;
            if (isspace (c))
                {
                    if (is_composing_number)
                        {
                            ids = mstd_arr_fit_at_least (ids, 1);
                            mstd_arr_push (ids, cur_number);
                        }
                    is_composing_number = 0;
                    cur_number = 0;
                    cur_power = 0;
                    continue;
                }
            assert (isdigit (c));
            is_composing_number = 1;
            int digit = c - '0';
            int multiplier = 1;
            for (int i = 0; i < cur_power; ++i)
                {
                    multiplier *= 10;
                }
            cur_number += digit * multiplier;
            ++cur_power;
        }
    if (is_composing_number)
        {
            ids = mstd_arr_fit_at_least (ids, 1);
            mstd_arr_push (ids, cur_number);
        }
    return ids;
}

int
main (void)
{
    const char *input_fname = "/home/kostr2010/aoc-2026/1/input/in.txt";
    const char *test_fname = "/home/kostr2010/aoc-2026/1/test/in.txt";
    const char *test_expected_fname
        = "/home/kostr2010/aoc-2026/1/test/out.txt";

    int expected;

    int *input = NULL;
    MSTD_MACRO_SCOPE (input = parse_input (test_expected_fname),
                      mstd_arr_delete (input))
    {
        CHECK_NONNULL (input);
        size_t id_count = mstd_arr_len (input);
        CHECK_EQ (1, id_count);
        expected = input[0];
    }

    // Test solution 1
    MSTD_MACRO_SCOPE (input = parse_input (test_fname),
                      mstd_arr_delete (input))
    {
        CHECK_NONNULL (input);
        size_t id_count = mstd_arr_len (input);
        int result = solution_1 (input, id_count);
        CHECK_EQ (result, expected);
    }

    // Run solution 1
    MSTD_MACRO_SCOPE (input = parse_input (input_fname),
                      mstd_arr_delete (input))
    {
        CHECK_NONNULL (input);
        size_t id_count = mstd_arr_len (input);
        int result = solution_1 (input, id_count);
        printf ("%d\n", result);
    }

    return EXIT_SUCCESS;
}
