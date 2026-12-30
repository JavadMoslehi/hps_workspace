#include "mem.h"
#include "../../../tests/testframwork/test_framework.h"

/* =====================================================================
 * TEST 1 — mem_alloc / mem_free
 * ===================================================================== */
TEST(test_mem_alloc_free)
{
    uint8_t *p = mem_alloc(10, sizeof(uint8_t));
    ASSERT_NOT_NULL(p);

    /* داده‌ها باید صفر باشند */
    for (int i = 0; i < 10; i++)
        ASSERT_EQ(p[i], 0);

    mem_free((void**)&p);
    ASSERT_NULL(p);
}

/* =====================================================================
 * TEST 2 — memory_new / memory_delete
 * ===================================================================== */
TEST(test_memory_new_delete)
{
    int *arr = memory_new(int, 5);
    ASSERT_NOT_NULL(arr);

    /* صفر بودن داده‌ها */
    for (int i = 0; i < 5; i++)
        ASSERT_EQ(arr[i], 0);

    memory_delete(arr);
    ASSERT_NULL(arr);
}

/* =====================================================================
 * TEST 3 — mem_resize (grow)
 * ===================================================================== */
TEST(test_mem_resize_grow)
{
    int *p = memory_new(int, 3);
    ASSERT_NOT_NULL(p);

    p[0] = 10;
    p[1] = 20;
    p[2] = 30;

    /* افزایش ظرفیت به 6 */
    p = memory_resize(int, p, 3, 6);
    ASSERT_NOT_NULL(p);

    /* سه مقدار اول باید حفظ شده باشند */
    ASSERT_EQ(p[0], 10);
    ASSERT_EQ(p[1], 20);
    ASSERT_EQ(p[2], 30);

    /* سه مقدار جدید باید صفر باشند */
    ASSERT_EQ(p[3], 0);
    ASSERT_EQ(p[4], 0);
    ASSERT_EQ(p[5], 0);

    memory_delete(p);
}

/* =====================================================================
 * TEST 4 — mem_resize to zero (free)
 * ===================================================================== */
TEST(test_mem_resize_to_zero)
{
    int *p = memory_new(int, 4);
    ASSERT_NOT_NULL(p);

    p = memory_resize(int, p, 4, 0);
    ASSERT_NULL(p);
}

/* =====================================================================
 * TEST 5 — mem_copy
 * ===================================================================== */
TEST(test_mem_copy)
{
    int src[4] = {1,2,3,4};
    int dst[4] = {0};

    memory_copy(int, dst, src, 4);

    ASSERT_MEM_EQ(dst, src, 4 * sizeof(int));
}

/* =====================================================================
 * TEST 6 — mem_move (overlap-safe)
 * ===================================================================== */
TEST(test_mem_move_overlap)
{
    uint8_t buf[8] = {1,2,3,4,5,6,7,8};

    /* move به سمت جلو: [1,2,3,4] → [3,4,5,6] */
    mem_move(buf + 2, buf, 4, sizeof(uint8_t));

    uint8_t expected[8] = {1,2,1,2,3,4,7,8};
    ASSERT_MEM_EQ(buf, expected, 8);
}

/* =====================================================================
 * TEST 7 — mem_clear
 * ===================================================================== */
TEST(test_mem_clear)
{
    int a[5] = {10,20,30,40,50};
    memory_clear(int, a, 5);

    for (int i = 0; i < 5; i++)
        ASSERT_EQ(a[i], 0);
}

/* =====================================================================
 * TEST 8 — mem_compare
 * ===================================================================== */
TEST(test_mem_compare)
{
    int a[3] = {1,2,3};
    int b[3] = {1,2,3};
    int c[3] = {1,2,4};

    ASSERT_EQ(mem_compare(a, b, 3, sizeof(int)), 0);
    ASSERT_NEQ(mem_compare(a, c, 3, sizeof(int)), 0);
}

/* =====================================================================
 * TEST 9 — mem_set
 * ===================================================================== */
TEST(test_mem_set)
{
    int src[3] = {7,8,9};
    int dst[3] = {0};

    memory_set(int, dst, src, 3);

    ASSERT_MEM_EQ(dst, src, 3 * sizeof(int));
}

/* =====================================================================
 * TEST 10 — mem_is_valid
 * ===================================================================== */
TEST(test_mem_is_valid)
{
    int x = 5;
    ASSERT_TRUE(mem_is_valid(&x));
    ASSERT_FALSE(mem_is_valid(NULL));
}

