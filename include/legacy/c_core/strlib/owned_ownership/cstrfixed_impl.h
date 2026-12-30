#pragma once


#ifdef __cplusplus
extern "C" {
#endif






#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdarg.h>
#include <string.h>
#include <stdio.h>
#include <strlib/owned_ownership/cstrfixed_type.h>


static inline size_t cstr__strlen(const char* s)
{
    if (!s) return 0;

    const char* p = s;
    while (*p) ++p;
    return (size_t)(p - s);
}

static inline int cstr__vsnprintf(char* dst, size_t cap, const char* fmt, va_list args)
{
    return vsnprintf(dst, cap, fmt, args);
}

/* ===============================
   IMPLEMENT METHODS
   =============================== */

#define cstrfixed_implement_methods(name, cap, policy)                                      \
                                                                                            \
/* --- basic info --- */                                                                   \
size_t name##_capacity(void){ return (cap); }                                               \
size_t name##_len(const name##_t* s){ return s->len; }                                      \
bool   name##_empty(const name##_t* s){ return s->len == 0; }                               \
bool   name##_full(const name##_t* s){ return s->len == (cap); }                            \
size_t name##_remaining(const name##_t* s){ return cap - s->len; }                          \
const char* name##_to_cstr(const name##_t* s){ return s->text; }                            \
                                                                                            \
/* --- validate whole string --- */                                                        \
static inline bool name##__validate_str(const char* src)                                    \
{                                                                                            \
    if (!src) return false;                                                                 \
    while (*src) { if (!(policy(*src))) return false; src++; }                              \
    return true;                                                                            \
}                                                                                            \
                                                                                            \
/* --- init --- */                                                                          \
name##_t name##_init(const char* src)                                                       \
{                                                                                            \
    name##_t s;                                                                              \
    s.len = 0;                                                                               \
    s.text[0] = '\0';                                                                        \
                                                                                            \
    if (!src || !name##__validate_str(src)) return s;                                       \
                                                                                            \
    size_t n = cstr__strlen(src);                                                            \
    if (n > cap) n = cap;                                                                    \
    memcpy(s.text, src, n);                                                                  \
    s.text[n] = '\0';                                                                        \
    s.len = n;                                                                               \
    return s;                                                                                \
}                                                                                            \
                                                                                            \
/* --- clear --- */                                                                         \
void name##_clear(name##_t* s){ s->len = 0; s->text[0] = '\0'; }                             \
                                                                                            \
/* --- copy --- */                                                                          \
bool name##_copy(name##_t* dst, const char* src)                                            \
{                                                                                            \
    if (!src) { dst->len = 0; dst->text[0] = '\0'; return true; }                           \
    if (!name##__validate_str(src)) return false;                                            \
    size_t n = cstr__strlen(src);                                                            \
    if (n > cap) return false;                                                               \
    memcpy(dst->text, src, n+1);                                                             \
    dst->len = n;                                                                            \
    return true;                                                                             \
}                                                                                            \
                                                                                            \
/* --- append --- */                                                                        \
bool name##_append(name##_t* s, const char* src)                                             \
{                                                                                            \
    if (!src || !*src) return true;                                                         \
    if (!name##__validate_str(src)) return false;                                            \
    size_t n = cstr__strlen(src);                                                            \
    if (s->len + n > cap) return false;                                                      \
    memcpy(s->text + s->len, src, n+1);                                                      \
    s->len += n;                                                                             \
    return true;                                                                             \
}                                                                                            \
                                                                                            \
/* --- push --- */                                                                          \
bool name##_push(name##_t* s, char c)                                                       \
{                                                                                            \
    if (!(policy(c))) return false;                                                          \
    if (s->len >= cap) return false;                                                        \
    s->text[s->len++] = c;                                                                   \
    s->text[s->len] = '\0';                                                                  \
    return true;                                                                             \
}                                                                                            \
                                                                                            \
/* --- pop --- */                                                                           \
bool name##_pop(name##_t* s, char* out)                                                     \
{                                                                                            \
    if (s->len == 0) return false;                                                           \
    s->len--;                                                                                \
    if (out) *out = s->text[s->len];                                                         \
    s->text[s->len] = '\0';                                                                  \
    return true;                                                                             \
}                                                                                            \
                                                                                            \
/* --- printf --- */                                                                        \
bool name##_printf(name##_t* s, const char* fmt, ...)                                        \
{                                                                                            \
    va_list args;                                                                            \
    va_start(args, fmt);                                                                     \
    char buf[(cap)+1];                                                                       \
    int w = cstr__vsnprintf(buf, (cap)+1, fmt, args);                                        \
    va_end(args);                                                                            \
    if (w < 0 || (size_t)w > cap) return false;                                              \
    for (int i = 0; i < w; ++i) if (!(policy(buf[i]))) return false;                         \
    memcpy(s->text, buf, w+1);                                                               \
    s->len = (size_t)w;                                                                      \
    return true;                                                                             \
}                                                                                            \
                                                                                            \
/* --- comparisons --- */                                                                   \
bool name##_equals(const name##_t* a, const name##_t* b)                                    \
{ return (a->len == b->len && memcmp(a->text,b->text,a->len)==0); }                         \
                                                                                            \
bool name##_equals_cstr(const name##_t* a, const char* b)                                   \
{                                                                                            \
    size_t n = cstr__strlen(b);                                                              \
    return (a->len == n && memcmp(a->text,b,n)==0);                                          \
}                                                                                            \
                                                                                            \
bool name##_starts_with(const name##_t* s, const char* p)                                   \
{                                                                                            \
    size_t n = cstr__strlen(p);                                                              \
    return (n <= s->len && memcmp(s->text,p,n)==0);                                          \
}                                                                                            \
                                                                                            \
bool name##_ends_with(const name##_t* s, const char* p)                                     \
{                                                                                            \
    size_t n = cstr__strlen(p);                                                              \
    return (n <= s->len && memcmp(s->text+s->len-n,p,n)==0);                                 \
}                                                                                            \
                                                                                            \
bool name##_contains(const name##_t* s, const char* sub)                                    \
{ return strstr(s->text, sub) != NULL; }                                                    \
                                                                                            \
int name##_index_of(const name##_t* s, char c)                                               \
{                                                                                            \
    for (size_t i=0;i<s->len;i++) if (s->text[i]==c) return (int)i;                          \
    return -1;                                                                               \
}                                                                                            \
                                                                                            \
int name##_last_index_of(const name##_t* s, char c)                                          \
{                                                                                            \
    for (int i=(int)s->len-1;i>=0;i--) if (s->text[i]==c) return i;                          \
    return -1;                                                                               \
}                                                                                            \
                                                                                            \
int name##_cmp(const name##_t* a, const name##_t* b)                                         \
{                                                                                            \
    size_t n = (a->len < b->len ? a->len : b->len);                                          \
    int r = memcmp(a->text,b->text,n);                                                       \
    return (r != 0 ? r : (int)a->len - (int)b->len);                                         \
}                                                                                            \
                                                                                            \
/* --- at / set_at --- */                                                                   \
bool name##_at(const name##_t* s, size_t i, char* out)                                      \
{ if (i>=s->len) return false; *out=s->text[i]; return true; }                              \
                                                                                            \
bool name##_set_at(name##_t* s, size_t i, char c)                                           \
{ if (i>=s->len) return false; if(!(policy(c)))return false; s->text[i]=c; return true; }   \
                                                                                            \
/* --- counting / replacing chars --- */                                                    \
size_t name##_count_char(const name##_t* s, char c)                                          \
{                                                                                            \
    size_t k=0;                                                                              \
    for(size_t i=0;i<s->len;i++) if(s->text[i]==c) k++;                                      \
    return k;                                                                                \
}                                                                                            \
                                                                                            \
size_t name##_replace_char(name##_t* s, char from, char to)                                 \
{                                                                                            \
    if(!(policy(to))) return 0;                                                              \
    size_t k=0;                                                                              \
    for(size_t i=0;i<s->len;i++) if(s->text[i]==from){s->text[i]=to;k++;}                    \
    return k;                                                                                \
}                                                                                            \
                                                                                            \
/* --- trim --- */                                                                          \
void name##_trim_left(name##_t* s, char ch)                                                 \
{                                                                                            \
    size_t i=0;                                                                              \
    while(i<s->len && s->text[i]==ch) i++;                                                   \
    if(i>0){ memmove(s->text, s->text+i, s->len-i+1); s->len -= i; }                         \
}                                                                                            \
                                                                                            \
void name##_trim_right(name##_t* s, char ch)                                                \
{                                                                                            \
    while(s->len>0 && s->text[s->len-1]==ch) s->len--;                                       \
    s->text[s->len] = '\0';                                                                  \
}                                                                                            \
                                                                                            \
void name##_trim(name##_t* s, char ch)                                                       \
{ name##_trim_right(s,ch); name##_trim_left(s,ch); }                                         \
                                                                                            \
/* ============================================================
   EXTRA: Advanced string manipulation
   ============================================================ */                           \
                                                                                            \
/* --- reverse --- */                                                                        \
void name##_reverse(name##_t* s)                                                            \
{                                                                                            \
    if(s->len<=1) return;                                                                    \
    size_t i=0, j=s->len-1;                                                                  \
    while(i<j){ char t=s->text[i]; s->text[i]=s->text[j]; s->text[j]=t; i++; j--; }          \
}                                                                                            \
                                                                                            \
/* --- tolower / toupper --- */                                                             \
void name##_tolower(name##_t* s)                                                            \
{                                                                                            \
    for(size_t i=0;i<s->len;i++){                                                            \
        unsigned char c=s->text[i];                                                          \
        if(c>='A'&&c<='Z'){ char nc=c+32; if(!(policy(nc)))return; s->text[i]=nc; }           \
    }                                                                                        \
}                                                                                            \
                                                                                            \
void name##_toupper(name##_t* s)                                                            \
{                                                                                            \
    for(size_t i=0;i<s->len;i++){                                                            \
        unsigned char c=s->text[i];                                                          \
        if(c>='a'&&c<='z'){ char nc=c-32; if(!(policy(nc)))return; s->text[i]=nc; }           \
    }                                                                                        \
}                                                                                            \
                                                                                            \
/* --- slice (returns new string) --- */                                                     \
name##_t name##_slice(const name##_t* s, size_t start, size_t length)                       \
{                                                                                            \
    name##_t out; out.len=0; out.text[0]='\\0';                                              \
    if(start>=s->len) return out;                                                            \
    size_t maxlen = s->len - start;                                                          \
    if(length > maxlen) length = maxlen;                                                     \
    if(length > cap) length = cap;                                                           \
    memcpy(out.text, s->text+start, length);                                                 \
    out.text[length]='\\0';                                                                  \
    out.len = length;                                                                        \
    return out;                                                                              \
}                                                                                            \
                                                                                            \
/* --- erase --- */                                                                          \
bool name##_erase(name##_t* s, size_t pos, size_t count)                                    \
{                                                                                            \
    if(pos>=s->len) return false;                                                            \
    if(pos+count > s->len) count = s->len - pos;                                             \
    memmove(s->text+pos, s->text+pos+count, s->len - pos - count + 1);                       \
    s->len -= count;                                                                          \
    return true;                                                                              \
}                                                                                            \
                                                                                            \
/* --- insert --- */                                                                         \
bool name##_insert(name##_t* s, size_t pos, const char* src)                                 \
{                                                                                            \
    if(!src || pos > s->len) return false;                                                   \
    if(!name##__validate_str(src)) return false;                                             \
    size_t n = cstr__strlen(src);                                                            \
    if(s->len + n > cap) return false;                                                       \
    memmove(s->text+pos+n, s->text+pos, s->len-pos+1);                                       \
    memcpy(s->text+pos, src, n);                                                             \
    s->len += n;                                                                             \
    return true;                                                                              \
}                                                                                            \
                                                                                            \
/* --- replace substring (first occurrence) --- */                                           \
bool name##_replace(name##_t* s, const char* from, const char* to)                           \
{                                                                                            \
    char* p = strstr(s->text, from);                                                         \
    if(!p) return false;                                                                     \
    if(!name##__validate_str(to)) return false;                                              \
    size_t pos  = (size_t)(p - (char*)s->text);                                                     \
    size_t flen = cstr__strlen(from);                                                        \
    size_t tlen = cstr__strlen(to);                                                          \
    if(s->len - flen + tlen > cap) return false;                                             \
    memmove(s->text+pos+tlen, s->text+pos+flen, s->len-pos-flen+1);                          \
    memcpy(s->text+pos, to, tlen);                                                           \
    s->len = s->len - flen + tlen;                                                           \
    return true;                                                                              \
}                                                                                            \
                                                                                            \
/* --- split (no heap; callback) --- */                                                      \
typedef void (*name##_split_func)(const char* token, size_t len, void* user);                \
                                                                                            \
void name##_split(const name##_t* s, char delim, name##_split_func fn, void* user)           \
{                                                                                            \
    size_t start=0;                                                                          \
    for(size_t i=0;i<=s->len;i++){                                                            \
        if(i==s->len || s->text[i]==delim){                                                   \
            size_t L = i - start;                                                             \
            fn(s->text+start, L, user);                                                       \
            start = i + 1;                                                                    \
        }                                                                                     \
    }                                                                                         \
}                                                                                            \
                                                                                            \
/* --- hash (FNV-1a) --- */                                                                  \
uint32_t name##_hash(const name##_t* s)                                                      \
{                                                                                            \
    uint32_t h = 2166136261u;                                                                \
    for(size_t i=0;i<s->len;i++){ h ^= (uint8_t)s->text[i]; h *= 16777619u; }                 \
    return h;                                                                                \
}

/* ===============================
   ITERATORS  (outside macro)
   =============================== */

#define cstrfixed_foreach_forward(s, idx, ch) \
    for(size_t idx=0; idx < (s)->len && (((ch)=(s)->text[idx]),1); idx++)

#define cstrfixed_foreach_backward(s, idx, ch) \
    for(size_t idx=(s)->len; idx-- > 0 && (((ch)=(s)->text[idx]),1); )




#define cstrfixed_t_and_implement_methods(name, cap, policy) \
    cstrfixed_t(name, cap, policy); \
    cstrfixed_implement_methods(name, cap, policy)


#ifdef __cplusplus
}
#endif
