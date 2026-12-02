#ifndef AOC_2026_UTIL_MACROS_H
#define AOC_2026_UTIL_MACROS_H

#include <assert.h>

#define CHECK_EQ(l, r) assert ((l) == (r))
#define CHECK_NEQ(l, r) assert ((l) != (r))
#define CHECK_NONNULL(v) CHECK_NEQ (NULL, (v))
#define CHECK_NULL(v) CHECK_EQ (NULL, (v))

#define ARR_LEN(arr) (sizeof ((arr)) / sizeof ((arr)[0]))

#endif // AOC_2026_UTIL_MACROS_H
