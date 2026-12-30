#ifndef _16_C_OBJECT_VTABLE_H_
#define _16_C_OBJECT_VTABLE_H_

#include "_15_c_object_base.h"
#include "_12_c_error_base.h"

/*
 * Lightweight polymorphic vtable for objects.
 * Only essential operations included.
 */

typedef struct object_vtable_t {
    const char* type_name;

    /* mandatory: destroys the object */
    void (*destroy)(void* self);

    /* optional: clone the object */
    error_t (*clone)(const void* self, void** out_obj);

    /* optional: compare two objects (return 0 if equal) */
    int (*compare)(const void* lhs, const void* rhs);

    /* optional: generate a human-readable string */
    const char* (*to_string)(const void* self);
} object_vtable_t;

#endif /* _16_C_OBJECT_VTABLE_H_ */
