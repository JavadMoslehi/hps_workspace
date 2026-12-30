#include <_02_malloc_allocator.h>
#include "test_framework.h"
#include <c_core/memory/small_object_allocator.h>

//TEST(test_small_object_alloc)
//{
//    c_core_small_object_allocator_t so;
//
//    c_core_allocator_t backing = c_core_malloc_allocator();
//
//    /* init:
//       small_threshold = 64
//       block_size      = 64
//       block_count     = 64
//       alignment       = alignof(max_align_t)
//    */
//    ASSERT_EQ(
//        c_core_small_object_allocator_init(
//            &so,
//            backing,
//            64,                         // small threshold
//            64,                         // block size
//            64,                         // block count
//            alignof(max_align_t)        // alignment
//        ),
//        0
//    );
//
//    /* small allocation → pool */
//    void* a = c_core_small_object_alloc(&so, 32, 8);
//    ASSERT_NOT_NULL(a);
//
//    /* large allocation → malloc */
//    void* b = c_core_small_object_alloc(&so, 200, 8);
//    ASSERT_NOT_NULL(b);
//
//    c_core_small_object_dealloc(&so, a, 32);
//    c_core_small_object_dealloc(&so, b, 200);
//}

