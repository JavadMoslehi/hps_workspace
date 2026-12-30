//#pragma once
//#include "allocator.h"
//
//typedef struct c_core_scope_entry {
//    void* ptr;
//    size_t size;
//    c_core_allocator_t allocator;
//} c_core_scope_entry_t;
//
//typedef struct c_core_scope {
//    c_core_scope_entry_t* entries;
//    size_t capacity;
//    size_t count;
//} c_core_scope_t;
//
//static inline void c_core_scope_init(c_core_scope_t* s, c_core_scope_entry_t* buffer, size_t capacity) {
//    s->entries = buffer;
//    s->capacity = capacity;
//    s->count = 0;
//}
//
//static inline void* c_core_scope_push(c_core_scope_t* s, c_core_allocator_t a, size_t size, size_t align) {
//    void* p = a.allocate(a.ctx, size, align);
//    if (!p) return NULL;
//
//    if (s->count < s->capacity) {
//        s->entries[s->count++] = (c_core_scope_entry_t){p, size, a};
//    } else {
//        /* در دنیای واقعی اینجا باید ری‌سایز شود یا پانیک کند */
//        a.deallocate(a.ctx, p, size);
//        return NULL;
//    }
//    return p;
//}
//
//static inline void c_core_scope_end(c_core_scope_t* s) {
//    /* آزاد سازی معکوس (LIFO) */
//    for (size_t i = s->count; i > 0; --i) {
//        c_core_scope_entry_t* e = &s->entries[i - 1];
//        e->allocator.deallocate(e->allocator.ctx, e->ptr, e->size);
//    }
//    s->count = 0;
//}
