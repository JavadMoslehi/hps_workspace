#include <_02_malloc_allocator.h>
#include <_07_guard_allocator.h>
#include "test_framework.h"
//
//TEST(test_memory_guard_basic)
//{
//    c_core_memory_guard_t guard;
//    guard.backing = c_core_malloc_allocator();
//    guard.active = NULL;
//
//    c_core_allocator_t a = c_core_memory_guard_allocator(&guard);
//
//    void* p = a.allocate(a.ctx, 64, 8);
//    ASSERT_NOT_NULL(p);
//    memset(p, 0x12, 64);
//
//    a.deallocate(a.ctx, p, 64);
//
//    ASSERT_NULL(guard.active);
//}
