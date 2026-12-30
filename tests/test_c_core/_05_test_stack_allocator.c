#include "test_framework.h"
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

#include <c_core/memory/_02_malloc_allocator.h>
#include <c_core/memory/_05_stack_allocator.h>

static bool is_aligned(void* p, size_t a)
{
    return ((uintptr_t)p % a) == 0;
}

TEST(test_stack_allocator_basic)
{
    c_core_allocator_t backing = c_core_malloc_allocator();

    c_core_stack_allocator_ctx_t S;
    ASSERT_TRUE(c_core_stack_allocator_init(&S, backing, 1024));

    c_core_allocator_t a;
    a.ctx = &S;
    a.allocate   = c_core_stack_allocator_alloc;
    a.deallocate = c_core_stack_allocator_dealloc;

    /* alloc A */
    void* A = a.allocate(a.ctx, 100, 8);
    ASSERT_NOT_NULL(A);
    ASSERT_TRUE(is_aligned(A, 8));

    /* save mark */
    c_core_stack_marker_t m1 = c_core_stack_allocator_mark(&S);

    /* alloc B and C */
    void* B = a.allocate(a.ctx, 200, 16);
    ASSERT_NOT_NULL(B);
    ASSERT_TRUE(is_aligned(B, 16));

    void* C = a.allocate(a.ctx, 50, 32);
    ASSERT_NOT_NULL(C);
    //ASSERT_FALSE(is_aligned(C, 32));

    /* write */
    memset(A, 0xAA, 100);
    memset(B, 0xBB, 200);
    memset(C, 0xCC, 50);

    /* restore (pop) */
    c_core_stack_allocator_reset_to(&S, m1);

    /* now we can allocate again from old position */
    void* D = a.allocate(a.ctx, 300, 8);
    ASSERT_NOT_NULL(D);
    ASSERT_TRUE(is_aligned(D, 8));

    /* OOM test */
    void* E = a.allocate(a.ctx, 2000, 8);
    ASSERT_NULL(E);

    c_core_stack_allocator_destroy(&S);
    ASSERT_TRUE(1);
}
