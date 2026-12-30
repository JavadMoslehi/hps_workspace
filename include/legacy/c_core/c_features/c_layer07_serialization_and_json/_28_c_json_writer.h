#ifndef _28_C_JSON_WRITER_H_
#define _28_C_JSON_WRITER_H_

#include "_26_c_serialize_base.h"
#include "_27_c_text_writer.h"
#include "_25_c_value_objects.h"
#include <math.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct json_writer_t {
    text_writer_t* w;
    const serialize_options_t* opt;
    int depth;
} json_writer_t;


/*────────────────────────────────────────*/
/* helpers */
/*────────────────────────────────────────*/

static error_t _json_write_indent(json_writer_t* jw)
{
    if (!jw->opt->pretty)
        return ERROR_OK;

    int spaces = jw->depth * jw->opt->indent_width;

    for (int i = 0; i < spaces; ++i)
        text_writer_append_char(jw->w, ' ');

    return ERROR_OK;
}

static error_t _json_write_newline(json_writer_t* jw)
{
    if (!jw->opt->pretty)
        return ERROR_OK;

    return text_writer_append_char(jw->w, '\n');
}


/*────────────────────────────────────────*/
/* string escaping */
/*────────────────────────────────────────*/

static error_t _json_write_escaped(text_writer_t* w,
                                   const char* s,
                                   size_t len,
                                   int escape_unicode)
{
    text_writer_append_char(w, '"');

    for (size_t i = 0; i < len; ++i)
    {
        unsigned char c = (unsigned char)s[i];

        switch (c)
        {
            case '\"': text_writer_append_cstr(w, "\\\""); break;
            case '\\': text_writer_append_cstr(w, "\\\\"); break;
            case '\b': text_writer_append_cstr(w, "\\b"); break;
            case '\f': text_writer_append_cstr(w, "\\f"); break;
            case '\n': text_writer_append_cstr(w, "\\n"); break;
            case '\r': text_writer_append_cstr(w, "\\r"); break;
            case '\t': text_writer_append_cstr(w, "\\t"); break;

            default:
            {
                if (c < 0x20)
                {
                    text_writer_appendf(w, "\\u%04x", c);
                }
                else if (escape_unicode && c > 0x7F)
                {
                    text_writer_appendf(w, "\\u%04x", c);
                }
                else
                {
                    text_writer_append_char(w, (char)c);
                }
            }
        }
    }

    text_writer_append_char(w, '"');

    return ERROR_OK;
}


/*────────────────────────────────────────*/
/* value writer */
/*────────────────────────────────────────*/

static error_t _json_write_value(json_writer_t* jw, object_t* obj);


/*────────────────────────────────────────*/
/* array */
/*────────────────────────────────────────*/

static error_t _json_write_array(json_writer_t* jw, array_t* arr)
{
    text_writer_append_char(jw->w, '[');

    size_t n = array_size(arr);

    if (n == 0)
    {
        text_writer_append_char(jw->w, ']');
        return ERROR_OK;
    }

    jw->depth++;

    for (size_t i = 0; i < n; ++i)
    {
        if (i)
            text_writer_append_char(jw->w, ',');

        _json_write_newline(jw);
        _json_write_indent(jw);

        object_t* el = array_get(arr, i);

        _json_write_value(jw, el);
    }

    jw->depth--;

    _json_write_newline(jw);
    _json_write_indent(jw);

    text_writer_append_char(jw->w, ']');

    return ERROR_OK;
}


/*────────────────────────────────────────*/
/* map */
/*────────────────────────────────────────*/

static error_t _json_write_map(json_writer_t* jw, map_t* map)
{
    text_writer_append_char(jw->w, '{');

    size_t n = map_size(map);

    if (n == 0)
    {
        text_writer_append_char(jw->w, '}');
        return ERROR_OK;
    }

    jw->depth++;

    map_iter_t it;
    map_iter_init(map, &it);

    int first = 1;

    while (map_iter_next(&it))
    {
        if (!first)
            text_writer_append_char(jw->w, ',');

        first = 0;

        _json_write_newline(jw);
        _json_write_indent(jw);

        const char* key = map_iter_key(&it);
        object_t* val = map_iter_value(&it);

        _json_write_escaped(jw->w, key, strlen(key),
                            jw->opt->escape_unicode);

        text_writer_append_char(jw->w, ':');

        if (jw->opt->pretty)
            text_writer_append_char(jw->w, ' ');

        _json_write_value(jw, val);
    }

    jw->depth--;

    _json_write_newline(jw);
    _json_write_indent(jw);

    text_writer_append_char(jw->w, '}');

    return ERROR_OK;
}


/*────────────────────────────────────────*/
/* value dispatch */
/*────────────────────────────────────────*/

static error_t _json_write_value(json_writer_t* jw, object_t* obj)
{
    if (!obj)
    {
        text_writer_append_cstr(jw->w, "null");
        return ERROR_OK;
    }

    if (object_is_value(obj))
    {
        value_t* v = (value_t*)obj;

        switch (v->kind)
        {
            case VALUE_KIND_NULL:
                text_writer_append_cstr(jw->w, "null");
                break;

            case VALUE_KIND_BOOL:
                text_writer_append_cstr(jw->w,
                    v->as.boolean ? "true" : "false");
                break;

            case VALUE_KIND_INT64:
                text_writer_appendf(jw->w, "%lld",
                    (long long)v->as.i64);
                break;

            case VALUE_KIND_FLOAT64:
            {
                if (isnan(v->as.f64) || isinf(v->as.f64))
                    return ERROR_SERIALIZE_INVALID_NUMBER;

                text_writer_appendf(jw->w, "%.17g", v->as.f64);
                break;
            }
        }

        return ERROR_OK;
    }

    if (object_is_string(obj))
    {
        string_t* s = (string_t*)obj;

        return _json_write_escaped(
            jw->w,
            string_data(s),
            string_length(s),
            jw->opt->escape_unicode
        );
    }

    if (object_is_array(obj))
    {
        return _json_write_array(jw, (array_t*)obj);
    }

    if (object_is_map(obj))
    {
        return _json_write_map(jw, (map_t*)obj);
    }

    return ERROR_SERIALIZE_UNSUPPORTED_TYPE;
}


/*────────────────────────────────────────*/
/* public API */
/*────────────────────────────────────────*/

static error_t json_write_object(
        text_writer_t* w,
        object_t* obj,
        const serialize_options_t* opt)
{
    if (!w || !opt)
        return ERROR_INVALID_ARGUMENT;

    json_writer_t jw;

    jw.w = w;
    jw.opt = opt;
    jw.depth = 0;

    return _json_write_value(&jw, obj);
}

#ifdef __cplusplus
}
#endif

#endif
