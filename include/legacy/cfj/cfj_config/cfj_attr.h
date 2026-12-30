#ifndef CFJ_ATTR_H
#define CFJ_ATTR_H

#include <cfj/cfj_config/cfj_feature.h>

/*
 * cfj_attr.h
 *
 * Portable compiler attributes and language helper macros.
 */

#ifndef cfj_join_impl
#   define cfj_join_impl(a, b) a##b
#endif

#ifndef cfj_join
#   define cfj_join(a, b) cfj_join_impl(a, b)
#endif

#ifndef cfj_inline
#   if defined(__cplusplus)
#       define cfj_inline inline
#   elif CFJ_C_LANG_99
#       define cfj_inline inline
#   elif CFJ_COMPILER_GCC || CFJ_COMPILER_CLANG
#       define cfj_inline __inline__
#   elif CFJ_COMPILER_MSVC
#       define cfj_inline __inline
#   else
#       define cfj_inline
#   endif
#endif

#ifndef cfj_static_inline
#   define cfj_static_inline static cfj_inline
#endif

#ifndef CFJ_ALWAYS_INLINE
#   if CFJ_COMPILER_GCC || CFJ_COMPILER_CLANG
#       define CFJ_ALWAYS_INLINE static cfj_inline __attribute__((always_inline))
#   elif CFJ_COMPILER_MSVC
#       define CFJ_ALWAYS_INLINE static __forceinline
#   else
#       define CFJ_ALWAYS_INLINE static cfj_inline
#   endif
#endif

#ifndef CFJ_NORETURN
#   if CFJ_C_LANG_11
#       define CFJ_NORETURN _Noreturn
#   elif CFJ_COMPILER_GCC || CFJ_COMPILER_CLANG
#       define CFJ_NORETURN __attribute__((noreturn))
#   elif CFJ_COMPILER_MSVC
#       define CFJ_NORETURN __declspec(noreturn)
#   else
#       define CFJ_NORETURN
#   endif
#endif

#ifndef CFJ_UNUSED
#   if CFJ_COMPILER_GCC || CFJ_COMPILER_CLANG
#       define CFJ_UNUSED __attribute__((unused))
#   else
#       define CFJ_UNUSED
#   endif
#endif

#ifndef cfj_unused_param
#   define cfj_unused_param(x) ((void)(x))
#endif

#ifndef CFJ_DEPRECATED
#   if CFJ_COMPILER_GCC || CFJ_COMPILER_CLANG
#       define CFJ_DEPRECATED __attribute__((deprecated))
#   elif CFJ_COMPILER_MSVC
#       define CFJ_DEPRECATED __declspec(deprecated)
#   else
#       define CFJ_DEPRECATED
#   endif
#endif

#ifndef CFJ_STATIC_ASSERT
#   if defined(__cplusplus) && (__cplusplus >= 201103L)
#       define CFJ_STATIC_ASSERT(expr, msg) static_assert((expr), msg)
#   elif CFJ_C_LANG_11
#       define CFJ_STATIC_ASSERT(expr, msg) _Static_assert((expr), msg)
#   else
#       define CFJ_STATIC_ASSERT(expr, msg) \
            typedef char CFJ_JOIN(cfj_static_assert_, __LINE__)[(expr) ? 1 : -1]
#   endif
#endif

#ifndef CFJ_THREAD_LOCAL
#   if defined(__cplusplus) && (__cplusplus >= 201103L)
#       define CFJ_THREAD_LOCAL thread_local
#   elif CFJ_C_LANG_11
#       define CFJ_THREAD_LOCAL _Thread_local
#   elif CFJ_COMPILER_MSVC
#       define CFJ_THREAD_LOCAL __declspec(thread)
#   elif CFJ_COMPILER_GCC || CFJ_COMPILER_CLANG
#       define CFJ_THREAD_LOCAL __thread
#   else
#       define CFJ_THREAD_LOCAL
#   endif
#endif

#ifndef CFJ_UNREACHABLE
#   if CFJ_HAS_BUILTIN_UNREACHABLE
#       define CFJ_UNREACHABLE() __builtin_unreachable()
#   elif CFJ_COMPILER_MSVC
#       define CFJ_UNREACHABLE() __assume(0)
#   else
#       define CFJ_UNREACHABLE() ((void)0)
#   endif
#endif

#endif /* CFJ_ATTR_H */
