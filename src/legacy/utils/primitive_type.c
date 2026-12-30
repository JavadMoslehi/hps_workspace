#include "primitive_type.h"
//------------------------------------------------------------------------
#include "strutils.h"
//------------------------------------------------------------------------
#define STRING_FORMAT_UINT8_DEC		(uint8_t*)"%hhu"
#define STRING_FORMAT_INT8_DEC		(uint8_t*)"%hhd"

#define STRING_FORMAT_UINT8_HEX		(uint8_t*)"0x%02hhX"
#define STRING_FORMAT_INT8_HEX		STRING_FORMAT_UINT8_HEX
//------------------------------------------------------------------------
#define STRING_FORMAT_UINT16_DEC	(uint8_t*)"%hu"
#define STRING_FORMAT_INT16_DEC		(uint8_t*)"%hd"

#define STRING_FORMAT_UINT16_HEX	(uint8_t*)"0x%04hX"
#define STRING_FORMAT_INT16_HEX		STRING_FORMAT_UINT16_HEX
//------------------------------------------------------------------------
#define STRING_FORMAT_LONG_DEC		(uint8_t*)"%ld"
#define STRING_FORMAT_ULONG_DEC		(uint8_t*)"%lu"

#define STRING_FORMAT_ULONG_HEX		(uint8_t*)"0x%04lx"
#define STRING_FORMAT_LONG_HEX		STRING_FORMAT_ULONG_HEX
//------------------------------------------------------------------------
#define STRING_FORMAT_UINT32_DEC	(uint8_t*)"%u"
#define STRING_FORMAT_INT32_DEC		(uint8_t*)"%d"

#define STRING_FORMAT_UINT32_HEX	(uint8_t*)"0x%08X"
#define STRING_FORMAT_INT32_HEX		STRING_FORMAT_UINT32_HEX
//------------------------------------------------------------------------
#define STRING_FORMAT_UINT64_DEC	(uint8_t*)"%llu"
#define STRING_FORMAT_INT64_DEC		(uint8_t*)"%lld"

#define STRING_FORMAT_UINT64_HEX	(uint8_t*)"0x%016llx"
#define STRING_FORMAT_INT64_HEX		STRING_FORMAT_UINT64_HEX
//------------------------------------------------------------------------
#define STRING_FORMAT_FLOAT_DEC		(uint8_t*)"%.9g"
#define STRING_FORMAT_DOUBLE_DEC	(uint8_t*)"%.17g"
//------------------------------------------------------------------------
#define STRING_FORMAT_SIZE_DEC		(uint8_t*)"%zu"
#define STRING_FORMAT_SIZE_HEX		(uint8_t*)"0x016%llx"
//------------------------------------------------------------------------

bool primitive_type_is_bool(uint8_t* type) {
	return ((strcmp(type, "bool") == 0));
}
bool primitive_type_is_int8(uint8_t* type) {
	return ((strcmp(type, "int8_t") == 0) || (strcmp(type, "char") == 0)	|| (strcmp(type, "signed char") == 0));
}
bool primitive_type_is_uint8(uint8_t* type) {
	return ((strcmp(type, "uint8_t") == 0) || (strcmp(type, "unsigned char") == 0));
}
bool primitive_type_is_int16(uint8_t* type) {
	return ((strcmp(type, "int16_t") == 0) || (strcmp(type, "short") == 0) || (strcmp(type, "signed short") == 0));
}
bool primitive_type_is_uint16(uint8_t* type) {
	return ((strcmp(type, "uint16_t") == 0) || (strcmp(type, "unsigned short") == 0));
}
bool primitive_type_is_int32(uint8_t* type) {
	return ((strcmp(type, "int32_t") == 0) || (strcmp(type, "int") == 0) || (strcmp(type, "signed int") == 0));
}
bool primitive_type_is_uint32(uint8_t* type) {
	return ((strcmp(type, "uint32_t") == 0) || (strcmp(type, "unsigned int") == 0)) ;
}
bool primitive_type_is_long(uint8_t* type) {
	return ((strcmp(type, "long") == 0) || (strcmp(type, "signed long") == 0));
}
bool primitive_type_is_ulong(uint8_t* type) {
	return ((strcmp(type, "unsigned long") == 0));
}
bool primitive_type_is_int64(uint8_t* type) {
	return ((strcmp(type, "int64_t") == 0) || (strcmp(type, "long long") == 0) || (strcmp(type, "signed long long") == 0));
}
bool primitive_type_is_uint64(uint8_t* type) {
	return ((strcmp(type, "uint64_t") == 0) || (strcmp(type, "unsigned long long") == 0));
}
bool primitive_type_is_float(uint8_t* type) {
	return ((strcmp(type, "float") == 0) || (strcmp(type, "float_t") == 0));
}
bool primitive_type_is_double(uint8_t* type) {
	return ((strcmp(type, "double") == 0) || (strcmp(type, "double_t") == 0));
}
bool primitive_type_is_longdouble(uint8_t* type) {
	return (strcmp(type, "long double") == 0);
}
bool primitive_type_is_size_t(uint8_t* type) {
	return (strcmp(type, "size_t") == 0);
}
//================================================================================================================================


