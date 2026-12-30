#include "smartenum.h"
#include "../../../tests/testframwork/test_framework.h"

/* ============================================================
 * تعریف enum برای تست
 * ============================================================ */

typedef enum {
    COLOR_RED = 0,
    COLOR_GREEN,
    COLOR_BLUE,
} color_t;

#define COLOR_ENUM_ITEMS(X) \
    X(COLOR_RED,   "RED")   \
    X(COLOR_GREEN, "GREEN") \
    X(COLOR_BLUE,  "BLUE")

SMARTENUM_DEFINE(color_t,
                 color,
                 COLOR_RED,
                 COLOR_BLUE,
                 COLOR_ENUM_ITEMS);


/* ============================================================
 * TEST 1 — color_to_name()
 * ============================================================ */
TEST(test_smartenum_to_name)
{
    ASSERT_STR_EQ(color_to_name(COLOR_RED), "RED");
    ASSERT_STR_EQ(color_to_name(COLOR_GREEN), "GREEN");
    ASSERT_STR_EQ(color_to_name(COLOR_BLUE), "BLUE");

    /* مقدار خارج بازه → UNKNOWN */
    ASSERT_STR_EQ(color_to_name((color_t)999), "UNKNOWN");
}

/* ============================================================
 * TEST 2 — color_to_string()
 * ============================================================ */
TEST(test_smartenum_to_string)
{
    char buf[64];

    ASSERT_NOT_NULL(color_to_string(COLOR_RED, buf, sizeof(buf)));
    ASSERT_STR_EQ(buf, "[color: RED]");

    ASSERT_NOT_NULL(color_to_string(COLOR_BLUE, buf, sizeof(buf)));
    ASSERT_STR_EQ(buf, "[color: BLUE]");

    /* ظرفیت صفر → هیچ کاری نمی‌کند */
    ASSERT_NULL(color_to_string(COLOR_GREEN, NULL, 10));
}

/* ============================================================
 * TEST 3 — color_from_string()
 * ============================================================ */
TEST(test_smartenum_from_string)
{
    color_t out;

    ASSERT_TRUE(color_from_string("RED", &out));
    ASSERT_EQ(out, COLOR_RED);

    ASSERT_TRUE(color_from_string("GREEN", &out));
    ASSERT_EQ(out, COLOR_GREEN);

    ASSERT_TRUE(color_from_string("BLUE", &out));
    ASSERT_EQ(out, COLOR_BLUE);

    /* نام اشتباه → false */
    ASSERT_FALSE(color_from_string("PURPLE", &out));

    /* NULL inputs */
    ASSERT_FALSE(color_from_string(NULL, &out));
    ASSERT_FALSE(color_from_string("RED", NULL));
}

/* ============================================================
 * TEST 4 — color_is_valid()
 * ============================================================ */
TEST(test_smartenum_is_valid)
{
    ASSERT_TRUE(color_is_valid(COLOR_RED));
    ASSERT_TRUE(color_is_valid(COLOR_GREEN));
    ASSERT_TRUE(color_is_valid(COLOR_BLUE));

    ASSERT_FALSE(color_is_valid((color_t)-1));
    ASSERT_FALSE(color_is_valid((color_t)3));
    ASSERT_FALSE(color_is_valid((color_t)500));
}

/* ============================================================
 * TEST 5 — color_count()
 * ============================================================ */
TEST(test_smartenum_count)
{
    ASSERT_EQ(color_count(), 3);
}

/* ============================================================
 * TEST 6 — color_iterate()
 * ============================================================ */
TEST(test_smartenum_iterate)
{
    color_t list[10];

    int n = color_iterate(list, 10);
    ASSERT_EQ(n, 3);

    ASSERT_EQ(list[0], COLOR_RED);
    ASSERT_EQ(list[1], COLOR_GREEN);
    ASSERT_EQ(list[2], COLOR_BLUE);

    /* ظرفیت کوچک */
    color_t small[1];
    int m = color_iterate(small, 1);
    ASSERT_EQ(m, 1);
    ASSERT_EQ(small[0], COLOR_RED);
}

/* ============================================================
 * TEST 7 — color_random()
 * ============================================================ */
TEST(test_smartenum_random)
{
    for (int i = 0; i < 100; i++) {
        color_t c = color_random();
        ASSERT_TRUE(color_is_valid(c));   /* باید همیشه در بازه باشد */
    }
}

