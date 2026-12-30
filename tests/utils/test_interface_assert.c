#include "interface_assert.h"
#include "../../../tests/testframwork/test_framework.h"

/*
 * یک اینترفیس نمونه تعریف می‌کنیم:
 */

typedef struct {
    int  (*add)(int a, int b);
    void (*log)(const char *msg);
} i_math_t;

/*
 * پیاده‌سازی صحیح
 */

int math_add(int a, int b) {
    return a + b;
}
override(i_math_t, add, math_add);

void math_log(const char *msg) {
    (void)msg; // هیچ کاری نمی‌کنیم
}

/*
 * اعمال override (باید کامپایل شود)
 */
override(i_math_t, log, math_log);

/* ============================================================
 * TEST 1 — اجرای موفق override‌های صحیح
 * ============================================================ */
TEST(test_interface_assert_valid_bindings)
{
    // اگر تا اینجا فایل به درستی کامپایل شده باشد، یعنی تست موفق است.
    ASSERT_TRUE(true);
}

/*
 * اکنون یک سناریو که نشان دهد غلط‌ها چگونه fail می‌شوند.
 * اما این را نمی‌توان در runtime تست کرد.
 *
 * برای مثال:
 *
 *   int math_add_wrong(int a);
 *   override(i_math_t, add, math_add_wrong);   // باید کامپایل fail شود
 *
 * این‌ها را در فایل جدا قرار دهید.
 */

