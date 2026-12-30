#ifndef _27_C_TEXT_WRITER_H_
#define _27_C_TEXT_WRITER_H_

#include "_19_c_buffer_object.h"
#include "_14_c_error_handling.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * text_writer_t
 * یک writer سبک که روی buffer_t می‌نویسد.
 * رشد buffer اتوماتیک است و appendها هزینه amortized O(1) دارند.
 */

typedef struct text_writer_t {
    buffer_t* buf;     /* مالکیت buffer با writer نیست */
    error_t   last_error;
} text_writer_t;

/*──────────────────────────────────────────────────────────────────────────────*/
/* internal helpers                                                             */
/*──────────────────────────────────────────────────────────────────────────────*/

static inline size_t _tw_capacity(const text_writer_t* w)
{
    return w->buf ? w->buf->capacity : 0;
}

static inline size_t _tw_size(const text_writer_t* w)
{
    return w->buf ? w->buf->size : 0;
}

static inline error_t _tw_reserve(text_writer_t* w, size_t extra)
{
    if (!w || !w->buf) return ERROR_INVALID_ARGUMENT;

    size_t required = w->buf->size + extra;

    if (required <= w->buf->capacity)
        return ERROR_OK;

    /* growth strategy: double capacity until enough */
    size_t newcap = w->buf->capacity ? w->buf->capacity : 64;
    while (newcap < required) {
        newcap *= 2;
    }

    return buffer_resize(w->buf, newcap);
}

/*──────────────────────────────────────────────────────────────────────────────*/
/* public API                                                                   */
/*──────────────────────────────────────────────────────────────────────────────*/

static inline error_t text_writer_init(text_writer_t* w, buffer_t* b)
{
    if (!w || !b) return ERROR_INVALID_ARGUMENT;
    w->buf = b;
    w->last_error = ERROR_OK;
    return ERROR_OK;
}

static inline void text_writer_reset_error(text_writer_t* w)
{
    if (!w) return;
    w->last_error = ERROR_OK;
}

static inline error_t text_writer_error(const text_writer_t* w)
{
    return w ? w->last_error : ERROR_INVALID_ARGUMENT;
}

static inline error_t text_writer_append_char(text_writer_t* w, char c)
{
    if (!w || !w->buf) return ERROR_INVALID_ARGUMENT;
    if (w->last_error) return w->last_error;

    error_t err = _tw_reserve(w, 1);
    if (err) {
        w->last_error = err;
        return err;
    }

    w->buf->data[w->buf->size++] = (uint8_t)c;
    return ERROR_OK;
}

static inline error_t text_writer_append_cstr(text_writer_t* w, const char* s)
{
    if (!w || !s) return ERROR_INVALID_ARGUMENT;
    if (w->last_error) return w->last_error;

    size_t len = strlen(s);

    error_t err = _tw_reserve(w, len);
    if (err) {
        w->last_error = err;
        return err;
    }

    memcpy(w->buf->data + w->buf->size, s, len);
    w->buf->size += len;

    return ERROR_OK;
}

static inline error_t text_writer_append_bytes(text_writer_t* w,
                                               const uint8_t* data,
                                               size_t len)
{
    if (!w || !data) return ERROR_INVALID_ARGUMENT;
    if (w->last_error) return w->last_error;

    error_t err = _tw_reserve(w, len);
    if (err) {
        w->last_error = err;
        return err;
    }

    memcpy(w->buf->data + w->buf->size, data, len);
    w->buf->size += len;

    return ERROR_OK;
}

/*
 * appendf — formatted printing
 * به جای vsnprintf دو مرحله‌ای (که کندتر است)، از یک scratch buffer ثابت استفاده می‌کنیم.
 * در پروژه‌های واقعی شاید یک استراتژی dynamic بهتر باشد، ولی این portable و ساده است.
 */

static inline error_t text_writer_appendf(text_writer_t* w,
                                          const char* fmt, ...)
{
    if (!w || !fmt) return ERROR_INVALID_ARGUMENT;
    if (w->last_error) return w->last_error;

    char tmp[512];
    va_list ap;
    va_start(ap, fmt);
#if defined(_MSC_VER)
    int n = _vsnprintf(tmp, sizeof(tmp), fmt, ap);
    tmp[sizeof(tmp)-1] = '\0';
#else
    int n = vsnprintf(tmp, sizeof(tmp), fmt, ap);
#endif
    va_end(ap);

    if (n < 0)
        return (w->last_error = ERROR_SERIALIZE_BUFFER_FAILED);

    if ((size_t)n >= sizeof(tmp)) {
        /* truncated; still append truncated safely */
        n = (int)(sizeof(tmp) - 1);
    }

    error_t err = _tw_reserve(w, (size_t)n);
    if (err) {
        w->last_error = err;
        return err;
    }

    memcpy(w->buf->data + w->buf->size, tmp, (size_t)n);
    w->buf->size += (size_t)n;

    return ERROR_OK;
}

/* helper: append quoted string (no escaping) */
static inline error_t text_writer_append_json_string_raw(text_writer_t* w,
                                                         const char* s,
                                                         size_t len)
{
    if (!w || !s) return ERROR_INVALID_ARGUMENT;
    if (w->last_error) return w->last_error;

    error_t err = _tw_reserve(w, len + 2);
    if (err) {
        w->last_error = err;
        return err;
    }

    /* add " */
    w->buf->data[w->buf->size++] = '"';
    memcpy(w->buf->data + w->buf->size, s, len);
    w->buf->size += len;
    /* add " */
    w->buf->data[w->buf->size++] = '"';

    return ERROR_OK;
}

#ifdef __cplusplus
}
#endif

#endif
