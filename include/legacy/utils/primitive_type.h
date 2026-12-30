#pragma once


#include "bool.h"


//================================================================================================================================
bool primitive_type_is_bool(uint8_t* type);
bool primitive_type_is_int8(uint8_t* type);
bool primitive_type_is_uint8(uint8_t* type);
bool primitive_type_is_int16(uint8_t* type);
bool primitive_type_is_uint16(uint8_t* type);
bool primitive_type_is_int32(uint8_t* type);
bool primitive_type_is_uint32(uint8_t* type);
bool primitive_type_is_long(uint8_t* type);
bool primitive_type_is_ulong(uint8_t* type);
bool primitive_type_is_int64(uint8_t* type);
bool primitive_type_is_uint64(uint8_t* type);
bool primitive_type_is_float(uint8_t* type);
bool primitive_type_is_double(uint8_t* type);
bool primitive_type_is_longdouble(uint8_t* type);
bool primitive_type_is_size_t(uint8_t* type);
//================================================================================================================================

size_t primitive_type_get_size(uint8_t* type) ;
uint8_t* primitive_type_get_dec_format_string(uint8_t* type);
uint8_t* primitive_type_get_hex_format_string(uint8_t* type);
