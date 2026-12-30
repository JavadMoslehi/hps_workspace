#pragma once
//==========================================================================================================================
#ifdef __cplusplus
extern "C" {
#endif
//==========================================================================================================================

//==========================================================================================================================

#include <stddef.h>
#include <stdint.h>
#include "byte_buffer_internal.h"

#define byte_buffer_decl(type_name, prefix) \
\
type_name* prefix##_init(type_name* self, const uint8_t* data, size_t len); \
type_name* prefix##_copy(type_name* self, const type_name* other); \
type_name* prefix##_clear(type_name* self); \
\
type_name prefix##_from(const uint8_t* data, size_t len); \
size_t prefix##_to_uint8array(const type_name* self, uint8_t* out, size_t cap); \
\
int prefix##_push(type_name* self, uint8_t value); \
size_t prefix##_append(type_name* self, const uint8_t* data, size_t len); \
int prefix##_pop(type_name* self, uint8_t* out); \
\
size_t prefix##_size(const type_name* self); \
size_t prefix##_capacity(const type_name* self); \
int prefix##_is_empty(const type_name* self); \
int prefix##_is_full(const type_name* self); \
\
byte_buffer_iterator_t prefix##_iter(const type_name* self); \
int prefix##_iter_next(byte_buffer_iterator_t* it, uint8_t* out); \
\
byte_buffer_slice_t prefix##_slice(const type_name* self, size_t start, size_t len); \
\
int prefix##_compare(const type_name* a, const type_name* b); \
int prefix##_equal(const type_name* a, const type_name* b); \
\
uint64_t prefix##_hash(const type_name* self); \
\
int prefix##_starts_with(const type_name* self, const uint8_t* data, size_t len); \
int prefix##_ends_with(const type_name* self, const uint8_t* data, size_t len); \
\
long prefix##_find(const type_name* self, const uint8_t* needle, size_t nlen); \
long prefix##_rfind(const type_name* self, const uint8_t* needle, size_t nlen);


//==========================================================================================================================
#ifdef __cplusplus
}
#endif
//==========================================================================================================================

