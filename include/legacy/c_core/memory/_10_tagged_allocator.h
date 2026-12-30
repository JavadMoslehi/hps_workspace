#pragma once
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "_01_allocator.h"
#include "_09_memory_tags.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================
 * Tagged Allocator — associates allocations with current tag
 * ============================================================ */

typedef struct {
    size_t size;
    c_core_memory_tag_t tag;
} c_core_tagged_header_t;

typedef struct {
    c_core_allocator_t backing;
    int tracking_enabled;
} c_core_tagged_allocator_ctx_t;

/* ------------------------------------------------------------
 * allocate
 * ------------------------------------------------------------ */
static inline void*
c_core_tagged_allocator_alloc(
    void* ctx,
    size_t size,
    size_t alignment)
{
    c_core_tagged_allocator_ctx_t* T = (c_core_tagged_allocator_ctx_t*)ctx;

    size_t header_size = T->tracking_enabled ? sizeof(c_core_tagged_header_t) : 0;

    uint8_t* raw = (uint8_t*)
        T->backing.allocate(T->backing.ctx, size + header_size, alignment);

    if (!raw) return NULL;

    if (T->tracking_enabled) {
        c_core_tagged_header_t* H = (c_core_tagged_header_t*)raw;
        H->size = size;
        H->tag  = c_core_memtags.current;

        /* update stats */
        c_core_memory_tag_stats_t* S = &c_core_memtags.stats[H->tag];
        S->current_bytes += size;
        if (S->current_bytes > S->peak_bytes)
            S->peak_bytes = S->current_bytes;
        S->total_allocs++;

        raw += sizeof(c_core_tagged_header_t);
    }

    return raw;
}

/* ------------------------------------------------------------
 * deallocate
 * ------------------------------------------------------------ */
static inline void
c_core_tagged_allocator_dealloc(
    void* ctx,
    void* ptr,
    size_t size)
{
    if (!ptr) return;

    c_core_tagged_allocator_ctx_t* T = (c_core_tagged_allocator_ctx_t*)ctx;

    uint8_t* raw = (uint8_t*)ptr;

    if (T->tracking_enabled) {
        raw -= sizeof(c_core_tagged_header_t);
        c_core_tagged_header_t* H = (c_core_tagged_header_t*)raw;

        /* update stats */
        c_core_memory_tag_stats_t* S = &c_core_memtags.stats[H->tag];
        S->current_bytes -= H->size;
        S->total_frees++;
    }

    T->backing.deallocate(T->backing.ctx, raw, size);
}

/* ------------------------------------------------------------
 * factory
 * ------------------------------------------------------------ */
static inline c_core_allocator_t
c_core_tagged_allocator(c_core_tagged_allocator_ctx_t* ctx,
                        c_core_allocator_t backing,
                        int tracking_enabled)
{
    ctx->backing = backing;
    ctx->tracking_enabled = tracking_enabled;

    c_core_allocator_t A;
    A.ctx = ctx;
    A.allocate   = c_core_tagged_allocator_alloc;
    A.deallocate = c_core_tagged_allocator_dealloc;
    return A;
}

#ifdef __cplusplus
}
#endif
