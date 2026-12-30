#include <_02_malloc_allocator.h>
#include "test_framework.h"
#include <c_core/memory/global_override.h>
//
//TEST(test_global_override_malloc)
//{
//    c_core_allocator_t a = c_core_malloc_allocator();
//    c_core_global_allocator_set(&a);
//
//    void* p = malloc(64);
//    ASSERT_NOT_NULL(p);
//
//    free(p);
//    ASSERT_TRUE(1);
//}
