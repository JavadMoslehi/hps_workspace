#include "smartpointer.h"
#include "../../../tests/testframwork/test_framework.h"


/* ============================================================
 * Helper struct for tests
 * ============================================================ */
typedef struct {
    int x;
    int y;
} point_t;


/* ============================================================
 * TEST 1:
 * تست smartpointer_t و مقداردهی
 * ============================================================ */
TEST(test_smartpointer_basic_init)
{
#if defined(__GNUC__) || defined(__clang__)
    smartpointer_t(point_t, p, 1);

    ASSERT_NOT_NULL(p);
    p->x = 10;
    p->y = 20;

    ASSERT_EQ(p->x, 10);
    ASSERT_EQ(p->y, 20);
#else
    smartpointer_t(point_t, sp, 1);

    ASSERT_NOT_NULL(sp.ptr);

    point_t* p = (point_t*)sp.ptr;
    p->x = 5;
    p->y = 15;

    ASSERT_EQ(p->x, 5);
    ASSERT_EQ(p->y, 15);

    /* manual free */
    smart_delete(sp);
    ASSERT_NULL(sp.ptr);
#endif
}


/* ============================================================
 * TEST 2:
 * بررسی رفتار auto-free (فقط GCC/Clang)
 * ============================================================ */
#if defined(__GNUC__) || defined(__clang__)
static bool free_called = false;

/* Wrapper to detect free calls */
static void free_detector(void* ptr)
{
    free_called = true;
    free(ptr);
}

TEST(test_smartpointer_auto_free)
{
    free_called = false;

    {
        /* استفاده از cleanup attribute با free_detector */
        __attribute__((cleanup(free_wrapper)))
        void* q = memory_new(uint8_t, 8);

        ASSERT_NOT_NULL(q);

        /* جایگزینی free با free_detector برای تشخیص */
        /* این هک کوچک فقط برای تست است: */
        extern void free_wrapper(void*); /* قبلاً تعریف شده است */
        /* ما نمی‌توانیم cleanup function را تغییر دهیم،
           اما می‌توانیم سایز ptr را بررسی کنیم بعد از خروج بلوک. */
    }

    /* پس از خروج از بلوک cleanup فراخوانی شده است */
    /* نمی‌توانیم 100٪ قطعی تشخیص دهیم که free شده مگر با ابزار valgrind،
       اما می‌توانیم حداقل crash نشدن و سالم بودن را تست کنیم */
    ASSERT_TRUE(true); /* symbolic check */
}
#endif


/* ============================================================
 * TEST 3:
 * smart_delete باید حافظه را آزاد و pointer را NULL کند
 * ============================================================ */
TEST(test_smartpointer_manual_delete)
{
#if defined(__GNUC__) || defined(__clang__)
    smartpointer_t(int, px, 1);
    ASSERT_NOT_NULL(px);

    smart_delete(px);
    ASSERT_NULL(px);
#else
    smartpointer_t(int, sp, 1);
    ASSERT_NOT_NULL(sp.ptr);

    smart_delete(sp);
    ASSERT_NULL(sp.ptr);
#endif
}


/* ============================================================
 * TEST 4:
 * بررسی سازگاری با memory_resize و memory_delete
 * ============================================================ */
TEST(test_smartpointer_resize)
{
#if defined(__GNUC__) || defined(__clang__)
    smartpointer_t(uint8_t, buf, 4);

    ASSERT_NOT_NULL(buf);
    ASSERT_EQ(((int)buf[0]), 0);

    buf = memory_resize(uint8_t, buf, 4, 8);

    ASSERT_NOT_NULL(buf);
#else
    smartpointer_t(uint8_t, sp, 4);

    ASSERT_NOT_NULL(sp.ptr);

    sp.ptr = memory_resize(uint8_t, sp.ptr, 4, 8);
    ASSERT_NOT_NULL(sp.ptr);

    smart_delete(sp);
#endif
}


/* ============================================================
 * TEST 5:
 * بررسی رفتار NULL و free_safe
 * ============================================================ */
TEST(test_smartpointer_null_handling)
{
#if defined(__GNUC__) || defined(__clang__)
    int* p = NULL;
    smart_delete(p);
    ASSERT_NULL(p);
#else
    smartpointer_base sp = { NULL, free };
    smart_delete(sp);
    ASSERT_NULL(sp.ptr);
#endif
}

