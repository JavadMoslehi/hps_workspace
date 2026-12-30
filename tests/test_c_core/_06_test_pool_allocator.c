#include "test_framework.h"
#include <stdint.h>
#include <string.h>

#include <c_core/memory/_02_malloc_allocator.h>
#include <c_core/memory/_06_pool_allocator.h>

TEST(test_pool_allocator_basic)
{
    c_core_allocator_t backing = c_core_malloc_allocator();

    c_core_pool_allocator_ctx_t P;
    ASSERT_TRUE(c_core_pool_allocator_init(&P, backing, 64, 10));

    c_core_allocator_t a;
    a.ctx = &P;
    a.allocate   = c_core_pool_allocator_alloc;
    a.deallocate = c_core_pool_allocator_dealloc;

    /* allocate all blocks */
    void* blocks[10];
    for (int i = 0; i < 10; i++) {
        blocks[i] = a.allocate(a.ctx, 40, 8);
        ASSERT_NOT_NULL(blocks[i]);
        memset(blocks[i], (uint8_t)i, 40);
    }

    /* pool must be empty now */
    void* extra = a.allocate(a.ctx, 40, 8);
    ASSERT_NULL(extra);

    /* free a few blocks */
    a.deallocate(a.ctx, blocks[3], 40);
    a.deallocate(a.ctx, blocks[7], 40);

    /* must be available again */
    void* r1 = a.allocate(a.ctx, 40, 8);
    void* r2 = a.allocate(a.ctx, 40, 8);

    ASSERT_NOT_NULL(r1);
    ASSERT_NOT_NULL(r2);

    /* no more blocks */
    ASSERT_NULL(a.allocate(a.ctx, 40, 8));

    c_core_pool_allocator_destroy(&P);
    ASSERT_TRUE(1);
}
