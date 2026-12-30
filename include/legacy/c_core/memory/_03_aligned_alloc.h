#pragma once
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================
 * Cross‑platform aligned allocation
 * ============================================================ */

/* ------------------------------------------------------------
 * Windows implementation
 * ------------------------------------------------------------ */
#if defined(_WIN32)

#include <malloc.h>

static inline void*
c_core_malloc_aligned(size_t alignment, size_t size)
{
    return _aligned_malloc(size, alignment);
}

static inline void
c_core_free_aligned(void* p)
{
    _aligned_free(p);
}


/* ------------------------------------------------------------
 * POSIX implementation (Linux/macOS)
 * ------------------------------------------------------------ */
#elif defined(_POSIX_VERSION)

static inline void*
c_core_malloc_aligned(size_t alignment, size_t size)
{
    void* p = NULL;
    if (posix_memalign(&p, alignment, size) != 0)
        return NULL;
    return p;
}

static inline void
c_core_free_aligned(void* p)
{
    free(p);
}


/* ------------------------------------------------------------
 * Fallback implementation — portable pure C
 * ------------------------------------------------------------ */
#else

/*
 * Allocates extra memory to realign manually.
 * Layout:
 *   raw_ptr ----> [original malloc ptr][padding][aligned ptr]
 * We store original malloc pointer 1 word before aligned block.
 */

static inline void*
c_core_malloc_aligned(size_t alignment, size_t size)
{
    if (alignment < sizeof(void*))
        alignment = sizeof(void*);

    size_t total = size + alignment + sizeof(void*);
    void* raw = malloc(total);
    if (!raw) return NULL;

    uintptr_t base = (uintptr_t)raw + sizeof(void*);
    uintptr_t aligned = (base + (alignment - 1)) & ~(uintptr_t)(alignment - 1);

    ((void**)aligned)[-1] = raw; /* store original ptr */
    return (void*)aligned;
}

static inline void
c_core_free_aligned(void* aligned)
{
    if (!aligned)
        return;
    void* raw = ((void**)aligned)[-1];
    free(raw);
}

#endif /* fallback */

#ifdef __cplusplus
}
#endif
