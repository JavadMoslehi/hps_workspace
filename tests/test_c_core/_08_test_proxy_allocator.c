#include "test_framework.h"
#include <string.h>

#include <c_core/memory/_02_malloc_allocator.h>
#include <c_core/memory/_08_proxy_allocator.h>

TEST(test_proxy_allocator_basic)
{
    c_core_allocator_t backing = c_core_malloc_allocator();

    c_core_proxy_allocator_ctx_t P;
    c_core_allocator_t A = c_core_proxy_allocator(&P, backing, 1);

    void* p1 = A.allocate(A.ctx, 100, 8);
    void* p2 = A.allocate(A.ctx, 200, 8);

    ASSERT_NOT_NULL(p1);
    ASSERT_NOT_NULL(p2);

    size_t cur, peak;
    c_core_proxy_allocator_report(&P, &cur, &peak, NULL, NULL);

    ASSERT_TRUE(cur == 300);
    ASSERT_TRUE(peak == 300);

    A.deallocate(A.ctx, p1, 100);
    A.deallocate(A.ctx, p2, 200);

    c_core_proxy_allocator_report(&P, &cur, NULL, NULL, NULL);
    ASSERT_TRUE(cur == 0);

    ASSERT_TRUE(1);
}
