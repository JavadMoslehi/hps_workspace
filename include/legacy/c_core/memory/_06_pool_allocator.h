#pragma once
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "_01_allocator.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================
 * Pool Allocator (fixed-size blocks)
 * ============================================================ */

typedef struct c_core_pool_allocator_ctx_t {
    uint8_t*  base;         /* start of pool memory     */
    size_t    block_size;   /* size of each block       */
    size_t    capacity;     /* number of blocks         */
    void*     free_list;    /* singly linked list of free blocks */
    c_core_allocator_t backing;
} c_core_pool_allocator_ctx_t;

/*
 * Node stored inside each free block:
 * [ pointer to next free block ]
 */
typedef struct c_core_pool_node_t {
    struct c_core_pool_node_t* next;
} c_core_pool_node_t;

/* ------------------------------------------------------------
 * allocate
 * ------------------------------------------------------------ */
static inline void*
c_core_pool_allocator_alloc(
    void* ctx,
    size_t size,
    size_t alignment)
{
    c_core_pool_allocator_ctx_t* p = (c_core_pool_allocator_ctx_t*)ctx;

    /* must request exactly block_size or smaller */
    if (size > p->block_size)
        return NULL;

    if (!p->free_list)
        return NULL; /* OOM */

    c_core_pool_node_t* node = (c_core_pool_node_t*)p->free_list;
    p->free_list = node->next;

    return (void*)node;
}

/* ------------------------------------------------------------
 * deallocate
 * ------------------------------------------------------------ */
static inline void
c_core_pool_allocator_dealloc(
    void* ctx,
    void* ptr,
    size_t size)
{
    (void)size;
    if (!ptr) return;

    c_core_pool_allocator_ctx_t* p = (c_core_pool_allocator_ctx_t*)ctx;

    c_core_pool_node_t* node = (c_core_pool_node_t*)ptr;
    node->next = (c_core_pool_node_t*)p->free_list;
    p->free_list = node;
}

/* ------------------------------------------------------------
 * init
 * ------------------------------------------------------------ */
static inline int
c_core_pool_allocator_init(
    c_core_pool_allocator_ctx_t* pool,
    c_core_allocator_t backing,
    size_t block_size,
    size_t capacity)
{
    if (block_size < sizeof(void*))
        block_size = sizeof(void*); /* ensure space for next ptr */

    pool->backing = backing;
    pool->block_size = block_size;
    pool->capacity = capacity;

    size_t total_bytes = block_size * capacity;

    pool->base = (uint8_t*)
        backing.allocate(backing.ctx, total_bytes, sizeof(void*));

    if (!pool->base)
        return 0;

    /* build free list: block0->block1->block2->... */
    pool->free_list = pool->base;
    for (size_t i = 0; i < capacity; i++) {
        uint8_t* block = pool->base + i * block_size;
        c_core_pool_node_t* node = (c_core_pool_node_t*)block;

        if (i + 1 < capacity)
            node->next = (c_core_pool_node_t*)(pool->base + (i + 1) * block_size);
        else
            node->next = NULL;
    }

    return 1;
}

/* ------------------------------------------------------------
 * destroy
 * ------------------------------------------------------------ */
static inline void
c_core_pool_allocator_destroy(
    c_core_pool_allocator_ctx_t* p)
{
    if (p->base) {
        p->backing.deallocate(p->backing.ctx, p->base, 0);
        p->base = NULL;
    }
    p->free_list = NULL;
    p->block_size = 0;
    p->capacity = 0;
}

#ifdef __cplusplus
}
#endif

