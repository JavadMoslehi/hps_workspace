#ifndef _03_C_PLATFORM_DETECT_H_
#define _03_C_PLATFORM_DETECT_H_

/*
 * Platform / OS / architecture detection.
 *
 * OS:
 *   C_PLATFORM_WINDOWS
 *   C_PLATFORM_LINUX
 *   C_PLATFORM_MACOS
 *   C_PLATFORM_IOS
 *   C_PLATFORM_ANDROID
 *   C_PLATFORM_UNIX
 *   C_PLATFORM_BSD
 *
 * Environment:
 *   C_PLATFORM_POSIX
 *   C_PLATFORM_EMBEDDED
 *
 * CPU:
 *   C_ARCH_X86
 *   C_ARCH_X86_64
 *   C_ARCH_ARM32
 *   C_ARCH_ARM64
 *   C_ARCH_MIPS
 *   C_ARCH_RISCV
 *   C_ARCH_PPC
 *
 * Word size:
 *   C_ARCH_64BIT
 *   C_ARCH_32BIT
 */

#if defined(_WIN32) || defined(_WIN64)
#  define C_PLATFORM_WINDOWS 1
#else
#  define C_PLATFORM_WINDOWS 0
#endif

#if defined(__linux__)
#  define C_PLATFORM_LINUX 1
#else
#  define C_PLATFORM_LINUX 0
#endif

#if defined(__APPLE__) && defined(__MACH__)
#  define C_PLATFORM_APPLE 1
#else
#  define C_PLATFORM_APPLE 0
#endif

#if defined(__APPLE__) && defined(__MACH__)
#  include <TargetConditionals.h>
#  if defined(TARGET_OS_IPHONE) && TARGET_OS_IPHONE
#    define C_PLATFORM_IOS 1
#    define C_PLATFORM_MACOS 0
#  else
#    define C_PLATFORM_IOS 0
#    define C_PLATFORM_MACOS 1
#  endif
#else
#  define C_PLATFORM_IOS 0
#  define C_PLATFORM_MACOS 0
#endif

#if defined(__ANDROID__)
#  define C_PLATFORM_ANDROID 1
#else
#  define C_PLATFORM_ANDROID 0
#endif

#if defined(__unix__) || defined(__unix) || defined(unix)
#  define C_PLATFORM_UNIX 1
#else
#  define C_PLATFORM_UNIX 0
#endif

#if defined(__FreeBSD__) || defined(__NetBSD__) || defined(__OpenBSD__) || defined(__DragonFly__)
#  define C_PLATFORM_BSD 1
#else
#  define C_PLATFORM_BSD 0
#endif

#if C_PLATFORM_LINUX || C_PLATFORM_MACOS || C_PLATFORM_IOS || C_PLATFORM_ANDROID || C_PLATFORM_BSD || C_PLATFORM_UNIX
#  define C_PLATFORM_POSIX 1
#else
#  define C_PLATFORM_POSIX 0
#endif

#if !C_PLATFORM_WINDOWS && !C_PLATFORM_POSIX
#  define C_PLATFORM_EMBEDDED 1
#else
#  define C_PLATFORM_EMBEDDED 0
#endif

#if defined(__x86_64__) || defined(_M_X64)
#  define C_ARCH_X86_64 1
#else
#  define C_ARCH_X86_64 0
#endif

#if defined(__i386__) || defined(_M_IX86)
#  define C_ARCH_X86 1
#else
#  define C_ARCH_X86 0
#endif

#if defined(__aarch64__) || defined(_M_ARM64)
#  define C_ARCH_ARM64 1
#else
#  define C_ARCH_ARM64 0
#endif

#if defined(__arm__) || defined(_M_ARM)
#  define C_ARCH_ARM32 1
#else
#  define C_ARCH_ARM32 0
#endif

#if defined(__mips__) || defined(__mips) || defined(__MIPS__)
#  define C_ARCH_MIPS 1
#else
#  define C_ARCH_MIPS 0
#endif

#if defined(__riscv)
#  define C_ARCH_RISCV 1
#else
#  define C_ARCH_RISCV 0
#endif

#if defined(__powerpc64__) || defined(__powerpc__) || defined(__ppc__) || defined(_M_PPC)
#  define C_ARCH_PPC 1
#else
#  define C_ARCH_PPC 0
#endif

#if defined(__LP64__) || defined(_LP64) || defined(_WIN64) || C_ARCH_X86_64 || C_ARCH_ARM64
#  define C_ARCH_64BIT 1
#  define C_ARCH_32BIT 0
#else
#  define C_ARCH_64BIT 0
#  define C_ARCH_32BIT 1
#endif

#endif /* _03_C_PLATFORM_DETECT_H_ */
