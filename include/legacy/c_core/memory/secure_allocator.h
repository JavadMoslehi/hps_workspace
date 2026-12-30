//#pragma once
//
//#include <stddef.h>
//#include <stdint.h>
//
//#include "allocator.h"
//#include "secure_zero.h"
//
//#ifdef __cplusplus
//extern "C" {
//#endif
//
///* ============================================================
// * Secure Allocator Context
// * This wraps an underlying allocator (e.g., malloc allocator)
// * and ensures memory is securely zeroed before deallocation.
// * ============================================================ */
//
//typedef struct c_core_secure_allocator {
//    c_core_allocator_t backend;
//} c_core_secure_allocator_t;
//
///* ------------------------------------------------------------
// * Allocate using underlying allocator
// * ------------------------------------------------------------ */
//static inline void*
//c_core_secure_alloc(void* ctx, size_t size, size_t alignment)
//{
//    c_core_secure_allocator_t* s = (c_core_secure_allocator_t*)ctx;
//    return s->backend.allocate(s->backend.ctx, size, alignment);
//}
//
///* ------------------------------------------------------------
// * Deallocate + secure_zero
// * ------------------------------------------------------------ */
//static inline void
//c_core_secure_dealloc(void* ctx, void* ptr, size_t size)
//{
//    if (!ptr || size == 0)
//        return;
//
//    c_core_secure_allocator_t* s = (c_core_secure_allocator_t*)ctx;
//
//    /* zero the memory BEFORE freeing */
//    c_core_secure_zero(ptr, size);
//
//    /* pass to backend */
//    s->backend.deallocate(s->backend.ctx, ptr, size);
//}
//
///* ============================================================
// * Factory function
// * ============================================================ */
//
//static inline c_core_allocator_t
//c_core_secure_allocator(c_core_allocator_t backend)
//{
//    c_core_secure_allocator_t* ctx =
//        (c_core_secure_allocator_t*)backend.allocate(
//            backend.ctx,
//            sizeof(c_core_secure_allocator_t),
//            alignof(c_core_secure_allocator_t)
//        );
//
//    /* zero out the allocator context (not strictly needed but nice) */
//    C_CORE_SECURE_ZERO_BUFFER(ctx, sizeof(*ctx));
//
//    ctx->backend = backend;
//
//    c_core_allocator_t a;
//    a.ctx        = ctx;
//    a.allocate   = c_core_secure_alloc;
//    a.deallocate = c_core_secure_dealloc;
//    return a;
//}
//
//#ifdef __cplusplus
//}
//#endif
