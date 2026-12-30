#include "test_framework.h"
#include <c_core/memory/_02_malloc_allocator.h>
#include <c_core/memory/_09_memory_tags.h>
#include <c_core/memory/_10_tagged_allocator.h>
#include <string.h>

TEST(test_memory_tags_basic)
{
    c_core_allocator_t backing = c_core_malloc_allocator();

    c_core_tagged_allocator_ctx_t C;
    c_core_allocator_t A = c_core_tagged_allocator(&C, backing, 1);

    c_core_memory_tag_push(C_CORE_TAG_RENDER);
    void* p1 = A.allocate(A.ctx, 100, 8);
    ASSERT_NOT_NULL(p1);

    c_core_memory_tag_push(C_CORE_TAG_AUDIO);
    void* p2 = A.allocate(A.ctx, 200, 8);
    ASSERT_NOT_NULL(p2);

    c_core_memory_tag_pop();

    A.deallocate(A.ctx, p1, 100);
    A.deallocate(A.ctx, p2, 200);

    c_core_memory_tag_stats_t R, Astat;
    c_core_memory_tag_get_stats(C_CORE_TAG_RENDER, &R);
    c_core_memory_tag_get_stats(C_CORE_TAG_AUDIO,  &Astat);

    ASSERT_TRUE(R.total_allocs == 1);
    ASSERT_TRUE(Astat.total_allocs == 1);

    ASSERT_TRUE(1);
}
