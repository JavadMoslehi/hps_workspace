//#pragma once
//
//#include "utils/utils.h"
//#include <stddef.h>
//#include <stdint.h>
//#include <stdio.h>
//#include "allocator.h"
//#include "secure_zero.h"
//
//#ifdef __cplusplus
//extern "C" {
//#endif
//
///* ================================================================
// * Leak Detector Proxy Allocator
// * ================================================================*/
//
//typedef struct c_core_leak_block {
//    struct c_core_leak_block* next;
//    struct c_core_leak_block* prev;
//    size_t size;
//    void*  user_ptr;
//} c_core_leak_block_t;
//
//typedef struct {
//    c_core_allocator_t backing;
//    c_core_leak_block_t* head;
//    size_t total_allocated;
//    size_t total_freed;
//} c_core_leak_detector_t;
//
///* ------------------------------------------------------------
// * allocate()
// * ----------------------------------------------------------- */
//static inline void*
//c_core_leak_alloc(void* ctx, size_t size, size_t align)
//{
//    c_core_leak_detector_t* ld = ctx;
//
//    size_t total = sizeof(c_core_leak_block_t) + size;
//    uint8_t* raw = ld->backing.allocate(ld->backing.ctx, total, align);
//    if (!raw)
//        return NULL;
//
//    c_core_leak_block_t* blk = (void*)raw;
//    blk->size = size;
//    blk->user_ptr = raw + sizeof(c_core_leak_block_t);
//
//    blk->next = ld->head;
//    blk->prev = NULL;
//    if (ld->head)
//        ld->head->prev = blk;
//    ld->head = blk;
//
//    ld->total_allocated += size;
//
//    return blk->user_ptr;
//}
//
///* ------------------------------------------------------------
// * free()
// * ----------------------------------------------------------- */
//static inline void
//c_core_leak_free(void* ctx, void* ptr, size_t size)
//{
//    if (!ptr) return;
//
//    c_core_leak_detector_t* ld = ctx;
//
//    c_core_leak_block_t* blk =
//        (c_core_leak_block_t*)((uint8_t*)ptr - sizeof(c_core_leak_block_t));
//
//    if (blk->prev)
//        blk->prev->next = blk->next;
//    else
//        ld->head = blk->next;
//
//    if (blk->next)
//        blk->next->prev = blk->prev;
//
//    ld->total_freed += blk->size;
//
//    ld->backing.deallocate(ld->backing.ctx, blk, size);
//}
//
///* ------------------------------------------------------------
// * report leaks
// * ----------------------------------------------------------- */
//static inline void
//c_core_leak_detector_report(c_core_leak_detector_t* ld, FILE* out)
//{
//    fprintf(out, "========== Leak Detector Report ==========\n");
//    fprintf(out, "Total allocated:    %zu bytes\n", ld->total_allocated);
//    fprintf(out, "Total freed:        %zu bytes\n", ld->total_freed);
//
//    size_t leaks = 0, leak_bytes = 0;
//
//    for (c_core_leak_block_t* it = ld->head; it; it = it->next) {
//        fprintf(out,
//                "LEAK: %zu bytes at %p\n",
//                it->size, it->user_ptr);
//        leaks++;
//        leak_bytes += it->size;
//    }
//
//    if (leaks == 0) {
//        fprintf(out, "No leaks detected.\n");
//    } else {
//        fprintf(out, "%zu leaks, %zu bytes total.\n", leaks, leak_bytes);
//    }
//
//    fprintf(out, "==========================================\n");
//}
//
///* ------------------------------------------------------------
// * adapter
// * ----------------------------------------------------------- */
//static inline c_core_allocator_t
//c_core_leak_detector_allocator(c_core_leak_detector_t* ld)
//{
//    c_core_allocator_t a;
//    a.ctx       = ld;
//    a.allocate   = c_core_leak_alloc;
//    a.deallocate = c_core_leak_free;
//    return a;
//}
//
//#ifdef __cplusplus
//}
//#endif
