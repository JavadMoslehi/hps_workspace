#pragma once

//==============================================================================new=========================================================================
#ifdef __cplusplus
extern "C" {
#endif
//==============================================================================new=========================================================================
#include "smartpointer.h"
#include "char.h"
#include "primitive_type.h"
//#include "bitwise.h"
//==========================================================================================================================================================

// تابع عمومی چاپ هگز — کاملاً مستقل
void print_hex_array(FILE *file, const char *title, const void *data, size_t count, size_t element_size);
// تابع عمومی چاپ دسیمال (شامل bool و float)
void print_dec_array(FILE *file, const char *title, const void *data, size_t count, size_t element_size);

// ماکروهای خیلی راحت برای استفاده (C99 کاملاً سازگار)
// ماکروهای خیلی راحت برای استفاده
#define PRINT_HEX(title, arr) \
    print_hex_array(stdout, title, (arr), \
                    sizeof(arr)/sizeof((arr)[0]), sizeof((arr)[0]))

#define PRINT_HEX_WITH_LENGTH(title, arr, arrLength) \
    print_hex_array(stdout, title, (arr), arrLength, sizeof((arr)[0]))

#define PRINT_DEC(title, arr) \
    print_dec_array(stdout, title, (arr), \
                    sizeof(arr)/sizeof((arr)[0]), sizeof((arr)[0]))

// مخصوص bool (اگه بخوای دقیق‌تر باشه)
#define PRINT_BOOL(title, arr) do { \
    size_t n = sizeof(arr)/sizeof((arr)[0]); \
    if (title) fprintf(stdout, "%s[%zu] = {", title, n); \
    for (size_t i = 0; i < n; ++i) { \
        fprintf(stdout, "%s%s", (arr)[i] ? "true" : "false", \
                i < n-1 ? ", " : ""); \
    } \
    fprintf(stdout, "};\n"); \
} while(0)












////=========================================================================================================================
static inline bool array_is_valid(uint8_t array[], size_t array_total_capacity) {
	//return (memory_is_valid(array) && ((((int64_t)array_total_capacity)) > 0));
	return ((array != NULL) && ((((int64_t) array_total_capacity)) > 0));
}



















/* ===================================================================
 * Common helpers
 * =================================================================== */

#define ARRAY_LENGTH(arr) (sizeof(arr) / sizeof((arr)[0]))

/* ===================================================================
 * Capacity helper
 * =================================================================== */

/**
 * Returns true if buffer with total_capacity and used_length
 * can accept 'needed' more bytes.
 */
bool uint8array_has_capacity(size_t total_capacity,
                             size_t used_length,
                             size_t needed);

/* ===================================================================
 * Fill & validation
 * =================================================================== */

/**
 * Fills up to 'count' bytes of array with 'byte'.
 * Returns number of bytes actually written (0 if array invalid or count==0).
 */
size_t uint8array_fill(uint8_t *buffer,
                       size_t buffer_capacity,
                       uint8_t byte,
                       size_t count);

/**
 * Returns true iff all bytes in buffer are hex chars: [0-9a-fA-F].
 */
bool uint8array_is_hex(const uint8_t *buffer,
                       size_t length);
size_t uint8array_make_space_range(
    uint8_t *inputarray,
    size_t   inputarray_total_capacity,
    size_t   inputarray_length,
    size_t   from_index,
    size_t   space_length,
    uint8_t  fill_value);
/* ===================================================================
 * Hex conversion
 * =================================================================== */

/**
 * Converts binary bytes to ASCII hex array (no null-termination).
 * Example: {0x1A,0x2B} -> {'3','1','4','3'} (بسته به nibble).
 * Returns number of ASCII bytes written.
 */
size_t uint8array_convert_binaryhexarray_to_asciihexarray(
    uint8_t       *output_asciihexarray,
    size_t         output_asciihexarray_total_capacity,
    const uint8_t *input_binaryhexarray,
    size_t         input_binaryhexarray_length);

