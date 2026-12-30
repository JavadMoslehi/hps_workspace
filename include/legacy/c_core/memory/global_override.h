//#pragma once
//#include <stddef.h>
//#include <stdint.h>
//#include <string.h>
//#include <stdlib.h>
//#include "allocator.h"
//
//#ifdef __cplusplus
//extern "C" {
//#endif
//
///* ====================================================================
// * Global Override Layer
// * ====================================================================*/
//
//static c_core_allocator_t* g_c_core_global_alloc = NULL;
//
//static inline void
//c_core_global_allocator_set(c_core_allocator_t* a)
//{
//    g_c_core_global_alloc = a;
//}
//
///* fallback internal allocator if not set */
//static inline void*
//c_core_global_default_malloc(size_t size)
//{
//    return malloc(size);
//}
//static inline void
//c_core_global_default_free(void* p)
//{
//    free(p);
//}
//
///* --------------------------------------------------------------------
// * OVERRIDE malloc/free
// * --------------------------------------------------------------------*/
//
//void* malloc(size_t size)
//{
//    if (!g_c_core_global_alloc)
//        return c_core_global_default_malloc(size);
//
//    return g_c_core_global_alloc->allocate(
//        g_c_core_global_alloc->ctx,
//        size,
//        sizeof(void*)
//    );
//}
//
//void free(void* ptr)
//{
//    if (!g_c_core_global_alloc)
//        return c_core_global_default_free(ptr);
//
//    g_c_core_global_alloc->deallocate(
//        g_c_core_global_alloc->ctx,
//        ptr,
//        0
//    );
//}
//
///* --------------------------------------------------------------------
// * calloc
// * --------------------------------------------------------------------*/
//
//void* calloc(size_t n, size_t size)
//{
//    size_t total = n * size;
//
//    if (!g_c_core_global_alloc) {
//        void* p = malloc(total);
//        if (p) memset(p, 0, total);
//        return p;
//    }
//
//    void* p = g_c_core_global_alloc->allocate(
//        g_c_core_global_alloc->ctx,
//        total,
//        sizeof(void*)
//    );
//    if (p)
//        memset(p, 0, total);
//    return p;
//}
//
///* --------------------------------------------------------------------
// * realloc
// * --------------------------------------------------------------------*/
//
//void* realloc(void* ptr, size_t size)
//{
//    if (!ptr)
//        return malloc(size);
//
//    if (!g_c_core_global_alloc) {
//        return realloc(ptr, size);
//    }
//
//    /* slow safe path: allocate new, copy, free old */
//    void* newp = g_c_core_global_alloc->allocate(
//        g_c_core_global_alloc->ctx,
//        size,
//        sizeof(void*)
//    );
//    if (!newp)
//        return NULL;
//
//    memcpy(newp, ptr, size); /* risky, but malloc has no old-size info */
//
//    g_c_core_global_alloc->deallocate(
//        g_c_core_global_alloc->ctx,
//        ptr,
//        0
//    );
//
//    return newp;
//}
//
//#ifdef __cplusplus
//}
//#endif
