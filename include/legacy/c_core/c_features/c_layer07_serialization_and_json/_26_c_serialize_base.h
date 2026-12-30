#ifndef _26_C_SERIALIZE_BASE_H_
#define _26_C_SERIALIZE_BASE_H_

#include "_25_c_value_objects.h"
#include "_20_c_string_object.h"
#include "_19_c_buffer_object.h"
#include "_21_c_array_object.h"
#include "_22_c_list_object.h"
#include "_23_c_map_object.h"

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* اگر این error codeها قبلاً در سیستم خطای تو تعریف نشده‌اند */
#ifndef ERROR_SERIALIZE_UNSUPPORTED_TYPE
#define ERROR_SERIALIZE_UNSUPPORTED_TYPE   ((error_t)3001)
#endif

#ifndef ERROR_SERIALIZE_DEPTH_EXCEEDED
#define ERROR_SERIALIZE_DEPTH_EXCEEDED     ((error_t)3002)
#endif

#ifndef ERROR_SERIALIZE_INVALID_KEY_TYPE
#define ERROR_SERIALIZE_INVALID_KEY_TYPE   ((error_t)3003)
#endif

#ifndef ERROR_SERIALIZE_BUFFER_FAILED
#define ERROR_SERIALIZE_BUFFER_FAILED      ((error_t)3004)
#endif

#ifndef ERROR_JSON_SYNTAX
#define ERROR_JSON_SYNTAX                  ((error_t)3101)
#endif

#ifndef ERROR_JSON_UNEXPECTED_TOKEN
#define ERROR_JSON_UNEXPECTED_TOKEN        ((error_t)3102)
#endif

#ifndef ERROR_JSON_INVALID_NUMBER
#define ERROR_JSON_INVALID_NUMBER          ((error_t)3103)
#endif

#ifndef ERROR_JSON_INVALID_ESCAPE
#define ERROR_JSON_INVALID_ESCAPE          ((error_t)3104)
#endif

#ifndef ERROR_JSON_UNTERMINATED_STRING
#define ERROR_JSON_UNTERMINATED_STRING     ((error_t)3105)
#endif

#ifndef ERROR_JSON_EXPECTED_COLON
#define ERROR_JSON_EXPECTED_COLON          ((error_t)3106)
#endif

#ifndef ERROR_JSON_EXPECTED_COMMA_OR_END
#define ERROR_JSON_EXPECTED_COMMA_OR_END   ((error_t)3107)
#endif

#ifndef ERROR_JSON_DUPLICATE_KEY
#define ERROR_JSON_DUPLICATE_KEY           ((error_t)3108)
#endif

#ifndef ERROR_JSON_READER_DEPTH_EXCEEDED
#define ERROR_JSON_READER_DEPTH_EXCEEDED   ((error_t)3109)
#endif

typedef enum serialize_format_t {
    SERIALIZE_FORMAT_JSON = 1
} serialize_format_t;

typedef enum json_binary_format_t {
    JSON_BINARY_HEX = 0,
    JSON_BINARY_BASE64 = 1 /* reserved for future */
} json_binary_format_t;

typedef struct serialize_options_t {
    int pretty;
    int indent_width;
    int sort_keys;
    int escape_unicode;
    int strict_numbers;
    int allow_comments;
    int allow_trailing_commas;
    int max_depth;
    json_binary_format_t binary_format;
} serialize_options_t;

typedef struct serialize_error_info_t {
    error_t     code;
    size_t      line;
    size_t      column;
    size_t      offset;
    const char* message;
} serialize_error_info_t;

static inline serialize_options_t serialize_options_default(void)
{
    serialize_options_t opt;
    opt.pretty = 0;
    opt.indent_width = 2;
    opt.sort_keys = 0;
    opt.escape_unicode = 0;
    opt.strict_numbers = 1;
    opt.allow_comments = 0;
    opt.allow_trailing_commas = 0;
    opt.max_depth = 256;
    opt.binary_format = JSON_BINARY_HEX;
    return opt;
}

/* Public API forward declarations */

struct text_writer_t;
struct json_tokenizer_t;

static error_t serialize_json_to_buffer(const object_t* obj,
                                        buffer_t* out_buffer,
                                        const serialize_options_t* opt);

static error_t serialize_json_to_string(const object_t* obj,
                                        string_t** out_string,
                                        const serialize_options_t* opt);

static error_t deserialize