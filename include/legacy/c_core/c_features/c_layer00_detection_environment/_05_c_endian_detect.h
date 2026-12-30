#ifndef _05_C_ENDIAN_DETECT_H_
#define _05_C_ENDIAN_DETECT_H_

#include "_03_c_platform_detect.h"

/*
 * Endianness detection.
 *
 * Exposes:
 *   C_ENDIAN_LITTLE
 *   C_ENDIAN_BIG
 *   C_ENDIAN_UNKNOWN
 */

#if defined(__BYTE_ORDER__) && defined(__ORDER_LITTLE_ENDIAN__) && (__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__)
#  define C_ENDIAN_LITTLE 1
#  define C_ENDIAN_BIG 0
#  define C_ENDIAN_UNKNOWN 0

#elif defined(__BYTE_ORDER__) && defined(__ORDER_BIG_ENDIAN__) && (__BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
#  define C_ENDIAN_LITTLE 0
#  define C_ENDIAN_BIG 1
#  define C_ENDIAN_UNKNOWN 0

#elif defined(_WIN32)
#  define C_ENDIAN_LITTLE 1
#  define C_ENDIAN_BIG 0
#  define C_ENDIAN_UNKNOWN 0

#elif C_ARCH_X86 || C_ARCH_X86_64 || C_ARCH_ARM32 || C_ARCH_ARM64 || C_ARCH_RISCV
#  define C_ENDIAN_LITTLE 1
#  define C_ENDIAN_BIG 0
#  define C_ENDIAN_UNKNOWN 0

#elif C_ARCH_MIPS || C_ARCH_PPC
#  define C_ENDIAN_LITTLE 0
#  define C_ENDIAN_BIG 0
#  define C_ENDIAN_UNKNOWN 1

#else
#  define C_ENDIAN_LITTLE 0
#  define C_ENDIAN_BIG 0
#  define C_ENDIAN_UNKNOWN 1
#endif

#endif /* _05_C_ENDIAN_DETECT_H_ */