/**
 * Converts binary bytes to a null-terminated hex string.
 * Output is like "1A2B3C\0". Returns length *without* null terminator.
 */
size_t uint8array_to_hexstring(
    uint8_t       *output_hexstring,
    size_t         output_hexstring_total_capacity,
    const uint8_t *inputarray,
    size_t         inputarray_length);

/**
 * Converts ASCII hex to bytes.
 * For odd length, last nibble is combined with padRightNibble (low nibble).
 * Returns number of bytes produced.
 */
size_t uint8array_from_asciihexarray_with_lastnibble_padding(
    uint8_t       *output_uint8array,
    size_t         output_uint8array_total_capacity,
    const uint8_t *input,
    size_t         input_length,
    uint8_t        padRightNibble);

/* ===================================================================
 * Copy / Move
 * =================================================================== */

/**
 * Copies [from_index, from_index+length) from input into output[0..].
 * Length is clamped to input length and output capacity.
 * Returns number of bytes copied.
 */
size_t uint8array_copy_range(
    uint8_t       *outputarray,
    size_t         outputarray_total_capacity,
    const uint8_t *inputarray,
    size_t         inputarray_length,
    size_t         from_index,
    size_t         length);

/**
 * Like copy_range but memmove-safe: can handle overlap
 * between src[from..] and dst[0..].
 */
size_t uint8array_move_range(
    uint8_t       *outputarray,
    size_t         outputarray_total_capacity,
    const uint8_t *src,
    size_t         src_len,
    size_t         from,
    size_t         length);

/**
 * Convenience: copies whole input into output.
 */
size_t uint8array_copy(
    uint8_t       *outputarray,
    size_t         outputarray_total_capacity,
    const uint8_t *inputarray,
    size_t         inputarray_length);

/* ===================================================================
 * Reverse
 * =================================================================== */

/**
 * Copies input to output and reverses the sub-range
 * [from_index, from_index + length) inside output.
 * Returns output length (number of bytes copied from input).
 */
size_t uint8array_reverse_range(
    uint8_t       *outputarray,
    size_t         outputarray_total_capacity,
    const uint8_t *inputarray,
    size_t         inputarray_length,
    size_t         from_index,
    size_t         length);

/**
 * Convenience: reverse whole array.
 */
size_t uint8array_reverse(
    uint8_t       *outputarray,
    size_t         outputarray_total_capacity,
    const uint8_t *inputarray,
    size_t         inputarray_length);

/* ===================================================================
 * Search
 * =================================================================== */

/**
 * Returns first index of 'value' in [from_index, from_index+length),
 * or -1 if not found or params invalid.
 */
int64_t uint8array_index_of_range(
    const uint8_t *inputarray,
    size_t         inputarray_length,
    size_t         from_index,
    size_t         length,
    uint8_t        value);

/**
 * Returns last index of 'value' in [from_index, from_index+length),
 * or -1 if not found or params invalid.
 */
int64_t uint8array_last_index_of_range(
    const uint8_t *inputarray,
    size_t         inputarray_length,
    size_t         from_index,
    size_t         length,
    uint8_t        value);

/* ===================================================================
 * Insert / Make space
 * =================================================================== */

/**
 * In-place: in buffer with given capacity and current length,
 * makes 'space_length' bytes of room at index 'from_index'
 * by shifting tail to the right. New space is filled with fill_value.
 * Returns new length (or original length on failure).
 */
size_t uint8array_make_space_range(
    uint8_t *inputarray,
    size_t   inputarray_total_capacity,
    size_t   inputarray_length,
    size_t   from_index,
    size_t   space_length,
    uint8_t  fill_value);

/**
 * In-place insert: creates space (if needed) and copies source[] into it.
 * Fill_value is used as space initializer (in case src shorter در آینده).
 * Returns new length (or original length on failure).
 */
size_t uint8array_insert_range(
    uint8_t       *inputarray,
    size_t         inputarray_total_capacity,
    size_t         inputarray_length,
    size_t         insert_index,
    const uint8_t *source,
    size_t         source_length,
    uint8_t        fill_value);

