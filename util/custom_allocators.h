#ifndef AOC_2026_UTIL_CUSTOM_ALLOCATORS_H
#define AOC_2026_UTIL_CUSTOM_ALLOCATORS_H

#include "mstd/include/mstd_alloc.h"

mstd_alloc default_alloc (void);

#endif // AOC_2026_UTIL_CUSTOM_ALLOCATORS_H

#ifdef AOC_2026_UTIL_CUSTOM_ALLOCATORS_IMPL

#include <stdlib.h>

#include "mstd/include/mstd_macro.h"

static void *
default_alloc_alloc (void *_Nullable resource, size_t align,
                     size_t bytes_count)
{
    MSTD_MACRO_UNUSED_VAR (resource);
    MSTD_MACRO_UNUSED_VAR (align);
    return malloc (bytes_count);
}

static void
default_alloc_free (void *_Nullable ptr, void *_Nullable resource,
                    size_t bytes_count_old)
{
    MSTD_MACRO_UNUSED_VAR (resource);
    MSTD_MACRO_UNUSED_VAR (bytes_count_old);
    free (ptr);
}

static void *
default_alloc_realloc (void *_Nullable ptr, void *_Nullable resource,
                       size_t bytes_count_old, size_t bytes_count_new)
{

    MSTD_MACRO_UNUSED_VAR (resource);
    MSTD_MACRO_UNUSED_VAR (bytes_count_old);
    return realloc (ptr, bytes_count_new);
}

mstd_alloc
default_alloc (void)
{
    return (mstd_alloc){
        .resource = NULL,
        .alloc = default_alloc_alloc,
        .free = default_alloc_free,
        .realloc = default_alloc_realloc,
    };
}

#endif // AOC_2026_UTIL_CUSTOM_ALLOCATORS_IMPL
