#pragma once
//======================================================================================================================
#ifdef __cplusplus
extern "C" {
#endif
//======================================================================================================================

#include "_05_c_platform.h"


#if CPU_X86_64 || CPU_X86_32

#if defined(__AES__)
#define CPU_HAS_AESNI 1
#else
#define CPU_HAS_AESNI 0
#endif

#if defined(__PCLMUL__)
#define CPU_HAS_PCLMUL 1
#else
#define CPU_HAS_PCLMUL 0
#endif

#if defined(__AVX__)
#define CPU_HAS_AVX 1
#else
#define CPU_HAS_AVX 0
#endif

#if defined(__AVX2__)
#define CPU_HAS_AVX2 1
#else
#define CPU_HAS_AVX2 0
#endif

#if defined(__SHA__)
#define CPU_HAS_SHA 1
#else
#define CPU_HAS_SHA 0
#endif

#endif



//======================================================================================================================
#ifdef __cplusplus
}
#endif
//======================================================================================================================
