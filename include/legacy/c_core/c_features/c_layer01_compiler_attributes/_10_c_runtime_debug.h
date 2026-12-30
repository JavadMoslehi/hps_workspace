#ifndef _10_C_RUNTIME_DEBUG_H_
#define _10_C_RUNTIME_DEBUG_H_

#include "_09_c_compiler_attributes.h"
#include "_08_c_bool_type.h"
#include <stdio.h>
#include <stdlib.h>

/*
 * Runtime debugging & panic utilities.
 *
 * Provides:
 *   foundation_panic(msg)
 *   foundation_debug_assert(expr)
 *   C_ASSERT_OR_PANIC(expr)
 */

/*──────────────────────────────────────────*/
/* panic()                                   */
/*──────────────────────────────────────────*/

C_NORETURN
static inline void foundation_panic(const char* msg)
{
    fprintf(stderr, "PANIC: %s\n", msg);
    fflush(stderr);
    abort();
}

/*──────────────────────────────────────────*/
/* debug assert                               */
/*──────────────────────────────────────────*/

#if !defined(NDEBUG)
#  define foundation_debug_assert(expr)                                 \
    do {                                                                \
        if (!(expr)) {                                                  \
            fprintf(stderr,                                             \
                "ASSERTION FAILED: %s\nFile: %s\nLine: %d\n",           \
                #expr, __FILE__, __LINE__);                             \
            abort();                                                    \
        }                                                               \
    } while (0)
#else
#  define foundation_debug_assert(expr) do { (void)sizeof(expr); } while (0)
#endif

/*──────────────────────────────────────────*/
/* always-on assert (never removed)           */
/*──────────────────────────────────────────*/

#define C_ASSERT_OR_PANIC(expr)                                         \
    do {                                                                \
        if (!(expr)) {                                                  \
            foundation_panic("Assertion failed: " #expr);               \
        }                                                               \
    } while (0)

#endif /* _10_C_RUNTIME_DEBUG_H_ */
