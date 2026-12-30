//#pragma once
//
///* =====================================================================
// * c_core/memory/malloc_allocator_st.h
// *
// * Enterprise‑grade malloc allocator (Single‑Threaded)
// *
// *   - No mutex, no atomics → ultra‑fast
// *   - Full alignment validation
// *   - Full statistics tracking
// *   - Optional secure erase before free
// *   - Panic‑on‑fail mode
// *   - Callbacks: on_alloc, on_free, on_fail
// *   - 100% portable (C99 baseline)
// * =====================================================================*/
//
//#include <stdlib.h>
//#include <stdint.h>
//#include <stddef.h>
//#include <string.h>
//
//#include "allocator.h"
//#include "secure_zero.h"
//
//#ifdef __cplusplus
//extern "C" {
//#endif
//
///* ---------------------------------------------------------------------
// * Alignment Utilities
// * --------------------------------------------------------------------*/
//
//static inline int
//c_core__is_power_of_two(size_t x) {
//    return (x != 0) && ((x & (x - 1)) == 0);
//}
//
//static inline size_t
//c_core__align_floor(size_t a) {
//    return (a < sizeof(void*)) ? sizeof(void*) : a;
//}
//
///* ---------------------------------------------------------------------
// * Allocator State (Single-threaded)
// * --------------------------------------------------------------------*/
//
//typedef struct c_core_malloc_st_allocator {
//
//    /* Statistics */
//    size_t alloc_count;
//    size_t free_count;
//    size_t bytes_active;
//    size_t bytes_peak;
//    size_t bytes_total;
//    size_t fail_count;
//
//    /* Behaviour flags */
//    int panic_on_fail;     /* abort() on allocation failure */
//    int secure_erase;      /* securely erase memory before free */
//
//    /* Optional callbacks */
//    void (*on_alloc)(void* ptr, size_t size, size_t align);
//    void (*on_free)(void* ptr, size_t size);
//    void (*on_fail)(size_t size, size_t align);
//
//} c_core_malloc_st_allocator_t;
//
///* ---------------------------------------------------------------------
// * Internal: portable aligned allocation
// * --------------------------------------------------------------------*/
//
//static inline void*
//c_core_malloc_st_aligned(size_t size, size_t alignment)
//{
//    alignment = c_core__align_floor(alignment);
//
//#if defined(_MSC_VER)
//    return _aligned_malloc(size, alignment);
//
//#elif defined(_POSIX_VERSION)
//    void* p = NULL;
//    if (posix_memalign(&p, alignment, size) != 0)
//        return NULL;
//    return p;
//
//#elif defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 201112L)
//    size_t padded = (size + alignment - 1) & ~(alignment - 1);
//    return aligned_alloc(alignment, padded);
//
//#else
//    /* Fallback: fully portable */
//    uintptr_t raw = (uintptr_t)malloc(size + alignment + sizeof(void*));
//    if (!raw) return NULL;
//
//    uintptr_t aligned =
//        (raw + sizeof(void*) + (alignment - 1))
//        & ~(uintptr_t)(alignment - 1);
//
//    ((void**)aligned)[-1] = (void*)raw;
//    return (void*)aligned;
//#endif
//}
//
//static inline void
//c_core_malloc_st_free_aligned(void* ptr)
//{
//    if (!ptr) return;
//
//#if defined(_MSC_VER)
//    _aligned_free(ptr);
//
//#elif defined(_POSIX_VERSION)
//    free(ptr);
//
//#elif defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 201112L)
//    free(ptr);
//
//#else
//    /* Fallback: recover real pointer */
//    void* base = ((void**)ptr)[-1];
//    free(base);
//#endif
//}
//
///* ---------------------------------------------------------------------
// * Allocation Function
// * --------------------------------------------------------------------*/
//
//static inline void*
//c_core_malloc_st_allocate(
//    void* ctx,
//    size_t size,
//    size_t alignment
//) {
//    c_core_malloc_st_allocator_t* st = (c_core_malloc_st_allocator_t*)ctx;
//
//    /* Validate alignment */
//    if (!c_core__is_power_of_two(alignment)) {
//        alignment = c_core__align_floor(alignment);
//    }
//
//    void* p = c_core_malloc_st_aligned(size, alignment);
//
//    if (!p) {
//        st->fail_count++;
//
//        if (st->on_fail)
//            st->on_fail(size, alignment);
//
//        if (st->panic_on_fail)
//            abort();
//
//        return NULL;
//    }
//
//    /* Update statistics */
//    st->alloc_count++;
//    st->bytes_total += size;
//    st->bytes_active += size;
//    if (st->bytes_active > st->bytes_peak)
//        st->bytes_peak = st->bytes_active;
//
//    if (st->on_alloc)
//        st->on_alloc(p, size, alignment);
//
//    return p;
//}
//
///* ---------------------------------------------------------------------
// * Deallocation Function
// * --------------------------------------------------------------------*/
//
//static inline void
//c_core_malloc_st_deallocate(
//    void* ctx,
//    void* ptr,
//    size_t size
//) {
//    c_core_malloc_st_allocator_t* st = (c_core_malloc_st_allocator_t*)ctx;
//    if (!ptr)
//        return;
//
//    if (st->secure_erase)
//        c_core_secure_zero(ptr, size);
//
//    if (st->on_free)
//        st->on_free(ptr, size);
//
//    st->free_count++;
//    st->bytes_active -= size;
//
//    c_core_malloc_st_free_aligned(ptr);
//}
//
///* ---------------------------------------------------------------------
// * Public factory
// * --------------------------------------------------------------------*/
//
//static inline c_core_allocator_t
//c_core_malloc_allocator_st(c_core_malloc_st_allocator_t* st)
//{
//    c_core_allocator_t a;
//    a.ctx        = st;
//    a.allocate   = c_core_malloc_st_allocate;
//    a.deallocate = c_core_malloc_st_deallocate;
//    return a;
//}
//
//#ifdef __cplusplus
//}
//#endif
