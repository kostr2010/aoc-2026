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

// More or less OK solution

struct Input
{
    mstd_view seed;
    uint64_t pass_start;
    uint64_t pass_len;
};
typedef struct Input Input;

static Input
parse_input (mstd_view *lbuf, size_t lcount)
{
    CHECK_NONNULL (lbuf);
    CHECK_EQ (3, lcount);

    Input res = { 0 };

    mstd_view seed_line = lbuf[0];

    const char *start = (const char *)seed_line.data;
    const char *end
        = (const char *)seed_line.data + seed_line.count * seed_line.elem_size;
    const char *ptr = start;

#define SEED_PREFIX "Seed: "
    for (size_t i = 0; i < ARR_LEN (SEED_PREFIX) - 1; ++i)
        {
            CHECK_EQ (*(ptr + i), SEED_PREFIX[i]);
        }
    ptr += ARR_LEN (SEED_PREFIX) - 1;
#undef SEED_PREFIX

    assert (ptr < end);

    const char *seed_start = ptr;
    while (ptr < end && !isspace (*ptr))
        {
            ++ptr;
        }
    assert (ptr <= end);
    res.seed = mstd_view_new (char, seed_start, (size_t)(ptr - seed_start));

    mstd_view pass_start_line = lbuf[1];

    start = (const char *)pass_start_line.data;
    end = (const char *)pass_start_line.data
          + pass_start_line.count * pass_start_line.elem_size;
    ptr = start;

#define PASS_START_PREFIX "Password start: "
    for (size_t i = 0; i < ARR_LEN (PASS_START_PREFIX) - 1; ++i)
        {
            CHECK_EQ (*(ptr + i), PASS_START_PREFIX[i]);
        }
    ptr += ARR_LEN (PASS_START_PREFIX) - 1;
#undef PASS_START_PREFIX

    assert (ptr < end);

    size_t pass_start_len = 0;
    int pass_start = parse_int (ptr, end, &pass_start_len);
    CHECK_NEQ (0, pass_start_len);

    assert (pass_start > 0);
    res.pass_start = (uint64_t)pass_start;

    mstd_view pass_len_line = lbuf[2];

    start = (const char *)pass_len_line.data;
    end = (const char *)pass_len_line.data
          + pass_len_line.count * pass_len_line.elem_size;
    ptr = start;

#define PASS_LEN_PREFIX "Password length: "
    for (size_t i = 0; i < ARR_LEN (PASS_LEN_PREFIX) - 1; ++i)
        {
            CHECK_EQ (*(ptr + i), PASS_LEN_PREFIX[i]);
        }
    ptr += ARR_LEN (PASS_LEN_PREFIX) - 1;
#undef PASS_LEN_PREFIX

    assert (ptr < end);

    size_t pass_len_len = 0;
    int pass_len = parse_int (ptr, end, &pass_len_len);
    CHECK_NEQ (0, pass_len_len);

    assert (pass_len > 0);
    res.pass_len = (uint64_t)pass_len;

    return res;
}

static uint64_t
seq_last (mstd_view seed, uint64_t step)
{
    uint64_t sum_of_step_len = step * (1 + step) / 2;
    return mstd_view_len (seed) + sum_of_step_len;
}

static uint64_t
isqrt (uint64_t n)
{
    uint64_t lo = 0;
    // approx sqrt(UINT64_MAX)
    uint64_t hi = UINT64_MAX >> (sizeof (uint64_t) * 8 / 2);

    while (lo < hi)
        {
            uint64_t mid = lo + (hi - lo + 1) / 2;

            if (mid * mid <= n)
                lo = mid;
            else
                hi = mid - 1;
        }
    return lo;
}

static uint64_t
seq_num_to_step (mstd_view seed, uint64_t idx)
{
    uint64_t seed_len = mstd_view_len (seed);
    if (idx <= seed_len)
        {
            return idx;
        }
    // since mstd_view_len (seed) + k(k+1)/2 need to be >= idx
    uint64_t step = isqrt (2 * (idx - seed_len));

    while (seq_last (seed, step) < idx)
        {
            ++step;
        }

    return step;
}

