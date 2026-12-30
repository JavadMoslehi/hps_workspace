#ifndef CFJ_STDINT_H
#define CFJ_STDINT_H

#ifdef __cplusplus
extern "C" {
#endif

	/*
	 * cfj_stdint.h
	 *
	 * Portable fixed-width integer support for C89/C90 through C23.
	 *
	 * - In C99/C11/C17/C23, <stdint.h> provides int8_t, uint8_t, ...
	 * - In older C89/C90 or old embedded compilers, this file provides a fallback.
	 * - Exact-width integer types are only valid when the target platform has
	 *   the required exact-width representation.
	 */

#if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)

	 /* C99 and newer */
#include <stdint.h>

#elif defined(_MSC_VER) && (_MSC_VER >= 1600)

	 /* Visual Studio 2010 and newer */
#include <stdint.h>

#else

#include <limits.h>

	 /* ========================================================================== */
	 /* Basic assumptions                                                          */
	 /* ========================================================================== */

#if CHAR_BIT != 8
#	error "cfj_stdint.h requires CHAR_BIT == 8."
#endif

/* ========================================================================== */
/* 8-bit integer types                                                        */
/* ========================================================================== */

	typedef signed char        int8_t;
	typedef unsigned char      uint8_t;

	/* ========================================================================== */
	/* 16-bit integer types                                                       */
	/* ========================================================================== */

#if SHRT_MAX == 32767
	typedef signed short       int16_t;
	typedef unsigned short     uint16_t;
#else
#	error "cfj_stdint.h cannot find a 16-bit integer type."
#endif

/* ========================================================================== */
/* 32-bit integer types                                                       */
/* ========================================================================== */

#if INT_MAX == 2147483647
	typedef signed int         int32_t;
	typedef unsigned int       uint32_t;
#elif LONG_MAX == 2147483647L
	typedef signed long        int32_t;
	typedef unsigned long      uint32_t;
#else
#	error "cfj_stdint.h cannot find a 32-bit integer type."
#endif

/* ========================================================================== */
/* 64-bit integer types                                                       */
/* ========================================================================== */

#if defined(_MSC_VER)
	typedef signed __int64     int64_t;
	typedef unsigned __int64   uint64_t;
#elif defined(__GNUC__) || defined(__clang__)
	typedef signed long long   int64_t;
	typedef unsigned long long uint64_t;
#elif LONG_MAX > 2147483647L
	typedef signed long        int64_t;
	typedef unsigned long      uint64_t;
#else
#	error "cfj_stdint.h cannot find a 64-bit integer type."
#endif

/* ========================================================================== */
/* Least-width integer types                                                  */
/* ========================================================================== */

	typedef int8_t             int_least8_t;
	typedef uint8_t            uint_least8_t;

	typedef int16_t            int_least16_t;
	typedef uint16_t           uint_least16_t;

	typedef int32_t            int_least32_t;
	typedef uint32_t           uint_least32_t;

	typedef int64_t            int_least64_t;
	typedef uint64_t           uint_least64_t;

	/* ========================================================================== */
	/* Fast integer types                                                         */
	/* ========================================================================== */

	typedef int8_t             int_fast8_t;
	typedef uint8_t            uint_fast8_t;

	typedef int32_t            int_fast16_t;
	typedef uint32_t           uint_fast16_t;

	typedef int32_t            int_fast32_t;
	typedef uint32_t           uint_fast32_t;

	typedef int64_t            int_fast64_t;
	typedef uint64_t           uint_fast64_t;

	/* ========================================================================== */
	/* Maximum-width integer types                                                */
	/* ========================================================================== */

	typedef int64_t            intmax_t;
	typedef uint64_t           uintmax_t;

	/* ========================================================================== */
	/* Pointer-sized integer types                                                */
	/* ========================================================================== */

#if defined(_WIN64) || defined(__x86_64__) || defined(__aarch64__) || defined(__LP64__)
	typedef int64_t            intptr_t;
	typedef uint64_t           uintptr_t;
#else
	typedef int32_t            intptr_t;
	typedef uint32_t           uintptr_t;
#endif

	/* ========================================================================== */
	/* Limits                                                                     */
	/* ========================================================================== */

#define INT8_MIN           (-128)
#define INT8_MAX           127
#define UINT8_MAX          255u

#define INT16_MIN          (-32768)
#define INT16_MAX          32767
#define UINT16_MAX         65535u

#define INT32_MIN          (-2147483647 - 1)
#define INT32_MAX          2147483647
#define UINT32_MAX         4294967295u

#if defined(_MSC_VER)
#	define INT64_MIN       (-9223372036854775807i64 - 1i64)
#	define INT64_MAX       9223372036854775807i64
#	define UINT64_MAX      18446744073709551615ui64
#else
#	define INT64_MIN       (-9223372036854775807LL - 1LL)
#	define INT64_MAX       9223372036854775807LL
#	define UINT64_MAX      18446744073709551615ULL
#endif

#define INT_LEAST8_MIN     INT8_MIN
#define INT_LEAST8_MAX     INT8_MAX
#define UINT_LEAST8_MAX    UINT8_MAX

#define INT_LEAST16_MIN    INT16_MIN
#define INT_LEAST16_MAX    INT16_MAX
#define UINT_LEAST16_MAX   UINT16_MAX

#define INT_LEAST32_MIN    INT32_MIN
#define INT_LEAST32_MAX    INT32_MAX
#define UINT_LEAST32_MAX   UINT32_MAX

#define INT_LEAST64_MIN    INT64_MIN
#define INT_LEAST64_MAX    INT64_MAX
#define UINT_LEAST64_MAX   UINT64_MAX

#define INT_FAST8_MIN      INT8_MIN
#define INT_FAST8_MAX      INT8_MAX
#define UINT_FAST8_MAX     UINT8_MAX

#define INT_FAST16_MIN     INT32_MIN
#define INT_FAST16_MAX     INT32_MAX
#define UINT_FAST16_MAX    UINT32_MAX

#define INT_FAST32_MIN     INT32_MIN
#define INT_FAST32_MAX     INT32_MAX
#define UINT_FAST32_MAX    UINT32_MAX

#define INT_FAST64_MIN     INT64_MIN
#define INT_FAST64_MAX     INT64_MAX
#define UINT_FAST64_MAX    UINT64_MAX

#define INTMAX_MIN         INT64_MIN
#define INTMAX_MAX         INT64_MAX
#define UINTMAX_MAX        UINT64_MAX

#if defined(_WIN64) || defined(__x86_64__) || defined(__aarch64__) || defined(__LP64__)
#	define INTPTR_MIN      INT64_MIN
#	define INTPTR_MAX      INT64_MAX
#	define UINTPTR_MAX     UINT64_MAX
#else
#	define INTPTR_MIN      INT32_MIN
#	define INTPTR_MAX      INT32_MAX
#	define UINTPTR_MAX     UINT32_MAX
#endif

/* ========================================================================== */
/* Integer constant macros                                                    */
/* ========================================================================== */

#define INT8_C(value)       value
#define UINT8_C(value)      value##u

#define INT16_C(value)      value
#define UINT16_C(value)     value##u

#define INT32_C(value)      value
#define UINT32_C(value)     value##u

#if defined(_MSC_VER)
#	define INT64_C(value)  value##i64
#	define UINT64_C(value) value##ui64
#else
#	define INT64_C(value)  value##LL
#	define UINT64_C(value) value##ULL
#endif

#define INTMAX_C(value)     INT64_C(value)
#define UINTMAX_C(value)    UINT64_C(value)

#endif /* stdint fallback */

#ifdef __cplusplus
}
#endif

#endif /* CFJ_STDINT_H */