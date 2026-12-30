#include "test_framework.h"
#include <string.h>

#include <c_core/memory/_02_malloc_allocator.h>
#include <c_core/memory/_07_guard_allocator.h>

TEST(test_guard_allocator_basic)
{
    c_core_allocator_t backing = c_core_malloc_allocator();

    c_core_guard_allocator_ctx_t G;
    c_core_allocator_t A = c_core_guard_allocator(&G, backing);

    void* p = A.allocate(A.ctx, 100, 8);
    ASSERT_NOT_NULL(p);

    /* write into user region */
    memset(p, 0x5A, 100);

    /* freeing should work without crash */
    A.deallocate(A.ctx, p, 100);

    ASSERT_TRUE(1);
}

/* we cannot reliably trigger guard corruption in test
 * but we can still verify multiple alloc/free
 */
TEST(test_guard_allocator_multiple)
{
    c_core_allocator_t backing = c_core_malloc_allocator();
    c_core_guard_allocator_ctx_t G;
    c_core_allocator_t A = c_core_guard_allocator(&G, backing);

    void* p1 = A.allocate(A.ctx, 50, 8);
    void* p2 = A.allocate(A.ctx, 200, 8);
    ASSERT_NOT_NULL(p1);
    ASSERT_NOT_NULL(p2);

    memset(p1, 1, 50);
    memset(p2, 2, 200);

    A.deallocate(A.ctx, p1, 50);
    A.deallocate(A.ctx, p2, 200);

    ASSERT_TRUE(1);
}
