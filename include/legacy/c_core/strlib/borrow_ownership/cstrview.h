
#pragma once


#ifdef __cplusplus
extern "C" {
#endif

#include<stdbool.h>
#include<stdint.h>
#include<stddef.h>

typedef struct {
    const uint8_t* data;
    size_t len;
} cstrview_t;

// --- ماکروها ---


#define CSTRVIEW_ARG(v) (int)(v).len, (v).data


cstrview_t cstrview_from_cstr(const uint8_t* s);
uint8_t* cstrview_to_cstr(cstrview_t* s, uint8_t* output_str, size_t output_str_capacity) ;
cstrview_t cstrview_slice(cstrview_t v, size_t start, size_t len);
bool cstrview_equals(cstrview_t a, cstrview_t b) ;
int64_t cstrview_find(cstrview_t v, uint8_t c);
bool cstrview_starts_with(cstrview_t v, cstrview_t prefix);
bool cstrview_ends_with(cstrview_t v, cstrview_t suffix);
void cstrview_print(cstrview_t v);


typedef struct {
	cstrview_t input;
    size_t pos;
    cstrview_t delims;      // همهٔ delimiterها (مثل ",;|")
    size_t trim_spaces;        // 1: trim اطراف توکن
    size_t allow_quotes;       // 1: پشتیبانی از "..." و '...'
    size_t allow_escape;       // 1: پشتیبانی از backslash escape
} cstrview_tokenizer_t;

void cstrview_tokenizer_init(cstrview_tokenizer_t* t, cstrview_t input, const uint8_t* delim);
int  cstrview_tokenizer_next(cstrview_tokenizer_t* t, cstrview_t* out);
void cstrview_tokenizer_init_adv(cstrview_tokenizer_t* t, cstrview_t input, const uint8_t* delims,
    size_t trim_spaces, size_t allow_quotes, size_t allow_escape);

bool cstrview_tokenizer_next_adv(cstrview_tokenizer_t* t, cstrview_t* out);

#ifdef __cplusplus
}
#endif