static char
seq (mstd_view seed, uint64_t num)
{
    const size_t seed_len = mstd_view_len (seed);

    uint64_t idx = num;
    while (idx > seed_len)
        {
            uint64_t step = seq_num_to_step (seed, idx);
            uint64_t step_seq_last = seq_last (seed, step);
            idx = step + step_seq_last - idx;
        }

    return *(const char *)mstd_view_at (seed, idx - 1);
}

static mstd_arr (char) solve (Input in)
{
    mstd_arr (char) res = mstd_arr_new (char, default_alloc ());
    CHECK_NONNULL (res);
    res = mstd_arr_fit (res, in.pass_len);
    CHECK_NONNULL (res);

    for (uint64_t i = in.pass_start; i < in.pass_start + in.pass_len; ++i)
        {
            mstd_arr_push (res, seq (in.seed, i));
        }

    return res;
}

static mstd_arr (char) part_1 (mstd_view *lbuf, size_t lcount)
{
    Input in = parse_input (lbuf, lcount);

    return solve (in);
}

static mstd_arr (char) part_2 (mstd_view *lbuf, size_t lcount)
{
    Input in = parse_input (lbuf, lcount);

    in.pass_start += 100000000000000;

    return solve (in);
}

static void
test_part_1 (const char fname_in[], const char fname_out[])
{
    mstd_arr (char) actual = NULL;
    MSTD_MACRO_SCOPE_FIN_ONLY (mstd_arr_delete (actual))
    {
        mstd_arr (char) chbuf = NULL;
        MSTD_MACRO_SCOPE (chbuf = read_char_buffer (fname_in),
                          mstd_arr_delete (chbuf))
        {
            CHECK_NONNULL (chbuf);
            mstd_arr (mstd_view) lbuf = NULL;
            MSTD_MACRO_SCOPE (lbuf
                              = to_lines_buffer (chbuf, mstd_arr_len (chbuf)),
                              mstd_arr_delete (lbuf))
            {
                CHECK_NONNULL (lbuf);
                actual = part_1 (lbuf, mstd_arr_len (lbuf));
            }
        }
        CHECK_NONNULL (actual);

        mstd_arr (char) expected = NULL;
        MSTD_MACRO_SCOPE (expected
                          = read_char_buffer_with_skip (fname_out, '\n'),
                          mstd_arr_delete (expected))
        {
            CHECK_NONNULL (expected);

            MSTD_TEST_ASSERT_EQ (mstd_arr_len (actual),
                                 mstd_arr_len (expected));
            MSTD_TEST_ASSERT_EQ (
                0, strncmp (actual, expected, mstd_arr_len (actual)));
        }
    }
}

static void
test_part_2 (const char fname_in[], const char fname_out[])
{
    mstd_arr (char) actual = NULL;
    MSTD_MACRO_SCOPE_FIN_ONLY (mstd_arr_delete (actual))
    {
        mstd_arr (char) chbuf = NULL;
        MSTD_MACRO_SCOPE (chbuf = read_char_buffer (fname_in),
                          mstd_arr_delete (chbuf))
        {
            CHECK_NONNULL (chbuf);
            mstd_arr (mstd_view) lbuf = NULL;
            MSTD_MACRO_SCOPE (lbuf
                              = to_lines_buffer (chbuf, mstd_arr_len (chbuf)),
                              mstd_arr_delete (lbuf))
            {
                CHECK_NONNULL (lbuf);
                actual = part_2 (lbuf, mstd_arr_len (lbuf));
            }
        }
        CHECK_NONNULL (actual);

        mstd_arr (char) expected = NULL;
        MSTD_MACRO_SCOPE (expected
                          = read_char_buffer_with_skip (fname_out, '\n'),
                          mstd_arr_delete (expected))
        {
            CHECK_NONNULL (expected);

            MSTD_TEST_ASSERT_EQ (mstd_arr_len (actual),
                                 mstd_arr_len (expected));
            MSTD_TEST_ASSERT_EQ (
                0, strncmp (actual, expected, mstd_arr_len (actual)));
        }
    }
}

