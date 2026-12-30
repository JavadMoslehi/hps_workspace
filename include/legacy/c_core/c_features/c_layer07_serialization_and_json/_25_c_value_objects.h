#ifndef _25_C_VALUE_OBJECTS_H_
#define _25_C_VALUE_OBJECTS_H_

#include "_18_c_object_runtime.h"
#include "_14_c_error_handling.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef C_VALUE_OBJECT_MAGIC
#define C_VALUE_OBJECT_MAGIC 0x56303155u
#endif

typedef enum value_kind_t {
    VALUE_KIND_NULL = 0,
    VALUE_KIND_BOOL = 1,
    VALUE_KIND_INT64 = 2,
    VALUE_KIND_FLOAT64 = 3
} value_kind_t;

typedef struct value_t {
    object_t      base;
    value_kind_t  kind;
    union {
        int       boolean;
        int64_t   i64;
        double    f64;
    } as;
} value_t;

/*──────────────────────────────────────────────────────────────────────────────*/
/* forward declarations                                                        */
/*──────────────────────────────────────────────────────────────────────────────*/

static void        value_destroy(void* self);
static const char* value_to_string(const void* self);

/* اگر compare/clone در runtime تو موجود نیست و nullable است، این‌ها مشکلی ندارند */
static const object_vtable_t VALUE_VTABLE = {
    "value_t",
    value_destroy,
    NULL,
    NULL,
    value_to_string
};

/*──────────────────────────────────────────────────────────────────────────────*/

static inline error_t value_init_null(value_t* v)
{
    if (!v) return ERROR_INVALID_ARGUMENT;
    memset(v, 0, sizeof(*v));
    object_init(&v->base, C_VALUE_OBJECT_MAGIC, &VALUE_VTABLE, OBJECT_FLAG_IMMUTABLE);
    v->kind = VALUE_KIND_NULL;
    return ERROR_OK;
}

static inline error_t value_init_bool(value_t* v, int b)
{
    if (!v) return ERROR_INVALID_ARGUMENT;
    memset(v, 0, sizeof(*v));
    object_init(&v->base, C_VALUE_OBJECT_MAGIC, &VALUE_VTABLE, OBJECT_FLAG_IMMUTABLE);
    v->kind = VALUE_KIND_BOOL;
    v->as.boolean = !!b;
    return ERROR_OK;
}

static inline error_t value_init_i64(value_t* v, int64_t x)
{
    if (!v) return ERROR_INVALID_ARGUMENT;
    memset(v, 0, sizeof(*v));
    object_init(&v->base, C_VALUE_OBJECT_MAGIC, &VALUE_VTABLE, OBJECT_FLAG_IMMUTABLE);
    v->kind = VALUE_KIND_INT64;
    v->as.i64 = x;
    return ERROR_OK;
}

static inline error_t value_init_f64(value_t* v, double x)
{
    if (!v) return ERROR_INVALID_ARGUMENT;
    memset(v, 0, sizeof(*v));
    object_init(&v->base, C_VALUE_OBJECT_MAGIC, &VALUE_VTABLE, OBJECT_FLAG_IMMUTABLE);
    v->kind = VALUE_KIND_FLOAT64;
    v->as.f64 = x;
    return ERROR_OK;
}

/* heap constructors */

static inline value_t* value_new_null(void)
{
    value_t* v = (value_t*)memory_alloc(sizeof(value_t));
    if (!v) return NULL;
    if (value_init_null(v) != ERROR_OK) {
        memory_free(v);
        return NULL;
    }
    return v;
}

static inline value_t* value_new_bool(int b)
{
    value_t* v = (value_t*)memory_alloc(sizeof(value_t));
    if (!v) return NULL;
    if (value_init_bool(v, b) != ERROR_OK) {
        memory_free(v);
        return NULL;
    }
    return v;
}

static inline value_t* value_new_i64(int64_t x)
{
    value_t* v = (value_t*)memory_alloc(sizeof(value_t));
    if (!v) return NULL;
    if (value_init_i64(v, x) != ERROR_OK) {
        memory_free(v);
        return NULL;
    }
    return v;
}

static inline value_t* value_new_f64(double x)
{
    value_t* v = (value_t*)memory_alloc(sizeof(value_t));
    if (!v) return NULL;
    if (value_init_f64(v, x) != ERROR_OK) {
        memory_free(v);
        return NULL;
    }
    return v;
}

/* accessors */

static inline int value_is_null(const value_t* v)
{
    return v && object_is_valid((const object_t*)v) && v->kind == VALUE_KIND_NULL;
}

static inline int value_as_bool(const value_t* v, int default_value)
{
    if (!v || !object_is_valid((const object_t*)v)) return default_value;
    return (v->kind == VALUE_KIND_BOOL) ? v->as.boolean : default_value;
}

static inline int64_t value_as_i64(const value_t* v, int64_t default_value)
{
    if (!v || !object_is_valid((const object_t*)v)) return default_value;
    return (v->kind == VALUE_KIND_INT64) ? v->as.i64 : default_value;
}

static inline double value_as_f64(const value_t* v, double default_value)
{
    if (!v || !object_is_valid((const object_t*)v)) return default_value;
    return (v->kind == VALUE_KIND_FLOAT64) ? v->as.f64 : default_value;
}

/*──────────────────────────────────────────────────────────────────────────────*/

static inline void value_invalidate(value_t* v)
{
    if (!v) return;
    object_invalidate(&v->base);
}

static void value_destroy(void* self)
{
    value_t* v = (value_t*)self;
    if (!v) return;
    value_invalidate(v);
    memory_free(v);
}

static const char* value_to_string(const void* self)
{
    static char buf[64];
    const value_t* v = (const value_t*)self;

    if (!v || !object_is_valid((const object_t*)v)) {
        return "<invalid-value>";
    }

    switch (v->kind) {
        case VALUE_KIND_NULL:
            return "null";

        case VALUE_KIND_BOOL:
            return v->as.boolean ? "true" : "false";

        case VALUE_KIND_INT64:
#if defined(_MSC_VER)
            _snprintf(buf, sizeof(buf), "%lld", (long long)v->as.i64);
#else
            snprintf(buf, sizeof(buf), "%lld", (long long)v->as.i64);
#endif
            buf[sizeof(buf) - 1] = '\0';
            return buf;

        case VALUE_KIND_FLOAT64:
#if defined(_MSC_VER)
            _snprintf(buf, sizeof(buf), "%.17g", v->as.f64);
#else
            snprintf(buf, sizeof(buf), "%.17g", v->as.f64);
#endif
            buf[sizeof(buf) - 1] = '\0';
            return buf;

        default:
            return "<unknown-value-kind>";
    }
}

#ifdef __cplusplus
}
#endif

#endif
