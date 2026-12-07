#ifndef AOC_2026_UTIL_FILE_READERS_H
#define AOC_2026_UTIL_FILE_READERS_H

#include "mstd/include/mstd_arr.h"
#include "mstd/include/mstd_view.h"

mstd_arr (char) read_char_buffer (const char *fname);
mstd_arr (char) read_char_buffer_with_skip (const char *fname, char skip);
mstd_arr (int) read_int_buffer (const char *fname);
int parse_int (const char *start, const char *end, size_t *count);
mstd_arr (mstd_view) to_lines_buffer (const char *chbuf, size_t count);

#endif // AOC_2026_UTIL_FILE_READERS_H

#ifdef AOC_2026_UTIL_FILE_READERS_IMPL

#include <ctype.h>
#include <stddef.h>
#include <stdio.h>

#include "mstd/include/mstd_macro.h"

#include "custom_allocators.h"
#include "macros.h"
#include "string_view.h"

mstd_arr (char) read_char_buffer (const char *fname)
{
    CHECK_NONNULL (fname);

    FILE *ifile = NULL;
    mstd_arr (char) chbuf = NULL;
    MSTD_MACRO_SCOPE (ifile = fopen (fname, "r"), fclose (ifile))
    {
        CHECK_NONNULL (ifile);

        CHECK_NEQ (-1, fseek (ifile, 0L, SEEK_SET));
        CHECK_NEQ (-1, fseek (ifile, 0L, SEEK_END));
        long fsize = ftell (ifile);
        assert (fsize > 0);
        CHECK_NEQ (-1, fseek (ifile, 0L, SEEK_SET));

        chbuf = mstd_arr_new (char, stdlib_alloc ());
        CHECK_NONNULL (chbuf);
        chbuf = mstd_arr_fit_exact (chbuf, fsize * sizeof (char));
        CHECK_NONNULL (chbuf);

        size_t count = fread (chbuf, sizeof (char), fsize, ifile);
        CHECK_EQ (fsize, (long)count);

        mstd_arr_get_header (chbuf)->elem_count = count;
    }

    return chbuf;
}

mstd_arr (char) read_char_buffer_with_skip (const char *fname, char skip)
{
    CHECK_NONNULL (fname);

    mstd_arr (char) skipbuf = NULL;
    mstd_arr (char) chbuf = NULL;

    MSTD_MACRO_SCOPE (chbuf = read_char_buffer (fname),
                      mstd_arr_delete (chbuf))
    {
        CHECK_NONNULL (chbuf);

        skipbuf = mstd_arr_new (char, stdlib_alloc ());
        CHECK_NONNULL (skipbuf);
        skipbuf = mstd_arr_fit (skipbuf, mstd_arr_len (chbuf));
        CHECK_NONNULL (skipbuf);

        for (size_t i = 0; i < mstd_arr_len (chbuf); ++i)
            {
                const char c = chbuf[i];
                if (c != skip)
                    {
                        mstd_arr_push (skipbuf, c);
                    }
            }
    }

    return skipbuf;
}

mstd_arr (int) read_int_buffer (const char *fname)
{
    CHECK_NONNULL (fname);

    mstd_arr (char) chbuf = NULL;
    mstd_arr (int) ibuf = NULL;

    MSTD_MACRO_SCOPE (chbuf = read_char_buffer (fname),
                      mstd_arr_delete (chbuf))
    {
        CHECK_NONNULL (chbuf);

        ibuf = mstd_arr_new (int, stdlib_alloc ());
        CHECK_NONNULL (ibuf);

        const char *ptr = chbuf;
        const char *end = chbuf + mstd_arr_len (chbuf);
        while (ptr < end)
            {
                char c = *ptr;
                if (isspace (c))
                    {
                        ++ptr;
                    }
                else
                    {
                        size_t num_len = 0;
                        int number = parse_int (ptr, end, &num_len);
                        CHECK_NEQ (0, num_len);
                        ptr += num_len;

                        ibuf = mstd_arr_fit (ibuf, 1);
                        CHECK_NONNULL (ibuf);
                        mstd_arr_push (ibuf, number);
                    }
            }
    }
    return ibuf;
}

#include <stdio.h>

int
parse_int (const char *start, const char *end, size_t *count)
{
    int sign = 1;
    int res = 0;
    const size_t max_len = end - start;
    for (size_t number_len = 0; number_len < max_len; ++number_len)
        {
            char c = start[number_len];
            if (!isdigit (c))
                {
                    if (number_len == 0)
                        {
                            switch (c)
                                {
                                case '-':
                                    sign = -1;
                                    break;
                                case '+':
                                    break;
                                default:
                                    // invalid number start
                                    CHECK_NEQ (0, number_len);
                                }
                        }
                    else
                        {
                            CHECK_NEQ (0, number_len);
                            if (count != NULL)
                                {
                                    *count = number_len;
                                }
                            break;
                        }
                }
            else
                {
                    CHECK_NEQ (0, isdigit (c));
                    res *= 10;
                    res += (c - '0');
                }
        }

    return sign * res;
}

mstd_arr (mstd_view) to_lines_buffer (const char *chbuf, size_t count)
{
    mstd_arr (mstd_view) lbuf = mstd_arr_new (mstd_view, stdlib_alloc ());
    CHECK_NONNULL (chbuf);

    mstd_view chview = mstd_view_new (char, chbuf, count);
    while (mstd_view_len (chview) != 0)
        {
            size_t line_len = 0;
            while (line_len < mstd_view_len (chview)
                   && *(const char *)mstd_view_at (chview, line_len) != '\n')
                {
                    ++line_len;
                }

            lbuf = mstd_arr_fit (lbuf, 1);
            CHECK_NONNULL (lbuf);

            mstd_view line = mstd_view_subview (chview, 0, line_len);
            mstd_arr_push (lbuf, line);
            // NOTE: breaks when no newline at the end of file
            chview = mstd_view_remove_first_n (chview, line_len + 1);
        }

    return lbuf;
}

#endif // AOC_2026_UTIL_FILE_READERS_IMPL
