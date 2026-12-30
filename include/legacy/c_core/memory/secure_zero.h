//#pragma once
//
//#include <stddef.h>
//#include <stdint.h>
//
//#ifdef __cplusplus
//extern "C" {
//#endif
//
///* ============================================================
// * Secure Zeroization
// * Prevents compiler from optimizing zeroing out.
// * This is CRITICAL for handling crypto keys/passwords.
// * ============================================================ */
//
///*
// * Core secure zero implementation using volatile pointers.
// * This pattern is accepted as safe and portable across:
// *   - GCC
// *   - Clang
// *   - MSVC
// *   - ARMCC / ICC
// *   - Embedded toolchains
// */
//static inline void
//c_core_secure_zero(void* ptr, size_t size)
//{
//    volatile uint8_t* p = (volatile uint8_t*)ptr;
//    while (size--) {
//        *p++ = 0;
//    }
//
//#if defined(__GNUC__) || defined(__clang__)
//    __asm__ __volatile__("" : : "r"(ptr) : "memory");
//#elif defined(_MSC_VER)
//    _ReadWriteBarrier();
//#endif
//}
//
///* ============================================================
// * Convenience Wrappers
// * ============================================================ */
//
//#define C_CORE_SECURE_ZERO_OBJECT(obj) \
//    c_core_secure_zero(&(obj), sizeof(obj))
//
//#define C_CORE_SECURE_ZERO_BUFFER(ptr, size) \
//    c_core_secure_zero((ptr), (size))
//
//#ifdef __cplusplus
//}
//#endif
