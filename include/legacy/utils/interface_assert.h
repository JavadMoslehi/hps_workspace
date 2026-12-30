#pragma once
//=========================================================================================================================
#ifdef __cplusplus
extern "C" {
#endif
//=========================================================================================================================
#include "bool.h"
/*
 * interface_assert.h
 * --------------------------------------------------------------------
 * Generic interface-method binding and compile-time type checking.
 *
 * هدف:
 *   - چک کردن امضای تابع پیاده‌سازی‌شده نسبت به امضای اینترفیس
 *     در زمان کامپایل (مشابه @Override در زبان‌های OOP).
 *   - جلوگیری از mismatch تصادفی بین:
 *        typeof(interface_struct.member)  و  typeof(&impl_function)
 *   - بدون ایجاد کد runtime (فقط typedef / static-assert).
 *
 * استفاده:
 *
 *   typedef struct {
 *       int  (*flush)(int);
 *       void (*reset)(void);
 *   } i_keyboard_t;
 *
 *   int keyboard_flush(int x);
 *   void keyboard_reset(void);
 *
 *   override(i_keyboard_t, flush, keyboard_flush);
 *   override(i_keyboard_t, reset, keyboard_reset);
 *
 *   اگر امضای keyboard_flush یا keyboard_reset غلط باشد،
 *   کامپایلر (GCC/Clang) خطای type mismatch می‌دهد.
 * --------------------------------------------------------------------
 */

/*  اگر در آینده خواستی assertion اختصاصی اضافه کنی، می‌توانی این‌جا include کنی.
 *  فعلاً چیزی لازم نیست. */
// #include "something_assert.h"

/*
 * IFACE_TYPECHECK
 * --------------------------------------------------------------------
 * expr_iface_method : expression → pointer به member اینترفیس
 * expr_function     : expression → pointer به تابع پیاده‌سازی
 * assert_tag        : suffix یکتا برای typedef name
 *
 * روی GCC/Clang:
 *   از __typeof__ + __builtin_types_compatible_p استفاده می‌کند.
 * روی سایر کامپایلرها:
 *   فقط یک typedef با طول ۱ (بدون چک واقعی) ایجاد می‌کند تا build نشکند.
 * --------------------------------------------------------------------
 */
#if defined(__clang__) || defined(__GNUC__)
    /* GCC / Clang — real static type-check */
    #define IFACE_TYPECHECK(expr_iface_method, expr_function, assert_tag)            \
        typedef char static_assert_##assert_tag[                                     \
            __builtin_types_compatible_p(__typeof__(expr_iface_method),              \
                                         __typeof__(expr_function)) ? 1 : -1]
#else
    /* Non-GNU/Non-Clang fallback — dummy typedef (no real type-check) */
    #define IFACE_TYPECHECK(expr_iface_method, expr_function, assert_tag) \
        typedef char static_assert_##assert_tag[1]
#endif


/*
 * IFACE_BIND
 * --------------------------------------------------------------------
 *   interface_type                     : نوع struct اینترفیس (مثلاً i_keyboard_t)
 *   interface_member_method_name       : نام فیلد تابع (مثلاً flush)
 *   interface_implementation_method_name : نام تابع پیاده‌سازی (مثلاً keyboard_flush)
 *
 * این macro هیچ کد runtime تولید نمی‌کند،
 * فقط اگر signature ها سازگار نباشند، کامپایل fail می‌شود (در GCC/Clang).
 * --------------------------------------------------------------------
 */
#define IFACE_BIND(interface_type, interface_member_method_name, interface_implementation_method_name)   \
    IFACE_TYPECHECK(                                                                                    \
        ((interface_type*)0)->interface_member_method_name,                                             \
        &(interface_implementation_method_name),                                                        \
        interface_type##_##interface_member_method_name##_impl_##interface_implementation_method_name)


/*
 * override
 * --------------------------------------------------------------------
 * Alias خواناتر برای IFACE_BIND — پیشنهاد می‌شود این را استفاده کنی:
 *
 *   override(i_keyboard_t, flush, keyboard_flush);
 * --------------------------------------------------------------------
 */
#define override(interface_type, interface_member_method_name, interface_implementation_method_name) \
    IFACE_BIND(interface_type, interface_member_method_name, interface_implementation_method_name)

//=========================================================================================================================
#ifdef __cplusplus
}
#endif
//=========================================================================================================================
