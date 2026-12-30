//#pragma once
//
///* =====================================================================
// * c_core/memory/malloc_allocator_at.h
// *
// * Enterprise‑grade malloc allocator (Atomic counters)
// *
// *  - Lock‑free fast path
// *  - Atomic statistics
// *  - Optional callback mutex
// *  - Secure erase support
// *  - Panic on allocation failure
// *  - C11 atomics with portable fallback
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
//#if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 201112L)
//    #include <stdatomic.h>
//    #define C_CORE_HAVE_ATOMICS 1
//#else
//    #define C_CORE_HAVE_ATOMICS 0
//#endif
//
//#ifdef _WIN32
//    #include <windows.h>
//#else
//    #include <pthread.h>
//#endif
//
//#ifdef __cplusplus
//extern "C" {
//#endif
//
//
///* ------------------------------------------------------------
// * Atomic abstraction
// * ------------------------------------------------------------*/
//
//#if C_CORE_HAVE_ATOMICS
//
//    typedef _Atomic size_t c_core_atomic_size_t;
//
//    #define c_core_atomic_inc(x) atomic_fetch_add_explicit(&(x), 1, memory_order_relaxed)
//    #define c_core_atomic_dec(x) atomic_fetch_sub_explicit(&(x), 1, memory_order_relaxed)
//    #define c_core_atomic_add(x,v) atomic_fetch_add_explicit(&(x), (v), memory_order_relaxed)
//    #define c_core_atomic_sub(x,v) atomic_fetch_sub_explicit(&(x), (v), memory_order_relaxed)
//
//#else
//    /* Fallback: no atomics → behaves like ST */
//    typedef size_t c_core_atomic_size_t;
//
//    #define c_core_atomic_inc(x) ((x)++)
//    #define c_core_atomic_dec(x) ((x)--)
//    #define c_core_atomic_add(x,v) ((x)+=(v))
//    #define c_core_atomic_sub(x,v) ((x)-=(v))
//#endif
//
//
///* ------------------------------------------------------------
// * Lightweight mutex (callbacks only)
// * ------------------------------------------------------------*/
//
//#ifdef _WIN32
//
//typedef CRITICAL_SECTION c_core_cb_mutex_t;
//
//static inline void c_core_cb_mutex_init(c_core_cb_mutex_t* m)
//{
//    InitializeCriticalSection(m);
//}
//
//static inline void c_core_cb_mutex_lock(c_core_cb_mutex_t* m)
//{
//    EnterCriticalSection(m);
//}
//
//static inline void c_core_cb_mutex_unlock(c_core_cb_mutex_t* m)
//{
//    LeaveCriticalSection(m);
//}
//
//#else
//
//typedef pthread_mutex_t c_core_cb_mutex_t;
//
//static inline void c_core_cb_mutex_init(c_core_cb_mutex_t* m)
//{
//    pthread_mutex_init(m, NULL);
//}
//
//static inline void c_core_cb_mutex_lock(c_core_cb_mutex_t* m)
//{
//    pthread_mutex_lock(m);
//}
//
//static inline void c_core_cb_mutex_unlock(c_core_cb_mutex_t* m)
//{
//    pthread_mutex_unlock(m);
//}
//
//#endif
//
//
///* ------------------------------------------------------------
// * Utilities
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
//typedef struct c_core_malloc_at_allocator
//{
//    /* statistics (atomic) */
//    c_core_atomic_size_t alloc_count;
//    c_core_atomic_size_t free_count;
//    c_core_atomic_size_t bytes_active;
//    c_core_atomic_size_t bytes_peak;
//    c_core_atomic_size_t bytes_total;
//    c_core_atomic_size_t fail_count;
//
//    /* behaviour */
//    int panic_on_fail;
//    int secure_erase;
//
//    /* callbacks */
//    c_core_cb_mutex_t cb_mutex;
//    void (*on_alloc)(void* ptr, size_t size, size_t align);
//    void (*on_free)(void* ptr, size_t size);
//    void (*on_fail)(size_t size, size_t align);
//
//} c_core_malloc_at_allocator_t;
//
//
///* ------------------------------------------------------------
// * Portable aligned allocation
// * ------------------------------------------------------------*/
//
//static inline void*
//c_core_malloc_at_aligned(size_t size, size_t alignment)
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
//    return (void*)aligned;
//
//#endif
//}
//
//static inline void
//c_core_malloc_at_free_aligned(void* ptr)
//{
//    if (!ptr)
//        return;
//
//#if defined(_MSC_VER)
//    _aligned_free(ptr);
//#elif defined(_POSIX_VERSION)
//    free(ptr);
//#elif defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 201112L)
//    free(ptr);
//#else
//    free(((void**)ptr)[-1]);
//#endif
//}
//
//
///* ------------------------------------------------------------
// * Allocation
// * ------------------------------------------------------------*/
//
//static inline void*
//c_core_malloc_at_allocate(
//    void* ctx,
//    size_t size,
//    size_t alignment)
//{
//    c_core_malloc_at_allocator_t* st =
//        (c_core_malloc_at_allocator_t*)ctx;
//
//    if (!c_core__is_power_of_two(alignment))
//        alignment = c_core__align_floor(alignment);
//
//    void* p = c_core_malloc_at_aligned(size, alignment);
//
//    if (!p)
//    {
//        c_core_atomic_inc(st->fail_count);
//
//        if (st->on_fail)
//        {
//            c_core_cb_mutex_lock(&st->cb_mutex);
//            st->on_fail(size, alignment);
//            c_core_cb_mutex_unlock(&st->cb_mutex);
//        }
//
//        if (st->panic_on_fail)
//            abort();
//
//        return NULL;
//    }
//
//    c_core_atomic_inc(st->alloc_count);
//    c_core_atomic_add(st->bytes_total, size);
//
//    size_t active =
//        c_core_atomic_add(st->bytes_active, size) + size;
//
//    /* peak update (benign race allowed) */
//    if (active > st->bytes_peak)
//        st->bytes_peak = active;
//
//    if (st->on_alloc)
//    {
//        c_core_cb_mutex_lock(&st->cb_mutex);
//        st->on_alloc(p, size, alignment);
//        c_core_cb_mutex_unlock(&st->cb_mutex);
//    }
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
//c_core_malloc_at_deallocate(
//    void* ctx,
//    void* ptr,
//    size_t size)
//{
//    if (!ptr)
//        return;
//
//    c_core_malloc_at_allocator_t* st =
//        (c_core_malloc_at_allocator_t*)ctx;
//
//    if (st->secure_erase)
//        c_core_secure_zero(ptr, size);
//
//    c_core_atomic_inc(st->free_count);
//    c_core_atomic_sub(st->bytes_active, size);
//
//    if (st->on_free)
//    {
//        c_core_cb_mutex_lock(&st->cb_mutex);
//        st->on_free(ptr, size);
//        c_core_cb_mutex_unlock(&st->cb_mutex);
//    }
//
//    c_core_malloc_at_free_aligned(ptr);
//}
//
//
///* ------------------------------------------------------------
// * Factory
// * ------------------------------------------------------------*/
//
//static inline c_core_allocator_t
//c_core_malloc_allocator_at(
//    c_core_malloc_at_allocator_t* st)
//{
//    c_core_allocator_t a;
//
//    c_core_cb_mutex_init(&st->cb_mutex);
//
//    a.ctx        = st;
//    a.allocate   = c_core_malloc_at_allocate;
//    a.deallocate = c_core_malloc_at_deallocate;
//
//    return a;
//}
//
//#ifdef __cplusplus
//}
//#endif
