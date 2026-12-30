#pragma once
//======================================================================================================================
#ifdef __cplusplus
extern "C" {
#endif
//======================================================================================================================

#include "_01_c_standard.h"

/* compiler detection */

#if defined(__clang__)
#define C_COMPILER_CLANG 1
#else
#define C_COMPILER_CLANG 0
#endif

#if defined(__GNUC__) && !defined(__clang__)
#define C_COMPILER_GCC 1
#else
#define C_COMPILER_GCC 0
#endif

#if defined(_MSC_VER)
#define C_COMPILER_MSVC 1
#else
#define C_COMPILER_MSVC 0
#endif


/* builtin detection */

#ifndef __has_builtin
#define __has_builtin(x) 0
#endif

#ifndef __has_attribute
#define __has_attribute(x) 0
#endif


/* language features */

#if C_LANG_11
#define C_HAS_STATIC_ASSERT 1
#define C_HAS_THREAD_LOCAL 1
#else
#define C_HAS_STATIC_ASSERT 0
#define C_HAS_THREAD_LOCAL 0
#endif


#if C_LANG_99
#define C_HAS_COMPOUND_LITERAL 1
#else
#define C_HAS_COMPOUND_LITERAL 0
#endif

//======================================================================================================================
#ifdef __cplusplus
}
#endif
//======================================================================================================================
