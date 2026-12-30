#pragma once
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "_01_allocator.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================
 * Arena Allocator
 * ============================================================ */

typedef struct {
    uint8_t*  base;      /* pointer to memory block       */
    size_t    capacity;  /* total size of block           */
    size_t    offset;    /* current used offset           */
    c_core_allocator_t backing; /* where large block came from */
} c_core_arena_allocator_ctx_t;

/* Aligns an offset up to required alignment */
static inline size_t c_core_arena_align_up(size_t x, size_t align)
{
    return (x + (align - 1)) & ~(align - 1);
}

/* ------------------------------------------------------------
 * allocate
 * ------------------------------------------------------------ */
static inline void*
c_core_arena_allocator_alloc(
    void* ctx,
    size_t size,
    size_t alignment)
{
    c_core_arena_allocator_ctx_t* a = (c_core_arena_allocator_ctx_t*)ctx;

    if (alignment < sizeof(void*))
        alignment = sizeof(void*);

    size_t aligned_off = c_core_arena_align_up(a->offset, alignment);

    if (aligned_off + size > a->capacity)
        return NULL; /* OOM */

    void* p = a->base + aligned_off;
    a->offset = aligned_off + size;

    return p;
}

/* ------------------------------------------------------------
 * deallocate  (ignored)
 * ------------------------------------------------------------ */
static inline void
c_core_arena_allocator_dealloc(
    void* ctx,
    void* ptr,
    size_t size)
{
    (void)ctx; (void)ptr; (void)size;
    /* Arena does not support individual free */
}

/* ------------------------------------------------------------
 * init
 * ------------------------------------------------------------ */
static inline int
c_core_arena_allocator_init(
    c_core_arena_allocator_ctx_t* arena,
    c_core_allocator_t backing,
    size_t capacity)
{
    arena->backing = backing;
    arena->capacity = capacity;
    arena->offset = 0;

    /* allocate raw block from backing allocator */
    arena->base = (uint8_t*)backing.allocate(backing.ctx, capacity, sizeof(void*));
    return (arena->base != NULL);
}

/* ------------------------------------------------------------
 * reset arena (instant free)
 * ------------------------------------------------------------ */
static inline void
c_core_arena_allocator_reset(
    c_core_arena_allocator_ctx_t* a)
{
    a->offset = 0;
}

/* ------------------------------------------------------------
 * destroy (free whole block)
 * ------------------------------------------------------------ */
static inline void
c_core_arena_allocator_destroy(
    c_core_arena_allocator_ctx_t* a)
{
    if (a->base) {
        a->backing.deallocate(a->backing.ctx, a->base, 0);
        a->base = NULL;
    }
    a->capacity = 0;
    a->offset = 0;
}

#ifdef __cplusplus
}
#endif
