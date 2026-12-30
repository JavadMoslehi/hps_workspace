//#pragma once
//#include <stddef.h>
//#include <stdint.h>
//#include "allocator.h"
//#include "pool_allocator.h"
//
//#ifdef __cplusplus
//extern "C" {
//#endif
//
///* =====================================================================
// * Small Object Allocator
// * ---------------------------------------------------------------------
// *  - sends small allocations to a pool
// *  - large allocations go to backing allocator
// * =====================================================================*/
//
//typedef struct c_core_small_object_allocator {
//    size_t small_threshold;
//
//    c_core_pool_allocator_t pool;
//    c_core_allocator_t      pool_alloc;
//
//    c_core_allocator_t      backing;
//} c_core_small_object_allocator_t;
//
//
///* ------------------------------------------------------------
// * Init
// * ----------------------------------------------------------- */
//static inline int
//c_core_small_object_allocator_init(
//    c_core_small_object_allocator_t* s,
//    c_core_allocator_t backing,
//    size_t small_threshold,
//    size_t block_size,
//    size_t block_count,
//    size_t alignment)
//{
//    s->small_threshold = small_threshold;
//    s->backing = backing;
//
//    if (c_core_pool_allocator_init(&s->pool, backing,
//                                   block_size,
//                                   block_count,
//                                   alignment) != 0)
//        return -1;
//
//    s->pool_alloc = c_core_pool_allocator(&s->pool);
//    return 0;
//}
//
//
///* ------------------------------------------------------------
// * allocate()
// * ----------------------------------------------------------- */
//static inline void*
//c_core_small_object_alloc(void* ctx, size_t size, size_t alignment)
//{
//    c_core_small_object_allocator_t* s = ctx;
//
//    if (size <= s->small_threshold)
//        return s->pool_alloc.allocate(s->pool_alloc.ctx, size, alignment);
//
//    return s->backing.allocate(s->backing.ctx, size, alignment);
//}
//
///* ------------------------------------------------------------
// * free()
// * ----------------------------------------------------------- */
//static inline void
//c_core_small_object_dealloc(void* ctx, void* ptr, size_t sz)
//{
//    c_core_small_object_allocator_t* s = ctx;
//
//    if (!ptr)
//        return;
//
//    if (sz <= s->small_threshold)
//        s->pool_alloc.deallocate(s->pool_alloc.ctx, ptr, sz);
//    else
//        s->backing.deallocate(s->backing.ctx, ptr, sz);
//}
//
//
