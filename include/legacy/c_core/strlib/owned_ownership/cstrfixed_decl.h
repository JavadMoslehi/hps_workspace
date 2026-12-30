#pragma once

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdarg.h>

#ifdef __cplusplus
extern "C" {
#endif


#include "c_core/strlib/owned_ownership/cstrfixed_type.h"





#define cstrfixed_declare_methods(name, cap, policy)                                  \
	size_t name##_capacity(void);												\
	size_t name##_len(const name##_t* s);												\
	bool   name##_empty(const name##_t* s);												\
	bool   name##_full(const name##_t* s);												\
	size_t name##_remaining(const name##_t* s);												\
	const char* name##_to_cstr(const name##_t* s);												\
	name##_t name##_init(const char* src)  ;                                                     \
	void name##_clear(name##_t* s)		;														\
	bool name##_copy(name##_t* dst, const char* src);                                            \
	bool name##_append(name##_t* s, const char* src)  ;                                           \
	bool name##_push(name##_t* s, char c);                                                       \
	bool name##_pop(name##_t* s, char* out)  ;                                                   \
	bool name##_printf(name##_t* s, const char* fmt, ...) ;                                       \
	bool name##_equals(const name##_t* a, const name##_t* b)  ;                                  \
	bool name##_equals_cstr(const name##_t* a, const char* b) ;                                  \
	bool name##_starts_with(const name##_t* s, const char* p) ;                                  \
	bool name##_ends_with(const name##_t* s, const char* p)    ;                                 \
	bool name##_contains(const name##_t* s, const char* sub)   ;                                 \
	int name##_index_of(const name##_t* s, char c)     ;                                          \
	int name##_last_index_of(const name##_t* s, char c)  ;                                        \
	int name##_cmp(const name##_t* a, const name##_t* b) ;                                        \
	bool name##_at(const name##_t* s, size_t i, char* out)  ;                                    \
	bool name##_set_at(name##_t* s, size_t i, char c)  ;                                         \
	size_t name##_count_char(const name##_t* s, char c) ;                                         \
	size_t name##_replace_char(name##_t* s, char from, char to)  ;                               \
	void name##_trim_left(name##_t* s, char ch)    ;                                             \
	void name##_trim_right(name##_t* s, char ch)   ;                                             \
	void name##_trim(name##_t* s, char ch)      ;                                                 \
	void name##_reverse(name##_t* s) ;                                                           \
	void name##_tolower(name##_t* s) ;                                                           \
	void name##_toupper(name##_t* s) ;                                                           \
	name##_t name##_slice(const name##_t* s, size_t start, size_t length)   ;                    \
	bool name##_erase(name##_t* s, size_t pos, size_t count) ;                                   \
	bool name##_insert(name##_t* s, size_t pos, const char* src) ;                                \
	bool name##_replace(name##_t* s, const char* from, const char* to);                           \
	typedef void (*name##_split_func)(const char* token, size_t len, void* user);                \
	void name##_split(const name##_t* s, char delim, name##_split_func fn, void* user);           \
	uint32_t name##_hash(const name##_t* s);





/* پایان ماکرو: بدون ; عمداً */


#define cstrfixed_t_and_declare_methods(name, cap, policy)									\
		cstrfixed_t(name, cap, policy);                                   					\
		cstrfixed_declare_methods(name, cap, policy)

#ifdef __cplusplus
}
#endif
