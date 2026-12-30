#ifndef _21_C_ARRAY_OBJECT_H_
#define _21_C_ARRAY_OBJECT_H_

#include "_18_c_object_runtime.h"
#include "_11b_c_memory_utils.h"

typedef struct array_t {
    object_t base;
    object_t** items;
    size_t size;
    size_t capacity;
} array_t;

/*────────────────────────────────*/

static void array_destroy(void* self);

static const object_vtable_t ARRAY_VTABLE = {
    .type_name = "Array",
    .destroy = array_destroy,
    .clone = NULL,
    .compare = NULL,
    .to_string = NULL
};

/*────────────────────────────────*/

static inline error_t array_init(array_t* arr)
{
    if (!arr) return ERROR_INVALID_ARGUMENT;

    object_init(&arr->base, 0x0301u, &ARRAY_VTABLE, OBJECT_FLAG_NONE);

    arr->items = NULL;
    arr->size = 0;
    arr->capacity = 0;

    return ERROR_OK;
}

/*────────────────────────────────*/

static inline error_t array_reserve(array_t* arr, size_t new_cap)
{
    if (new_cap <= arr->capacity)
        return ERROR_OK;

    void* mem = mem_resize(arr->items, new_cap * sizeof(object_t*));
    if (!mem)
        return ERROR_NO_MEMORY;

    arr->items = mem;
    arr->capacity = new_cap;

    return ERROR_OK;
}

/*────────────────────────────────*/

static inline error_t array_push(array_t* arr, object_t* obj)
{
    if (!arr || !obj)
        return ERROR_INVALID_ARGUMENT;

    if (arr->size == arr->capacity)
    {
        size_t new_cap = arr->capacity ? arr->capacity * 2 : 8;
        error_t err = array_reserve(arr, new_cap);
        if (err) return err;
    }

    arr->items[arr->size++] = object_retain(obj);
    return ERROR_OK;
}

/*────────────────────────────────*/

static inline object_t* array_get(const array_t* arr, size_t index)
{
    if (!arr || index >= arr->size)
        return NULL;

    return arr->items[index];
}

/*────────────────────────────────*/

static inline size_t array_size(const array_t* arr)
{
    return arr ? arr->size : 0;
}

/*────────────────────────────────*/

static void array_destroy(void* self)
{
    array_t* arr = (array_t*)self;

    for (size_t i = 0; i < arr->size; ++i)
        object_release(arr->items[i]);

    mem_free(arr->items);

    object_invalidate(&arr->base);
}

#endif
