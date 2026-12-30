#ifndef CFJ_STDDEF_H
#define CFJ_STDDEF_H

/*
 * cfj_stddef.h
 *
 * Portable wrapper for <stddef.h>.
 *
 * <stddef.h> is part of ISO C since C89/C90 and provides:
 * - size_t
 * - ptrdiff_t
 * - wchar_t
 * - NULL
 * - offsetof
 *
 * Default behavior:
 * - use the compiler-provided standard <stddef.h>
 *
 * Fallback behavior:
 * - define CFJ_STDDEF_USE_FALLBACK only for broken/non-conforming embedded
 *   toolchains that do not provide a usable <stddef.h>.
 */

#ifndef CFJ_STDDEF_USE_FALLBACK

#include <stddef.h>

#else

 /*
  * Fallback mode.
  *
  * Use only when the target compiler does not provide <stddef.h>.
  * On any standard C89+ compiler, prefer the system <stddef.h>.
  */

  /* ========================================================================== */
  /* NULL                                                                       */
  /* ========================================================================== */

#ifndef NULL
#	if defined(__cplusplus)
#		define NULL 0
#	else
#		define NULL ((void *)0)
#	endif
#endif

/* ========================================================================== */
/* size_t                                                                     */
/* ========================================================================== */

#ifndef CFJ_SIZE_T_DEFINED
#define CFJ_SIZE_T_DEFINED

#	if defined(__SIZE_TYPE__)
typedef __SIZE_TYPE__ size_t;
#	elif defined(_WIN64)
typedef unsigned __int64 size_t;
#	elif defined(_MSC_VER)
typedef unsigned int size_t;
#	elif defined(__x86_64__) || defined(__aarch64__) || defined(__LP64__)
typedef unsigned long size_t;
#	else
typedef unsigned int size_t;
#	endif

#endif /* CFJ_SIZE_T_DEFINED */

/* ========================================================================== */
/* ptrdiff_t                                                                  */
/* ========================================================================== */

#ifndef CFJ_PTRDIFF_T_DEFINED
#define CFJ_PTRDIFF_T_DEFINED

#	if defined(__PTRDIFF_TYPE__)
typedef __PTRDIFF_TYPE__ ptrdiff_t;
#	elif defined(_WIN64)
typedef __int64 ptrdiff_t;
#	elif defined(_MSC_VER)
typedef int ptrdiff_t;
#	elif defined(__x86_64__) || defined(__aarch64__) || defined(__LP64__)
typedef long ptrdiff_t;
#	else
typedef int ptrdiff_t;
#	endif

#endif /* CFJ_PTRDIFF_T_DEFINED */

/* ========================================================================== */
/* wchar_t                                                                    */
/* ========================================================================== */

#ifndef CFJ_WCHAR_T_DEFINED
#define CFJ_WCHAR_T_DEFINED

#	if defined(__cplusplus)
/*
 * wchar_t is a built-in type in C++.
 * Do not typedef it.
 */
#	elif defined(__WCHAR_TYPE__)
typedef __WCHAR_TYPE__ wchar_t;
#	elif defined(_MSC_VER)
typedef unsigned short wchar_t;
#	else
typedef int wchar_t;
#	endif

#endif /* CFJ_WCHAR_T_DEFINED */

/* ========================================================================== */
/* offsetof                                                                   */
/* ========================================================================== */

#ifndef offsetof
#define offsetof(type, member) ((size_t)&(((type *)0)->member))
#endif

#endif /* CFJ_STDDEF_USE_FALLBACK */

#endif /* CFJ_STDDEF_H */