MSTD_TEST (part_1_input_1, simple_pretest, simple_posttest)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "2026/8/test/part_1/in1.txt";
    const char fname_out[] = "2026/8/test/part_1/out1.txt";

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_2_input_1, simple_pretest, simple_posttest)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "2026/8/test/part_2/in1.txt";
    const char fname_out[] = "2026/8/test/part_2/out1.txt";

    test_part_2 (fname_in, fname_out);
}

MSTD_TEST_SUITE (day8, simple_presuite, simple_postsuite, part_1_input_1,
                 part_2_input_1);

int
main (void)
{
    SimpleEnv env = { 0 };
    if (0 != mstd_test_suite_run (day8, &env, MSTD_TEST_PARAMS_NONE))
        {
            return EXIT_FAILURE;
        }

    const char fname_in[] = "2026/8/input/in.txt";

    mstd_arr (char) res_part_1 = NULL;
    MSTD_MACRO_SCOPE_FIN_ONLY (mstd_arr_delete (res_part_1))
    {
        mstd_arr (char) chbuf = NULL;
        MSTD_MACRO_SCOPE (chbuf = read_char_buffer (fname_in),
                          mstd_arr_delete (chbuf))
        {
            CHECK_NONNULL (chbuf);
            mstd_arr (mstd_view) lbuf = NULL;
            MSTD_MACRO_SCOPE (lbuf
                              = to_lines_buffer (chbuf, mstd_arr_len (chbuf)),
                              mstd_arr_delete (lbuf))
            {
                CHECK_NONNULL (lbuf);
                res_part_1 = part_1 (lbuf, mstd_arr_len (lbuf));
            }
        }

        CHECK_NONNULL (res_part_1);
#define PART_1_EXPECTED "sdpbwhcbpghcssbw"
        MSTD_TEST_ASSERT_EQ (ARR_LEN (PART_1_EXPECTED) - 1,
                             mstd_arr_len (res_part_1));
        CHECK_EQ (0, strncmp (PART_1_EXPECTED, res_part_1,
                              mstd_arr_len (res_part_1)));
#undef PART_1_EXPECTED

        printf ("%.*s\n", (int)mstd_arr_len (res_part_1), res_part_1);
    }

    mstd_arr (char) res_part_2 = NULL;
    MSTD_MACRO_SCOPE_FIN_ONLY (mstd_arr_delete (res_part_2))
    {
        mstd_arr (char) chbuf = NULL;
        MSTD_MACRO_SCOPE (chbuf = read_char_buffer (fname_in),
                          mstd_arr_delete (chbuf))
        {
            CHECK_NONNULL (chbuf);
            mstd_arr (mstd_view) lbuf = NULL;
            MSTD_MACRO_SCOPE (lbuf
                              = to_lines_buffer (chbuf, mstd_arr_len (chbuf)),
                              mstd_arr_delete (lbuf))
            {
                CHECK_NONNULL (lbuf);
                res_part_2 = part_2 (lbuf, mstd_arr_len (lbuf));
            }
        }

        CHECK_NONNULL (res_part_2);
#define PART_2_EXPECTED "dppcsdpghwbsdpgc"
        MSTD_TEST_ASSERT_EQ (ARR_LEN (PART_2_EXPECTED) - 1,
                             mstd_arr_len (res_part_2));
        CHECK_EQ (0, strncmp (PART_2_EXPECTED, res_part_2,
                              mstd_arr_len (res_part_2)));
#undef PART_2_EXPECTED

        printf ("%.*s\n", (int)mstd_arr_len (res_part_2), res_part_2);
    }
}
