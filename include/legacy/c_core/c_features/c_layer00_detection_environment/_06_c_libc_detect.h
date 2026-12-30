#ifndef _06_C_LIBC_DETECT_H_
#define _06_C_LIBC_DETECT_H_

/*
 * C library detection.
 *
 * Exposes:
 *   C_LIBC_GLIBC
 *   C_LIBC_MUSL
 *   C_LIBC_UCLIBC
 *   C_LIBC_NEWLIB
 *   C_LIBC_BIONIC
 *   C_LIBC_MSVCRT
 *   C_LIBC_APPLE
 *   C_LIBC_UNKNOWN
 */

#if defined(__GLIBC__)
#  define C_LIBC_GLIBC 1
#else
#  define C_LIBC_GLIBC 0
#endif

#if defined(__UCLIBC__)
#  define C_LIBC_UCLIBC 1
#else
#  define C_LIBC_UCLIBC 0
#endif

#if defined(__NEWLIB__)
#  define C_LIBC_NEWLIB 1
#else
#  define C_LIBC_NEWLIB 0
#endif

#if defined(__BIONIC__)
#  define C_LIBC_BIONIC 1
#else
#  define C_LIBC_BIONIC 0
#endif

#if defined(_MSC_VER)
#  define C_LIBC_MSVCRT 1
#else
#  define C_LIBC_MSVCRT 0
#endif

#if defined(__APPLE__) && defined(__MACH__)
#  define C_LIBC_APPLE 1
#else
#  define C_LIBC_APPLE 0
#endif

/*
 * musl intentionally does not provide a canonical official macro everywhere.
 * A conservative heuristic is used when common libc families are absent on Linux.
 */
#if defined(__linux__) && !C_LIBC_GLIBC && !C_LIBC_UCLIBC && !C_LIBC_BIONIC && !C_LIBC_NEWLIB
#  define C_LIBC_MUSL 1
#else
#  define C_LIBC_MUSL 0
#endif

#if C_LIBC_GLIBC || C_LIBC_MUSL || C_LIBC_UCLIBC || C_LIBC_NEWLIB || C_LIBC_BIONIC || C_LIBC_MSVCRT || C_LIBC_APPLE
#  define C_LIBC_UNKNOWN 0
#else
#  define C_LIBC_UNKNOWN 1
#endif

#endif /* _06_C_LIBC_DETECT_H_ */

