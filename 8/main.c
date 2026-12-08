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

struct Input
{
    mstd_view seed;
    int pass_start;
    int pass_len;
};
typedef struct Input Input;

Input
parse_input (mstd_view *lbuf, size_t lcount)
{
    CHECK_NONNULL (lbuf);
    CHECK_EQ (3, lcount);

    Input res = { 0 };

    mstd_view seed_line = lbuf[0];

    const char *start = seed_line.data;
    const char *end = seed_line.data + seed_line.count * seed_line.elem_size;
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
    while (!isspace (*ptr))
        {
            ++ptr;
        }
    assert (ptr <= end);
    res.seed = mstd_view_new (char, seed_start, ptr - seed_start);

    mstd_view pass_start_line = lbuf[1];

    start = pass_start_line.data;
    end = pass_start_line.data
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

    res.pass_start = pass_start;

    mstd_view pass_len_line = lbuf[2];

    start = pass_len_line.data;
    end = pass_len_line.data + pass_len_line.count * pass_len_line.elem_size;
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

    res.pass_len = pass_len;

    return res;
}

int
part_1 (void)
{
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
    MSTD_MACRO_UNUSED_VAR (fname_in);
    MSTD_MACRO_UNUSED_VAR (fname_out);
    int actual = part_1 ();

    int expected = 0;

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

    const char fname_in[] = "8/test/part_1/in1.txt";
    const char fname_out[] = "8/test/part_1/out1.txt";

    MSTD_MACRO_UNUSED_VAR (fname_in);
    MSTD_MACRO_UNUSED_VAR (fname_out);

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_2_input_1)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "8/test/part_2/in1.txt";
    const char fname_out[] = "8/test/part_2/out1.txt";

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

    const char fname_in[] = "8/input/in.txt";

    MSTD_MACRO_UNUSED_VAR (fname_in);

    int res_part_1;
    int res_part_2;

    res_part_1 = part_1 ();
    res_part_2 = part_2 ();

    // CHECK_EQ (FIXME:, res_part_1);
    // CHECK_EQ (FIXME:, res_part_2);

    printf ("%d\n", res_part_1);
    printf ("%d\n", res_part_2);
}