/**
 * Convenience: insert without fill (fills with zero).
 */
size_t uint8array_insert(
    uint8_t       *inputarray,
    size_t         inputarray_total_capacity,
    size_t         inputarray_length,
    size_t         insert_index,
    const uint8_t *source,
    size_t         source_length);

/* ===================================================================
 * Membership
 * =================================================================== */

/**
 * Returns true iff every byte in inputarray is contained in allowed[].
 */
bool uint8array_is_consist_of(
    const uint8_t *inputarray,
    size_t         inputarray_length,
    const uint8_t *allowed,
    size_t         allowed_len);


size_t uint8array_delete_from_index_to_length(uint8_t array[], size_t total_capacity, size_t current_length,size_t from_index, size_t delete_length);

size_t uint8array_delete_range(uint8_t array[],size_t total_capacity,size_t current_length, size_t start, size_t end);
size_t uint8array_delete_at( uint8_t array[],size_t total_capacity, size_t current_length, size_t index);
size_t uint8array_delete_value( uint8_t array[], size_t total_capacity, size_t current_length, uint8_t value);
size_t uint8array_delete_all_value(uint8_t array[], size_t total_capacity, size_t current_length, uint8_t value);
size_t uint8array_insert_at( uint8_t array[], size_t  total_capacity, size_t  current_length, size_t  index, uint8_t value);
size_t uint8array_insert_bytes(uint8_t array[], size_t total_capacity, size_t current_length, size_t index, const uint8_t src[], size_t src_len);
size_t uint8array_replace_range(uint8_t array[], size_t total_capacity, size_t current_length, size_t from,size_t length, const uint8_t source[], size_t source_len);
size_t uint8array_overwrite_range(uint8_t array[], size_t total_capacity, size_t current_length, size_t from, const uint8_t src[],size_t src_len);
size_t uint8array_trim_left( uint8_t array[], size_t total_capacity, size_t current_length, uint8_t value) ;
size_t uint8array_trim_right( uint8_t array[], size_t total_capacity, size_t current_length, uint8_t value);
size_t uint8array_trim(uint8_t array[],size_t total_capacity, size_t current_length, uint8_t value);
bool uint8array_contains(const uint8_t array[],size_t length, uint8_t value);
bool uint8array_starts_with(const uint8_t array[], size_t length, const uint8_t prefix[], size_t prefix_len);
bool uint8array_ends_with( const uint8_t array[], size_t length, const uint8_t suffix[], size_t suffix_len);
int64_t uint8array_find_subarray(const uint8_t array[], size_t array_len,const uint8_t pattern[],size_t pattern_len);
int64_t uint8array_find_last_subarray(const uint8_t array[], size_t array_len, const uint8_t pattern[], size_t pattern_len);
uint8_t uint8array_bit_read(const uint8_t array[], size_t array_length, size_t bit_index);
bool uint8array_bit_set( uint8_t *array, size_t   array_length, size_t   bit_index);
bool uint8array_bit_clear(uint8_t array[],size_t array_length,size_t bit_index);
bool uint8array_bit_toggle(uint8_t array[], size_t array_length, size_t bit_index);




size_t uint8array_copy_from_index_to_index(
    uint8_t       *output,
    size_t         output_capacity,
    const uint8_t *input,
    size_t         input_len,
    size_t         from_index,
    size_t         end_index);
size_t uint8array_copy_from_index(
    uint8_t       *output,
    size_t         output_capacity,
    const uint8_t *input,
    size_t         input_len,
    size_t         from_index);


size_t uint8array_reverse_from_index_to_index(
    uint8_t       *output,
    size_t         output_capacity,
    const uint8_t *input,
    size_t         input_len,
    size_t         from_index,
    size_t         end_index);

size_t uint8array_reverse_from_index(
    uint8_t       *output,
    size_t         output_capacity,
    const uint8_t *input,
    size_t         input_len,
    size_t         from_index);




#ifdef __cplusplus
}
#endif
