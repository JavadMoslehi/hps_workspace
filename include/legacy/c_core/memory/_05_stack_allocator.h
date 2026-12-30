#pragma once
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "_01_allocator.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================
 * Stack Allocator (LIFO)
 * ============================================================ */

typedef struct {
    uint8_t*  base;      /* start of buffer               */
    size_t    capacity;  /* total capacity                */
    size_t    offset;    /* current top position          */
    c_core_allocator_t backing;
} c_core_stack_allocator_ctx_t;

/* a stack "marker" — used to restore previous state */
typedef size_t c_core_stack_marker_t;

/* ------------------------------------------------------------
 * align up helper
 * ------------------------------------------------------------ */
static inline size_t c_core_stack_align_up(size_t v, size_t a)
{
    return (v + (a - 1)) & ~(a - 1);
}

/* ------------------------------------------------------------
 * allocate
 * ------------------------------------------------------------ */
static inline void*
c_core_stack_allocator_alloc(
    void* ctx,
    size_t size,
    size_t alignment)
{
    c_core_stack_allocator_ctx_t* s = (c_core_stack_allocator_ctx_t*)ctx;

    if (alignment < sizeof(void*))
        alignment = sizeof(void*);

    size_t aligned = c_core_stack_align_up(s->offset, alignment);

    if (aligned + size > s->capacity)
        return NULL;

    void* p = s->base + aligned;
    s->offset = aligned + size;

    return p;
}

/* ------------------------------------------------------------
 * deallocate — invalid in stack model
 * ------------------------------------------------------------ */
static inline void
c_core_stack_allocator_dealloc(
    void* ctx,
    void* ptr,
    size_t size)
{
    (void)ctx; (void)ptr; (void)size;
    /* cannot free individual blocks */
}

/* ------------------------------------------------------------
 * push (save point)
 * ------------------------------------------------------------ */
static inline c_core_stack_marker_t
c_core_stack_allocator_mark(
    c_core_stack_allocator_ctx_t* s)
{
    return s->offset;
}

/* ------------------------------------------------------------
 * pop (restore state)
 * ------------------------------------------------------------ */
static inline void
c_core_stack_allocator_reset_to(
    c_core_stack_allocator_ctx_t* s,
    c_core_stack_marker_t marker)
{
    if (marker <= s->capacity)
        s->offset = marker;
}

/* ------------------------------------------------------------
 * full reset
 * ------------------------------------------------------------ */
static inline void
c_core_stack_allocator_reset(
    c_core_stack_allocator_ctx_t* s)
{
    s->offset = 0;
}

/* ------------------------------------------------------------
 * init
 * ------------------------------------------------------------ */
static inline int
c_core_stack_allocator_init(
    c_core_stack_allocator_ctx_t* s,
    c_core_allocator_t backing,
    size_t capacity)
{
    s->backing = backing;
    s->capacity = capacity;
    s->offset = 0;

    s->base = (uint8_t*)backing.allocate(backing.ctx, capacity, sizeof(void*));
    return (s->base != NULL);
}

/* ------------------------------------------------------------
 * destroy
 * ------------------------------------------------------------ */
static inline void
c_core_stack_allocator_destroy(
    c_core_stack_allocator_ctx_t* s)
{
    if (s->base) {
        s->backing.deallocate(s->backing.ctx, s->base, 0);
        s->base = NULL;
    }
    s->capacity = 0;
    s->offset = 0;
}

#ifdef __cplusplus
}
#endif
