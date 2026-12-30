#ifndef _09_C_COMPILER_ATTRIBUTES_H_
#define _09_C_COMPILER_ATTRIBUTES_H_

#include "_02_c_compiler_detect.h"
#include "_04_c_lang_features.h"

/*
 * Portable compiler attributes.
 *
 * Provided attributes:
 *   C_ALWAYS_INLINE
 *   C_NEVER_INLINE
 *   C_NORETURN
 *   C_UNUSED
 *   C_USED
 *   C_PURE
 *   C_CONSTFUNC
 *   C_NONNULL(...)
 *   C_PACKED
 *   C_ALIGNED(n)
 *   C_MAYBE_UNUSED
 *
 * Builtins:
 *   C_LIKELY(x)
 *   C_UNLIKELY(x)
 */

/*──────────────────────────────────────────*/
/* Inline / noinline                        */
/*──────────────────────────────────────────*/

#if C_COMPILER_GCC || C_COMPILER_CLANG || C_COMPILER_ARMCLANG
#  define C_ALWAYS_INLINE __attribute__((always_inline)) inline
#  define C_NEVER_INLINE  __attribute__((noinline))
#elif C_COMPILER_MSVC
#  define C_ALWAYS_INLINE __forceinline
#  define C_NEVER_INLINE __declspec(noinline)
#else
#  define C_ALWAYS_INLINE inline
#  define C_NEVER_INLINE
#endif

/*──────────────────────────────────────────*/
/* noreturn                                 */
/*──────────────────────────────────────────*/

#if C_COMPILER_GCC || C_COMPILER_CLANG || C_COMPILER_ARMCLANG
#  define C_NORETURN __attribute__((noreturn))
#elif C_COMPILER_MSVC
#  define C_NORETURN __declspec(noreturn)
#else
#  define C_NORETURN
#endif

/*──────────────────────────────────────────*/
/* unused / used                             */
/*──────────────────────────────────────────*/

#if C_COMPILER_GCC || C_COMPILER_CLANG
#  define C_UNUSED __attribute__((unused))
#  define C_USED   __attribute__((used))
#else
#  define C_UNUSED
#  define C_USED
#endif

/*──────────────────────────────────────────*/
/* pure / const                              */
/*──────────────────────────────────────────*/

#if C_COMPILER_GCC || C_COMPILER_CLANG
#  define C_PURE __attribute__((pure))
#  define C_CONSTFUNC __attribute__((const))
#else
#  define C_PURE
#  define C_CONSTFUNC
#endif

/*──────────────────────────────────────────*/
/* nonnull                                    */
/*──────────────────────────────────────────*/

#if C_COMPILER_GCC || C_COMPILER_CLANG
#  define C_NONNULL(...) __attribute__((nonnull(__VA_ARGS__)))
#else
#  define C_NONNULL(...)
#endif

/*──────────────────────────────────────────*/
/* packed / aligned                           */
/*──────────────────────────────────────────*/

#if C_COMPILER_GCC || C_COMPILER_CLANG || C_COMPILER_ARMCLANG
#  define C_PACKED __attribute__((packed))
#  define C_ALIGNED(n) __attribute__((aligned(n)))
#elif C_COMPILER_MSVC
#  define C_PACKED
#  define C_ALIGNED(n) __declspec(align(n))
#else
#  define C_PACKED
#  define C_ALIGNED(n)
#endif

/*──────────────────────────────────────────*/
/* maybe_unused                               */
/*──────────────────────────────────────────*/

#if C_COMPILER_GCC || C_COMPILER_CLANG
#  define C_MAYBE_UNUSED __attribute__((unused))
#elif C_COMPILER_MSVC
#  define C_MAYBE_UNUSED __pragma(warning(suppress:4100 4101))
#else
#  define C_MAYBE_UNUSED
#endif

/*──────────────────────────────────────────*/
/* branch prediction                          */
/*──────────────────────────────────────────*/

#if C_HAS_BUILTIN_EXPECT
#  define C_LIKELY(x)   __builtin_expect(!!(x), 1)
#  define C_UNLIKELY(x) __builtin_expect(!!(x), 0)
#else
#  define C_LIKELY(x)   (x)
#  define C_UNLIKELY(x) (x)
#endif

#endif /* _09_C_COMPILER_ATTRIBUTES_H_ */
