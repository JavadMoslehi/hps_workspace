#include "test_framework.h"
#include <stdint.h>
#include <string.h>
#include <c_core/memory/_03_aligned_alloc.h>

static int is_aligned(void* p, size_t a)
{
    return ((uintptr_t)p % a) == 0;
}

TEST(test_aligned_alloc_basic)
{
    size_t alignments[] = {8, 16, 32, 64};
    for (int i = 0; i < 4; i++) {
        size_t A = alignments[i];

        void* p = c_core_malloc_aligned(A, 200);
        ASSERT_NOT_NULL(p);
        ASSERT_TRUE(is_aligned(p, A));

        memset(p, 0xEF, 200);

        c_core_free_aligned(p);
    }

    ASSERT_TRUE(1);
}
