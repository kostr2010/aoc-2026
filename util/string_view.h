#ifndef AOC_2026_UTIL_STRING_VIEW_H
#define AOC_2026_UTIL_STRING_VIEW_H

#include "mstd/include/mstd_view.h"

mstd_view trim_view (mstd_view vw);
size_t find_in_view (mstd_view vw, char c);

#endif // AOC_2026_UTIL_STRING_VIEW_H

#ifdef AOC_2026_UTIL_STRING_VIEW_IMPL

#include <ctype.h>
#include <stddef.h>
#include <stdint.h>

#include "macros.h"

mstd_view
trim_view (mstd_view vw)
{
    while (isspace (*(const char *)mstd_view_front (vw)))
        {
            vw = mstd_view_remove_first_n (vw, 1);
        }
    while (isspace (*(const char *)mstd_view_back (vw)))
        {
            vw = mstd_view_remove_last_n (vw, 1);
        }

    return vw;
}

size_t
find_in_view (mstd_view vw, char c)
{
    for (size_t i = 0; i < mstd_view_len (vw); ++i)
        {
            if (c == *(const char *)mstd_view_at (vw, i))
                {
                    return i;
                }
        }

    return SIZE_MAX;
}

#endif // AOC_2026_UTIL_STRING_VIEW_IMPL
