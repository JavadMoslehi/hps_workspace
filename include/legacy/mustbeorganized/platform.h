#pragma once



#include "Operator.h"

// Compiler detection
#if defined(__clang__)
    #define SYSTEM_COMPILER_NAME "Clang"
    #define SYSTEM_COMPILER_VERSION_MAJOR __clang_major__
    #define SYSTEM_COMPILER_VERSION_MINOR __clang_minor__
    #define SYSTEM_COMPILER_VERSION_PATCH __clang_patchlevel__
#elif defined(__GNUC__)
    #define SYSTEM_COMPILER_NAME "GCC"
    #define SYSTEM_COMPILER_VERSION_MAJOR __GNUC__
    #define SYSTEM_COMPILER_VERSION_MINOR __GNUC_MINOR__
    #define SYSTEM_COMPILER_VERSION_PATCH __GNUC_PATCHLEVEL__
#elif defined(_MSC_VER)
    #define SYSTEM_COMPILER_NAME "MSVC"
    #define SYSTEM_COMPILER_VERSION_MAJOR _MSC_VER
    #define SYSTEM_COMPILER_VERSION_MINOR 0
    #define SYSTEM_COMPILER_VERSION_PATCH 0
#else
    #define SYSTEM_COMPILER_NAME "Unknown"
    #define SYSTEM_COMPILER_VERSION_MAJOR 0
    #define SYSTEM_COMPILER_VERSION_MINOR 0
    #define SYSTEM_COMPILER_VERSION_PATCH 0
#endif

// Platform detection
#if defined(_WIN64)
    #define SYSTEM_OS_PLATFORM_NAME "Windows 64-bit"
#elif defined(_WIN32)
    #define SYSTEM_OS_PLATFORM_NAME "Windows 32-bit"
#elif defined(__APPLE__) && defined(__MACH__)
    #define SYSTEM_OS_PLATFORM_NAME "macOS"
#elif defined(__linux__)
    #define SYSTEM_OS_PLATFORM_NAME "Linux"
#elif defined(__unix__)
    #define SYSTEM_OS_PLATFORM_NAME "Unix"
#else
    #define SYSTEM_OS_PLATFORM_NAME "Unknown"
#endif

// Architecture detection
#if defined(__x86_64__) || defined(_M_X64)
    #define SYSTEM_ARCHITECTURE_NAME		"x86_64 (64-bit)"
#elif defined(__i386__) || defined(_M_IX86)
    #define SYSTEM_ARCHITECTURE_NAME		"x86 (32-bit)"
#elif defined(__aarch64__) || defined(_M_ARM64)
    #define SYSTEM_ARCHITECTURE_NAME		"ARM64"
#elif defined(__arm__) || defined(_M_ARM)
    #define SYSTEM_ARCHITECTURE_NAME		"ARM (32-bit)"
#else
    #define SYSTEM_ARCHITECTURE_NAME "Unknown"
#endif



uint8_t* system_compiler_getName(uint8_t* outputType, size_t outputTypeTotalCapacity);
uint8_t* system_compiler_getVersion(uint8_t* outputVersion, size_t outputVersionTotalCapacity);
uint8_t* system_os_getName(uint8_t* outputPlatform, size_t outputPlatformTotalCapacity);
uint8_t* system_os_getArchitecture(uint8_t* outputArchitecture, size_t outputArchitectureTotalCapacity);
uint8_t* system_os_getVersion(uint8_t* outputOsVersion, size_t outputOsVersionTotalCapacity);
uint8_t* system_compiler_getStandardOfC(uint8_t* outputCStandardVersion, size_t outputCStandardVersionTotalCapacity);

bool system_compiler_isStandard();



