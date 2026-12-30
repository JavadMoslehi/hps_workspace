#include <_01_allocator.h>
#include "test_framework.h"
#include <stdlib.h>
#include <string.h>

/* Dummy malloc-based allocator for test */
static void* test_alloc(void* ctx, size_t size, size_t align)
{
    (void)ctx; (void)align;
    return malloc(size);
}
static void test_free(void* ctx, void* ptr, size_t size)
{
    (void)ctx; (void)size;
    free(ptr);
}

TEST(test_allocator_base)
{
    c_core_allocator_t a;
    a.ctx = NULL;
    a.allocate = test_alloc;
    a.deallocate = test_free;

    void* p = a.allocate(a.ctx, 128, sizeof(void*));
    ASSERT_NOT_NULL(p);

    memset(p, 0xAB, 128);

    a.deallocate(a.ctx, p, 0);

    ASSERT_TRUE(1);
}
