#ifndef _07_C_POSIX_DETECT_H_
#define _07_C_POSIX_DETECT_H_

#include "_03_c_platform_detect.h"

/*
 * POSIX detection / level.
 *
 * Exposes:
 *   C_POSIX_AVAILABLE
 *   C_POSIX_VERSION
 *   C_XOPEN_VERSION
 */

#if defined(_POSIX_VERSION)
#  define C_POSIX_AVAILABLE 1
#  define C_POSIX_VERSION _POSIX_VERSION
#else
#  define C_POSIX_AVAILABLE 0
#  define C_POSIX_VERSION 0L
#endif

#if defined(_XOPEN_VERSION)
#  define C_XOPEN_VERSION _XOPEN_VERSION
#else
#  define C_XOPEN_VERSION 0L
#endif

/*
 * Fallback: some build environments may not expose _POSIX_VERSION
 * until specific feature-test macros are defined, but platform itself
 * is POSIX-like. Keep the numeric version at 0 in that case.
 */
#if !C_POSIX_AVAILABLE && C_PLATFORM_POSIX
#  undef C_POSIX_AVAILABLE
#  define C_POSIX_AVAILABLE 1
#endif

#endif /* _07_C_POSIX_DETECT_H_ */

