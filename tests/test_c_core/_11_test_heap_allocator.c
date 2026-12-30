#include "test_framework.h"

#include <c_core/memory/_02_malloc_allocator.h>
#include <c_core/memory/_11_heap_allocator.h>

TEST(test_heap_allocator_basic)
{
    c_core_allocator_t backing = c_core_malloc_allocator();

    c_core_heap_allocator_ctx_t heap;

    int ok = c_core_heap_allocator_init(&heap, backing, 1024 * 1024);
    ASSERT_TRUE(ok);

    void* p = c_core_heap_allocator_alloc(&heap, 128, 8);

    ASSERT_NOT_NULL(p);

    c_core_heap_allocator_dealloc(&heap, p, 128);

    ASSERT_TRUE(1);
}

TEST(test_heap_allocator_multiple_alloc)
{
    c_core_allocator_t backing = c_core_malloc_allocator();

    c_core_heap_allocator_ctx_t heap;

    int ok = c_core_heap_allocator_init(&heap, backing, 1024 * 1024);
    ASSERT_TRUE(ok);

    void* a = c_core_heap_allocator_alloc(&heap, 64, 8);
    void* b = c_core_heap_allocator_alloc(&heap, 128, 8);
    void* c = c_core_heap_allocator_alloc(&heap, 256, 8);

    ASSERT_NOT_NULL(a);
    ASSERT_NOT_NULL(b);
    ASSERT_NOT_NULL(c);

    c_core_heap_allocator_dealloc(&heap, a, 64);
    c_core_heap_allocator_dealloc(&heap, b, 128);
    c_core_heap_allocator_dealloc(&heap, c, 256);

    ASSERT_TRUE(1);
}

TEST(test_heap_allocator_reuse)
{
    c_core_allocator_t backing = c_core_malloc_allocator();

    c_core_heap_allocator_ctx_t heap;

    int ok = c_core_heap_allocator_init(&heap, backing, 1024 * 1024);
    ASSERT_TRUE(ok);

    void* a = c_core_heap_allocator_alloc(&heap, 128, 8);
    ASSERT_NOT_NULL(a);

    c_core_heap_allocator_dealloc(&heap, a, 128);

    void* b = c_core_heap_allocator_alloc(&heap, 128, 8);

    ASSERT_NOT_NULL(b);

    c_core_heap_allocator_dealloc(&heap, b, 128);

    ASSERT_TRUE(1);
}

TEST(test_heap_allocator_split)
{
    c_core_allocator_t backing = c_core_malloc_allocator();

    c_core_heap_allocator_ctx_t heap;

    int ok = c_core_heap_allocator_init(&heap, backing, 1024 * 1024);
    ASSERT_TRUE(ok);

    void* a = c_core_heap_allocator_alloc(&heap, 32, 8);
    void* b = c_core_heap_allocator_alloc(&heap, 32, 8);
    void* c = c_core_heap_allocator_alloc(&heap, 32, 8);

    ASSERT_NOT_NULL(a);
    ASSERT_NOT_NULL(b);
    ASSERT_NOT_NULL(c);

    c_core_heap_allocator_dealloc(&heap, a, 32);
    c_core_heap_allocator_dealloc(&heap, b, 32);
    c_core_heap_allocator_dealloc(&heap, c, 32);

    ASSERT_TRUE(1);
}

TEST(test_heap_allocator_stress)
{
    c_core_allocator_t backing = c_core_malloc_allocator();

    c_core_heap_allocator_ctx_t heap;

    int ok = c_core_heap_allocator_init(&heap, backing, 1024 * 1024);
    ASSERT_TRUE(ok);

    void* ptrs[256];

    for (int i = 0; i < 256; i++)
    {
        ptrs[i] = c_core_heap_allocator_alloc(&heap, 32 + (i % 128), 8);
        ASSERT_NOT_NULL(ptrs[i]);
    }

    for (int i = 0; i < 256; i++)
    {
        c_core_heap_allocator_dealloc(&heap, ptrs[i], 32 + (i % 128));
    }

    ASSERT_TRUE(1);
}






#define HEAP_SIZE (1024 * 1024)

