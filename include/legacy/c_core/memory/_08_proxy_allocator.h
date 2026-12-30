#pragma once
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "_01_allocator.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================
 * Proxy Allocator — logging / profiling wrapper
 * ============================================================ */

typedef struct c_core_proxy_allocator_ctx_t {
    c_core_allocator_t backing;

    /* stats */
    size_t current_bytes;
    size_t peak_bytes;
    size_t total_alloc_count;
    size_t total_free_count;

    /* optional: track per-allocation sizes */
    int track_sizes;
} c_core_proxy_allocator_ctx_t;

/* ------------------------------------------------------------
 * allocate
 * ------------------------------------------------------------ */
static inline void*
c_core_proxy_allocator_alloc(
    void* ctx,
    size_t size,
    size_t alignment)
{
    c_core_proxy_allocator_ctx_t* P = (c_core_proxy_allocator_ctx_t*)ctx;

    /* allocate size + metadata */
    size_t header_size = P->track_sizes ? sizeof(size_t) : 0;

    uint8_t* raw = (uint8_t*)
        P->backing.allocate(P->backing.ctx, size + header_size, alignment);

    if (!raw) return NULL;

    /* store allocation size */
    if (P->track_sizes) {
        *((size_t*)raw) = size;
        raw += sizeof(size_t);
    }

    /* update stats */
    P->current_bytes += size;
    if (P->current_bytes > P->peak_bytes)
        P->peak_bytes = P->current_bytes;

    P->total_alloc_count++;

    return raw;
}

/* ------------------------------------------------------------
 * deallocate
 * ------------------------------------------------------------ */
static inline void
c_core_proxy_allocator_dealloc(
    void* ctx,
    void* user_ptr,
    size_t size)
{
    c_core_proxy_allocator_ctx_t* P = (c_core_proxy_allocator_ctx_t*)ctx;
    if (!user_ptr) return;

    uint8_t* raw = (uint8_t*)user_ptr;

    /* fetch stored size */
    size_t actual_size = size;
    if (P->track_sizes) {
        raw -= sizeof(size_t);
        actual_size = *((size_t*)raw);
    }

    /* update stats */
    P->current_bytes -= actual_size;
    P->total_free_count++;

    /* free raw block */
    P->backing.deallocate(P->backing.ctx, raw, actual_size);
}

/* ------------------------------------------------------------
 * factory
 * ------------------------------------------------------------ */
static inline c_core_allocator_t
c_core_proxy_allocator(c_core_proxy_allocator_ctx_t* ctx,
                       c_core_allocator_t backing,
                       int track_sizes)
{
    memset(ctx, 0, sizeof(*ctx));
    ctx->backing = backing;
    ctx->track_sizes = track_sizes;

    c_core_allocator_t A;
    A.ctx = ctx;
    A.allocate = c_core_proxy_allocator_alloc;
    A.deallocate = c_core_proxy_allocator_dealloc;
    return A;
}

/* ------------------------------------------------------------
 * report (optional helper)
 * ------------------------------------------------------------ */
static inline void
c_core_proxy_allocator_report(
    c_core_proxy_allocator_ctx_t* P,
    size_t* current_bytes,
    size_t* peak_bytes,
    size_t* allocs,
    size_t* frees)
{
    if (current_bytes) *current_bytes = P->current_bytes;
    if (peak_bytes)    *peak_bytes    = P->peak_bytes;
    if (allocs)        *allocs        = P->total_alloc_count;
    if (frees)         *frees         = P->total_free_count;
}

#ifdef __cplusplus
}
#endif
