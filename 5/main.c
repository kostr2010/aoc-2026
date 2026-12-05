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
    MAX_BUTTON_PRESS_COUNT = 3,
};

enum CmdKind
{
    CMD_APPEND,
    CMD_DIV = '/',
    CMD_MUL = '*',
    CMD_OCT = 'o',
    CMD_BKSP = 'b',
    CMD_REPL = '-',
};
typedef enum CmdKind CmdKind;

struct SingleInput
{
    unsigned a;
};
typedef struct SingleInput SingleInput;

struct DoubleInput
{
    unsigned a;
    unsigned b;
};
typedef struct DoubleInput DoubleInput;

struct Cmd
{
    CmdKind kind;
    union
    {
        SingleInput si;
        DoubleInput di;
    };
};
typedef struct Cmd Cmd;

#define RET_RES_OR_ACC(res, acc) return res > 9999 ? acc : res

unsigned
cmd_append (unsigned acc, Cmd cmd)
{
    CHECK_EQ (cmd.kind, CMD_APPEND);
    unsigned res = acc * 10 + cmd.si.a;
    // printf ("%d[%d]=%d\n", acc, cmd.si.a, res);
    RET_RES_OR_ACC (res, acc);
}

unsigned
cmd_mul (unsigned acc, Cmd cmd)
{
    CHECK_EQ (cmd.kind, CMD_MUL);
    unsigned res = acc * cmd.si.a;
    // printf ("%d[*%d]=%d\n", acc, cmd.si.a, res);
    RET_RES_OR_ACC (res, acc);
}

unsigned
cmd_div (unsigned acc, Cmd cmd)
{
    CHECK_EQ (cmd.kind, CMD_DIV);
    unsigned res = acc / cmd.si.a;
    // printf ("%d[/%d]=%d\n", acc, cmd.si.a, res);
    RET_RES_OR_ACC (res, acc);
}

unsigned
cmd_replace (unsigned acc, Cmd cmd)
{
    CHECK_EQ (cmd.kind, CMD_REPL);
    if (acc == 0)
        {
            // printf ("%d[%d->%d]=%d\n", acc, cmd.di.a, cmd.di.b, cmd.di.b);
            return cmd.di.b;
        }
    unsigned res = 0;
    for (unsigned n = acc, pow = 1; n > 0; (pow *= 10, n = acc / pow))
        {
            unsigned digit = n % 10;
            _Bool should_replace = digit == cmd.di.a;
            res += pow * (should_replace * cmd.di.b + !should_replace * digit);
        }
    // printf ("%d[%d->%d]=%d\n", acc, cmd.di.a, cmd.di.b, res);
    RET_RES_OR_ACC (res, acc);
}

unsigned
cmd_oct (unsigned acc, Cmd cmd)
{
#define LOG8_2 (3)
#define OCTAL_BIT_MASK ((1 << LOG8_2) - 1)

    CHECK_EQ (cmd.kind, CMD_OCT);
    unsigned res = 0;
    unsigned shift = LOG8_2;
    unsigned pow = 1;
    // printf ("%d[oct]=", acc);
    while (acc > 0)
        {
            res += (acc & OCTAL_BIT_MASK) * pow;
            acc >>= shift;
            pow *= 10;
        }
    // printf ("%d\n", res);
    RET_RES_OR_ACC (res, acc);

#undef OCTAL_BIT_MASK
#undef LOG8_2
}

unsigned
cmd_bksp (unsigned acc, Cmd cmd)
{
    CHECK_EQ (cmd.kind, CMD_BKSP);
    unsigned res = acc / 10;
    // printf ("%d[bksp]=%d\n", acc, res);
    RET_RES_OR_ACC (res, acc);
}

unsigned
execute_cmd (Cmd cmd, unsigned acc)
{
    switch (cmd.kind)
        {
        case CMD_APPEND:
            return cmd_append (acc, cmd);
        case CMD_DIV:
            return cmd_div (acc, cmd);
        case CMD_MUL:
            return cmd_mul (acc, cmd);
        case CMD_OCT:
            return cmd_oct (acc, cmd);
        case CMD_BKSP:
            return cmd_bksp (acc, cmd);
        case CMD_REPL:
            return cmd_replace (acc, cmd);
        default:
            CHECK_NONNULL (NULL);
        }
}

