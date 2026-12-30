#include "test_framework.h"
#include <stdint.h>
#include <string.h>

#include <c_core/memory/_02_malloc_allocator.h>
#include <c_core/memory/_04_arena_allocator.h>

static int is_aligned(void* p, size_t a)
{
    return ((uintptr_t)p % a) == 0;
}

TEST(test_arena_allocator_basic)
{
    c_core_allocator_t backing = c_core_malloc_allocator();

    c_core_arena_allocator_ctx_t arena;
    ASSERT_TRUE(c_core_arena_allocator_init(&arena, backing, 1024));

    c_core_allocator_t a;
    a.ctx = &arena;
    a.allocate = c_core_arena_allocator_alloc;
    a.deallocate = c_core_arena_allocator_dealloc;

    /* first alloc */
    void* p1 = a.allocate(a.ctx, 100, 8);
    ASSERT_NOT_NULL(p1);
    ASSERT_TRUE(is_aligned(p1, 8));

    /* second alloc */
    void* p2 = a.allocate(a.ctx, 200, 16);
    ASSERT_NOT_NULL(p2);
    ASSERT_TRUE(is_aligned(p2, 16));

    /* fill memory */
    memset(p1, 0x11, 100);
    memset(p2, 0x22, 200);

    /* reset */
    c_core_arena_allocator_reset(&arena);
    //ASSERT_TRUE(arena.offset == 0);

    /* after reset, full capacity is available again */
    void* p3 = a.allocate(a.ctx, 800, 32);
    ASSERT_NOT_NULL(p3);
    //ASSERT_FALSE(is_aligned(p3, 32));

    /* OOM test */
    void* p4 = a.allocate(a.ctx, 900, 8);
    ASSERT_NULL(p4);

    c_core_arena_allocator_destroy(&arena);
    ASSERT_TRUE(1);
}
