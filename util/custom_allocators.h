#ifndef AOC_2026_UTIL_CUSTOM_ALLOCATORS_H
#define AOC_2026_UTIL_CUSTOM_ALLOCATORS_H

#include "mstd/include/mstd_alloc.h"

void *stdlib_alloc (void *_Nullable resource, size_t align,
                    size_t bytes_count);

void stdlib_free (void *_Nullable ptr, void *_Nullable resource,
                  size_t bytes_count_old);

void *stdlib_realloc (void *_Nullable ptr, void *_Nullable resource,
                      size_t bytes_count_old, size_t bytes_count_new);

mstd_alloc get_stdlib_allocator (void);

#endif // AOC_2026_UTIL_CUSTOM_ALLOCATORS_H

#ifdef AOC_2026_UTIL_CUSTOM_ALLOCATORS_IMPL

#include <stdlib.h>

#include "mstd/include/mstd_macro.h"

void *
stdlib_alloc (void *_Nullable resource, size_t align, size_t bytes_count)
{
    MSTD_MACRO_UNUSED_VAR (resource);
    MSTD_MACRO_UNUSED_VAR (align);
    return malloc (bytes_count);
}

void
stdlib_free (void *_Nullable ptr, void *_Nullable resource,
             size_t bytes_count_old)
{
    MSTD_MACRO_UNUSED_VAR (resource);
    MSTD_MACRO_UNUSED_VAR (bytes_count_old);
    free (ptr);
}

void *
stdlib_realloc (void *_Nullable ptr, void *_Nullable resource,
                size_t bytes_count_old, size_t bytes_count_new)
{

    MSTD_MACRO_UNUSED_VAR (resource);
    MSTD_MACRO_UNUSED_VAR (bytes_count_old);
    return realloc (ptr, bytes_count_new);
}

mstd_alloc
get_stdlib_allocator (void)
{
    return (mstd_alloc){
        .resource = NULL,
        .alloc = stdlib_alloc,
        .free = stdlib_free,
        .realloc = stdlib_realloc,
    };
}

#endif // AOC_2026_UTIL_CUSTOM_ALLOCATORS_IMPL
