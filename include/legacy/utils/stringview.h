#pragma once
//=========================================================================================================================
#ifdef __cplusplus
extern "C" {
#endif
//=========================================================================================================================
#include "uint8array.h"

typedef struct {
    uint8_t *data;//buffer (null-terminated)
    size_t   length;//current length without '\0'
    size_t   capacity;//total buffer size with counting '\0'
} stringview_t;




bool stringview_new_copy(stringview_t *out,  const uint8_t *src_data, size_t src_len);
void stringview_delete(stringview_t *s);

bool stringview_init(stringview_t *s, uint8_t *buffer, size_t capacity);
bool stringview_init_from_cstr(stringview_t *s,uint8_t *buffer, size_t capacity, const char *cstr) ;
bool stringview_clone(const stringview_t *src,stringview_t *dst,uint8_t *buffer, size_t capacity);
void stringview_clear(stringview_t *s);
void stringview_free(stringview_t *s);
bool stringview_substring(const stringview_t *src, size_t from, size_t length, stringview_t *dst);
bool stringview_copy(const stringview_t *src, stringview_t *dst);
bool stringview_delete_range(stringview_t *s, size_t from, size_t length);
bool stringview_delete_at(stringview_t *s, size_t index);
bool stringview_insert(stringview_t *s, size_t index, const uint8_t *src, size_t src_len);
bool stringview_insert_char(stringview_t *s, size_t index, uint8_t c);
bool stringview_replace_range(stringview_t *s, size_t from, size_t length, const uint8_t *src, size_t src_len);
bool stringview_trim_left(stringview_t *s, uint8_t ch);
bool stringview_trim_right(stringview_t *s, uint8_t ch);
bool stringview_trim(stringview_t *s, uint8_t ch);
bool stringview_left(const stringview_t *src, size_t count, stringview_t *dst);
bool stringview_right(const stringview_t *src, size_t count, stringview_t *dst);
bool stringview_pad_left(stringview_t *s, size_t target_len, uint8_t pad_char);
bool stringview_pad_right(stringview_t *s, size_t target_len, uint8_t pad_char);
bool stringview_repeat_char(stringview_t *dst, uint8_t ch, size_t count);
bool stringview_remove_spaces(stringview_t *s);
bool stringview_remove_non_printable(stringview_t *s);
int64_t stringview_index_of_char_from(const stringview_t *s, uint8_t ch, size_t from_index);
int64_t stringview_index_of_char(const stringview_t *s, uint8_t ch);
int64_t stringview_last_index_of_char_from(const stringview_t *s, uint8_t ch, size_t from_index);
int64_t stringview_last_index_of_char(const stringview_t *s, uint8_t ch);
int64_t stringview_index_of_from(const stringview_t *s, const stringview_t *pattern, size_t from_index);
int64_t stringview_index_of(const stringview_t *s, const stringview_t *pattern);
int64_t stringview_last_index_of_from(const stringview_t *s,const stringview_t *pattern, size_t from_index);
int64_t stringview_last_index_of(const stringview_t *s, const stringview_t *pattern);
bool stringview_contains_char(const stringview_t *s, uint8_t ch);
bool stringview_contains(const stringview_t *s, const stringview_t *pattern);
bool stringview_starts_with(const stringview_t *s, const stringview_t *prefix);
bool stringview_ends_with(const stringview_t *s, const stringview_t *suffix);
bool stringview_replace_char(stringview_t *s,uint8_t old_ch, uint8_t new_ch);
size_t stringview_replace_char_all(stringview_t *s,uint8_t old_ch,uint8_t new_ch);
bool stringview_replace_first(stringview_t*s, const stringview_t *pattern, const stringview_t *replacement);
size_t stringview_replace_all(stringview_t*s,const stringview_t *pattern, const stringview_t *replacement);
size_t stringview_split_char(const stringview_t *s, uint8_t delimiter, stringview_t *out_list, size_t out_capacity,bool keep_empty);
size_t stringview_split_str(const stringview_t *s,const stringview_t *delimiter, stringview_t *out_list, size_t out_capacity, bool keep_empty);
bool stringview_join_char(stringview_t*out, stringview_t const *list,size_t count, uint8_t delimiter);

//=========================================================================================================================
#ifdef __cplusplus
}
#endif
//=========================================================================================================================