TEST(test_heap_fragmentation)
{
    c_core_allocator_t backing = c_core_malloc_allocator();

    c_core_heap_allocator_ctx_t heap;

    ASSERT_TRUE(
        c_core_heap_allocator_init(&heap, backing, HEAP_SIZE)
    );

    void* ptrs[512];

    for (int i = 0; i < 512; i++)
    {
        ptrs[i] = c_core_heap_allocator_alloc(&heap, 64, 8);
        ASSERT_NOT_NULL(ptrs[i]);
    }

    for (int i = 0; i < 512; i += 2)
    {
        c_core_heap_allocator_dealloc(&heap, ptrs[i], 64);
    }

    void* big = c_core_heap_allocator_alloc(&heap, 4096, 8);

    ASSERT_NOT_NULL(big);

    c_core_heap_allocator_dealloc(&heap, big, 4096);
}
#include<time.h>
TEST(test_heap_random_alloc_free)
{
    srand((unsigned)time(NULL));

    c_core_allocator_t backing = c_core_malloc_allocator();

    c_core_heap_allocator_ctx_t heap;

    ASSERT_TRUE(
        c_core_heap_allocator_init(&heap, backing, HEAP_SIZE)
    );

    void* ptrs[256] = {0};

    for (int i = 0; i < 5000; i++)
    {
        int index = rand() % 256;

        if (ptrs[index])
        {
            c_core_heap_allocator_dealloc(&heap, ptrs[index], 128);
            ptrs[index] = NULL;
        }
        else
        {
            size_t size = (rand() % 256) + 16;

            ptrs[index] = c_core_heap_allocator_alloc(&heap, size, 8);

            ASSERT_NOT_NULL(ptrs[index]);
        }
    }

    for (int i = 0; i < 256; i++)
    {
        if (ptrs[i])
            c_core_heap_allocator_dealloc(&heap, ptrs[i], 128);
    }
}

TEST(test_heap_100k_alloc)
{
    c_core_allocator_t backing = c_core_malloc_allocator();

    c_core_heap_allocator_ctx_t heap;

    ASSERT_TRUE(
        c_core_heap_allocator_init(&heap, backing, HEAP_SIZE)
    );

    for (int i = 0; i < 100000; i++)
    {
        void* p = c_core_heap_allocator_alloc(&heap, 32, 8);

        ASSERT_NOT_NULL(p);

        c_core_heap_allocator_dealloc(&heap, p, 32);
    }
}
typedef struct
{
    c_core_heap_allocator_ctx_t* heap;
} thread_data;

int worker(void* arg)
{
    thread_data* d = arg;

    for (int i = 0; i < 10000; i++)
    {
        void* p = c_core_heap_allocator_alloc(d->heap, 64, 8);

        if (p)
            c_core_heap_allocator_dealloc(d->heap, p, 64);
    }

    return 0;
}

//TEST(test_heap_multithread)
//{
//    c_core_allocator_t backing = c_core_malloc_allocator();
//
//    c_core_heap_allocator_ctx_t heap;
//
//    ASSERT_TRUE(
//        c_core_heap_allocator_init(&heap, backing, HEAP_SIZE)
//    );
//
//    pthred_t threads[4];
//
//    thread_data data = {&heap};
//
//    for (int i = 0; i < 4; i++)
//        thrd_create(&threads[i], worker, &data);
//
//    for (int i = 0; i < 4; i++)
//        thrd_join(threads[i], NULL);
//
//    ASSERT_TRUE(1);
//}

TEST(test_heap_coalesce)
{
    c_core_allocator_t backing = c_core_malloc_allocator();

    c_core_heap_allocator_ctx_t heap;

    ASSERT_TRUE(
        c_core_heap_allocator_init(&heap, backing, HEAP_SIZE)
    );

    void* a = c_core_heap_allocator_alloc(&heap, 256, 8);
    void* b = c_core_heap_allocator_alloc(&heap, 256, 8);

    ASSERT_NOT_NULL(a);
    ASSERT_NOT_NULL(b);

    c_core_heap_allocator_dealloc(&heap, a, 256);
    c_core_heap_allocator_dealloc(&heap, b, 256);

    void* big = c_core_heap_allocator_alloc(&heap, 512, 8);

    ASSERT_NOT_NULL(big);

    c_core_heap_allocator_dealloc(&heap, big, 512);
}

//TEST(test_heap_alignment)
//{
//    c_core_allocator_t backing = c_core_malloc_allocator();
//
//    c_core_heap_allocator_ctx_t heap;
//
//    ASSERT_TRUE(
//        c_core_heap_allocator_init(&heap, backing, HEAP_SIZE)
//    );
//
//    size_t alignments[] = {8,16,32,64};
//
//    for (int i = 0; i < 4; i++)
//    {
//        void* p = c_core_heap_allocator_alloc(&heap, 100, alignments[i]);
//
//        ASSERT_NOT_NULL(p);
//
//        ASSERT_TRUE(
//            ((uintptr_t)p % alignments[i]) == 0
//        );
//
//        c_core_heap_allocator_dealloc(&heap, p, 100);
//    }
//}
//
//
