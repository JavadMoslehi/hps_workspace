#pragma once
//=========================================================================================================================
#ifdef __cplusplus
extern "C" {
#endif
//=========================================================================================================================
#include "bool.h"
//=========================================================================================================================
typedef struct stringbuilder {
    uint8_t *data;   /* owned buffer, always null-terminated if data != NULL */
    size_t   length; /* number of valid characters (excluding '\0') */
    size_t   capacity; /* allocated size in bytes (including space for '\0') */
} stringbuilder_t;
//=========================================================================================================================
void stringbuilder_init(stringbuilder_t *sb) ;
bool stringbuilder_init_with_capacity(stringbuilder_t *sb, size_t initial_capacity) ;
void stringbuilder_free(stringbuilder_t *sb) ;
void stringbuilder_clear(stringbuilder_t *sb) ;
bool stringbuilder_shrink_to_fit(stringbuilder_t *sb) ;
const uint8_t* stringbuilder_data(const stringbuilder_t *sb) ;
size_t stringbuilder_length(const stringbuilder_t *sb) ;
size_t stringbuilder_capacity(const stringbuilder_t *sb) ;
bool stringbuilder_append_bytes(stringbuilder_t *sb, const uint8_t *bytes, size_t len) ;
bool stringbuilder_append_char(stringbuilder_t *sb, uint8_t c) ;
bool stringbuilder_append_cstr(stringbuilder_t *sb, const char *str);
bool stringbuilder_append_u8str(stringbuilder_t *sb, const uint8_t *str) ;
bool stringbuilder_append_vformat(stringbuilder_t *sb, const char *fmt, va_list args);
bool stringbuilder_append_format(stringbuilder_t *sb, const char *fmt, ...) ;
bool stringbuilder_append_int32(stringbuilder_t *sb, int32_t value);
bool stringbuilder_append_uint32(stringbuilder_t *sb, uint32_t value);
bool stringbuilder_append_int64(stringbuilder_t *sb, int64_t value);
bool stringbuilder_append_uint64(stringbuilder_t *sb, uint64_t value);
bool stringbuilder_append_double(stringbuilder_t *sb, double value) ;
bool stringbuilder_append_bool(stringbuilder_t *sb, bool value);
bool stringbuilder_append_quoted(stringbuilder_t *sb, const char *str);
bool stringbuilder_append_json_escaped(stringbuilder_t *sb, const uint8_t *input);

const char* stringbuilder_cstr(const stringbuilder_t *sb) ;
//=========================================================================================================================
#ifdef __cplusplus
}
#endif
//=========================================================================================================================
