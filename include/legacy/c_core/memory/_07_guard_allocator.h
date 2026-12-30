#pragma once
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "_01_allocator.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================
 * Guard Allocator — debugging wrapper
 * ============================================================ */

#define C_CORE_GUARD_PATTERN_FRONT 0xAB
#define C_CORE_GUARD_PATTERN_BACK  0xCD
#define C_CORE_GUARD_PATTERN_FREE  0xE5

/* header before each allocation */
typedef struct {
    size_t size;         /* requested size */
    uint32_t front_magic;
    uint32_t back_magic;
} c_core_guard_header_t;

typedef struct {
    c_core_allocator_t backing;
} c_core_guard_allocator_ctx_t;

static inline void
c_core_guard_fill(uint8_t* p, size_t n, uint8_t v)
{
    memset(p, v, n);
}

/* ------------------------------------------------------------
 * allocate
 * ------------------------------------------------------------ */
static inline void*
c_core_guard_allocator_alloc(
    void* ctx,
    size_t size,
    size_t alignment)
{
    c_core_guard_allocator_ctx_t* g = (c_core_guard_allocator_ctx_t*)ctx;

    size_t front = 16;  /* front padding size */
    size_t back  = 16;  /* back padding size   */

    size_t header_size = sizeof(c_core_guard_header_t);
    size_t total = header_size + front + size + back;

    uint8_t* raw = (uint8_t*)
        g->backing.allocate(g->backing.ctx, total, alignment);

    if (!raw) return NULL;

    c_core_guard_header_t* H = (c_core_guard_header_t*)raw;
    H->size = size;
    H->front_magic = 0x12345678;
    H->back_magic  = 0x87654321;

    uint8_t* front_region = raw + header_size;
    uint8_t* user_region  = front_region + front;
    uint8_t* back_region  = user_region + size;

    c_core_guard_fill(front_region, front, C_CORE_GUARD_PATTERN_FRONT);
    c_core_guard_fill(back_region, back, C_CORE_GUARD_PATTERN_BACK);

    /* poison user data for safety */
    c_core_guard_fill(user_region, size, 0xCC);

    return user_region;
}

/* ------------------------------------------------------------
 * deallocate
 * ------------------------------------------------------------ */
static inline void
c_core_guard_allocator_dealloc(
    void* ctx,
    void* user_ptr,
    size_t size)
{
    c_core_guard_allocator_ctx_t* g = (c_core_guard_allocator_ctx_t*)ctx;
    if (!user_ptr) return;

    uint8_t* user = (uint8_t*)user_ptr;

    c_core_guard_header_t* H =
        (c_core_guard_header_t*)(user - 16 - sizeof(c_core_guard_header_t));

    size_t front = 16;
    size_t back  = 16;
    uint8_t* raw = (uint8_t*)H;

    uint8_t* front_region = raw + sizeof(c_core_guard_header_t);
    uint8_t* user_region  = front_region + front;
    uint8_t* back_region  = user_region + H->size;

    /* integrity check */
    int ok = 1;

    if (H->front_magic != 0x12345678 ||
        H->back_magic  != 0x87654321)
        ok = 0;

    for (size_t i = 0; i < front; i++)
        if (front_region[i] != C_CORE_GUARD_PATTERN_FRONT) ok = 0;

    for (size_t i = 0; i < back; i++)
        if (back_region[i] != C_CORE_GUARD_PATTERN_BACK) ok = 0;

    /* poison user region after free */
    c_core_guard_fill(user_region, H->size, C_CORE_GUARD_PATTERN_FREE);

    /* free whole block */
    g->backing.deallocate(g->backing.ctx, raw, 0);

    /* NOTE:
       In a real engine we would log or assert here.
       For now we just detect silently.
    */

    if (!ok) {
        /* In real system → report or abort. */
    }
}

/* ------------------------------------------------------------
 * factory
 * ------------------------------------------------------------ */
static inline c_core_allocator_t
c_core_guard_allocator(c_core_guard_allocator_ctx_t* ctx,
                       c_core_allocator_t backing)
{
    ctx->backing = backing;

    c_core_allocator_t A;
    A.ctx = ctx;
    A.allocate = c_core_guard_allocator_alloc;
    A.deallocate = c_core_guard_allocator_dealloc;
    return A;
}

#ifdef __cplusplus
}
#endif
