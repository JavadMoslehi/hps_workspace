#pragma once
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include "_01_allocator.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================
 * Malloc Allocator
 * ============================================================ */

typedef struct {
    /* no state needed */
    int unused;
} c_core_malloc_allocator_ctx_t;

/* ------------------------------------------------------------
 * allocate
 * ------------------------------------------------------------ */
static inline void*
c_core_malloc_allocator_alloc(
    void* ctx,
    size_t size,
    size_t alignment)
{
    (void)ctx;

    /* malloc همیشه حداقل alignment مناسب برای هر نوع را برمی‌گرداند */
    (void)alignment;

    return malloc(size);
}

/* ------------------------------------------------------------
 * deallocate
 * ------------------------------------------------------------ */
static inline void
c_core_malloc_allocator_dealloc(
    void* ctx,
    void* ptr,
    size_t size)
{
    (void)ctx;
    (void)size;

    free(ptr);
}

/* ------------------------------------------------------------
 * factory function
 * ------------------------------------------------------------ */
static inline c_core_allocator_t
c_core_malloc_allocator(void)
{
    c_core_allocator_t a;
    a.ctx       = NULL;
    a.allocate  = c_core_malloc_allocator_alloc;
    a.deallocate = c_core_malloc_allocator_dealloc;
    return a;
}

#ifdef __cplusplus
}
#endif
