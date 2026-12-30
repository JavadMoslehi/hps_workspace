#ifndef CFJ_FEATURE_H
#define CFJ_FEATURE_H

#include <newapp/sdk/cfj/cfj_config/cfj_c_lang.h>
#include <newapp/sdk/cfj/cfj_config/cfj_compiler.h>

/*
 * cfj_feature.h
 *
 * Language and compiler feature detection.
 */

#if CFJ_C_LANG_99
#   define CFJ_HAS_C99_INLINE 1
#   define CFJ_HAS_COMPOUND_LITERAL 1
#   define CFJ_HAS_VARIADIC_MACRO 1
#else
#   define CFJ_HAS_C99_INLINE 0
#   define CFJ_HAS_COMPOUND_LITERAL 0
#   define CFJ_HAS_VARIADIC_MACRO 0
#endif

#if CFJ_C_LANG_11
#   define CFJ_HAS_STATIC_ASSERT 1
#   define CFJ_HAS_THREAD_LOCAL 1
#   define CFJ_HAS_ALIGNAS 1
#   define CFJ_HAS_ALIGNOF 1
#else
#   define CFJ_HAS_STATIC_ASSERT 0
#   define CFJ_HAS_THREAD_LOCAL 0
#   define CFJ_HAS_ALIGNAS 0
#   define CFJ_HAS_ALIGNOF 0
#endif

#if CFJ_C_LANG_23
#   define CFJ_HAS_C23_BOOL 1
#else
#   define CFJ_HAS_C23_BOOL 0
#endif

#if CFJ_COMPILER_GCC || CFJ_COMPILER_CLANG
#   define CFJ_HAS_GNU_ATTRIBUTE 1
#   define CFJ_HAS_GNU_STATEMENT_EXPR 1
#else
#   define CFJ_HAS_GNU_ATTRIBUTE 0
#   define CFJ_HAS_GNU_STATEMENT_EXPR 0
#endif

#if CFJ_COMPILER_GCC && !defined(__cplusplus)
#   define CFJ_HAS_GNU_NESTED_FUNCTION 1
#else
#   define CFJ_HAS_GNU_NESTED_FUNCTION 0
#endif

#if CFJ_HAS_GNU_STATEMENT_EXPR && CFJ_HAS_GNU_NESTED_FUNCTION
#   define CFJ_HAS_ANONYMOUS_LAMBDA 1
#else
#   define CFJ_HAS_ANONYMOUS_LAMBDA 0
#endif

#if CFJ_HAS_BUILTIN(__builtin_expect) || CFJ_COMPILER_GCC
#   define CFJ_HAS_BUILTIN_EXPECT 1
#else
#   define CFJ_HAS_BUILTIN_EXPECT 0
#endif

#if CFJ_HAS_BUILTIN(__builtin_unreachable) || CFJ_COMPILER_GCC
#   define CFJ_HAS_BUILTIN_UNREACHABLE 1
#else
#   define CFJ_HAS_BUILTIN_UNREACHABLE 0
#endif

#endif /* CFJ_FEATURE_H */
