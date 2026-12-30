#ifndef _04_C_LANG_FEATURES_H_
#define _04_C_LANG_FEATURES_H_

#include "_01_c_std_detect.h"
#include "_02_c_compiler_detect.h"

/*
 * Language / compiler feature detection.
 *
 * Exposes:
 *   C_HAS_STATIC_ASSERT
 *   C_HAS_THREAD_LOCAL
 *   C_HAS_COMPOUND_LITERALS
 *   C_HAS_DESIGNATED_INITIALIZERS
 *   C_HAS_STATEMENT_EXPRESSIONS
 *   C_HAS_TYPEOF
 *   C_HAS_BUILTIN_EXPECT
 *   C_HAS_BUILTIN_TYPES_COMPATIBLE_P
 *   C_HAS_BUILTIN_CHOOSE_EXPR
 *   C_HAS_LAMBDA_MACRO_SUPPORT
 */

#if C_HAS_C11
#  define C_HAS_STATIC_ASSERT 1
#else
#  define C_HAS_STATIC_ASSERT 0
#endif

#if C_HAS_C11
#  define C_HAS_THREAD_LOCAL 1
#elif defined(__STDC_NO_THREADS__)
#  define C_HAS_THREAD_LOCAL 0
#elif C_COMPILER_MSVC
#  define C_HAS_THREAD_LOCAL 1
#elif C_COMPILER_GCC || C_COMPILER_CLANG
#  define C_HAS_THREAD_LOCAL 1
#else
#  define C_HAS_THREAD_LOCAL 0
#endif

#if C_HAS_C99 || C_COMPILER_GCC || C_COMPILER_CLANG
#  define C_HAS_COMPOUND_LITERALS 1
#else
#  define C_HAS_COMPOUND_LITERALS 0
#endif

#if C_HAS_C99 || C_COMPILER_GCC || C_COMPILER_CLANG
#  define C_HAS_DESIGNATED_INITIALIZERS 1
#else
#  define C_HAS_DESIGNATED_INITIALIZERS 0
#endif

#if C_COMPILER_GCC || C_COMPILER_CLANG || C_COMPILER_ARMCLANG
#  define C_HAS_STATEMENT_EXPRESSIONS 1
#else
#  define C_HAS_STATEMENT_EXPRESSIONS 0
#endif

#if C_COMPILER_GCC || C_COMPILER_CLANG || C_COMPILER_ARMCLANG
#  define C_HAS_TYPEOF 1
#else
#  define C_HAS_TYPEOF 0
#endif

#if C_COMPILER_GCC || C_COMPILER_CLANG || C_COMPILER_ARMCLANG
#  define C_HAS_BUILTIN_EXPECT 1
#else
#  define C_HAS_BUILTIN_EXPECT 0
#endif

#if C_COMPILER_GCC || C_COMPILER_CLANG || C_COMPILER_ARMCLANG
#  define C_HAS_BUILTIN_TYPES_COMPATIBLE_P 1
#  define C_HAS_BUILTIN_CHOOSE_EXPR 1
#else
#  define C_HAS_BUILTIN_TYPES_COMPATIBLE_P 0
#  define C_HAS_BUILTIN_CHOOSE_EXPR 0
#endif

#if C_HAS_STATEMENT_EXPRESSIONS && C_HAS_TYPEOF
#  define C_HAS_LAMBDA_MACRO_SUPPORT 1
#else
#  define C_HAS_LAMBDA_MACRO_SUPPORT 0
#endif

#if C_HAS_THREAD_LOCAL
#  if C_HAS_C11
#    define C_THREAD_LOCAL _Thread_local
#  elif C_COMPILER_MSVC
#    define C_THREAD_LOCAL __declspec(thread)
#  elif C_COMPILER_GCC || C_COMPILER_CLANG || C_COMPILER_ARMCLANG
#    define C_THREAD_LOCAL __thread
#  else
#    define C_THREAD_LOCAL
#  endif
#else
#  define C_THREAD_LOCAL
#endif

#if C_HAS_STATIC_ASSERT
#  define C_STATIC_ASSERT(expr, msg) _Static_assert((expr), msg)
#else
#  define C_STATIC_ASSERT(expr, msg) typedef char c_static_assertion__[(expr) ? 1 : -1]
#endif

#endif /* _04_C_LANG_FEATURES_H_ */
