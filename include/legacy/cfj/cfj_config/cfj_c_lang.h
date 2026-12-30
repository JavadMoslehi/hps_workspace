#ifndef CFJ_C_LANG_H
#define CFJ_C_LANG_H

/*
 * cfj_c_lang.h
 *
 * C language standard detection helpers.
 *
 * Notes:
 * - __STDC_VERSION__ is not defined in C89/C90.
 * - C95 reports 199409L.
 * - C99 reports 199901L.
 * - C11 reports 201112L.
 * - C17/C18 reports 201710L.
 * - C23 final commonly reports 202311L.
 */

#if defined(__STDC_VERSION__)
#   define CFJ_STDC_VERSION __STDC_VERSION__
#else
#   define CFJ_STDC_VERSION 0L
#endif

#if defined(__cplusplus)
#   define CFJ_LANG_CPP 1
#else
#   define CFJ_LANG_CPP 0
#endif

#if !defined(__cplusplus)
#   define CFJ_LANG_C 1
#else
#   define CFJ_LANG_C 0
#endif

#if CFJ_LANG_C && !defined(__STDC_VERSION__)
#   define CFJ_C_LANG_90 1
#else
#   define CFJ_C_LANG_90 0
#endif

#if CFJ_LANG_C && defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199409L)
#   define CFJ_C_LANG_95 1
#else
#   define CFJ_C_LANG_95 0
#endif

#if CFJ_LANG_C && defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
#   define CFJ_C_LANG_99 1
#else
#   define CFJ_C_LANG_99 0
#endif

#if CFJ_LANG_C && defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 201112L)
#   define CFJ_C_LANG_11 1
#else
#   define CFJ_C_LANG_11 0
#endif

#if CFJ_LANG_C && defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 201710L)
#   define CFJ_C_LANG_17 1
#else
#   define CFJ_C_LANG_17 0
#endif

#if CFJ_LANG_C && defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 202311L)
#   define CFJ_C_LANG_23 1
#else
#   define CFJ_C_LANG_23 0
#endif

#if CFJ_LANG_C && defined(__STDC_VERSION__) && (__STDC_VERSION__ > 201710L)
#   define CFJ_C_LANG_2X 1
#else
#   define CFJ_C_LANG_2X 0
#endif

#if CFJ_C_LANG_23
#   define CFJ_C_LANG_EXACT_23 1
#else
#   define CFJ_C_LANG_EXACT_23 0
#endif

#if CFJ_C_LANG_17 && !CFJ_C_LANG_2X
#   define CFJ_C_LANG_EXACT_17 1
#else
#   define CFJ_C_LANG_EXACT_17 0
#endif

#if CFJ_C_LANG_11 && !CFJ_C_LANG_17
#   define CFJ_C_LANG_EXACT_11 1
#else
#   define CFJ_C_LANG_EXACT_11 0
#endif

#if CFJ_C_LANG_99 && !CFJ_C_LANG_11
#   define CFJ_C_LANG_EXACT_99 1
#else
#   define CFJ_C_LANG_EXACT_99 0
#endif

#if CFJ_C_LANG_95 && !CFJ_C_LANG_99
#   define CFJ_C_LANG_EXACT_95 1
#else
#   define CFJ_C_LANG_EXACT_95 0
#endif

#if CFJ_C_LANG_90
#   define CFJ_C_LANG_EXACT_90 1
#else
#   define CFJ_C_LANG_EXACT_90 0
#endif

#if CFJ_C_LANG_23
#   define CFJ_C_LANG_VERSION 23
#elif CFJ_C_LANG_17
#   define CFJ_C_LANG_VERSION 17
#elif CFJ_C_LANG_11
#   define CFJ_C_LANG_VERSION 11
#elif CFJ_C_LANG_99
#   define CFJ_C_LANG_VERSION 99
#elif CFJ_C_LANG_95
#   define CFJ_C_LANG_VERSION 95
#elif CFJ_C_LANG_90
#   define CFJ_C_LANG_VERSION 90
#else
#   define CFJ_C_LANG_VERSION 0
#endif

#endif /* CFJ_C_LANG_H */
