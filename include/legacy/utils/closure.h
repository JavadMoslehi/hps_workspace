#pragma once

#include "comparator.h"
/* ============================================================
 * Compiler Identification
 * ============================================================ */
#if defined(__clang__)
#   define LAMBDA_COMPILER "Clang"
#elif defined(__GNUC__)
#   define LAMBDA_COMPILER "GCC"
#elif defined(_MSC_VER)
#   define LAMBDA_COMPILER "MSVC"
#elif defined(__ICCARM__) || defined(__IAR_SYSTEMS_ICC__)
#   define LAMBDA_COMPILER "IAR"
#elif defined(__CC_ARM) || defined(__ARMCC_VERSION)
#   define LAMBDA_COMPILER "ARMCC"
#else
#   define LAMBDA_COMPILER "Unknown"
#endif


 /* ============================================================
  * Detect Statement-Expression Capability
  *
  * GCC:
  *   ? GCC 5+     ? supports stable statement-expressions
  *   ? GCC 4.5+   ? mostly works (but with edge-case bugs)
  *   ? GCC < 4.5 ? DO NOT SUPPORT (including GCC 4.1.x)
  *
  * Clang:
  *   ? supports statement-expressions fully
  *
  * MSVC / ARMCC / IAR / Keil:
  *   ? NEVER supports statement-expressions
  * ============================================================ */

#if defined(__clang__)
#define LAMBDA_HAS_STATEMENT_EXPR 1

#elif defined(__GNUC__)
#if (__GNUC__ >= 5)
#define LAMBDA_HAS_STATEMENT_EXPR 1     /* good */
#elif (__GNUC__ == 4 && __GNUC_MINOR__ >= 5)
#define LAMBDA_HAS_STATEMENT_EXPR 1     /* mostly OK */
#else
#define LAMBDA_HAS_STATEMENT_EXPR 0     /* ? GCC <4.5 (your 4.1.0 here) */
#endif

#else
#define LAMBDA_HAS_STATEMENT_EXPR 0         /* MSVC/ARMCC/IAR/Keil */
#endif



  /* ============================================================
   *  DEFINE: lambda(return_type, name, args, body)
   *
   *  ? If statement-expression is supported ? real anonymous lambda
   *  ? Otherwise ? fallback inline function (requires name)
   * ============================================================ */

#if LAMBDA_HAS_STATEMENT_EXPR

   /* ========== Real Lambda Mode (GCC 4.5+ / GCC 5+ / Clang) ========== */
#define lambda(return_type, args, body) \
        ({ return_type __fn__ args body __fn__; })

#else

   /* ========== Fallback Mode (GCC 4.1.x, MSVC, ARMCC, IAR, Keil…) ========== */
#define lambda(return_type, name, args, body) \
        static inline return_type name args body

#endif
