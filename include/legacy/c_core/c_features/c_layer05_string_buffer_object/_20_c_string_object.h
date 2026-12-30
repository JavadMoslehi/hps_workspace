#ifndef _20_C_STRING_OBJECT_H_
#define _20_C_STRING_OBJECT_H_

#include "_19_c_buffer_object.h"
#include "_11b_c_memory_utils.h"
#include <string.h>

/*
 * String Object — immutable text with length tracking.
 */

typedef struct string_t {
    buffer_t buf; /* inherits object_t */
} string_t;

/*──────────────────────────────────────────*/
/* forward declarations                      */
/*──────────────────────────────────────────*/

static void string_destroy(void* self);
static int  string_compare(const void* lhs, const void* rhs);
static const char* string_to_string(const void* self);

/*──────────────────────────────────────────*/
/* vtable                                    */
/*──────────────────────────────────────────*/

static const object_vtable_t STRING_VTABLE = {
    .type_name = "String",
    .destroy   = string_destroy,
    .clone     = NULL,
    .compare   = string_compare,
    .to_string = string_to_string
};

/*──────────────────────────────────────────*/
/* constructors                              */
/*──────────────────────────────────────────*/

static inline error_t string_init(string_t* str, const char* cstr)
{
    if (!str || !cstr) return ERROR_INVALID_ARGUMENT;
    size_t len = strlen(cstr);
    buffer_t* buf = &str->buf;
    object_init(&buf->base, 0x0202u, &STRING_VTABLE,
                OBJECT_FLAG_IMMUTABLE | OBJECT_FLAG_NONE);
    buf->data = mem_alloc(len + 1);
    if (!buf->data) return ERROR_NO_MEMORY;
    mem_copy(buf->data, cstr, len + 1);
    buf->size = len;
    buf->capacity = len + 1;
    return ERROR_OK;
}

/*──────────────────────────────────────────*/
/* destroy                                   */
/*──────────────────────────────────────────*/

static void string_destroy(void* self)
{
    string_t* str = (string_t*)self;
    buffer_t* buf = &str->buf;

    if (!object_is_valid(&buf->base)) return;

    if (buf->data) {
        mem_secure_clear(buf->data, buf->size + 1);
        mem_free(buf->data);
        buf->data = NULL;
    }

    buf->size = buf->capacity = 0;
    object_invalidate(&buf->base);
}

/*──────────────────────────────────────────*/
/* compare                                   */
/*──────────────────────────────────────────*/

static int string_compare(const void* lhs, const void* rhs)
{
    const string_t* a = (const string_t*)lhs;
    const string_t* b = (const string_t*)rhs;
    return strcmp((const char*)a->buf.data, (const char*)b->buf.data);
}

/*──────────────────────────────────────────*/
/* to_string (identity)                      */
/*──────────────────────────────────────────*/

static const char* string_to_string(const void* self)
{
    const string_t* s = (const string_t*)self;
    return (const char*)s->buf.data;
}

/*──────────────────────────────────────────*/
/* utilities                                 */
/*──────────────────────────────────────────*/

static inline const char* string_data(const string_t* s)
{
    return s ? (const char*)s->buf.data : NULL;
}

static inline size_t string_length(const string_t* s)
{
    return s ? s->buf.size : 0;
}

#endif /* _20_C_STRING_OBJECT_H_ */
