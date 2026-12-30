#ifndef CFJ_CPU_FEATURE_H
#define CFJ_CPU_FEATURE_H

#include <newapp/sdk/cfj/cfj_config/cfj_platform.h>

/*
 * cfj_cpu_feature.h
 *
 * Compile-time CPU instruction feature detection.
 *
 * Important:
 * These macros detect compiler target flags, not runtime CPU capability.
 */

#if CFJ_CPU_X86_64 || CFJ_CPU_X86_32

#   if defined(__AES__)
#       define CFJ_CPU_HAS_AESNI 1
#   else
#       define CFJ_CPU_HAS_AESNI 0
#   endif

#   if defined(__PCLMUL__) || defined(__PCLMULQDQ__)
#       define CFJ_CPU_HAS_PCLMUL 1
#   else
#       define CFJ_CPU_HAS_PCLMUL 0
#   endif

#   if defined(__SSE2__) || defined(_M_X64) || \
       (defined(_M_IX86_FP) && (_M_IX86_FP >= 2))
#       define CFJ_CPU_HAS_SSE2 1
#   else
#       define CFJ_CPU_HAS_SSE2 0
#   endif

#   if defined(__SSE4_1__)
#       define CFJ_CPU_HAS_SSE4_1 1
#   else
#       define CFJ_CPU_HAS_SSE4_1 0
#   endif

#   if defined(__AVX__)
#       define CFJ_CPU_HAS_AVX 1
#   else
#       define CFJ_CPU_HAS_AVX 0
#   endif

#   if defined(__AVX2__)
#       define CFJ_CPU_HAS_AVX2 1
#   else
#       define CFJ_CPU_HAS_AVX2 0
#   endif

#   if defined(__SHA__)
#       define CFJ_CPU_HAS_SHA 1
#   else
#       define CFJ_CPU_HAS_SHA 0
#   endif

#else

#   define CFJ_CPU_HAS_AESNI 0
#   define CFJ_CPU_HAS_PCLMUL 0
#   define CFJ_CPU_HAS_SSE2 0
#   define CFJ_CPU_HAS_SSE4_1 0
#   define CFJ_CPU_HAS_AVX 0
#   define CFJ_CPU_HAS_AVX2 0
#   define CFJ_CPU_HAS_SHA 0

#endif

#if CFJ_CPU_ARM || CFJ_CPU_ARM64

#   if defined(__ARM_NEON) || defined(__ARM_NEON__) || defined(__ARM_NEON_FP)
#       define CFJ_CPU_HAS_NEON 1
#   else
#       define CFJ_CPU_HAS_NEON 0
#   endif

#   if defined(__ARM_FEATURE_CRYPTO)
#       define CFJ_CPU_HAS_ARM_CRYPTO 1
#   else
#       define CFJ_CPU_HAS_ARM_CRYPTO 0
#   endif

#else

#   define CFJ_CPU_HAS_NEON 0
#   define CFJ_CPU_HAS_ARM_CRYPTO 0

#endif

#endif /* CFJ_CPU_FEATURE_H */
