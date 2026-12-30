/**
 * @file bytearray.h
 * @brief High-performance dynamic byte buffer (vector<uint8_t> equivalent)
 *
 * A fast, safe, and industrial-grade dynamic byte array used in:
 * - Network protocols (HTTP, TLS, MQTT, WebSocket)
 * - Binary serialization (MessagePack, CBOR, Protocol Buffers)
 * - File parsing, firmware, crypto, embedded systems
 *
 * @author Your Name
 * @date 2025
 */

#pragma once





#ifdef __cplusplus
extern "C" {
#endif


#include "bool.h"
#include "mem.h"
#include "strutils.h"
#include "uint8array.h"
#include "mustbeorganized/libIntArray.h"
#include "mustbeorganized/Debug.h"


//---------------------------------------------------------------------------------------------------------------

/**
 * @struct bytearray_t
 * @brief Dynamic byte buffer structure
 *
 * Equivalent to std::vector<uint8_t> in C++ or Vec<u8> in Rust
 */
struct bytearray {
    size_t   size;     ///< Number of bytes currently used
    size_t   capacity;///< Total allocated bytes (>= size)
    uint8_t* data;    ///< Pointer to allocated buffer
};
typedef struct bytearray bytearray_t;
//---------------------------------------------------------------------------------------------------------------
#define BYTEARRAY_PRINT_HEX(ba)\
		print_hex_array(stdout, "length:  ", ((bytearray_t*)ba)->data, ((bytearray_t*)ba)->size, sizeof (uint8_t));\
		print_hex_array(stdout, "capacity:", ((bytearray_t*)ba)->data, ((bytearray_t*)ba)->capacity, sizeof (uint8_t));

#define BYTEARRAY_PRINT_STRING(ba) \
		fprintf(stdout, "%s\n", ((bytearray_t*)ba)->data)
//---------------------------------------------------------------------------------------------------------------
size_t bytearray_get_data(bytearray_t *ba, uint8_t output_array[],size_t output_array_total_capacity) ;
size_t bytearray_get_length(bytearray_t *ba) ;
size_t bytearray_get_capacity(bytearray_t *ba) ;
bool bytearray_has_capacity(bytearray_t *ba) ;
bool bytearray_is_empty(bytearray_t *ba) ;

void bytearray_delete(bytearray_t *ba) ;
bytearray_t* bytearray_new_with_capacity(size_t capacity) ;
bytearray_t* bytearray_new_with_data(const uint8_t data[], size_t len) ;
bytearray_t* bytearray_new_with_string(const uint8_t*string);
void bytearray_clear(bytearray_t *ba, bool secure);
bool bytearray_append_uint8array(bytearray_t *ba, const uint8_t *data,size_t len) ;
bool bytearray_append_string(bytearray_t *ba, const uint8_t *string);
bool bytearray_append_string_n(bytearray_t *ba, const uint8_t *s, size_t n);
bool bytearray_append_byte(bytearray_t *ba, uint8_t byte) ;

bool bytearray_append_le16(bytearray_t *ba, uint16_t v) ;

bool bytearray_append_be16(bytearray_t *ba, uint16_t v) ;

bool bytearray_append_le32(bytearray_t *ba, uint32_t v) ;

bool bytearray_append_be32(bytearray_t *ba, uint32_t v);
bool bytearray_append_le64(bytearray_t *ba, uint64_t v) ;

bool bytearray_append_be64(bytearray_t *ba, uint64_t v) ;
bool bytearray_append_float_le(bytearray_t *ba, float f);

bool bytearray_append_float_be(bytearray_t *ba, float f);

bool bytearray_append_double_le(bytearray_t *ba, double d);

bool bytearray_append_double_be(bytearray_t *ba, double d) ;

void bytearray_print_hex(FILE *f, const uint8_t *title, bytearray_t *ba) ;
bool bytearray_read_le16(bytearray_t* ba, size_t* pos, uint16_t* out);

bool bytearray_read_be16(bytearray_t* ba, size_t* pos, uint16_t* out);
bool bytearray_read_le32(bytearray_t* ba, size_t* pos, uint32_t* out);

bool bytearray_read_be32(bytearray_t* ba, size_t* pos, uint32_t* out);
bool bytearray_read_le64(bytearray_t* ba, size_t* pos, uint64_t* out);
 bool bytearray_read_be64(bytearray_t* ba, size_t* pos, uint64_t* out);
 bool bytearray_read_float_le(bytearray_t* ba, size_t* pos, float* out);
 bool bytearray_read_float_be(bytearray_t* ba, size_t* pos, float* out);
 bool bytearray_read_double_le(bytearray_t* ba, size_t* pos, double* out);
 bool bytearray_read_double_be(bytearray_t* ba, size_t* pos, double* out);
bool bytearray_read_bytes(bytearray_t* ba, size_t* pos, uint8_t* out, size_t len);
bool bytearray_read_string(bytearray_t* ba, size_t* pos, char* out, size_t max_len);
const uint8_t* bytearray_read_cstr(bytearray_t* ba, size_t* pos);
bool bytearray_skip(bytearray_t* ba, size_t* pos, size_t n);
bool bytearray_eof(bytearray_t* ba, size_t pos);


#define bytearray_debug(ba)					\
	debug_uint8Array_sendToFileStream(true, \
			(int8_t*)__FILE__, \
			(int8_t*)__func__, \
			(size_t)__LINE__, \
			(int8_t*)"bytearray: ", \
			(int8_t*)ba->data, \
			(size_t)ba->size, \
			(int8_t*)NULL);






#ifdef __cplusplus
}
#endif
