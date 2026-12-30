//#pragma once
//
///* =====================================================================
// * c_core/memory/malloc_allocator_mt.h
// *
// * Enterprise‑grade malloc allocator (Mutex protected)
// *
// *  - Fully thread-safe
// *  - POSIX pthread / Win32 mutex support
// *  - Full statistics tracking
// *  - Optional secure erase
// *  - Panic on allocation failure
// *  - Allocation callbacks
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
//#ifdef _WIN32
//#include <windows.h>
//#else
//#include <pthread.h>
//#endif
//
//#ifdef __cplusplus
//extern "C" {
//#endif
//
//
///* ------------------------------------------------------------
// * Mutex abstraction
// * ------------------------------------------------------------*/
//
//#ifdef _WIN32
//
//typedef CRITICAL_SECTION c_core_mutex_t;
//
//static inline void c_core_mutex_init(c_core_mutex_t* m)
//{
//    InitializeCriticalSection(m);
//}
//
//static inline void c_core_mutex_lock(c_core_mutex_t* m)
//{
//    EnterCriticalSection(m);
//}
//
//static inline void c_core_mutex_unlock(c_core_mutex_t* m)
//{
//    LeaveCriticalSection(m);
//}
//
//static inline void c_core_mutex_destroy(c_core_mutex_t* m)
//{
//    DeleteCriticalSection(m);
//}
//
//#else
//
//typedef pthread_mutex_t c_core_mutex_t;
//
//static inline void c_core_mutex_init(c_core_mutex_t* m)
//{
//    pthread_mutex_init(m, NULL);
//}
//
//static inline void c_core_mutex_lock(c_core_mutex_t* m)
//{
//    pthread_mutex_lock(m);
//}
//
//static inline void c_core_mutex_unlock(c_core_mutex_t* m)
//{
//    pthread_mutex_unlock(m);
//}
//
//static inline void c_core_mutex_destroy(c_core_mutex_t* m)
//{
//    pthread_mutex_destroy(m);
//}
//
//#endif
//
//
///* ------------------------------------------------------------
// * Utility
// * ------------------------------------------------------------*/
//
//static inline int
//c_core__is_power_of_two(size_t x)
//{
//    return (x != 0) && ((x & (x - 1)) == 0);
//}
//
//static inline size_t
//c_core__align_floor(size_t a)
//{
//    return (a < sizeof(void*)) ? sizeof(void*) : a;
//}
//
//
///* ------------------------------------------------------------
// * Allocator State
// * ------------------------------------------------------------*/
//
//typedef struct c_core_malloc_mt_allocator
//{
//    c_core_mutex_t mutex;
//
//    /* statistics */
//    size_t alloc_count;
//    size_t free_count;
//    size_t bytes_active;
//    size_t bytes_peak;
//    size_t bytes_total;
//    size_t fail_count;
//
//    /* behaviour */
//    int panic_on_fail;
//    int secure_erase;
//
//    /* callbacks */
//    void (*on_alloc)(void* ptr, size_t size, size_t align);
//    void (*on_free)(void* ptr, size_t size);
//    void (*on_fail)(size_t size, size_t align);
//
//} c_core_malloc_mt_allocator_t;
//
//
///* ------------------------------------------------------------
// * Portable aligned allocation
// * ------------------------------------------------------------*/
//
//static inline void*
//c_core_malloc_mt_aligned(size_t size, size_t alignment)
//{
//    alignment = c_core__align_floor(alignment);
//
//#if defined(_MSC_VER)
//
//    return _aligned_malloc(size, alignment);
//
//#elif defined(_POSIX_VERSION)
//
//    void* p = NULL;
//    if (posix_memalign(&p, alignment, size) != 0)
//        return NULL;
//
//    return p;
//
//#elif defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 201112L)
//
//    size_t padded = (size + alignment - 1) & ~(alignment - 1);
//    return aligned_alloc(alignment, padded);
//
//#else
//
//    uintptr_t raw = (uintptr_t)malloc(size + alignment + sizeof(void*));
//    if (!raw)
//        return NULL;
//
//    uintptr_t aligned =
//        (raw + sizeof(void*) + (alignment - 1))
//        & ~(uintptr_t)(alignment - 1);
//
//    ((void**)aligned)[-1] = (void*)raw;
//
//    return (void*)aligned;
//
//#endif
//}
//
//static inline void
//c_core_malloc_mt_free_aligned(void* ptr)
//{
//    if (!ptr)
//        return;
//
//#if defined(_MSC_VER)
//
//    _aligned_free(ptr);
//
//#elif defined(_POSIX_VERSION)
//
//    free(ptr);
//
//#elif defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 201112L)
//
//    free(ptr);
//
//#else
//
//    void* base = ((void**)ptr)[-1];
//    free(base);
//
//#endif
//}
//
//
///* ------------------------------------------------------------
// * Allocation
// * ------------------------------------------------------------*/
//
//static inline void*
//c_core_malloc_mt_allocate(
//    void* ctx,
//    size_t size,
//    size_t alignment)
//{
//    c_core_malloc_mt_allocator_t* st =
//        (c_core_malloc_mt_allocator_t*)ctx;
//
//    if (!c_core__is_power_of_two(alignment))
//        alignment = c_core__align_floor(alignment);
//
//    void* p = c_core_malloc_mt_aligned(size, alignment);
//
//    c_core_mutex_lock(&st->mutex);
//
//    if (!p)
//    {
//        st->fail_count++;
//
//        if (st->on_fail)
//            st->on_fail(size, alignment);
//
//        c_core_mutex_unlock(&st->mutex);
//
//        if (st->panic_on_fail)
//            abort();
//
//        return NULL;
//    }
//
//    st->alloc_count++;
//    st->bytes_total += size;
//    st->bytes_active += size;
//
//    if (st->bytes_active > st->bytes_peak)
//        st->bytes_peak = st->bytes_active;
//
//    if (st->on_alloc)
//        st->on_alloc(p, size, alignment);
//
//    c_core_mutex_unlock(&st->mutex);
//
//    return p;
//}
//
//
///* ------------------------------------------------------------
// * Deallocation
// * ------------------------------------------------------------*/
//
//static inline void
//c_core_malloc_mt_deallocate(
//    void* ctx,
//    void* ptr,
//    size_t size)
//{
//    if (!ptr)
//        return;
//
//    c_core_malloc_mt_allocator_t* st =
//        (c_core_malloc_mt_allocator_t*)ctx;
//
//    if (st->secure_erase)
//        c_core_secure_zero(ptr, size);
//
//    c_core_mutex_lock(&st->mutex);
//
//    st->free_count++;
//    st->bytes_active -= size;
//
//    if (st->on_free)
//        st->on_free(ptr, size);
//
//    c_core_mutex_unlock(&st->mutex);
//
//    c_core_malloc_mt_free_aligned(ptr);
//}
//
//
///* ------------------------------------------------------------
// * Factory
// * ------------------------------------------------------------*/
//
//static inline c_core_allocator_t
//c_core_malloc_allocator_mt(
//    c_core_malloc_mt_allocator_t* st)
//{
//    c_core_allocator_t a;
//
//    a.ctx        = st;
//    a.allocate   = c_core_malloc_mt_allocate;
//    a.deallocate = c_core_malloc_mt_deallocate;
//
//    return a;
//}
//
//#ifdef __cplusplus
//}
//#endif
