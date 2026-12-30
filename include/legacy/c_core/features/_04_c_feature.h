#pragma once
//======================================================================================================================
#ifdef __cplusplus
extern "C" {
#endif
//======================================================================================================================

#include "_02_c_feature_check.h"


/* inline */

#if C_LANG_99
#define C_INLINE inline
#else
#if C_COMPILER_MSVC
#define C_INLINE __inline
#else
#define C_INLINE inline
#endif
#endif


/* noreturn */

#if __has_attribute(noreturn)
#define C_NORETURN __attribute__((noreturn))
#elif C_COMPILER_MSVC
#define C_NORETURN __declspec(noreturn)
#else
#define C_NORETURN
#endif


/* always inline */

#if __has_attribute(always_inline)
#define C_ALWAYS_INLINE inline __attribute__((always_inline))
#elif C_COMPILER_MSVC
#define C_ALWAYS_INLINE __forceinline
#else
#define C_ALWAYS_INLINE inline
#endif


/* static assert */

#if C_HAS_STATIC_ASSERT
#define C_STATIC_ASSERT(expr,msg) _Static_assert(expr,msg)
#else
#define C_STATIC_ASSERT(expr,msg) typedef char static_assert_##msg[(expr)?1:-1]
#endif



//======================================================================================================================
#ifdef __cplusplus
}
#endif
//======================================================================================================================
