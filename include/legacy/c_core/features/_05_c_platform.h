#pragma once
//======================================================================================================================
#ifdef __cplusplus
extern "C" {
#endif
//======================================================================================================================

#include "_02_c_feature_check.h"


/* cpu */

#if defined(__x86_64__) || defined(_M_X64)
#define CPU_X86_64 1
#else
#define CPU_X86_64 0
#endif

#if defined(__i386__)
#define CPU_X86_32 1
#else
#define CPU_X86_32 0
#endif

#if defined(__arm__)
#define CPU_ARM 1
#else
#define CPU_ARM 0
#endif

#if defined(__aarch64__)
#define CPU_ARM64 1
#else
#define CPU_ARM64 0
#endif

#if defined(__riscv)
#define CPU_RISCV 1
#else
#define CPU_RISCV 0
#endif



/* os */

#if defined(_WIN32)
#define OS_WINDOWS 1
#else
#define OS_WINDOWS 0
#endif

#if defined(__linux__)
#define OS_LINUX 1
#else
#define OS_LINUX 0
#endif

#if defined(__APPLE__)
#define OS_APPLE 1
#else
#define OS_APPLE 0
#endif



/* endian */

#if defined(__BYTE_ORDER__) && (__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__)
#define CPU_LITTLE_ENDIAN 1
#define CPU_BIG_ENDIAN 0
#else
#define CPU_LITTLE_ENDIAN 0
#define CPU_BIG_ENDIAN 1
#endif



/* branch prediction */

#if __has_builtin(__builtin_expect)
#define likely(x) __builtin_expect(!!(x),1)
#define unlikely(x) __builtin_expect(!!(x),0)
#else
#define likely(x) (x)
#define unlikely(x) (x)
#endif


//======================================================================================================================
#ifdef __cplusplus
}
#endif
//======================================================================================================================


