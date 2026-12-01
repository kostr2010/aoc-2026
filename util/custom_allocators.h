#ifndef AOC_2026_UTIL_CUSTOM_ALLOCATORS_H
#define AOC_2026_UTIL_CUSTOM_ALLOCATORS_H

#include "mstd/include/mstd_alloc.h"

static void *malloc_alloc (void *_Nullable resource, size_t align,
                           size_t bytes_count);

static void malloc_free (void *_Nullable ptr, void *_Nullable resource,
                         size_t bytes_count_old);

static void *malloc_realloc (void *_Nullable ptr, void *_Nullable resource,
                             size_t bytes_count_old, size_t bytes_count_new);

static mstd_alloc get_malloc_allocator ();

#ifdef AOC_2026_UTIL_CUSTOM_ALLOCATORS_IMPL

#include <stdlib.h>

#include "mstd/include/mstd_macro.h"

static void *
malloc_alloc (void *_Nullable resource, size_t align, size_t bytes_count)
{
    MSTD_MACRO_UNUSED_VAR (resource);
    MSTD_MACRO_UNUSED_VAR (align);
    return malloc (bytes_count);
}

static void
malloc_free (void *_Nullable ptr, void *_Nullable resource,
             size_t bytes_count_old)
{
    MSTD_MACRO_UNUSED_VAR (resource);
    MSTD_MACRO_UNUSED_VAR (bytes_count_old);
    return free (ptr);
}

static void *
malloc_realloc (void *_Nullable ptr, void *_Nullable resource,
                size_t bytes_count_old, size_t bytes_count_new)
{

    MSTD_MACRO_UNUSED_VAR (resource);
    MSTD_MACRO_UNUSED_VAR (bytes_count_old);
    return realloc (ptr, bytes_count_new);
}

static mstd_alloc
get_malloc_allocator ()
{
    return (mstd_alloc){
        .resource = NULL,
        .alloc = malloc_alloc,
        .free = malloc_free,
        .realloc = malloc_realloc,
    };
}

#endif // AOC_2026_UTIL_CUSTOM_ALLOCATORS_IMPL

#endif // AOC_2026_UTIL_CUSTOM_ALLOCATORS_H
