#ifndef CFJ_PLATFORM_H
#define CFJ_PLATFORM_H

#include <newapp/sdk/cfj/cfj_config/cfj_feature.h>

/*
 * cfj_platform.h
 *
 * CPU, OS, endianness and branch prediction detection.
 */

#if defined(__x86_64__) || defined(_M_X64)
#   define CFJ_CPU_X86_64 1
#else
#   define CFJ_CPU_X86_64 0
#endif

#if defined(__i386__) || defined(_M_IX86)
#   define CFJ_CPU_X86_32 1
#else
#   define CFJ_CPU_X86_32 0
#endif

#if defined(__arm__) || defined(_M_ARM)
#   define CFJ_CPU_ARM 1
#else
#   define CFJ_CPU_ARM 0
#endif

#if defined(__aarch64__) || defined(_M_ARM64)
#   define CFJ_CPU_ARM64 1
#else
#   define CFJ_CPU_ARM64 0
#endif

#if defined(__riscv)
#   define CFJ_CPU_RISCV 1
#else
#   define CFJ_CPU_RISCV 0
#endif

#if defined(__mips__) || defined(__mips) || defined(_M_MRX000)
#   define CFJ_CPU_MIPS 1
#else
#   define CFJ_CPU_MIPS 0
#endif

#if defined(__powerpc__) || defined(__ppc__) || defined(_M_PPC)
#   define CFJ_CPU_POWERPC 1
#else
#   define CFJ_CPU_POWERPC 0
#endif

#if !CFJ_CPU_X86_64 && !CFJ_CPU_X86_32 \
    && !CFJ_CPU_ARM && !CFJ_CPU_ARM64 && \
    !CFJ_CPU_RISCV && !CFJ_CPU_MIPS \
    && !CFJ_CPU_POWERPC
#   define CFJ_CPU_UNKNOWN 1
#else
#   define CFJ_CPU_UNKNOWN 0
#endif

#if defined(_WIN32) || defined(_WIN64)
#   define CFJ_OS_WINDOWS 1
#else
#   define CFJ_OS_WINDOWS 0
#endif

#if defined(__ANDROID__)
#   define CFJ_OS_ANDROID 1
#else
#   define CFJ_OS_ANDROID 0
#endif

#if defined(__linux__) && !defined(__ANDROID__)
#   define CFJ_OS_LINUX 1
#else
#   define CFJ_OS_LINUX 0
#endif

#if defined(__APPLE__)
#   define CFJ_OS_APPLE 1
#else
#   define CFJ_OS_APPLE 0
#endif

#if defined(__unix__) || defined(__unix)
#   define CFJ_OS_UNIX 1
#else
#   define CFJ_OS_UNIX 0
#endif

#if !CFJ_OS_WINDOWS && !CFJ_OS_ANDROID && !CFJ_OS_LINUX && !CFJ_OS_APPLE && !CFJ_OS_UNIX
#   define CFJ_OS_UNKNOWN 1
#else
#   define CFJ_OS_UNKNOWN 0
#endif

#if defined(__BYTE_ORDER__) && defined(__ORDER_LITTLE_ENDIAN__) && \
    (__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__)
#   define CFJ_CPU_LITTLE_ENDIAN 1
#   define CFJ_CPU_BIG_ENDIAN 0
#elif defined(__BYTE_ORDER__) && defined(__ORDER_BIG_ENDIAN__) && \
      (__BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
#   define CFJ_CPU_LITTLE_ENDIAN 0
#   define CFJ_CPU_BIG_ENDIAN 1
#elif defined(_WIN32) || defined(_WIN64)
#   define CFJ_CPU_LITTLE_ENDIAN 1
#   define CFJ_CPU_BIG_ENDIAN 0
#elif defined(__LITTLE_ENDIAN__) || defined(__ARMEL__) || defined(__AARCH64EL__) || defined(_M_ARM) || defined(_M_ARM64)
#   define CFJ_CPU_LITTLE_ENDIAN 1
#   define CFJ_CPU_BIG_ENDIAN 0
#elif defined(__BIG_ENDIAN__) || defined(__ARMEB__) || defined(__AARCH64EB__)
#   define CFJ_CPU_LITTLE_ENDIAN 0
#   define CFJ_CPU_BIG_ENDIAN 1
#else
#   define CFJ_CPU_LITTLE_ENDIAN 0
#   define CFJ_CPU_BIG_ENDIAN 0
#endif

#if !CFJ_CPU_LITTLE_ENDIAN && !CFJ_CPU_BIG_ENDIAN
#   define CFJ_CPU_ENDIAN_UNKNOWN 1
#else
#   define CFJ_CPU_ENDIAN_UNKNOWN 0
#endif

#if CFJ_HAS_BUILTIN_EXPECT
#   define CFJ_LIKELY(x)   __builtin_expect(!!(x), 1)
#   define CFJ_UNLIKELY(x) __builtin_expect(!!(x), 0)
#else
#   define CFJ_LIKELY(x)   (x)
#   define CFJ_UNLIKELY(x) (x)
#endif

#endif /* CFJ_PLATFORM_H */
