#ifndef CFJ_COMPILER_H
#define CFJ_COMPILER_H

/*
 * cfj_compiler.h
 *
 * Compiler identification and compiler feature query wrappers.
 */

#if defined(__clang__)
#   define CFJ_COMPILER_CLANG 1
#else
#   define CFJ_COMPILER_CLANG 0
#endif

#if defined(__GNUC__) && !defined(__clang__)
#   define CFJ_COMPILER_GCC 1
#else
#   define CFJ_COMPILER_GCC 0
#endif

#if defined(_MSC_VER)
#   define CFJ_COMPILER_MSVC 1
#else
#   define CFJ_COMPILER_MSVC 0
#endif

#if defined(__ICCARM__) || defined(__IAR_SYSTEMS_ICC__)
#   define CFJ_COMPILER_IAR 1
#else
#   define CFJ_COMPILER_IAR 0
#endif

#if defined(__CC_ARM) || defined(__ARMCC_VERSION)
#   define CFJ_COMPILER_ARMCC 1
#else
#   define CFJ_COMPILER_ARMCC 0
#endif

#if defined(__TINYC__)
#   define CFJ_COMPILER_TCC 1
#else
#   define CFJ_COMPILER_TCC 0
#endif

#if defined(__BORLANDC__)
#   define CFJ_COMPILER_BORLAND 1
#else
#   define CFJ_COMPILER_BORLAND 0
#endif

#if !CFJ_COMPILER_CLANG && !CFJ_COMPILER_GCC && !CFJ_COMPILER_MSVC && \
    !CFJ_COMPILER_IAR && !CFJ_COMPILER_ARMCC && !CFJ_COMPILER_TCC && \
    !CFJ_COMPILER_BORLAND
#   define CFJ_COMPILER_UNKNOWN 1
#else
#   define CFJ_COMPILER_UNKNOWN 0
#endif

#if CFJ_COMPILER_CLANG
#   define CFJ_COMPILER_NAME "Clang"
#elif CFJ_COMPILER_GCC
#   define CFJ_COMPILER_NAME "GCC"
#elif CFJ_COMPILER_MSVC
#   define CFJ_COMPILER_NAME "MSVC"
#elif CFJ_COMPILER_IAR
#   define CFJ_COMPILER_NAME "IAR"
#elif CFJ_COMPILER_ARMCC
#   define CFJ_COMPILER_NAME "ARMCC"
#elif CFJ_COMPILER_TCC
#   define CFJ_COMPILER_NAME "TinyCC"
#elif CFJ_COMPILER_BORLAND
#   define CFJ_COMPILER_NAME "Borland"
#else
#   define CFJ_COMPILER_NAME "Unknown"
#endif

#if CFJ_COMPILER_GCC || CFJ_COMPILER_CLANG
#   define CFJ_COMPILER_VERSION_MAJOR __GNUC__
#   define CFJ_COMPILER_VERSION_MINOR __GNUC_MINOR__
#   if defined(__GNUC_PATCHLEVEL__)
#       define CFJ_COMPILER_VERSION_PATCH __GNUC_PATCHLEVEL__
#   else
#       define CFJ_COMPILER_VERSION_PATCH 0
#   endif
#elif CFJ_COMPILER_MSVC
#   define CFJ_COMPILER_VERSION_MAJOR _MSC_VER
#   define CFJ_COMPILER_VERSION_MINOR 0
#   define CFJ_COMPILER_VERSION_PATCH 0
#else
#   define CFJ_COMPILER_VERSION_MAJOR 0
#   define CFJ_COMPILER_VERSION_MINOR 0
#   define CFJ_COMPILER_VERSION_PATCH 0
#endif

#if defined(__has_builtin)
#   define CFJ_HAS_BUILTIN(x) __has_builtin(x)
#else
#   define CFJ_HAS_BUILTIN(x) 0
#endif

#if defined(__has_attribute)
#   define CFJ_HAS_ATTRIBUTE(x) __has_attribute(x)
#else
#   define CFJ_HAS_ATTRIBUTE(x) 0
#endif

#if defined(__has_declspec_attribute)
#   define CFJ_HAS_DECLSPEC_ATTRIBUTE(x) __has_declspec_attribute(x)
#else
#   define CFJ_HAS_DECLSPEC_ATTRIBUTE(x) 0
#endif

#if defined(__has_include)
#   define CFJ_HAS_INCLUDE(x) __has_include(x)
#else
#   define CFJ_HAS_INCLUDE(x) 0
#endif

#endif /* CFJ_COMPILER_H */
