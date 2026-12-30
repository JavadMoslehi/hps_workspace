#ifndef _30_C_JSON_READER_H_
#define _30_C_JSON_READER_H_

#include "_29_c_json_tokenizer.h"
#include "_25_c_value_objects.h"
#include "_17_c_array_object.h"
#include "_18_c_map_object.h"
#include "_20_c_string_object.h"
#include <stdlib.h>
#include <errno.h>

#ifdef __cplusplus
extern "C" {
#endif

/*────────────────────────────────────────────────────────────*/
/* parser structure                                           */
/*────────────────────────────────────────────────────────────*/

typedef struct json_reader_t {
    json_tokenizer_t tokz;
    json_token_t     current;
    const serialize_options_t* opt;
    int depth;
} json_reader_t;


/*────────────────────────────────────────────────────────────*/
/* forward declarations                                       */
/*────────────────────────────────────────────────────────────*/

static error_t _jr_next(json_reader_t* r);
static error_t _jr_parse_value(json_reader_t* r, object_t** out);


/*────────────────────────────────────────────────────────────*/
/* advance token                                              */
/*────────────────────────────────────────────────────────────*/

static error_t _jr_next(json_reader_t* r)
{
    return json_tokenizer_next(&r->tokz, &r->current);
}


/*────────────────────────────────────────────────────────────*/
/* expect helper                                              */
/*────────────────────────────────────────────────────────────*/

static error_t _jr_expect(json_reader_t* r, json_token_kind_t k)
{
    if (r->current.kind != k)
        return ERROR_SERIALIZE_UNEXPECTED_TOKEN;
    return ERROR_OK;
}


/*────────────────────────────────────────────────────────────*/
/* parse number                                               */
/*────────────────────────────────────────────────────────────*/

static error_t _jr_parse_number(json_reader_t* r, object_t** out)
{
    const char* s = r->current.start;
    size_t len = r->current.length;

    char tmp[64];
    if (len >= sizeof(tmp))
        return ERROR_SERIALIZE_INVALID_NUMBER;

    memcpy(tmp, s, len);
    tmp[len] = '\0';

    /* detect float vs int */
    if (strchr(tmp, '.') || strchr(tmp, 'e') || strchr(tmp, 'E'))
    {
        char* endptr = NULL;
        errno = 0;
        double v = strtod(tmp, &endptr);

        if (errno != 0 || endptr != tmp + len)
            return ERROR_SERIALIZE_INVALID_NUMBER;

        *out = (object_t*)value_new_f64(v);
    }
    else
    {
        char* endptr = NULL;
        errno = 0;
        long long v = strtoll(tmp, &endptr, 10);

        if (errno != 0 || endptr != tmp + len)
            return ERROR_SERIALIZE_INVALID_NUMBER;

        *out = (object_t*)value_new_i64((int64_t)v);
    }

    return ERROR_OK;
}


/*────────────────────────────────────────────────────────────*/
/* parse string                                               */
/*────────────────────────────────────────────────────────────*/

static error_t _jr_parse_string(json_reader_t* r, object_t** out)
{
    const char* s = r->current.start;
    size_t len = r->current.length;

    string_t* str = string_new_len(s, len);
    if (!str)
        return ERROR_OUT_OF_MEMORY;

    *out = (object_t*)str;
    return ERROR_OK;
}


/*────────────────────────────────────────────────────────────*/
/* parse array                                                */
/*────────────────────────────────────────────────────────────*/

static error_t _jr_parse_array(json_reader_t* r, object_t** out)
{
    if (r->depth >= r->opt->max_depth)
        return ERROR_SERIALIZE_MAX_DEPTH;

    r->depth++;

    array_t* arr = array_new();
    if (!arr)
        return ERROR_OUT_OF_MEMORY;

    _jr_next(r); /* consume '[' */

    if (r->current.kind == JSON_TOKEN_RBRACKET)
    {
        _jr_next(r);
        *out = (object_t*)arr;
        r->depth--;
        return ERROR_OK;
    }

    while (1)
    {
        object_t* val = NULL;
        error_t err = _jr_parse_value(r, &val);
        if (err) return err;

        array_push(arr, val);
        object_release(val);

        if (r->current.kind == JSON_TOKEN_COMMA)
        {
            _jr_next(r);
            continue;
        }

        if (r->current.kind == JSON_TOKEN_RBRACKET)
        {
            _jr_next(r);
            break;
        }

        return ERROR_SERIALIZE_UNEXPECTED_TOKEN;
    }

    r->depth--;
    *out = (object_t*)arr;
    return ERROR_OK;
}


/*────────────────────────────────────────────────────────────*/
/* parse object                                               */
/*────────────────────────────────────────────────────────────*/

static error_t _jr_parse_object(json_reader_t* r, object_t** out)
{
    if (r->depth >= r->opt->max_depth)
        return ERROR_SERIALIZE_MAX_DEPTH;

    r->depth++;

    map_t* map = map_new();
    if (!map)
        return ERROR_OUT_OF_MEMORY;

    _jr_next(r); /* consume '{' */

    if (r->current.kind == JSON_TOKEN_RBRACE)
    {
        _jr_next(r);
        *out = (object_t*)map;
        r->depth--;
        return ERROR_OK;
    }

    while (1)
    {
        if (r->current.kind != JSON_TOKEN_STRING)
            return ERROR_SERIALIZE_EXPECTED_KEY;

        object_t* key_obj = NULL;
        _jr_parse_string(r, &key_obj);

        const char* key = string_data((string_t*)key_obj);

        _jr_next(r);

        if (r->current.kind != JSON_TOKEN_COLON)
            return ERROR_SERIALIZE_EXPECTED_COLON;

        _jr_next(r);

        object_t* val = NULL;
        error_t err = _jr_parse_value(r, &val);
        if (err) return err;

        map_put(map, key, val);

        object_release(val);
        object_release(key_obj);

        if (r->current.kind == JSON_TOKEN_COMMA)
        {
            _jr_next(r);
            continue;
        }

        if (r->current.kind == JSON_TOKEN_RBRACE)
        {
            _jr_next(r);
            break;
        }

        return ERROR_SERIALIZE_UNEXPECTED_TOKEN;
    }

    r->depth--;
    *out = (object_t*)map;
    return ERROR_OK;
}


/*────────────────────────────────────────────────────────────*/
/* parse value dispatch                                       */
/*────────────────────────────────────────────────────────────*/

static error_t _jr_parse_value(json_reader_t* r, object_t** out)
{
    switch (r->current.kind)
    {
        case JSON_TOKEN_NULL:
            *out = (object_t*)value_new_null();
            _jr_next(r);
            return ERROR_OK;

        case JSON_TOKEN_TRUE:
            *out = (object_t*)value_new_bool(1);
            _jr_next(r);
            return ERROR_OK;

        case JSON_TOKEN_FALSE:
            *out = (object_t*)value_new_bool(0);
            _jr_next(r);
            return ERROR_OK;

        case JSON_TOKEN_NUMBER:
        {
            error_t err = _jr_parse_number(r, out);
            _jr_next(r);
            return err;
        }

        case JSON_TOKEN_STRING:
        {
            error_t err = _jr_parse_string(r, out);
            _jr_next(r);
            return err;
        }

        case JSON_TOKEN_LBRACKET:
            return _jr_parse_array(r, out);

        case JSON_TOKEN_LBRACE:
            return _jr_parse_object(r, out);

        default:
            return ERROR_SERIALIZE_UNEXPECTED_TOKEN;
    }
}


/*────────────────────────────────────────────────────────────*/
/* public API                                                 */
/*────────────────────────────────────────────────────────────*/

static error_t json_read_object(
        const char* input,
        size_t len,
        object_t** out,
        const serialize_options_t* opt)
{
    if (!input || !out)
        return ERROR_INVALID_ARGUMENT;

    serialize_options_t default_opt;
    if (!opt)
    {
        serialize_options_default(&default_opt);
        opt = &default_opt;
    }

    json_reader_t r;

    json_tokenizer_init(&r.tokz, input, len, opt);
    r.opt = opt;
    r.depth = 0;

    error_t err = _jr_next(&r);
    if (err) return err;

    err = _jr_parse_value(&r, out);
    if (err) return err;

    if (r.current.kind != JSON_TOKEN_EOF)
        return ERROR_SERIALIZE_TRAILING_DATA;

    return ERROR_OK;
}

#ifdef __cplusplus
}
#endif

#endif