Cmd
parse_cmd (const char *start, const char *end, size_t *count)
{
#define DELIM_CMD_START '['
#define DELIM_CMD_END ']'

    CHECK_NONNULL (start);
    CHECK_NONNULL (end);
    CHECK_NONNULL (count);

    size_t len = 0;
    Cmd cmd;

    assert (start + len < end);
    CHECK_EQ (start[len++], DELIM_CMD_START);
    assert (start + len < end);

    switch (start[len])
        {
        case CMD_DIV:
            {
                ++len;
                assert (start + len < end);
                size_t num_len = 0;
                unsigned a = parse_unsigned (start + len, end, &num_len);
                len += num_len;
                cmd = (Cmd){ .kind = CMD_DIV, .si = (SingleInput){ .a = a } };
            };
            break;
        case CMD_MUL:
            {
                ++len;
                assert (start + len < end);
                size_t num_len = 0;
                unsigned a = parse_unsigned (start + len, end, &num_len);
                len += num_len;
                cmd = (Cmd){ .kind = CMD_MUL, .si = (SingleInput){ .a = a } };
            };
            break;
        case CMD_OCT:
            {
                len += ARR_LEN ("oct") - 1;
                cmd = (Cmd){ .kind = CMD_OCT };
            };
            break;
        case CMD_BKSP:
            {
                len += ARR_LEN ("bksp") - 1;
                cmd = (Cmd){ .kind = CMD_BKSP };
            };
            break;
        default:
            {
                size_t num_len = 0;
                unsigned a = parse_unsigned (start + len, end, &num_len);
                len += num_len;
                assert (start + len < end);
                if (start[len] == CMD_REPL)
                    {
                        len += ARR_LEN ("->") - 1;
                        assert (start + len < end);
                        unsigned b
                            = parse_unsigned (start + len, end, &num_len);
                        len += num_len;

                        cmd = (Cmd){ .kind = CMD_REPL,
                                     .di = (DoubleInput){ .a = a, .b = b } };
                    }
                else
                    {
                        cmd = (Cmd){ .kind = CMD_APPEND,
                                     .si = (SingleInput){ .a = a } };
                    }
            }
        }

    assert (start + len < end);
    CHECK_EQ (start[len++], DELIM_CMD_END);
    assert (start + len <= end);

    *count = len;

    return cmd;

#undef DELIM_CMD_START
#undef DELIM_CMD_END
}

mstd_arr (Cmd) parse_buttons (const char *chbuf, size_t count)
{
    const char *end = chbuf + count;
    // trim endline to leave only the command sequence
    while (chbuf < end && isspace (*(end - 1)))
        {
            --end;
        }
    mstd_arr (Cmd) buttons = mstd_arr_new (Cmd, stdlib_alloc ());
    CHECK_NONNULL (buttons);
    const char *i = chbuf;
    while (i < end)
        {
            buttons = mstd_arr_fit (buttons, 1);
            CHECK_NONNULL (buttons);
            size_t cmd_len = 0;
            mstd_arr_push (buttons, parse_cmd (i, end, &cmd_len));
            i += cmd_len;
        }
    return buttons;
}

int
unsigned_cmp (const void *l, const void *r)
{
    return *(const unsigned *)l < *(const unsigned *)r;
}

