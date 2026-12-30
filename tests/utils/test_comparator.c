#include "comparator.h"
#include "../../../tests/testframwork/test_framework.h"

/* ============================================================
 * Helper: convert compare result to {-1,0,1}
 * (در بعضی پلتفرم‌ها (a>b)-(a<b) ممکن است دقیقاً همین مقدار بدهد،
 * ولی استاندارد نبودن را با نرمال‌سازی تست می‌کنیم)
 * ============================================================ */
static int norm(int v) {
    if (v < 0) return -1;
    if (v > 0) return 1;
    return 0;
}

/* ============================================================
 * TEST 1 — cmp_ptr
 * ============================================================ */
TEST(test_cmp_ptr)
{
    int a, b;
    int *pa = &a;
    int *pb = &b;

    ASSERT_TRUE(norm(cmp_ptr(pa, pa)) == 0);

    if (pa < pb) {
        ASSERT_TRUE(norm(cmp_ptr(pa, pb)) < 0);
        ASSERT_TRUE(norm(cmp_ptr(pb, pa)) > 0);
    } else {
        ASSERT_TRUE(norm(cmp_ptr(pa, pb)) > 0);
        ASSERT_TRUE(norm(cmp_ptr(pb, pa)) < 0);
    }
}

/* ============================================================
 * TEST 2 — cmp_int
 * ============================================================ */
TEST(test_cmp_int)
{
    intptr_t a = 5;
    intptr_t b = 10;
    intptr_t c = 5;

    ASSERT_EQ(norm(cmp_int(&a, &b)), -1);
    ASSERT_EQ(norm(cmp_int(&b, &a)), 1);
    ASSERT_EQ(norm(cmp_int(&a, &c)), 0);
}

/* ============================================================
 * TEST 3 — cmp_uint
 * ============================================================ */
TEST(test_cmp_uint)
{
    uintptr_t a = 3;
    uintptr_t b = 7;
    uintptr_t c = 3;

    ASSERT_EQ(norm(cmp_uint(&a, &b)), -1);
    ASSERT_EQ(norm(cmp_uint(&b, &a)), 1);
    ASSERT_EQ(norm(cmp_uint(&a, &c)), 0);
}

/* ============================================================
 * TEST 4 — cmp_str
 * ============================================================ */
TEST(test_cmp_str)
{
    const char *s1 = "Apple";
    const char *s2 = "Banana";
    const char *s3 = "Apple";

    const char *a = s1;
    const char *b = s2;
    const char *c = s3;

    ASSERT_EQ(norm(cmp_str(&a, &c)), 0);
    ASSERT_TRUE(cmp_str(&a, &b) < 0);
    ASSERT_TRUE(cmp_str(&b, &a) > 0);
}

/* ============================================================
 * TEST 5 — cmp_str_case
 * ============================================================ */
TEST(test_cmp_str_case)
{
    const char *s1 = "hello";
    const char *s2 = "HELLO";
    const char *s3 = "WORLD";

    const char *a = s1;
    const char *b = s2;
    const char *c = s3;

    ASSERT_EQ(norm(cmp_str_case(&a, &b)), 0);
    ASSERT_TRUE(cmp_str_case(&a, &c) < 0 || cmp_str_case(&a, &c) > 0);
}

/* ============================================================
 * TEST 6 — cmp_equals_default
 * ============================================================ */
TEST(test_cmp_equals_default)
{
    intptr_t a = 100;
    intptr_t b = 100;
    intptr_t c = 200;

    comparator_t cmp;
    cmp.compare = cmp_int;
    cmp.equals = NULL;

    ASSERT_TRUE(cmp_equals_default(&a, &b, cmp));
    ASSERT_FALSE(cmp_equals_default(&a, &c, cmp));
}

/* ============================================================
 * TEST 7 — cmp_equals_default (string version)
 * ============================================================ */
TEST(test_cmp_equals_default_str)
{
    const char *a = "Alpha";
    const char *b = "Alpha";
    const char *c = "Beta";

    comparator_t cmp;
    cmp.compare = cmp_str;
    cmp.equals = NULL;

    ASSERT_TRUE(cmp_equals_default(&a, &b, cmp));
    ASSERT_FALSE(cmp_equals_default(&a, &c, cmp));
}

