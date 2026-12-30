#pragma once
#include <stddef.h>
#include <stdint.h>
#include <stdatomic.h>
#include <string.h>

#include "_01_allocator.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ============================================================
 * Buddy System Heap Allocator
 * ============================================================ */

#define C_CORE_HEAP_MAX_ORDER 30   /* 2^30 = 1GB */
#define C_CORE_HEAP_MIN_BLOCK   8  /* minimum block size */





/* block header */
typedef struct c_core_heap_block_header {
    uint32_t order;
    uint32_t is_free;
} c_core_heap_block_header_t;

typedef struct c_core_heap_free_node {
    struct c_core_heap_free_node* next;
} c_core_heap_free_node_t;

/* heap context */
typedef struct {
    uint8_t* buffer;
    size_t   capacity;
    size_t   min_block;

    c_core_heap_free_node_t* free_lists[C_CORE_HEAP_MAX_ORDER];
    atomic_flag lock;

    c_core_allocator_t backing;
} c_core_heap_allocator_ctx_t;

/* ------------------------------------------
 * helpers
 * ------------------------------------------ */
static inline size_t order_to_size(size_t min_block, uint32_t order) {
    return min_block << order;
}

static inline uint8_t get_order_for_size(size_t size, size_t min_block) {
    uint32_t order = 0;
    size_t cur = min_block;
    while (cur < size && order < C_CORE_HEAP_MAX_ORDER) {
        cur <<= 1;
        order++;
    }
    return order;
}

static inline uint8_t* ptr_from_header(c_core_heap_block_header_t* h) {
    return (uint8_t*)h;
}

static inline c_core_heap_block_header_t*
header_from_ptr(uint8_t* p) {
    return (c_core_heap_block_header_t*)p;
}

/* buddy address */
static inline uint8_t*
get_buddy(uint8_t* block, size_t block_size, uint8_t* base) {
    size_t offset = block - base;
    size_t buddy_offset = offset ^ block_size;
    return base + buddy_offset;
}

/* ------------------------------------------
 * initialization
 * ------------------------------------------ */
static inline int
c_core_heap_allocator_init(
    c_core_heap_allocator_ctx_t* H,
    c_core_allocator_t backing,
    size_t capacity)
{
    memset(H, 0, sizeof(*H));
    H->backing = backing;
    H->min_block = C_CORE_HEAP_MIN_BLOCK;
    H->capacity = capacity;

    atomic_flag_clear(&H->lock);

    /* allocate raw buffer */
    H->buffer = (uint8_t*)backing.allocate(backing.ctx, capacity, H->min_block);
    if (!H->buffer) return 0;

    /* find nearest order for full buffer */
    uint32_t order = get_order_for_size(capacity, H->min_block);

    /* init header */
    c_core_heap_block_header_t* h = (c_core_heap_block_header_t*)H->buffer;
    h->order = order;
    h->is_free = 1;

    /* add to free list */
    c_core_heap_free_node_t* node =
        (c_core_heap_free_node_t*)(H->buffer + sizeof(c_core_heap_block_header_t));

    node->next = NULL;
    H->free_lists[order] = node;

    return 1;
}

/* ------------------------------------------
 * allocation
 * ------------------------------------------ */
static inline void*
c_core_heap_allocator_alloc(
    void* ctx,
    size_t size,
    size_t alignment)
{
    c_core_heap_allocator_ctx_t* H = (c_core_heap_allocator_ctx_t*)ctx;

    /* lock */
    while (atomic_flag_test_and_set(&H->lock));

    size_t required_size =
        sizeof(c_core_heap_block_header_t) + size;

    if (required_size < H->min_block)
        required_size = H->min_block;

    uint32_t want_order = get_order_for_size(required_size, H->min_block);

    /* search for a free block */
    uint32_t cur_order = want_order;
    while (cur_order < C_CORE_HEAP_MAX_ORDER &&
           H->free_lists[cur_order] == NULL)
    {
        cur_order++;
    }

    if (cur_order >= C_CORE_HEAP_MAX_ORDER) {
        atomic_flag_clear(&H->lock);
        return NULL;
    }

    /* remove block */
    c_core_heap_free_node_t* node = H->free_lists[cur_order];
    H->free_lists[cur_order] = node->next;

    uint8_t* block_ptr = (uint8_t*)node - sizeof(c_core_heap_block_header_t);
    c_core_heap_block_header_t* h = header_from_ptr(block_ptr);

    /* split down to wanted order */
    while (cur_order > want_order) {
        cur_order--;

        size_t block_size = order_to_size(H->min_block, cur_order);
        uint8_t* buddy = get_buddy(block_ptr, block_size, H->buffer);

        /* buddy header */
        c_core_heap_block_header_t* bh = header_from_ptr(buddy);
        bh->order = cur_order;
        bh->is_free = 1;

        /* add buddy to free list */
        c_core_heap_free_node_t* bnode =
            (c_core_heap_free_node_t*)(buddy + sizeof(c_core_heap_block_header_t));

        bnode->next = H->free_lists[cur_order];
        H->free_lists[cur_order] = bnode;

        /* shrink original block */
        h->order = cur_order;
    }

    h->is_free = 0;

    void* user_ptr = block_ptr + sizeof(c_core_heap_block_header_t);

    atomic_flag_clear(&H->lock);
    return user_ptr;




}

/* ------------------------------------------
 * deallocation + coalesce
 * ------------------------------------------ */
static inline void
c_core_heap_allocator_dealloc(
    void* ctx,
    void* ptr,
    size_t size)
{
    if (!ptr) return;

    c_core_heap_allocator_ctx_t* H = (c_core_heap_allocator_ctx_t*)ctx;

    while (atomic_flag_test_and_set(&H->lock));

    uint8_t* block_ptr = (uint8_t*)ptr - sizeof(c_core_heap_block_header_t);
    c_core_heap_block_header_t* h = header_from_ptr(block_ptr);

    h->is_free = 1;

    uint32_t order = h->order;

    /* try coalescing */
    while (order < C_CORE_HEAP_MAX_ORDER - 1) {
        size_t block_size = order_to_size(H->min_block, order);

        uint8_t* buddy = get_buddy(block_ptr, block_size, H->buffer);
        c_core_heap_block_header_t* bh = header_from_ptr(buddy);

        if (!bh->is_free || bh->order != order)
            break;

        /* remove buddy from free list */
        c_core_heap_free_node_t** list = &H->free_lists[order];
        c_core_heap_free_node_t* prev = NULL;
        c_core_heap_free_node_t* cur = *list;

        while (cur) {
            uint8_t* cptr = (uint8_t*)cur - sizeof(c_core_heap_block_header_t);
            if (cptr == buddy) {
                if (prev) prev->next = cur->next;
                else *list = cur->next;
                break;
            }
            prev = cur;
            cur = cur->next;
        }

        /* merge: choose lower address as block */
        if (buddy < block_ptr)
            block_ptr = buddy;

        h = header_from_ptr(block_ptr);
        order++;
        h->order = order;
        h->is_free = 1;
    }

    /* insert merged block */
    c_core_heap_free_node_t* node =
        (c_core_heap_free_node_t*)(block_ptr + sizeof(c_core_heap_block_header_t));

    node->next = H->free_lists[order];
    H->free_lists[order] = node;

    atomic_flag_clear(&H->lock);
}

#ifdef __cplusplus
}
#endif
