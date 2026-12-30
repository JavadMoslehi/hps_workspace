#pragma once

#include "c_core/features/features.h"


/* =========================================================
   bool
   ========================================================= */

#if C_LANG_99

#include <stdbool.h>

#else

typedef unsigned char bool;

#ifndef true
#define true (!0)
#endif

#ifndef false
#define false (0)
#endif

#endif



/* =========================================================
   Fixed width integers
   ========================================================= */

#if C_LANG_99

#include <stdint.h>

#else

/* ---------- 8 bit ---------- */

typedef signed char        int8_t;
typedef unsigned char      uint8_t;


/* ---------- 16 bit ---------- */

typedef signed short       int16_t;
typedef unsigned short     uint16_t;


/* ---------- 32 bit ---------- */

#if defined(_MSC_VER)

typedef signed int         int32_t;
typedef unsigned int       uint32_t;

#else

typedef signed long        int32_t;
typedef unsigned long      uint32_t;

#endif


/* ---------- 64 bit ---------- */

#if defined(_MSC_VER)

typedef signed __int64     int64_t;
typedef unsigned __int64   uint64_t;

#else

typedef signed long long   int64_t;
typedef unsigned long long uint64_t;

#endif

#endif



/* =========================================================
   Pointer sized integers
   ========================================================= */

#if C_LANG_99

#include <stdint.h>

#else

typedef unsigned long uintptr_t;
typedef long intptr_t;

#endif



/* =========================================================
   Size types
   ========================================================= */

#ifndef __cplusplus

#include <stddef.h>

#endif



/* =========================================================
   Integer limits (fallback)
   ========================================================= */

#ifndef UINT8_MAX
#define UINT8_MAX  0xffu
#endif

#ifndef UINT16_MAX
#define UINT16_MAX 0xffffu
#endif

#ifndef UINT32_MAX
#define UINT32_MAX 0xffffffffu
#endif

#ifndef UINT64_MAX
#define UINT64_MAX 0xffffffffffffffffull
#endif



/* =========================================================
   Compile time verification
   ========================================================= */

#if C_HAS_STATIC_ASSERT

C_STATIC_ASSERT(sizeof(uint8_t)  == 1, "uint8_t must be 1 byte");
C_STATIC_ASSERT(sizeof(uint16_t) == 2, "uint16_t must be 2 bytes");
C_STATIC_ASSERT(sizeof(uint32_t) == 4, "uint32_t must be 4 bytes");

#endif
