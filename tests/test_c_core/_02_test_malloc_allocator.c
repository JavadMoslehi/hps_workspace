#include "test_framework.h"
#include <string.h>
#include <c_core/memory/_02_malloc_allocator.h>

TEST(test_malloc_allocator_basic)
{
    c_core_allocator_t a = c_core_malloc_allocator();

    void* p = a.allocate(a.ctx, 256, sizeof(void*));
    ASSERT_NOT_NULL(p);

    memset(p, 0xCD, 256);

    a.deallocate(a.ctx, p, 0);

    ASSERT_TRUE(1);
}

TEST(test_malloc_allocator_multiple)
{
    c_core_allocator_t a = c_core_malloc_allocator();

    void* p1 = a.allocate(a.ctx, 64, sizeof(void*));
    void* p2 = a.allocate(a.ctx, 128, sizeof(void*));
    void* p3 = a.allocate(a.ctx, 32, sizeof(void*));

    ASSERT_NOT_NULL(p1);
    ASSERT_NOT_NULL(p2);
    ASSERT_NOT_NULL(p3);

    memset(p1, 1, 64);
    memset(p2, 2, 128);
    memset(p3, 3, 32);

    a.deallocate(a.ctx, p1, 0);
    a.deallocate(a.ctx, p2, 0);
    a.deallocate(a.ctx, p3, 0);

    ASSERT_TRUE(1);
}
