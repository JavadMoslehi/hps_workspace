#pragma once
//=========================================================================================================================
#ifdef __cplusplus
extern "C" {
#endif
//=========================================================================================================================

#include "uint8array.h"
//===============================================================================================================================================
bool string_is_empty(const uint8_t *str);
bool string_has_content(const uint8_t *str);
size_t string_length(const uint8_t *str);
bool string_has_capacity_for( const uint8_t *str, size_t total_capacity, size_t additional);

uint8_t* string_copy_range(uint8_t*output_string, size_t output_string_total_capacity, const uint8_t *input_string, size_t start_index, size_t length);
uint8_t* string_copy_from_index_to_index(uint8_t*output_string, size_t output_string_total_capacity, const uint8_t *input_string, size_t start_index, size_t end_index);
uint8_t* string_copy_from_index(uint8_t*output_string, size_t output_string_total_capacity, const uint8_t *input_string, size_t start_index);
uint8_t* string_copy(uint8_t *output_string, size_t output_string_total_capacity, const uint8_t *input_string);
uint8_t* string_substring(uint8_t*output_string, size_t output_string_total_capacity, const uint8_t *input_string, size_t start_index, size_t length);
size_t string_get_length_can_be_copied(const uint8_t * __this__, size_t __thisTotalCapacity__, const uint8_t * inputString) ;
bool string_is_consist_of(const uint8_t * __this__, const uint8_t allowedArray[], size_t allowedArrayLength);
int64_t string_get_empty_space(const int8_t * inputString, uint64_t totalCapacity);
int8_t* string_clear_empty_space(int8_t * __this__, uint64_t totalCapacity);
size_t string_make_string_with_character(uint8_t * __thisString__,size_t totalCapacity,uint8_t ch, size_t count);
int8_t* string_delete_from_index_to_length(int8_t *inputString, size_t startIndex, size_t length);
int8_t* string_delete_from_index_to_index(int8_t *inputString, uint64_t startIndex, uint64_t endIndex);
int8_t* string_delete_from_index(int8_t *inputString, uint64_t startIndex);
int8_t* string_delete_char_at(int8_t *inputString, size_t characterIndex);
int8_t* string_reverse_from_index_to_index(int8_t *inputString, size_t startIndex, size_t endIndex);
int8_t* string_reverse_from_index(int8_t *inputString, size_t startIndex) ;
int8_t* string_reverse(int8_t *inputString);
int32_t string_compare_length(const int8_t *s1,const int8_t *s2, size_t length);
int32_t string_compare(const int8_t *s1, const int8_t *s2);
int32_t string_compare_ignore_case(const int8_t *s1, const int8_t *s2);
int64_t string_to_lower_from_index_to_length(int8_t *outputString,int64_t outputCapacity, const int8_t *inputString, int64_t startIndex, int64_t length);
int8_t* string_to_upper_from_index_to_length(int8_t *outputString, const int8_t *inputString, int64_t startIndex, int64_t length);
size_t string_parse(const int8_t *inputString, const int8_t *formatString, ...);
size_t string_format(int8_t *outputString, const int8_t *formatString, ...);
int8_t* string_replace_character(int8_t *outputString, int32_t outputCapacity, const int8_t *inputString, int8_t oldChar, int8_t newChar);
int8_t* string_to_uppercase(int8_t*outputString, int32_t outputCapacity, const int8_t *inputString);
int8_t* string_to_lowercase(int8_t*outputString, int32_t outputCapacity, const int8_t *inputString);
int8_t* string_remove_character(int8_t *outputString, size_t outputCapacity, const int8_t *inputString,int8_t removableChar);
int8_t* string_concatenate_from_index_to_length(int8_t*thisString, int64_t thisCapacity, const int8_t *inputString, int64_t indexFrom, int64_t length);
bool string_is_binary(const int8_t *const thisString);
int8_t* string_inverse_binary_string_bits(int8_t*output,int64_t outputCapacity,const int8_t *input);
int8_t* string_inverse_binary_string_bits_with_count(int8_t*output, int64_t outputCapacity,const int8_t *input,int64_t count);
bool string_is_decimal(const int8_t *thisString);
bool string_is_octal(const int8_t *thisString);
bool string_is_hex(const int8_t *thisString);
bool string_is_alphabetic(const int8_t *thisString);
size_t string_convert_hexstring_to_uint8array(uint8_t outputArray[], size_t  outputArrayTotalCapacity, uint8_t *inputHexString);
size_t string_convert_asciistring_to_uint8array(uint8_t outputArray[], size_t  outputArrayTotalCapacity, uint8_t *inputAsciiString);
size_t string_to_uint8array(uint8_t outputUint8Array[],size_t  outputUint8ArrayTotalCapacity,uint8_t *inputString, bool hexMode);
size_t string_convert_hexstring_to_asciistring(uint8_t *outputAsciiString, size_t   outputAsciiStringTotalCapacity, uint8_t *inputHexString);
size_t string_convert_asciistring_to_hexstring(uint8_t *outputHexString,size_t   outputHexStringTotalCapacity,uint8_t *inputAsciiString);
uint8_t* string_separate_indexes_by_character( uint8_t*output, int64_t outputCapacity, const uint8_t *input,int64_t indexToIndex, uint8_t separator);
int64_t string_index_of_string_from_index(const uint8_t *str, size_t fromIndex, const uint8_t *sub);
int64_t string_index_of_string(const uint8_t *str, const uint8_t *sub) ;
size_t string_splitted_counts_by_string(uint8_t *str, const uint8_t *delim);
uint8_t* string_splitted_index_by_string(uint8_t *output, size_t outputCapacity,const uint8_t *input, size_t index, const uint8_t *delim);
uint8_t* string_substring_from_last_string(const uint8_t *str, const uint8_t *sub);
int64_t string_last_index_of_string_from_index(const uint8_t *str, size_t fromIndex, const uint8_t *sub);
uint8_t* legacy_string_substring_from_index_to_length(uint8_t *output, size_t outputCapacity, const uint8_t *input, size_t startIndex, size_t length);
uint8_t* string_substring_from_index_to_index(uint8_t*output, size_t outputCapacity, const uint8_t *input, size_t startIndex, size_t endIndex);
uint8_t* string_substring_from_index(uint8_t *output, size_t   outputCapacity, const uint8_t *input, size_t startIndex) ;
uint8_t* string_substring_from_first_character(const uint8_t *str, uint8_t ch);
int64_t string_index_of_character_from_index(const uint8_t *str, size_t fromIndex, uint8_t ch);
int64_t string_index_Of_character(const uint8_t *str,uint8_t ch);
int64_t string_last_index_of_character_from_index(const uint8_t *str, size_t fromIndex,uint8_t ch);
int64_t string_last_index_of_character( const uint8_t *str, uint8_t ch);
uint8_t* string_substring_from_first_string(const uint8_t *thisString,const uint8_t *subString);
uint8_t* string_remove_left_characters(uint8_t*output, size_t outputCapacity,const uint8_t *input, uint8_t leftChar);
uint8_t* string_remove_right_characters(uint8_t*output, size_t outputCapacity, const uint8_t *input, uint8_t rightChar);
uint8_t* string_remove_characters(uint8_t *output, size_t outputCapacity, const uint8_t *input, uint8_t removableChar);
uint8_t* string_remove_nondigits( uint8_t *output, size_t   outputCapacity, const uint8_t *input);
uint8_t* string_remove_digits(uint8_t *output, size_t   outputCapacity, const uint8_t *input);
uint8_t* string_remove_substring( uint8_t *output, size_t outputCapacity, const uint8_t *input, const uint8_t *sub);
uint8_t* string_pad_string_with_count(uint8_t *output, size_t outputCapacity, const uint8_t *input,const uint8_t *pad, size_t padCount, bool padLeft);
uint8_t* string_pad_string_to_left(uint8_t *output,size_t   capacity,const uint8_t *input, const uint8_t *pad);
uint8_t* string_pad_string_to_right(uint8_t *output, size_t   capacity,const uint8_t *input,const uint8_t *pad);
uint8_t* string_pad_string(uint8_t *output,size_t   capacity,const uint8_t *input,const uint8_t *padLeft,const uint8_t *padRight);
uint8_t* string_pad_character_with_count(uint8_t *output, size_t capacity, const uint8_t *input, uint8_t padChar, size_t padCount, bool padLeft);
uint8_t* string_pad_character_to_left( uint8_t *output, size_t   capacity, const uint8_t *input, uint8_t  padChar);
uint8_t* string_pad_character_to_right(uint8_t *output, size_t capacity, const uint8_t *input, uint8_t padChar);
uint8_t* string_pad_character( uint8_t *output,size_t capacity,const uint8_t *input, uint8_t leftChar, uint8_t rightChar);
uint8_t* string_trim_from_left_with_string( const uint8_t *input, const uint8_t *trimStr);
uint8_t* string_trim_from_right_with_string(uint8_t *output,size_t   outputCapacity,const uint8_t *input, const uint8_t *trimStr);
uint8_t* string_trim_from_left_and_right_with_string(uint8_t *output,size_t   capacity, const uint8_t *input, const uint8_t *trimLeft, const uint8_t *trimRight);
uint8_t* string_trim_from_left_with_character(const uint8_t *input,uint8_t trimChar);
uint8_t* string_trim_from_right_with_character(uint8_t *output,size_t   capacity,const uint8_t *input, uint8_t trimChar);
uint8_t* string_trim_from_left_and_right_with_character(uint8_t *output,size_t   capacity,const uint8_t *input,uint8_t leftChar, uint8_t rightChar) ;
uint8_t* string_trim(uint8_t *output,size_t   capacity, const uint8_t *input);
//==============================================================================================================================================================================================
#define STRINGIZER(x)   #x
#define STRING_EMPTY ""
//==============================================================================================================================================================================================
#define string_boolalpha(boolValue) ((uint8_t *)((((bool)boolValue) == true) ? "true" : "false"))
//==============================================================================================================================================================================================
#define STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(thisString, inputString) ((size_t)((((size_t)string_length(inputString)) > ((size_t)(sizeof(thisString) - 1)) ? (sizeof(thisString) - 1) : (string_length(inputString)))))
//==============================================================================================================================================================================================
// this is better
#define STRING_LENGTH_THAT_CAN_BECOPIED(thisString, thisStringTotalCapacity, inputString) ((size_t)(array_is_valid(thisString, thisStringTotalCapacity) ? ((((thisStringTotalCapacity - 1) >= string_length(inputString)) ? string_length(inputString) : (thisStringTotalCapacity - 1))) : (0)))
//==============================================================================================================================================================================================

//==============================================================================================================================================================================================
//#define string_copy_safe(output_string, output_string_total_capacity, input_string) {                                               \
//        if (array_is_valid(output_string, output_string_total_capacity) && string_has_content(input_string)) {                       \
//            array_clear(output_string, output_string_total_capacity);                                                               \
//            strncpy(output_string, input_string, string_get_length_can_be_copied(output_string, output_string_total_capacity, input_string));  \
//        }                                                                                                                           \
//}
//===========================================================================================================================================

//===========================================================================================================================================
uint64_t string_convertHexStringToUint64(const uint8_t *const thisString);
//===========================================================================================================================================
//===========================================================================================================================================
uint8_t *string_getMaximum(uint8_t *string1, uint8_t *string2);
uint8_t *string_getMinimum(uint8_t *string1, uint8_t *string2);
//============================================================================================================================================================

//=============================================================================================================================================================
uint8_t* string_extractFileNameWithExtension(uint8_t* inputPath) ;
uint8_t* string_extractFileNameWithoutExtension(uint8_t*outputString, size_t outputStringTotalCapacity, uint8_t*inputPath);
//=============================================================================================================================================================

//=============================================================================================================================================================
//=============================================================================================================================================================
//=============================================================================================================================================================
uint8_t *string_copy_range(uint8_t *outputString, size_t outputStringTotalCapacity, const uint8_t *const inputString, const size_t startIndex, const size_t length);
uint8_t *string_copy_from_index_to_index(uint8_t *outputString, size_t outputStringTotalCapacity, const uint8_t *const inputString, const size_t startIndex, const size_t endIndex) ;
uint8_t *string_copy_from_index(uint8_t *outputString, size_t outputStringTotalCapacity, const uint8_t *const inputString, const size_t startIndex) ;

//=============================================================================================================================================================
uint8_t *string_formatStringForTitleValue(uint8_t *outputString, size_t outputStringTotalCapacity, uint8_t *titleString, uint8_t *middleString, uint8_t *valueString);
//=============================================================================================================================================================
uint8_t *const string_addDecimalNumericStrings(uint8_t *const outputDecimalNumericString, size_t outputDecimalNumericStringTotalLength, const uint8_t *const inputDecimalNumericStringAmount1, const uint8_t *const inputDecimalNumericStringAmount2);
//=============================================================================================================================================================




// Generic formatter
uint8_t* string_append_formatted(uint8_t* outputFormattedString, size_t outputFormattedStringTotalCapacity, const uint8_t* format, ...) ;
// Wrappers for different types
uint8_t* string_append_string(uint8_t* outputFormattedString, size_t outputFormattedStringTotalCapacity, const uint8_t* format, const uint8_t* input) ;
uint8_t* string_append_bool(uint8_t* outputFormattedString, size_t outputFormattedStringTotalCapacity, const uint8_t* format, bool input);
uint8_t* string_append_int8(uint8_t* outputFormattedString, size_t outputFormattedStringTotalCapacity, const uint8_t* format, int8_t input) ;
uint8_t* string_append_int16(uint8_t* outputFormattedString, size_t outputFormattedStringTotalCapacity, const uint8_t* format, int16_t input) ;
uint8_t* string_append_int32(uint8_t* outputFormattedString, size_t outputFormattedStringTotalCapacity, const uint8_t* format, int32_t input);
uint8_t* string_append_int64(uint8_t* outputFormattedString, size_t outputFormattedStringTotalCapacity, const uint8_t* format, int64_t input) ;
uint8_t* string_append_float(uint8_t* outputFormattedString, size_t outputFormattedStringTotalCapacity, const uint8_t* format, float input);
uint8_t* string_append_double(uint8_t* outputFormattedString, size_t outputFormattedStringTotalCapacity, const uint8_t* format, double input);
//=============================================================================================================================================================================================
uint8_t* string_extract_filename_with_extension(uint8_t* inputPath);
uint8_t* string_extract_filename_without_extension(uint8_t* outputString, size_t outputStringTotalCapacity, uint8_t* inputPath);
//=============================================================================================================================================================================================
uint8_t*string_of_array(uint8_t*output, size_t output_total_capacity, bool hexformat_status, uint8_t*title, uint8_t*type, void *input_array, size_t input_array_length);

bool cstr_is_numeric(const uint8_t *__this__) ;
bool cstr_is_alphanumeric(const uint8_t *__this__);
//=========================================================================================================================
#ifdef __cplusplus
}
#endif
//=========================================================================================================================
