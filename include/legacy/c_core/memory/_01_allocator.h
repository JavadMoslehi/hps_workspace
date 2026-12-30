#pragma once
#include <stddef.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================
 * Base Allocator Interface
 * ============================================================ */

typedef struct c_core_allocator_t {

    /* opaque context pointer (allocator state) */
    void* ctx;

    /* allocate:
       size: بایت مورد نیاز
       alignment: حداقل alignment
       return: pointer یا NULL
    */
    void* (*allocate)(
        void* ctx,
        size_t size,
        size_t alignment
    );

    /* deallocate:
       ptr: پوینتر قبلی
       size: در اکثر allocatorها 0 یا نادیده گرفته می‌شود
    */
    void (*deallocate)(
        void* ctx,
        void* ptr,
        size_t size
    );

} c_core_allocator_t;

/* helper small wrapper: alloc + zero‑init */
static inline void*
c_core_allocator_alloc_zero(
    c_core_allocator_t* a,
    size_t size,
    size_t alignment)
{
    void* p = a->allocate(a->ctx, size, alignment);
    if (p)
        memset(p, 0, size);
    return p;
}

#ifdef __cplusplus
}
#endif
