#ifndef _19_C_BUFFER_OBJECT_H_
#define _19_C_BUFFER_OBJECT_H_

#include "_18_c_object_runtime.h"
#include "_11b_c_memory_utils.h"
#include <string.h>

/*
 * Buffer Object — manages raw byte arrays with owned memory.
 */

typedef struct buffer_t {
    object_t base;
    void* data;
    size_t size;
    size_t capacity;
} buffer_t;

/*──────────────────────────────────────────*/
/* forward declarations                      */
/*──────────────────────────────────────────*/

static void buffer_destroy(void* self);
static int buffer_compare(const void* lhs, const void* rhs);

/*──────────────────────────────────────────*/
/* vtable                                    */
/*──────────────────────────────────────────*/

static const object_vtable_t BUFFER_VTABLE = {
    .type_name = "Buffer",
    .destroy = buffer_destroy,
    .clone   = NULL,
    .compare = buffer_compare,
    .to_string = NULL
};

/*──────────────────────────────────────────*/
/* init/create                               */
/*──────────────────────────────────────────*/

static inline error_t buffer_init_empty(buffer_t* buf)
{
    if (!buf) return ERROR_INVALID_ARGUMENT;
    object_init(&buf->base, 0x0201u, &BUFFER_VTABLE, OBJECT_FLAG_NONE);
    buf->data = NULL;
    buf->size = 0;
    buf->capacity = 0;
    return ERROR_OK;
}

static inline error_t buffer_init_copy(buffer_t* buf, const void* src, size_t len)
{
    if (!buf || (!src && len > 0)) return ERROR_INVALID_ARGUMENT;
    error_t err = buffer_init_empty(buf);
    if (err != ERROR_OK) return err;

    if (len > 0) {
        buf->data = mem_alloc(len);
        if (!buf->data) return ERROR_NO_MEMORY;
        mem_copy(buf->data, src, len);
    }
    buf->size = buf->capacity = len;
    return ERROR_OK;
}

/*──────────────────────────────────────────*/
/* destroy                                   */
/*──────────────────────────────────────────*/

static void buffer_destroy(void* self)
{
    buffer_t* buf = (buffer_t*)self;
    if (!object_is_valid(&buf->base)) return;

    if (buf->data) {
        mem_secure_clear(buf->data, buf->size);
        mem_free(buf->data);
        buf->data = NULL;
    }

    buf->size = buf->capacity = 0;
    object_invalidate(&buf->base);
}

/*──────────────────────────────────────────*/
/* compare                                   */
/*──────────────────────────────────────────*/

static int buffer_compare(const void* lhs, const void* rhs)
{
    const buffer_t* a = (const buffer_t*)lhs;
    const buffer_t* b = (const buffer_t*)rhs;
    if (a->size != b->size)
        return (a->size > b->size) ? 1 : -1;
    return mem_compare(a->data, b->data, a->size);
}

/*──────────────────────────────────────────*/
/* basic helpers                             */
/*──────────────────────────────────────────*/

static inline const void* buffer_data(const buffer_t* buf)
{
    return buf ? buf->data : NULL;
}

static inline size_t buffer_size(const buffer_t* buf)
{
    return buf ? buf->size : 0;
}

static inline error_t buffer_resize(buffer_t* buf, size_t new_size)
{
    if (!buf || buf->flags & OBJECT_FLAG_IMMUTABLE) return ERROR_ACCESS_DENIED;
    void* new_data = mem_resize(buf->data, new_size);
    if (!new_data) return ERROR_NO_MEMORY;
    buf->data = new_data;
    buf->capacity = new_size;
    if (buf->size > new_size)
        buf->size = new_size;
    return ERROR_OK;
}

#endif /* _19_C_BUFFER_OBJECT_H_ */
