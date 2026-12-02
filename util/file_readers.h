#ifndef AOC_2026_UTIL_FILE_READERS_H
#define AOC_2026_UTIL_FILE_READERS_H

#include "mstd/include/mstd_arr.h"

mstd_arr (char) read_char_buffer (const char *fname);
mstd_arr (int) read_int_buffer (const char *fname);

#endif // AOC_2026_UTIL_FILE_READERS_H

#ifdef AOC_2026_UTIL_FILE_READERS_IMPL

#include <ctype.h>
#include <stddef.h>
#include <stdio.h>

#include "mstd/include/mstd_macro.h"

#include "custom_allocators.h"
#include "macros.h"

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

        chbuf = mstd_arr_new (char, get_stdlib_allocator ());
        CHECK_NONNULL (chbuf);
        chbuf = mstd_arr_fit (chbuf, fsize * sizeof (char));
        CHECK_NONNULL (chbuf);

        size_t count = fread (chbuf, sizeof (char), fsize, ifile);
        CHECK_EQ (fsize, (long)count);

        mstd_arr_get_header (chbuf)->elem_count = count;
    }

    return chbuf;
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

        int is_composing_number = 0;
        char *cur_number_start = NULL;
        ibuf = mstd_arr_new (int, get_stdlib_allocator ());
        for (char *ptr = chbuf; ptr < chbuf + mstd_arr_len (chbuf); ptr++)
            {
                char c = *ptr;
                if (isspace (c))
                    {
                        if (is_composing_number)
                            {
                                is_composing_number = 0;
                                ibuf = mstd_arr_fit_at_least (ibuf, 1);
                                int cur_number_multiplier = 1;
                                for (int i = 1; i < ptr - cur_number_start;
                                     ++i)
                                    {
                                        cur_number_multiplier *= 10;
                                    }
                                int cur_number = 0;
                                for (char *i = cur_number_start; i < ptr; ++i)
                                    {
                                        cur_number += (*i - '0')
                                                      * cur_number_multiplier;
                                        cur_number_multiplier /= 10;
                                    }
                                mstd_arr_push (ibuf, cur_number);
                            }
                        continue;
                    }
                assert (isdigit (c));
                if (is_composing_number == 0)
                    {
                        is_composing_number = 1;
                        cur_number_start = ptr;
                    }
            }
        CHECK_EQ (0, is_composing_number);
    }

    return ibuf;
}

#endif // AOC_2026_UTIL_FILE_READERS_IMPL
