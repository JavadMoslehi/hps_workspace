//#pragma once
//
///* =====================================================================
// * c_core/memory/allocator_debug.h
// *
// * Debug Proxy Allocator:
// *  - Magic numbers for header validation.
// *  - Canary bytes for detecting Buffer Overflows.
// *  - Active allocation tracking (Linked List).
// *  - Leak reporting.
// * =====================================================================*/
//
//#include "allocator.h"
//#include <stdio.h>
//#include <assert.h>
//
//#ifdef __cplusplus
//extern "C" {
//#endif
//
//#define C_CORE_DEBUG_MAGIC  0xDEADC0DE
//#define C_CORE_CANARY_VALUE 0xAA
//#define C_CORE_CANARY_SIZE  8
//
///* ---------------------------------------------------------------------
// * Metadata Header (در ابتدای هر بلاک ذخیره می‌شود)
// * --------------------------------------------------------------------*/
//typedef struct c_core_debug_header {
//    uint32_t magic;
//    size_t requested_size;
//    struct c_core_debug_header* next;
//    struct c_core_debug_header* prev;
//    /* Canary bytes follow the header... */
//} c_core_debug_header_t;
//
///* ---------------------------------------------------------------------
// * Debug Allocator State
// * --------------------------------------------------------------------*/
//typedef struct c_core_debug_allocator {
//    c_core_allocator_t base;        /* آلوکیتور واقعی (مثلاً malloc_st) */
//    c_core_debug_header_t* head;    /* لیست پیوندی بلاک‌های زنده */
//    size_t active_allocations;
//    size_t total_leaked_bytes;
//} c_core_debug_allocator_t;
//
///* ---------------------------------------------------------------------
// * Internal Helpers
// * --------------------------------------------------------------------*/
//
//static inline void
//c_core_debug_verify_canary(void* ptr, size_t size) {
//    uint8_t* canary = (uint8_t*)ptr + size;
//    for (size_t i = 0; i < C_CORE_CANARY_SIZE; ++i) {
//        if (canary[i] != C_CORE_CANARY_VALUE) {
//            fprintf(stderr, "[MEM ERROR] Buffer Overflow detected at %p!\n", ptr);
//            abort();
//        }
//    }
//}
//
///* ---------------------------------------------------------------------
// * Implementation
// * --------------------------------------------------------------------*/
//
//static inline void*
//c_core_debug_allocate(void* ctx, size_t size, size_t alignment) {
//    c_core_debug_allocator_t* dbg = (c_core_debug_allocator_t*)ctx;
//
//    /* محاسبه اندازه کل: Header + Canary + User Size + Tail Canary */
//    size_t total_size = sizeof(c_core_debug_header_t) + C_CORE_CANARY_SIZE + size + C_CORE_CANARY_SIZE;
//
//    /* از آلوکیتور پایه حافظه می‌گیریم */
//    void* raw = dbg->base.allocate(dbg->base.ctx, total_size, alignment);
//    if (!raw) return NULL;
//
//    /* تنظیم Header */
//    c_core_debug_header_t* header = (c_core_debug_header_t*)raw;
//    header->magic = C_CORE_DEBUG_MAGIC;
//    header->requested_size = size;
//
//    /* مدیریت لیست پیوندی */
//    header->next = dbg->head;
//    header->prev = NULL;
//    if (dbg->head) dbg->head->prev = header;
//    dbg->head = header;
//
//    dbg->active_allocations++;
//    dbg->total_leaked_bytes += size;
//
//    /* نوشتن Canaryها */
//    uint8_t* head_canary = (uint8_t*)raw + sizeof(c_core_debug_header_t);
//    memset(head_canary, C_CORE_CANARY_VALUE, C_CORE_CANARY_SIZE);
//
//    void* user_ptr = head_canary + C_CORE_CANARY_SIZE;
//    uint8_t* tail_canary = (uint8_t*)user_ptr + size;
//    memset(tail_canary, C_CORE_CANARY_VALUE, C_CORE_CANARY_SIZE);
//
//    return user_ptr;
//}
//
//static inline void
//c_core_debug_deallocate(void* ctx, void* ptr, size_t size) {
//    if (!ptr) return;
//    c_core_debug_allocator_t* dbg = (c_core_debug_allocator_t*)ctx;
//
//    /* عقب رفتن برای رسیدن به Header */
//    uint8_t* head_canary = (uint8_t*)ptr - C_CORE_CANARY_SIZE;
//    c_core_debug_header_t* header = (c_core_debug_header_t*)(head_canary - sizeof(c_core_debug_header_t));
//
//    /* ۱. چک کردن Magic Number */
//    if (header->magic != C_CORE_DEBUG_MAGIC) {
//        fprintf(stderr, "[MEM ERROR] Invalid free or Double free at %p!\n", ptr);
//        abort();
//    }
//
//    /* ۲. چک کردن سرریز (Canaries) */
//    c_core_debug_verify_canary(ptr, header->requested_size);
//
//    /* ۳. حذف از لیست پیوندی */
//    if (header->prev) header->prev->next = header->next;
//    if (header->next) header->next->prev = header->prev;
//    if (dbg->head == header) dbg->head = header->next;
//
//    dbg->active_allocations--;
//    dbg->total_leaked_bytes -= header->requested_size;
//
//    /* ۴. ابطال Magic برای جلوگیری از Double Free */
//    header->magic = 0;
//
//    /* ۵. آزادسازی واقعی */
//    size_t total_size = sizeof(c_core_debug_header_t) + C_CORE_CANARY_SIZE + header->requested_size + C_CORE_CANARY_SIZE;
//    dbg->base.deallocate(dbg->base.ctx, header, total_size);
//}
//
///* ---------------------------------------------------------------------
// * Leak Report
// * --------------------------------------------------------------------*/
//static inline void
//c_core_debug_report_leaks(c_core_debug_allocator_t* dbg) {
//    if (dbg->active_allocations == 0) {
//        printf("[MEM] No leaks detected. Perfect!\n");
//        return;
//    }
//
//    fprintf(stderr, "[MEM] --- LEAK REPORT ---\n");
//    fprintf(stderr, "[MEM] Active allocations: %zu\n", dbg->active_allocations);
//    fprintf(stderr, "[MEM] Total leaked bytes: %zu\n", dbg->total_leaked_bytes);
//
//    c_core_debug_header_t* curr = dbg->head;
//    while (curr) {
//        void* user_ptr = (uint8_t*)curr + sizeof(c_core_debug_header_t) + C_CORE_CANARY_SIZE;
//        fprintf(stderr, "[MEM] Leak at %p, size: %zu\n", user_ptr, curr->requested_size);
//        curr = curr->next;
//    }
//}
//
//static inline c_core_allocator_t
//c_core_allocator_debug(c_core_debug_allocator_t* dbg, c_core_allocator_t base) {
//    dbg->base = base;
//    dbg->head = NULL;
//    dbg->active_allocations = 0;
//    dbg->total_leaked_bytes = 0;
//
//    c_core_allocator_t a;
//    a.ctx = dbg;
//    a.allocate = c_core_debug_allocate;
//    a.deallocate = c_core_debug_deallocate;
//    return a;
//}
//
//#ifdef __cplusplus
//}
//#endif
