#ifndef _11B_C_MEMORY_UTILS_H_
#define _11B_C_MEMORY_UTILS_H_

#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdint.h>

/*──────────────────────────────────────────*/
/* pointer validation                       */
/*──────────────────────────────────────────*/

static inline int memory_is_valid(const void* ptr)
{
    return ptr != NULL;
}

/*──────────────────────────────────────────*/
/* allocation helpers                       */
/*──────────────────────────────────────────*/

static inline void* memory_alloc(size_t count, size_t size)
{
    if (count == 0 || size == 0)
        return NULL;

    return calloc(count, size);
}

static inline void memory_delete(void* ptr)
{
    if (ptr)
        free(ptr);
}

#define memory_new(type) \
    ((type*)memory_alloc(1, sizeof(type)))

/*──────────────────────────────────────────*/
/* resize with zero init                    */
/*──────────────────────────────────────────*/

static inline void* memory_resize(void* ptr,
                                  size_t old_count,
                                  size_t new_count,
                                  size_t elem_size)
{
    if (!ptr)
        return memory_alloc(new_count, elem_size);

    void* new_ptr = realloc(ptr, new_count * elem_size);
    if (!new_ptr)
        return NULL;

    if (new_count > old_count) {
        size_t diff = (new_count - old_count) * elem_size;
        memset((char*)new_ptr + old_count * elem_size, 0, diff);
    }

    return new_ptr;
}

#define memory_renew(ptr, oldc, newc) \
    memory_resize((ptr), (oldc), (newc), sizeof(*(ptr)))

/*──────────────────────────────────────────*/
/* memory ops                               */
/*──────────────────────────────────────────*/

#define memory_clear(ptr, count) \
    memset((ptr), 0, (count) * sizeof(*(ptr)))

#define memory_copy(dst, src, count) \
    memcpy((dst), (src), (count) * sizeof(*(dst)))

#define memory_move(dst, src, count) \
    memmove((dst), (src), (count) * sizeof(*(dst)))

#define memory_compare(a, b, count) \
    memcmp((a), (b), (count) * sizeof(*(a)))

/*──────────────────────────────────────────*/
/* duplicate                                */
/*──────────────────────────────────────────*/

static inline void* memory_duplicate(const void* src,
                                     size_t count,
                                     size_t elem_size)
{
    void* dst = memory_alloc(count, elem_size);
    if (!dst)
        return NULL;

    memcpy(dst, src, count * elem_size);
    return dst;
}

/*──────────────────────────────────────────*/
/* swap                                     */
/*──────────────────────────────────────────*/

static inline void memory_swap(void* a,
                               void* b,
                               size_t size)
{
    unsigned char tmp[256];

    while (size > 0) {
        size_t chunk = size > sizeof(tmp) ? sizeof(tmp) : size;

        memcpy(tmp, a, chunk);
        memcpy(a, b, chunk);
        memcpy(b, tmp, chunk);

        a = (unsigned char*)a + chunk;
        b = (unsigned char*)b + chunk;
        size -= chunk;
    }
}

/*──────────────────────────────────────────*/
/* constant-time compare                    */
/*──────────────────────────────────────────*/

static inline int memory_equal_const(const void* a,
                                     const void* b,
                                     size_t size)
{
    const uint8_t* pa = (const uint8_t*)a;
    const uint8_t* pb = (const uint8_t*)b;

    uint8_t result = 0;

    for (size_t i = 0; i < size; ++i)
        result |= pa[i] ^ pb[i];

    return result == 0;
}

/*──────────────────────────────────────────*/
/* secure clear                             */
/*──────────────────────────────────────────*/

static inline void memory_secure_clear(void* ptr, size_t size)
{
    volatile unsigned char* p = (volatile unsigned char*)ptr;

    while (size--)
        *p++ = 0;
}

/*──────────────────────────────────────────*/
/* c-string helpers                         */
/*──────────────────────────────────────────*/

static inline size_t cstr__strlen(const char* s)
{
    return s ? strlen(s) : 0;
}

static inline int cstr__vsnprintf_compat(char* buffer,
                                         size_t size,
                                         const char* fmt,
                                         va_list args)
{
#if defined(_MSC_VER)
    return vsnprintf_s(buffer, size, _TRUNCATE, fmt, args);
#else
    return vsnprintf(buffer, size, fmt, args);
#endif
}

#endif /* _11B_C_MEMORY_UTILS_H_ */