// still no hash set, so we settle for the linear search for current step and
// nlogn for all previous steps :(
unsigned
solution (const char *chbuf, size_t count, size_t max_steps)
{
    // poor-man's tree impl
    // sorted arrays of results for each step
    mstd_arr (mstd_arr (unsigned)) results
        = mstd_arr_new (mstd_arr (unsigned), stdlib_alloc ());

    // Init the first step
    results = mstd_arr_fit (results, 1);
    CHECK_NONNULL (results);
    mstd_arr_push (results, mstd_arr_new (unsigned, stdlib_alloc ()));
    CHECK_NONNULL (results[0]);
    results[0] = mstd_arr_fit (results[0], 1);
    mstd_arr_push (results[0], 0);

    unsigned ans = 0;
    mstd_arr (Cmd) buttons = NULL;
    MSTD_MACRO_SCOPE (buttons = parse_buttons (chbuf, count),
                      mstd_arr_delete (buttons))
    {
        CHECK_NONNULL (buttons);
        size_t button_count = mstd_arr_len (buttons);
        for (size_t button_press = 1; button_press < 1 + max_steps;
             ++button_press)
            {
                mstd_arr (unsigned) results_cur
                    = mstd_arr_new (unsigned, stdlib_alloc ());
                CHECK_NONNULL (results_cur);
                mstd_arr (unsigned) results_prev = results[button_press - 1];
                CHECK_NONNULL (results_prev);
                size_t results_prev_count = mstd_arr_len (results_prev);
                for (size_t res_idx = 0; res_idx < results_prev_count;
                     ++res_idx)
                    {
                        unsigned acc = results_prev[res_idx];

                        for (size_t button_idx = 0; button_idx < button_count;
                             ++button_idx)
                            {
                                unsigned result
                                    = execute_cmd (buttons[button_idx], acc);
                                _Bool found = 0;
                                for (size_t i = 0; i < button_press; ++i)
                                    {
                                        mstd_arr (unsigned) bp_i = results[i];
                                        unsigned *bp_i_end
                                            = bp_i + mstd_arr_len (bp_i);
                                        unsigned *lb = mstd_algo_lower_bound (
                                            bp_i, bp_i_end, sizeof (unsigned),
                                            unsigned_cmp, &result);
                                        if (lb != bp_i_end && *lb == result)
                                            {
                                                found = 1;
                                                break;
                                            }
                                    }
                                if (found)
                                    {
                                        continue;
                                    }
                                for (size_t i = 0;
                                     i < mstd_arr_len (results_cur); ++i)
                                    {
                                        if (results_cur[i] == result)
                                            {
                                                found = 1;
                                                break;
                                            }
                                    }
                                if (found)
                                    {
                                        continue;
                                    }
                                results_cur = mstd_arr_fit (results_cur, 1);
                                CHECK_NONNULL (results_cur);
                                mstd_arr_push (results_cur, result);
                                ans += result;
                            }
                    }
                if (mstd_arr_len (results_cur) == 0)
                    {
                        break;
                    }
                mstd_algo_qsort (results_cur,
                                 results_cur + mstd_arr_len (results_cur),
                                 sizeof (unsigned), unsigned_cmp);
                results = mstd_arr_fit (results, 1);
                mstd_arr_push (results, results_cur);
                CHECK_NONNULL (results[button_press]);
            }
    }

    for (size_t i = 0; i < mstd_arr_len (results); ++i)
        {
            mstd_arr_delete (results[i]);
        }
    mstd_arr_delete (results);

    return ans;
}

unsigned
part_1 (const char *chbuf, size_t count)
{
    return solution (chbuf, count, MAX_BUTTON_PRESS_COUNT);
}

unsigned
part_2 (const char *chbuf, size_t count)
{
    return solution (chbuf, count, UINT_MAX);
}

static void
test_part_1 (const char fname_in[], const char fname_out[])
{
    unsigned actual;
    mstd_arr (char) chbuf = NULL;
    MSTD_MACRO_SCOPE (chbuf = read_char_buffer_with_skip (fname_in, ' '),
                      mstd_arr_delete (chbuf))
    {
        CHECK_NONNULL (chbuf);
        actual = part_1 (chbuf, mstd_arr_len (chbuf));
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
    mstd_arr (char) chbuf = NULL;
    MSTD_MACRO_SCOPE (chbuf = read_char_buffer_with_skip (fname_in, ' '),
                      mstd_arr_delete (chbuf))
    {
        CHECK_NONNULL (chbuf);
        actual = part_2 (chbuf, mstd_arr_len (chbuf));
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

    const char fname_in[] = "5/test/part_1/in1.txt";
    const char fname_out[] = "5/test/part_1/out1.txt";

    MSTD_MACRO_UNUSED_VAR (fname_in);
    MSTD_MACRO_UNUSED_VAR (fname_out);

    test_part_1 (fname_in, fname_out);
}

MSTD_TEST (part_2_input_1)
{
    MSTD_MACRO_UNUSED_VAR (env);

    const char fname_in[] = "5/test/part_2/in1.txt";
    const char fname_out[] = "5/test/part_2/out1.txt";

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

    const char fname_in[] = "5/input/in.txt";

    MSTD_MACRO_UNUSED_VAR (fname_in);

    unsigned res_part_1;
    mstd_arr (char) chbuf = NULL;
    MSTD_MACRO_SCOPE (chbuf = read_char_buffer_with_skip (fname_in, ' '),
                      mstd_arr_delete (chbuf))
    {
        CHECK_NONNULL (chbuf);
        res_part_1 = part_1 (chbuf, mstd_arr_len (chbuf));
    }
    CHECK_EQ (22560, res_part_1);
    printf ("%d\n", res_part_1);

    unsigned res_part_2;
    chbuf = NULL;
    MSTD_MACRO_SCOPE (chbuf = read_char_buffer_with_skip (fname_in, ' '),
                      mstd_arr_delete (chbuf))
    {
        CHECK_NONNULL (chbuf);
        res_part_2 = part_2 (chbuf, mstd_arr_len (chbuf));
    }
    // CHECK_EQ (FIXME:, res_part_2);

    printf ("%d\n", res_part_2);
}
