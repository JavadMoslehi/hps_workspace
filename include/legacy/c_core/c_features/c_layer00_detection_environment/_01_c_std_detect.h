#ifndef _01_C_STD_DETECT_H_
#define _01_C_STD_DETECT_H_

/*
 * Detect active C language standard level.
 *
 * Exposes:
 *   C_STD_VERSION
 *   C_STD_C89
 *   C_STD_C90
 *   C_STD_C95
 *   C_STD_C99
 *   C_STD_C11
 *   C_STD_C17
 *   C_STD_C23
 *
 * Convenience predicates:
 *   C_HAS_C99
 *   C_HAS_C11
 *   C_HAS_C17
 *   C_HAS_C23
 */

#if defined(__STDC_VERSION__)
#  define C_STD_VERSION __STDC_VERSION__
#else
#  define C_STD_VERSION 0L
#endif

#define C_STD_C89 0L
#define C_STD_C90 0L
#define C_STD_C95 199409L
#define C_STD_C99 199901L
#define C_STD_C11 201112L
#define C_STD_C17 201710L
#define C_STD_C23 202311L

#if (C_STD_VERSION >= C_STD_C99)
#  define C_HAS_C99 1
#else
#  define C_HAS_C99 0
#endif

#if (C_STD_VERSION >= C_STD_C11)
#  define C_HAS_C11 1
#else
#  define C_HAS_C11 0
#endif

#if (C_STD_VERSION >= C_STD_C17)
#  define C_HAS_C17 1
#else
#  define C_HAS_C17 0
#endif

#if (C_STD_VERSION >= C_STD_C23)
#  define C_HAS_C23 1
#else
#  define C_HAS_C23 0
#endif

#endif /* _01_C_STD_DETECT_H_ */