static size_t primitive_type_get(uint8_t* output_format_dec_string,size_t output_format_dec_string_total_capacity, uint8_t* output_format_hex_string,size_t output_format_hex_string_total_capacity, uint8_t* input_type_string) {
	char* type = (char*)input_type_string;
	size_t element_size = 0;
	uint8_t* format_dec_string = NULL;
	uint8_t* format_hex_string = NULL;
	if ((strcmp(type, "bool") == 0)) {
		element_size = sizeof(bool);
		format_dec_string = STRING_FORMAT_INT8_DEC;
		format_hex_string = STRING_FORMAT_INT8_HEX;
	} else if ((strcmp(type, "int8_t") == 0)
			|| (strcmp(type, "char") == 0)
			|| (strcmp(type, "signed char") == 0)) {
		element_size = sizeof(int8_t);
		format_dec_string = STRING_FORMAT_INT8_DEC;
		format_hex_string = STRING_FORMAT_INT8_HEX;
	} else if ((strcmp(type, "uint8_t") == 0)
			|| (strcmp(type, "unsigned char") == 0)) {
		element_size = sizeof(uint8_t);
		format_dec_string = STRING_FORMAT_UINT8_DEC;
		format_hex_string = STRING_FORMAT_UINT8_HEX;
	} else if ((strcmp(type, "int16_t") == 0)
			|| (strcmp(type, "short") == 0)
			|| (strcmp(type, "signed short") == 0)) {
		element_size = sizeof(int16_t);
		format_dec_string = STRING_FORMAT_INT16_DEC;
		format_hex_string = STRING_FORMAT_INT16_HEX;
	} else if ((strcmp(type, "uint16_t") == 0)
			|| (strcmp(type, "unsigned short") == 0)) {
		element_size = sizeof(uint16_t);
		format_dec_string = STRING_FORMAT_UINT16_DEC;
		format_hex_string = STRING_FORMAT_UINT16_HEX;
	} else if ((strcmp(type, "int32_t") == 0)
			|| (strcmp(type, "int") == 0)
			|| (strcmp(type, "signed int") == 0)) {
		element_size = sizeof(int32_t);
		format_dec_string = STRING_FORMAT_INT32_DEC;
		format_hex_string = STRING_FORMAT_INT32_HEX;
	} else if ((strcmp(type, "uint32_t") == 0)
			|| (strcmp(type, "unsigned int") == 0)) {
		element_size = sizeof(uint32_t);
		format_dec_string = STRING_FORMAT_UINT32_DEC;
		format_hex_string = STRING_FORMAT_UINT32_HEX;
	} else if ((strcmp(type, "long") == 0)
			|| (strcmp(type, "signed long") == 0)) {
		element_size = sizeof(long);
		format_dec_string = STRING_FORMAT_LONG_DEC;
		format_hex_string = STRING_FORMAT_LONG_HEX;
	} else if ((strcmp(type, "unsigned long") == 0)) {
		element_size = sizeof(unsigned long);
		format_dec_string = STRING_FORMAT_ULONG_DEC;
		format_hex_string = STRING_FORMAT_ULONG_HEX;
	} else if ((strcmp(type, "int64_t") == 0)
			|| (strcmp(type, "long long") == 0)
			|| (strcmp(type, "signed long long") == 0)) {
		element_size = sizeof(int64_t);
		format_dec_string = STRING_FORMAT_INT64_DEC;
		format_hex_string = STRING_FORMAT_INT64_HEX;
	} else if ((strcmp(type, "uint64_t") == 0)
			|| (strcmp(type, "unsigned long long") == 0)) {
		element_size = sizeof(uint64_t);
		format_dec_string = STRING_FORMAT_UINT64_DEC;
		format_hex_string = STRING_FORMAT_UINT64_HEX;
	} else if ((strcmp(type, "float") == 0)
			|| (strcmp(type, "float_t") == 0)) {
		element_size = sizeof(float);
		format_dec_string = STRING_FORMAT_FLOAT_DEC;
		format_hex_string = STRING_FORMAT_FLOAT_DEC;//????????
	} else if ((strcmp(type, "double") == 0)
			|| (strcmp(type, "double_t") == 0)) {
		element_size = sizeof(double);
		format_dec_string = STRING_FORMAT_DOUBLE_DEC;
		format_hex_string = STRING_FORMAT_DOUBLE_DEC;//????????
	} else if (strcmp(type, "long double") == 0) {
		element_size = sizeof(long double);
		format_dec_string = STRING_FORMAT_DOUBLE_DEC;//????????
		format_hex_string = STRING_FORMAT_DOUBLE_DEC;//????????
	} else if (strcmp(type, "size_t") == 0) {
		element_size = sizeof(size_t);
		format_dec_string = STRING_FORMAT_SIZE_DEC;
		format_hex_string = STRING_FORMAT_SIZE_HEX;
	}
	string_copy(output_format_dec_string, output_format_dec_string_total_capacity, format_dec_string);
	string_copy(output_format_hex_string, output_format_hex_string_total_capacity, format_hex_string);
	return element_size;
}

size_t primitive_type_get_size(uint8_t* type) {
	return primitive_type_get(NULL, 0, NULL, 0, type);
}
uint8_t* primitive_type_get_dec_format_string(uint8_t* type) {
	static uint8_t output_format_dec_string[10] = { 0 };
	primitive_type_get(output_format_dec_string, 10, NULL, 0, type);
	return output_format_dec_string;
}
uint8_t* primitive_type_get_hex_format_string(uint8_t* type) {
	static uint8_t output_format_hex_string[10] = { 0 };
	primitive_type_get(NULL, 0, output_format_hex_string, 10, type);
	return output_format_hex_string;
}




