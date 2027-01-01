#include "strutils.h"

//===============================================================================================================================================

//===============================================================================================================================================

//===============================================================================================================================================

bool string_is_empty(const uint8_t *str){
	return (str == NULL) || (str[0] == '\0');
}
bool string_has_content(const uint8_t *str) {
	return (!string_is_empty(str));
}
size_t string_length(const uint8_t *str){
    if (str == NULL) return 0;
    const uint8_t *p = str;
    while (*p != '\0') ++p;
    return (size_t)(p - str);
}
bool string_has_capacity_for(const uint8_t *_this_string_, size_t _this_string_total_capacity_, size_t additional){
	if (_this_string_total_capacity_ == 0) {
		return false;
	}
    size_t used = string_length(_this_string_);
    //used + 1 = consist of current'\0'
    if (used + 1 > _this_string_total_capacity_){
    	return false;
    }
    //It wanna to be occupy additional new characters + '\0' char
    size_t current_used_bytes = used + 1; /* با '\0' */
    return uint8array_has_capacity(_this_string_total_capacity_, current_used_bytes, additional);
}
//===============================================================================================================================================
uint8_t* string_copy_range(uint8_t*output_string, size_t output_string_total_capacity, const uint8_t *input_string, size_t start_index, size_t length){
    if (output_string == NULL || output_string_total_capacity == 0) {
    	return NULL;
    }
    size_t input_string_length = string_length(input_string);
    if (string_is_empty(input_string) || (start_index >= input_string_length)) {
    	*(output_string+0) = '\0';
        return output_string;
    }

    /* clamp length */
    size_t max_len = input_string_length - start_index;
    if (length > max_len){
    	length = max_len;
    }

    //1byte for \0
    size_t usable = output_string_total_capacity - 1;
    if (length > usable){
    	length = usable;
    }
    size_t copied = 0;
    if (length > 0) {
        copied = uint8array_copy_range(output_string,usable,input_string,input_string_length,start_index,length);
    }
    *(output_string + copied) = '\0';
    return output_string;
}
uint8_t* string_copy_from_index_to_index(uint8_t*output_string, size_t output_string_total_capacity, const uint8_t *input_string, size_t start_index, size_t end_index) {
	return string_copy_range(output_string, output_string_total_capacity, input_string, start_index, (end_index - start_index + 1));
}
uint8_t* string_copy_from_index(uint8_t*output_string, size_t output_string_total_capacity, const uint8_t *input_string, size_t start_index) {
	return string_copy_range(output_string, output_string_total_capacity, input_string, start_index, (string_length(input_string) - start_index));
}
uint8_t* string_copy(uint8_t *output_string, size_t output_string_total_capacity, const uint8_t *input_string) {
	return string_copy_range(output_string, output_string_total_capacity, input_string, 0, string_length(input_string));
}
uint8_t* string_substring(uint8_t*output_string, size_t output_string_total_capacity, const uint8_t *input_string, size_t start_index, size_t length){
    return string_copy_range(output_string, output_string_total_capacity, input_string, start_index, length);
}
//===============================================================================================================================================

//===============================================================================================================================================

//===============================================================================================================================================

//===============================================================================================================================================

//===============================================================================================================================================

//===============================================================================================================================================

//===============================================================================================================================================

//===============================================================================================================================================

//===============================================================================================================================================

//===============================================================================================================================================

//===============================================================================================================================================

//===============================================================================================================================================

size_t string_get_length_can_be_copied(const uint8_t * __this__, size_t __thisTotalCapacity__, const uint8_t * inputString) {
    (void)__this__; /* شرکت‌کننده نیست ولی برای سازگاری امضا پذیرفته شده */

    if (inputString == NULL || __thisTotalCapacity__ == 0)
        return 0;

    size_t input_len = string_length(inputString);

    /* حداکثر فضای قابل کپی قبل از '\0' */
    size_t usable = (__thisTotalCapacity__ > 0)
                    ? (__thisTotalCapacity__ - 1)
                    : 0;

    return (input_len < usable) ? input_len : usable;
}

bool string_is_consist_of(const uint8_t * __this__, const uint8_t allowedArray[], size_t allowedArrayLength){
    return uint8array_is_consist_of(__this__, string_length(__this__),allowedArray,allowedArrayLength);
}
int64_t string_get_empty_space(const int8_t * inputString, uint64_t totalCapacity){
    if (inputString == NULL)
        return -1;

    if ((int64_t)totalCapacity <= 0)
        return -2;

    uint64_t len = string_length((const uint8_t*)inputString);

    /* آیا طول فعلی بیش از ظرفیت است؟ */
    if (totalCapacity - 1 < len)
        return -3;

    return (int64_t)((totalCapacity - 1) - len);
}
int8_t* string_clear_empty_space(int8_t * __this__, uint64_t totalCapacity) {
    if (__this__ == NULL)
        return NULL;

    if ((int64_t)totalCapacity <= 0)
        return NULL;

    uint64_t len = string_length((uint8_t*)__this__);

    /* اگر وضعیت غیرعادی بود */
    if (totalCapacity - 1 < len)
        return NULL;

    int64_t empty = string_get_empty_space(__this__, totalCapacity);
    if (empty < 0)
        return NULL;

    /* پر کردن فضای خالی با '\0' (اگر قبلاً نبود) */
    memset(__this__ + len, '\0', (size_t)empty);

    return __this__;
}



size_t string_make_string_with_character(uint8_t * __thisString__,size_t totalCapacity,uint8_t ch, size_t count){
    if (__thisString__ == NULL || totalCapacity == 0)
        return 0;
    /* یک بایت برای '\0' نگه می‌داریم */
    size_t usable = totalCapacity - 1;
    size_t written = uint8array_fill(__thisString__, usable, ch, count);
    __thisString__[written] = '\0';
    return written;
}


int8_t* string_delete_from_index_to_length(int8_t *inputString, size_t startIndex, size_t length) {
    if (inputString == NULL)
        return NULL;
    size_t str_len = string_length((uint8_t*)inputString);
    if (startIndex > str_len)
        return NULL;
    /* حذف محدوده */
    size_t new_len = uint8array_delete_from_index_to_length((uint8_t*)inputString, str_len + 1,       /* ظرفیت واقعی را نداریم → از طول فعلی +1 استفاده می‌کنیم */
                        str_len,
                        startIndex,
                        length);

    /* تضمین '\0' */
    inputString[new_len] = '\0';
    return inputString;
}
int8_t* string_delete_from_index_to_index(int8_t *inputString, uint64_t startIndex, uint64_t endIndex) {
    if (inputString == NULL)
        return NULL;
    size_t len = string_length((uint8_t*)inputString);

    if (startIndex >= len || endIndex >= len || endIndex <= startIndex)
        return NULL;

    size_t count = endIndex - startIndex;

    size_t new_len = uint8array_delete_range(
                        (uint8_t*)inputString,
                        len + 1,
                        len,
                        startIndex,
                        endIndex);

    inputString[new_len] = '\0';
    return inputString;
}
int8_t* string_delete_from_index(int8_t *inputString, uint64_t startIndex) {
    return string_delete_from_index_to_length(inputString, startIndex, string_length((uint8_t*)inputString) - startIndex + 1);
}


int8_t* string_delete_char_at(int8_t *inputString, size_t characterIndex){
    return string_delete_from_index_to_index(inputString, characterIndex, characterIndex + 1);
}

int8_t* string_reverse_from_index_to_index(int8_t *inputString, size_t startIndex, size_t endIndex) {
    if (inputString == NULL)
        return NULL;

    size_t len = string_length((uint8_t*)inputString);

    if (startIndex >= len || endIndex >= len || startIndex > endIndex)
        return NULL;

    size_t range_len = (endIndex - startIndex) + 1;

    /* برای ساده‌سازی، از uint8array_reverse_range استفاده می‌کنیم */
    uint8array_reverse_range((uint8_t*)inputString,len + 1,/* ظرفیت موجود */(uint8_t*)inputString, len, startIndex, range_len );

    return inputString;
}
int8_t* string_reverse_from_index(int8_t *inputString, size_t startIndex) {
    return string_reverse_from_index_to_index(inputString, startIndex, string_length((uint8_t*)inputString) - 1);
}
int8_t* string_reverse(int8_t *inputString) {
    return string_reverse_from_index_to_index(inputString, 0, string_length((uint8_t*)inputString) - 1);
}
int32_t string_compare_length(const int8_t *s1,const int8_t *s2, size_t length) {
    if (length == 0)
        return 0;
    if (s1 == NULL && s2 == NULL)
        return 0;
    if (s1 == NULL)
        return -(int8_t)(*s2);
    if (s2 == NULL)
        return (int8_t)(*s1);
    while (length--) {
        int8_t c1 = *s1;
        int8_t c2 = *s2;

        if (c1 == '\0' || c2 == '\0' || c1 != c2)
            return (int32_t)(c1 - c2);

        s1++;
        s2++;
    }
    return 0;
}
int32_t string_compare(const int8_t *s1, const int8_t *s2)
{
    if (s1 == NULL && s2 == NULL)
        return 0;

    if (s1 == NULL)
        return -(int8_t)(*s2);

    if (s2 == NULL)
        return (int8_t)(*s1);

    while (*s1 != '\0' && *s2 != '\0') {
        if (*s1 != *s2)
            return (int32_t)(*s1 - *s2);
        s1++;
        s2++;
    }

    return (int32_t)(*s1 - *s2);
}
int32_t string_compare_ignore_case(const int8_t *s1, const int8_t *s2) {
    if (s1 == NULL && s2 == NULL)
        return 0;

    if (s1 == NULL)
        return -(int8_t)(*s2);

    if (s2 == NULL)
        return (int8_t)(*s1);

    while (*s1 != '\0' && *s2 != '\0') {

        /* تبدیل به lowercase ساده: OR با 0x20 */
        uint8_t c1 = (uint8_t)(*s1);
        uint8_t c2 = (uint8_t)(*s2);

        uint8_t l1 = c1 | 0x20;
        uint8_t l2 = c2 | 0x20;

        if (l1 != l2)
            return (int32_t)(c1 - c2);

        s1++;
        s2++;
    }

    return (int32_t)(*s1 - *s2);
}
int64_t string_to_lower_from_index_to_length(int8_t *outputString,int64_t outputCapacity, const int8_t *inputString, int64_t startIndex, int64_t length){
    if (outputString == NULL)
        return -1;
    if (inputString == NULL)
        return -2;
    if (startIndex < 0)
        return -3;
    if (length <= 0)
        return -4;
    if (outputCapacity <= 0)
        return -6;

    size_t in_len = string_length((const uint8_t*)inputString);
    if ((size_t)startIndex > in_len)
        return -5;

    size_t usable = (size_t)outputCapacity - 1;  /* برای '\0' */

    /* clamp طول بر اساس ظرفیت خروجی */
    size_t max_possible = (in_len > (size_t)startIndex)
                          ? (in_len - (size_t)startIndex)
                          : 0;

    size_t real_len = (length < 0) ? 0 : (size_t)length;
    if (real_len > max_possible)
        real_len = max_possible;

    if (real_len > usable)
        real_len = usable;

    /* تبدیل */
    size_t j = 0;
    for (size_t i = (size_t)startIndex; j < real_len; i++, j++) {
        uint8_t ch = (uint8_t)inputString[i];
        if (ch >= 'A' && ch <= 'Z')
            outputString[j] = (int8_t)(ch + ('a' - 'A'));
        else
            outputString[j] = (int8_t)ch;
    }

    outputString[j] = '\0';
    return (int64_t)j;
}

int8_t* string_to_upper_from_index_to_length(int8_t *outputString, const int8_t *inputString, int64_t startIndex, int64_t length){
	if (outputString == NULL || inputString == NULL)
        return NULL;

    if (startIndex < 0 || length <= 0)
        return NULL;

    size_t in_len = string_length((const uint8_t*)inputString);
    if ((size_t)startIndex > in_len)
        return NULL;

    size_t real_len = (size_t)length;
    size_t max_possible = (in_len > (size_t)startIndex)
                          ? (in_len - (size_t)startIndex)
                          : 0;
    if (real_len > max_possible)
        real_len = max_possible;

    size_t j = 0;
    for (size_t i = (size_t)startIndex; j < real_len; i++, j++) {
        uint8_t ch = (uint8_t)inputString[i];
        if (ch >= 'a' && ch <= 'z')
            outputString[j] = (int8_t)(ch - ('a' - 'A'));
        else
            outputString[j] = (int8_t)ch;
    }

    outputString[j] = '\0';
    return outputString;
}
size_t string_parse(const int8_t *inputString, const int8_t *formatString, ...){
    if (inputString == NULL || formatString == NULL)
        return 0;

    va_list args;
    va_start(args, formatString);
    size_t count = vsscanf((const char*)inputString,
                           (const char*)formatString,
                           args);
    va_end(args);
    return count;
}
size_t string_format(int8_t *outputString, const int8_t *formatString, ...){
    if (outputString == NULL || formatString == NULL)
        return 0;

    va_list args;
    va_start(args, formatString);
    size_t len = vsprintf((char*)outputString,
                          (const char*)formatString,
                          args);
    va_end(args);
    return len;
}
int8_t* string_replace_character(int8_t *outputString, int32_t outputCapacity, const int8_t *inputString, int8_t oldChar, int8_t newChar){
    if (outputString == NULL || inputString == NULL)
        return NULL;

    if (outputCapacity <= 0)
        return outputString;

    if (oldChar == '\0' || newChar == '\0')
        return outputString;

    size_t in_len = string_length((const uint8_t*)inputString);
    size_t usable = (size_t)outputCapacity - 1;

    size_t n = (in_len < usable) ? in_len : usable;

    for (size_t i = 0; i < n; i++) {
        if (inputString[i] == oldChar)
            outputString[i] = newChar;
        else
            outputString[i] = inputString[i];
    }

    outputString[n] = '\0';
    return outputString;
}

int8_t* string_to_uppercase(int8_t*outputString, int32_t outputCapacity, const int8_t *inputString){
    if (outputString == NULL || inputString == NULL)
        return NULL;
    if (outputCapacity <= 0)
        return outputString;

    size_t in_len = string_length((const uint8_t*)inputString);
    size_t usable = (size_t)outputCapacity - 1;
    size_t n = (in_len < usable) ? in_len : usable;

    for (size_t i = 0; i < n; i++) {
        uint8_t ch = (uint8_t)inputString[i];
        if (ch >= 'a' && ch <= 'z')
            outputString[i] = (int8_t)(ch - ('a' - 'A'));
        else
            outputString[i] = (int8_t)ch;
    }

    outputString[n] = '\0';
    return outputString;
}
int8_t* string_to_lowercase(int8_t*outputString, int32_t outputCapacity, const int8_t *inputString) {
    if (outputString == NULL || inputString == NULL)
        return NULL;

    if (outputCapacity <= 0)
        return outputString;

    size_t in_len = string_length((const uint8_t*)inputString);
    size_t usable = (size_t)outputCapacity - 1;
    size_t n = (in_len < usable) ? in_len : usable;

    for (size_t i = 0; i < n; i++) {
        uint8_t ch = (uint8_t)inputString[i];
        if (ch >= 'A' && ch <= 'Z')
            outputString[i] = (int8_t)(ch + ('a' - 'A'));
        else
            outputString[i] = (int8_t)ch;
    }

    outputString[n] = '\0';
    return outputString;
}
int8_t* string_remove_character(int8_t *outputString, size_t outputCapacity, const int8_t *inputString,int8_t removableChar){
    if (outputString == NULL || inputString == NULL)
        return outputString;

    if (outputCapacity == 0)
        return outputString;

    if (removableChar == '\0')
        return outputString;

    size_t in_len = string_length((const uint8_t*)inputString);
    size_t usable = outputCapacity - 1;

    size_t j = 0;
    for (size_t i = 0; i < in_len && j < usable; i++) {
        if (inputString[i] != removableChar) {
            outputString[j++] = inputString[i];
        }
    }

    outputString[j] = '\0';
    return outputString;
}
int8_t* string_concatenate_from_index_to_length(int8_t*thisString, int64_t thisCapacity, const int8_t *inputString, int64_t indexFrom, int64_t length){
    if (thisString == NULL || thisCapacity <= 0)
        return thisString;
    if (inputString == NULL)
        return thisString;
    if (indexFrom < 0 || length <= 0)
        return thisString;
    size_t in_len = string_length((const uint8_t*)inputString);
    if ((size_t)indexFrom > in_len)
        return thisString;
    int64_t empty = string_get_empty_space(thisString, thisCapacity);
    if (empty <= 0)
        return thisString;
    /* محاسبهٔ طول درست substring */
    size_t max_available = in_len - (size_t)indexFrom;
    size_t request       = (size_t)length;
    size_t can_copy      = (request < max_available ? request : max_available);
    if (can_copy > (size_t)empty)
        can_copy = (size_t)empty;
    size_t cur_len = string_length((uint8_t*)thisString);
    /* Copy bytes */
    for (size_t i = 0; i < can_copy; i++)
        thisString[cur_len + i] = inputString[indexFrom + i];

    /* '\0' */
    thisString[cur_len + can_copy] = '\0';

    /* Zero remaining */
    int64_t remain = string_get_empty_space(thisString, thisCapacity);
    if (remain > 0)
        memset(thisString + cur_len + can_copy, 0, (size_t)remain);

    return thisString;
}
bool string_is_binary(const int8_t*thisString) {
	if (string_is_empty((uint8_t*)thisString)) {
		return false;
	}
	bool result = true;
	while (result && (*thisString != '\0')) {
		switch (*thisString) {
		case '0':
		case '1':
			break;
		default:
			result = false;
			break;
		}
		thisString++;
	}

	return result;
}
int8_t* string_inverse_binary_string_bits(int8_t*output,int64_t outputCapacity,const int8_t *input) {
    if (output == NULL || input == NULL)
        return NULL;

    if (outputCapacity <= 0)
        return NULL;

    if (!string_is_binary(input))
        return NULL;

    size_t in_len = string_length((const uint8_t*)input);

    if (in_len > (size_t)(outputCapacity - 1))
        return NULL;

    for (size_t i = 0; i < in_len; i++) {
        output[i] = (input[i] == '1') ? '0' : '1';
    }

    output[in_len] = '\0';
    return output;
}
int8_t* string_inverse_binary_string_bits_with_count(int8_t*output, int64_t outputCapacity,const int8_t *input,int64_t count) {
    if (output == NULL || input == NULL)
        return NULL;
    if (outputCapacity <= 0)
        return NULL;
    if (!string_is_binary(input))
        return NULL;
    if (count < 0)
        return NULL;
    size_t in_len = string_length((const uint8_t*)input);
    if (in_len > (size_t)(outputCapacity - 1))
        return NULL;
    /* اگر count زوج باشد → همان کپی ساده کافی است */
    bool doInvert = (count % 2) != 0;
    if (!doInvert) {
        memcpy(output, input, in_len);
        output[in_len] = '\0';
        return output;
    }
    /* اگر count فرد باشد → عکس رشته را تولید کن */
    for (size_t i = 0; i < in_len; i++)
        output[i] = (input[i] == '1') ? '0' : '1';
    output[in_len] = '\0';
    return output;
}
bool string_is_decimal(const int8_t*thisString) {
	if (string_is_empty((uint8_t*)thisString)) {
		return false;
	}
	while (*thisString) {
		switch (char_is_decimal(*thisString)) {
		case true:
			break;
		case false:
			return false;
		}
		thisString++;
	}
	return true;
}
bool string_is_octal(const int8_t *thisString) {
	if (string_is_empty((uint8_t*)thisString)) {
		return false;
	}
	while (*thisString) {
		switch (char_is_octal(*thisString)) {
		case true:
			break;
		case false:
			return false;
		}
		thisString++;
	}
	return true;
}
bool string_is_hex(const int8_t*thisString) {
	if (string_is_empty((uint8_t*)thisString)) {
		return false;
	}
	while (*thisString) {
		switch (char_is_hex(*thisString)) {
		case true:
			break;
		case false:
			return false;
		}
		thisString++;
	}
	return true;
}
bool string_is_alphabetic(const int8_t*thisString) {
	if (string_is_empty((uint8_t*)thisString)) {
		return false;
	}
	while (*thisString) {
		switch (char_is_alpha(*thisString)) {
		case true:
			break;
		case false:
			return false;
		}
		thisString++;
	}
	return true;
}
size_t string_convert_hexstring_to_uint8array(uint8_t outputArray[], size_t  outputArrayTotalCapacity, uint8_t *inputHexString){
    if (outputArray == NULL || outputArrayTotalCapacity == 0 || inputHexString == NULL)
        return 0;
    size_t in_len = string_length(inputHexString);
    if (in_len == 0)
        return 0;

    size_t produced = 0;

    /* حالت 1: طول زوج */
    if ((in_len % 2) == 0) {
        produced = uint8array_from_asciihexarray_with_lastnibble_padding(outputArray,outputArrayTotalCapacity,inputHexString,in_len,0x0);
        return produced;
    }

    /*
     * حالت 2: طول فرد
     * مثال:  A B C → "ABC"
     *  - نیم‌بایت اول جدا → 'A'
     *  - بقیه جفت می‌شوند → "BC"
     */

    if (outputArrayTotalCapacity < 1)
        return 0;

    /* اول بقیهٔ فرضاً حتی‌شده را تبدیل می‌کنیم */
    produced = uint8array_from_asciihexarray_with_lastnibble_padding(outputArray + 1, outputArrayTotalCapacity - 1, inputHexString + 1, in_len - 1, 0x0);

    /* نیم‌بایت اول را اضافه می‌کنیم */
    uint8_t left_n  = char_hex_to_nibble('0');               /* نیم‌بایت چپ → 0 */
    uint8_t right_n = char_hex_to_nibble(inputHexString[0]); /* نیم‌بایت راست */

    byte_set_nibbles(outputArray, left_n, right_n);

    return produced + 1;
}
size_t string_convert_asciistring_to_uint8array(uint8_t outputArray[], size_t  outputArrayTotalCapacity, uint8_t *inputAsciiString) {
    if (outputArray == NULL || outputArrayTotalCapacity == 0 || inputAsciiString == NULL)
        return 0;

    memset(outputArray, 0, outputArrayTotalCapacity);

    size_t written = 0;
    size_t in_len  = string_length(inputAsciiString);

    while (written < in_len && written < outputArrayTotalCapacity) {
        outputArray[written] = inputAsciiString[written];
        written++;
    }

    return written;
}

size_t string_to_uint8array(uint8_t outputUint8Array[],size_t  outputUint8ArrayTotalCapacity,uint8_t *inputString, bool hexMode) {
    if (outputUint8Array == NULL || outputUint8ArrayTotalCapacity == 0 || inputString == NULL)
        return 0;

    /* اگر hexMode روشن باشد و ورودی رشته‌ی hex معتبر باشد */
    if (hexMode && string_is_hex((const int8_t *)(inputString))) {
        return string_convert_hexstring_to_uint8array(outputUint8Array,outputUint8ArrayTotalCapacity,inputString);
    }

    /* در غیر این صورت تبدیل ASCII عادی */
    return string_convert_asciistring_to_uint8array(outputUint8Array,outputUint8ArrayTotalCapacity,inputString);
}
size_t string_convert_hexstring_to_asciistring(uint8_t *outputAsciiString, size_t   outputAsciiStringTotalCapacity, uint8_t *inputHexString){
    if (outputAsciiString == NULL || outputAsciiStringTotalCapacity == 0)
        return 0;

    /* برای '\0' */
    size_t usable = outputAsciiStringTotalCapacity - 1;

    size_t out_len = string_convert_hexstring_to_uint8array(outputAsciiString,usable, inputHexString);

    outputAsciiString[out_len] = '\0';
    return out_len;
}

size_t string_convert_asciistring_to_hexstring(uint8_t *outputHexString,size_t   outputHexStringTotalCapacity,uint8_t *inputAsciiString){
    return uint8array_to_hexstring(outputHexString,outputHexStringTotalCapacity,inputAsciiString,string_length(inputAsciiString));
}
uint8_t* string_separate_indexes_by_character( uint8_t*output, int64_t outputCapacity, const uint8_t *input,int64_t indexToIndex, uint8_t separator){
    if (output == NULL || outputCapacity <= 1 || string_is_empty(input) || indexToIndex <= 0 || separator == '\0') {
        return output;
    }

    size_t in_len = string_length(input);
    size_t block  = (size_t)indexToIndex;

    /* فضای واقعی برای نوشتن */
    size_t usable = (size_t)outputCapacity - 1;

    size_t out_i = 0;
    size_t pos   = 0;

    /* اگر طول اولیه < block، یک بلوک کوتاه می‌شود */
    size_t firstBlock = in_len % block;
    if (firstBlock == 0)
        firstBlock = block;

    while (pos < in_len) {

        size_t chunk_len = (pos == 0 ? firstBlock : block);
        if (chunk_len > (in_len - pos))
            chunk_len = (in_len - pos);

        /* آیا جا داریم؟ */
        if (chunk_len > (usable - out_i))
            break;

        memcpy(output + out_i, input + pos, chunk_len);
        out_i += chunk_len;
        pos   += chunk_len;

        if (pos >= in_len)
            break;

        /* جا برای separator؟ */
        if (out_i >= usable)
            break;

        output[out_i++] = separator;
    }

    output[out_i] = '\0';
    return output;
}

int64_t string_index_of_string_from_index(const uint8_t *str, size_t fromIndex, const uint8_t *sub) {
    if (string_is_empty(str) || string_is_empty(sub) || fromIndex >= string_length(str)) {
        return -1;
    }

    size_t str_len = string_length(str);
    size_t sub_len = string_length(sub);

    int64_t pos = uint8array_find_subarray(str + fromIndex,str_len - fromIndex,sub,sub_len);

    if (pos < 0)
        return -1;

    return (int64_t)(fromIndex + (size_t)pos);
}

int64_t string_index_of_string(const uint8_t *str, const uint8_t *sub) {
    return string_index_of_string_from_index(str, 0, sub);
}

size_t string_splitted_counts_by_string(uint8_t *str, const uint8_t *delim){
    if (string_is_empty(str) || string_is_empty(delim))
        return 0;

    size_t delim_len = string_length(delim);
    size_t str_len   = string_length(str);

    if (str_len < delim_len)
        return 0;

    size_t count = 0;
    uint8_t *p  = str;

    while (true) {
        int64_t pos = string_index_of_string_from_index(p, 0, delim);
        if (pos < 0)
            break;

        /* جابه‌جایی p به بعد از delimiter */
        p = p + pos + delim_len;
        count++;
    }

    /* اگر بخشی باقی مانده، یک بخش دیگر حساب می‌شود */
    if (*p != '\0')
        count++;
    return count;
}

uint8_t* string_splitted_index_by_string(uint8_t *output, size_t outputCapacity,const uint8_t *input, size_t index, const uint8_t *delim) {
    if (!output || outputCapacity == 0 ||
        string_is_empty(input) || string_is_empty(delim))
        return NULL;

    size_t delim_len = string_length(delim);
    uint8_t *p = (uint8_t*)input;

    /* حرکت تا بخش مورد نظر */
    for (size_t i = 0; i < index; i++) {
        int64_t pos = string_index_of_string_from_index(p, 0, delim);
        if (pos < 0)
            return NULL;
        p = p + pos + delim_len;
    }

    /* بررسی اینکه بخش بعدی کجاست */
    int64_t pos = string_index_of_string_from_index(p, 0, delim);
    if (pos < 0) {
        /* آخرین بخش */
        return string_copy(output, outputCapacity, p);
    }

    /* بخش بین p و p+pos */
    return string_copy_range(output, outputCapacity, p, 0, (size_t)pos);
}
//uint8_t* string_substring_from_last_string(const uint8_t *str, const uint8_t *sub){
//    if (string_is_empty(str) || string_is_empty(sub))
//        return NULL;
//    int64_t pos = uint8array_find_last_subarray(str, string_length(str), sub, string_length(sub));
//    if (pos < 0)
//        return NULL;
//    return (uint8_t*)(str + pos);
//}
int64_t string_last_index_of_string_from_index(const uint8_t *str, size_t fromIndex, const uint8_t *sub) {
    if (string_is_empty(str) || string_is_empty(sub))
        return -1;
    size_t len = string_length(str);
    if (fromIndex >= len)
        return -1;
    int64_t pos = uint8array_find_last_subarray(str + fromIndex, len - fromIndex,sub, string_length(sub));
    if (pos < 0)
        return -1;
    return (int64_t)(fromIndex + pos);
}

int64_t string_last_index_of_string(const uint8_t *str, const uint8_t *sub) {
    return string_last_index_of_string_from_index(str, 0, sub);
}
uint8_t* legacy_string_substring_from_index_to_length(uint8_t *output, size_t outputCapacity, const uint8_t *input, size_t startIndex, size_t length){
    if (!output || outputCapacity == 0 || string_is_empty(input)) return NULL;
    if (startIndex >= string_length(input)) return NULL;
    return string_copy_range(output, outputCapacity, input, startIndex, length);
}
uint8_t* string_substring_from_index_to_index(uint8_t*output, size_t outputCapacity, const uint8_t *input, size_t startIndex, size_t endIndex){
    return legacy_string_substring_from_index_to_length(output, outputCapacity, input,startIndex, (endIndex >= startIndex ? (endIndex - startIndex + 1) : 0));
}
uint8_t* string_substring_from_index(uint8_t *output, size_t outputCapacity, const uint8_t *input, size_t startIndex) {
    return string_copy_range(output, outputCapacity,input, startIndex, string_length(input) - startIndex);
}
// This function acts like strchr
uint8_t* string_substring_from_first_character(const uint8_t *str, uint8_t ch){
    if (string_is_empty(str) || ch == '\0')
        return NULL;
    while (*str) {
        if (*str == ch){
        	return (uint8_t*)str;
        }
        str++;
    }
    return NULL;
}

int64_t string_index_of_character_from_index(const uint8_t *str, size_t fromIndex, uint8_t ch){
    if (string_is_empty(str) || ch == '\0')
        return -1;
    size_t len = string_length(str);
    if (fromIndex >= len)
        return -1;
    uint8_t *found = string_substring_from_first_character(str + fromIndex, ch);
    if (!found)
        return -1;
    return (int64_t)(found - str);
}

int64_t string_index_Of_character(const uint8_t *str,uint8_t ch) {
    return string_index_of_character_from_index(str, 0, ch);
}

// This function acts like strrchr
uint8_t* string_substring_from_last_character(const uint8_t *str, uint8_t ch) {
    if (string_is_empty(str) || ch == '\0')
        return NULL;

    uint8_t *last = NULL;
    while (*str) {
        if (*str == ch)
            last = (uint8_t*)str;
        str++;
    }
    return last;
}

int64_t string_last_index_of_character_from_index(const uint8_t *str, size_t fromIndex,uint8_t ch){
    if (string_is_empty(str) || ch == '\0')
        return -1;
    if (fromIndex >= string_length(str))
        return -1;
    uint8_t *found = string_substring_from_last_character(str + fromIndex, ch);
    if (!found)
        return -1;
    return (int64_t)(found - str);
}

int64_t string_last_index_of_character( const uint8_t *str, uint8_t ch) {
    return string_last_index_of_character_from_index(str, 0, ch);
}
// This function acts like strstr
uint8_t* string_substring_from_first_string(const uint8_t *thisString,const uint8_t *subString){
    if (string_is_empty(thisString) || string_is_empty(subString))
        return NULL;
    size_t this_len = string_length(thisString);
    size_t sub_len  = string_length(subString);
    if (sub_len > this_len)
        return NULL;
    int64_t pos = uint8array_find_subarray(thisString, this_len, subString, sub_len);
    if (pos < 0)
        return NULL;
    return (uint8_t*)(thisString + pos);
}
// This function acts like strقstr
uint8_t* string_substring_from_last_string(const uint8_t *thisString,const uint8_t *subString){
    if (string_is_empty(thisString) || string_is_empty(subString))
        return NULL;
    size_t str_len = string_length(thisString);
    size_t sub_len = string_length(subString);
    if (sub_len > str_len)
        return NULL;
    int64_t pos = uint8array_find_last_subarray(thisString, str_len, subString,sub_len);
    if (pos < 0)
        return NULL;
    return (uint8_t*)(thisString + pos);
}
uint8_t* string_remove_left_characters(uint8_t*output, size_t outputCapacity,const uint8_t *input, uint8_t leftChar){
    if ( output == NULL || outputCapacity == 0||string_is_empty(input))
        return output ? output : NULL;

    size_t in_len = string_length(input);

    /* باید جا برای همه ورودی + '\0' داشته باشیم */
    if (outputCapacity <= in_len)
        return output;

    memset(output, 0, outputCapacity);

    /* پیدا کردن اولین کاراکتر غیر leftChar */
    size_t i = 0;
    while (i < in_len && input[i] == leftChar)
        i++;

    /* اگر چیزی باقی ماند */
    if (i < in_len) {
        size_t remain = in_len - i;

        /* جلوگیری از Overflow خروجی */
        if (remain >= outputCapacity)
            remain = outputCapacity - 1;

        memcpy(output, input + i, remain);
        output[remain] = '\0';
    } else {
        /* کل رشته فقط شامل leftChar بود → رشته‌ی خروجی خالی می‌شود */
        output[0] = '\0';
    }

    return output;
}
uint8_t* string_remove_right_characters(uint8_t*output, size_t outputCapacity, const uint8_t *input, uint8_t rightChar) {
    if (string_is_empty(input) || output == NULL || outputCapacity == 0)
        return output ? output : NULL;

    size_t in_len = string_length(input);

    /* جا برای کل رشته + '\0' لازم است */
    if (outputCapacity <= in_len)
        in_len = outputCapacity - 1;

    memcpy(output, input, in_len);
    output[in_len] = '\0';

    /* Trim Right */
    size_t end = in_len;
    while (end > 0 && output[end - 1] == rightChar)
        end--;

    output[end] = '\0';
    return output;
}
uint8_t* string_remove_characters(uint8_t *output, size_t outputCapacity, const uint8_t *input, uint8_t removableChar){
    if (string_is_empty(input) || output == NULL || outputCapacity == 0)
        return output ? output : NULL;

    size_t in_len = string_length(input);
    size_t out_i = 0;

    for (size_t i = 0; i < in_len; i++) {

        if (input[i] == removableChar)
            continue;

        if (out_i + 1 >= outputCapacity)
            break; /* ظرفیت تمام شد */

        output[out_i++] = input[i];
    }

    output[out_i] = '\0';
    return output;
}
uint8_t* string_remove_nondigits( uint8_t *output, size_t   outputCapacity, const uint8_t *input){
    if (!output || outputCapacity == 0 || string_is_empty(input))
        return output ? output : NULL;

    size_t in_len = string_length(input);

    /* تضمین ظرفیت */
    if (outputCapacity <= 1) {
        output[0] = '\0';
        return output;
    }

    size_t out_i = 0;

    for (size_t i = 0; i < in_len; i++) {
        if (isdigit(input[i])) {
            if (out_i + 1 >= outputCapacity)
                break; /* گنجایش تمام شد */
            output[out_i++] = input[i];
        }
    }

    output[out_i] = '\0';
    return output;
}
uint8_t* string_remove_digits(uint8_t *output, size_t   outputCapacity, const uint8_t *input){
    if (!output || outputCapacity == 0 || string_is_empty(input))
        return output ? output : NULL;

    size_t in_len = string_length(input);

    if (outputCapacity <= 1) {
        output[0] = '\0';
        return output;
    }

    size_t out_i = 0;

    for (size_t i = 0; i < in_len; i++) {
        if (!isdigit(input[i])) {
            if (out_i + 1 >= outputCapacity)
                break;
            output[out_i++] = input[i];
        }
    }

    output[out_i] = '\0';
    return output;
}
uint8_t* string_remove_substring( uint8_t *output, size_t outputCapacity, const uint8_t *input, const uint8_t *sub){
    if (!output || outputCapacity == 0 || string_is_empty(input))
        return output ? output : NULL;

    size_t in_len  = string_length(input);
    size_t sub_len = string_length(sub);

    /* حذف substring خالی → هیچ کاری نکن */
    if (sub_len == 0) {
        string_copy(output, outputCapacity, input);
        return output;
    }

    if (outputCapacity <= 1) {
        output[0] = '\0';
        return output;
    }

    size_t out_i = 0;           /* index در خروجی */
    size_t pos   = 0;           /* index در ورودی */

    while (pos < in_len) {

        /* پیدا کردن substring از pos */
        int64_t found = uint8array_find_subarray(
                            input + pos,
                            in_len - pos,
                            sub,
                            sub_len);

        if (found < 0) {
            /* بقیهٔ رشته را کپی کن */
            while (pos < in_len && out_i + 1 < outputCapacity) {
                output[out_i++] = input[pos++];
            }
            break;
        }

        /* بخش قبل از substring را کپی می‌کنیم */
        size_t block_len = (size_t)found;
        size_t k = 0;

        while (k < block_len && out_i + 1 < outputCapacity) {
            output[out_i++] = input[pos + k];
            k++;
        }

        /* پرش از substring */
        pos += block_len + sub_len;
    }

    output[out_i] = '\0';
    return output;
}

uint8_t* string_pad_string_with_count(uint8_t *output, size_t outputCapacity, const uint8_t *input,const uint8_t *pad, size_t padCount, bool padLeft){
    if (!output || outputCapacity == 0 ||
        string_is_empty(input) || string_is_empty(pad))
        return output ? output : NULL;

    size_t input_len = string_length(input);
    size_t pad_len   = string_length(pad);

    /* ظرفیت usable */
    if (outputCapacity <= 1) {
        output[0] = '\0';
        return output;
    }

    size_t usable = outputCapacity - 1;
    size_t out_i  = 0;

    memset(output, 0, outputCapacity);

    /* padLeft؟ اول pad را بچسبان */
    if (padLeft) {
        for (size_t i = 0; i < padCount; i++) {
            if (out_i + pad_len > usable)
                break;
            memcpy(output + out_i, pad, pad_len);
            out_i += pad_len;
        }

        /* حالا input */
        size_t copy_len = input_len;
        if (out_i + copy_len > usable)
            copy_len = usable - out_i;

        memcpy(output + out_i, input, copy_len);
        out_i += copy_len;
    }

    /* padRight */
    else {
        /* اول input */
        size_t copy_len = input_len;
        if (copy_len > usable)
            copy_len = usable;

        memcpy(output + out_i, input, copy_len);
        out_i += copy_len;

        /* حالا pad */
        for (size_t i = 0; i < padCount; i++) {
            if (out_i + pad_len > usable)
                break;
            memcpy(output + out_i, pad, pad_len);
            out_i += pad_len;
        }
    }

    output[out_i] = '\0';
    return output;
}

uint8_t* string_pad_string_to_left(uint8_t *output,size_t capacity,const uint8_t *input, const uint8_t *pad) {
    return string_pad_string_with_count(output, capacity, input, pad, 1, true);
}
uint8_t* string_pad_string_to_right(uint8_t *output, size_t   capacity,const uint8_t *input,const uint8_t *pad) {
    return string_pad_string_with_count(output, capacity, input, pad, 1, false);
}
uint8_t* string_pad_string(uint8_t *output,size_t   capacity,const uint8_t *input,const uint8_t *padLeft,const uint8_t *padRight){
    if (!output || capacity == 0 || string_is_empty(input))
        return output;

    /* ابتدا left pad روی یک buffer موقت کوچک تولید می‌کنیم */
    size_t temp_cap = capacity;
    uint8_t *temp = memory_new(uint8_t, temp_cap);//malloc(temp_cap);
    if (!temp)
        return output;

    string_pad_string_to_left(temp, temp_cap, input, padLeft);

    /* سپس بر اساس temp به راست pad می‌کنیم */
    string_pad_string_to_right(output, capacity, temp, padRight);

    memory_delete(temp);//free(temp);
    return output;
}
uint8_t* string_pad_character_with_count(uint8_t *output, size_t capacity, const uint8_t *input, uint8_t  padChar, size_t   padCount, bool padLeft){
    return string_pad_string_with_count(output, capacity, input, (uint8_t[]){ padChar, '\0' }, padCount, padLeft);
}

uint8_t* string_pad_character_to_left( uint8_t *output, size_t   capacity, const uint8_t *input, uint8_t  padChar){
    return string_pad_character_with_count(output, capacity, input, padChar, 1, true);
}

uint8_t* string_pad_character_to_right(uint8_t *output, size_t capacity, const uint8_t *input, uint8_t padChar){
    return string_pad_character_with_count(output, capacity, input, padChar, 1, false);
}
uint8_t* string_pad_character( uint8_t *output,size_t capacity,const uint8_t *input, uint8_t  leftChar, uint8_t  rightChar){
    return string_pad_string(output, capacity, input, (uint8_t[]){ leftChar,  '\0' }, (uint8_t[]){ rightChar,  '\0' });
}



uint8_t* string_trim_from_left_with_string( const uint8_t *input, const uint8_t *trimStr) {
    if (string_is_empty(input) || string_is_empty(trimStr))
        return (uint8_t*)input;

    size_t trim_len = string_length(trimStr);
    size_t pos = 0;

    while (strncmp((const char*)(input + pos), (const char*)trimStr, trim_len) == 0) {
        pos += trim_len;
    }

    return (uint8_t*)(input + pos);
}
uint8_t* string_trim_from_right_with_string(uint8_t *output,size_t   outputCapacity,const uint8_t *input, const uint8_t *trimStr){
    if (!output || outputCapacity == 0 || string_is_empty(input))
        return output ? output : NULL;

    memset(output, 0, outputCapacity);

    size_t in_len  = string_length(input);
    size_t trim_len = string_length(trimStr);

    if (trim_len == 0) {
        string_copy(output, outputCapacity, input);
        return output;
    }

    /* نقطهٔ شروع بررسی از انتهای رشته */
    size_t end = in_len;

    while (end >= trim_len && strncmp((const char*)(input + end - trim_len), (const char*)trimStr,trim_len) == 0) {
        end -= trim_len;
    }

    /* اکنون end محل اتمام واقعی رشتهٔ trim‌شده است */
    string_copy_range(output, outputCapacity, input, 0, end);
    return output;
}
uint8_t* string_trim_from_left_and_right_with_string(uint8_t *output,size_t   capacity, const uint8_t *input, const uint8_t *trimLeft, const uint8_t *trimRight){
    const uint8_t *leftTrimmed = string_trim_from_left_with_string(input, trimLeft);
    return string_trim_from_right_with_string(output, capacity, leftTrimmed, trimRight);
}
uint8_t* string_trim_from_left_with_character(const uint8_t *input,uint8_t trimChar){
    return string_trim_from_left_with_string(input, (uint8_t[]){ trimChar, '\0' });
}
uint8_t* string_trim_from_right_with_character(uint8_t *output,size_t   capacity,const uint8_t *input, uint8_t trimChar){
    return string_trim_from_right_with_string(output, capacity, input, (uint8_t[]){ trimChar, '\0' });
}
uint8_t* string_trim_from_left_and_right_with_character(uint8_t *output,size_t   capacity,const uint8_t *input,uint8_t leftChar, uint8_t rightChar) {
    return string_trim_from_right_with_character(output, capacity,string_trim_from_left_with_character(input, leftChar),rightChar);
}
uint8_t* string_trim(uint8_t *output,size_t   capacity, const uint8_t *input) {
    return string_trim_from_left_and_right_with_string(output, capacity, input, (uint8_t*)" ", (uint8_t*)" ");
}
// Generic formatter
uint8_t* string_append_formatted(uint8_t *output,size_t   capacity,const uint8_t *format, ...){
    if (!output || capacity == 0 || string_is_empty(format))
        return output ? output : NULL;
    size_t current_len = string_length(output);
    /* اگر حتی یک بایت هم جا نداریم → خروجی همان output است */
    if (current_len >= capacity - 1)
        return output;
    size_t available = capacity - current_len;
    va_list args;
    va_start(args, format);
    int written = vsnprintf((char*)(output + current_len),available,(const char*)format, args);
    va_end(args);

    /* vsnprintf همیشه '\0' می‌گذارد، اما ممکن است بُرش داده شده باشد */
    if (written < 0 || (size_t)written >= available) {
        output[capacity - 1] = '\0';
    }

    return output;
}
// Wrappers for different types
uint8_t* string_append_string( uint8_t *output, size_t capacity, const uint8_t *format, const uint8_t *input){
    if (string_is_empty(input))
        return output;
    return string_append_formatted(output, capacity, format, input);
}
uint8_t* string_append_bool( uint8_t *output, size_t   capacity, const uint8_t *format, bool value){
    return string_append_formatted( output,capacity,format, bool_to_string(value));
}

uint8_t* string_append_int8( uint8_t *output, size_t   capacity,const uint8_t *format,int8_t value){
    return string_append_formatted(output, capacity, format, value);
}

uint8_t* string_append_int16(uint8_t *output, size_t   capacity,const uint8_t *format, int16_t value){
    return string_append_formatted(output, capacity, format, value);
}

uint8_t* string_append_int32(uint8_t *output, size_t   capacity, const uint8_t *format, int32_t value){
    return string_append_formatted(output, capacity, format, value);
}

uint8_t* string_append_int64(uint8_t *output,size_t   capacity, const uint8_t *format, int64_t value){
    return string_append_formatted(output, capacity, format, value);
}

uint8_t* string_append_float(uint8_t *output,size_t   capacity, const uint8_t *format, float value){
    return string_append_formatted(output, capacity, format, value);
}

uint8_t* string_append_double( uint8_t *output, size_t   capacity, const uint8_t *format, double value){
    return string_append_formatted(output, capacity, format, value);
}


static inline void byte_to_hex(uint8_t byte, uint8_t *out){
    static const char hex[] = "0123456789ABCDEF";
    out[0] = hex[(byte >> 4) & 0x0F];
    out[1] = hex[(byte     ) & 0x0F];
}
uint8_t* string_append_hexarray_compact(uint8_t *output,size_t capacity, const uint8_t hexarray[], size_t hexarray_length){
	size_t i;
    for (i = 0; i < hexarray_length; i++) {
        uint8_t buf[2+1] = {0};
        byte_to_hex(hexarray[i], buf);
        string_append_formatted(output, capacity, (const uint8_t *)("%s"), buf);
    }
    return output;
}
uint8_t* string_append_hexarray_spaced(uint8_t *output, size_t capacity, const uint8_t hexarray[], size_t hexarray_length){
	size_t i;
    for (i = 0; i < hexarray_length; i++) {
        uint8_t buf[3+1] = {0};
        byte_to_hex(hexarray[i], buf);
        if (i > 0){
        	string_append_formatted(output, capacity, " ");
        }
        string_append_formatted(output, capacity, (const uint8_t *)("%s"), buf);
    }
    return output;
}
uint8_t* string_append_hexarray_prefixed( uint8_t *output, size_t capacity, const uint8_t hexarray[], size_t hexarray_length){
	size_t i;
    for (i = 0; i < hexarray_length; i++) {
        uint8_t buf[2+1] = {0};
        byte_to_hex(hexarray[i], buf);
        if (i > 0){
        	string_append_formatted(output, capacity, ",");
        }
        string_append_formatted(output, capacity, (const uint8_t *)("0x%s"), buf);
    }
    return output;
}
static inline void byte_to_binary(uint8_t byte, uint8_t *out) {
	int i;
    for (i = 7; i >= 0; i--) {
        out[7 - i] = (byte & (1 << i)) ? '1' : '0';
    }
    out[8] = '\0';
}

uint8_t* string_append_binary(uint8_t *output,size_t capacity, const uint8_t data[], size_t length) {
    uint8_t tmp[8 + 1];
    size_t i;
    for ( i = 0; i < length; i++) {
        byte_to_binary(data[i], tmp);
        string_append_formatted(output, capacity, (const uint8_t *)("%s"), tmp);
    }
    return output;
}
uint8_t* string_append_binary_grouped(uint8_t *output,size_t capacity, const uint8_t data[], size_t length) {
    uint8_t tmp[8 + 1] = {0};
    size_t i;
    for (i = 0; i < length; i++) {
        byte_to_binary(data[i], tmp);
        if (i > 0)
            string_append_formatted(output, capacity, (const uint8_t *)(" "));
        string_append_formatted(output, capacity, (const uint8_t *)("%s"), tmp);
    }
    return output;
}
uint8_t* string_append_uint8array_csv(uint8_t *output,size_t   capacity,const uint8_t data[],size_t length) {
	size_t i;
    for (i = 0; i < length; i++) {
        if (i > 0)
            string_append_formatted(output, capacity, (const uint8_t *)(","));
        string_append_formatted(output, capacity, (const uint8_t *)("%u"), data[i]);
    }
    return output;
}
uint8_t* string_append_uint8array_brackets(uint8_t *output,size_t   capacity, const uint8_t data[], size_t length) {
    string_append_formatted(output, capacity, (const uint8_t *)("["));
    size_t i;
    for ( i = 0; i < length; i++) {
        if (i > 0)
            string_append_formatted(output, capacity, (const uint8_t *)(", "));
        string_append_formatted(output, capacity, (const uint8_t *)("%u"), data[i]);
    }

    string_append_formatted(output, capacity, (const uint8_t *)("]"));
    return output;
}
uint8_t* string_append_smart(uint8_t *output,size_t capacity,const uint8_t *ellipsis,const uint8_t *fmt, ...){
    if (!output || capacity == 0)
        return output;

    size_t len = string_length(output);

    if (len >= capacity - 1)
        return output;

    size_t available = capacity - len;

    uint8_t buffer[1024];
    va_list args;
    va_start(args, fmt);
    int w = vsnprintf((char*)buffer, sizeof(buffer), (const char*)fmt, args);
    va_end(args);

    if (w < 0)
        return output;

    /* اگر جا داریم، کامل می‌نویسیم */
    if ((size_t)w < available) {
        string_append_formatted(output, capacity, (const uint8_t *)("%s"), buffer);
        return output;
    }

    /* جا نداریم → از ellipsis استفاده کن */
    size_t ell_len = string_length(ellipsis);
    if (available <= ell_len + 1)
        return output; /* حتی جا برای ellipsis هم نیست */

    size_t copy_len = available - ell_len - 1;
    size_t i;
    for ( i = 0; i < copy_len; i++)
        output[len + i] = buffer[i];

    memcpy(output + len + copy_len, ellipsis, ell_len);
    output[len + copy_len + ell_len] = '\0';

    return output;
}

uint8_t* string_append_json_escaped(uint8_t *out,size_t capacity,const uint8_t *input){
	while (*input) {
        uint8_t c = *input++;

        switch (c) {
        case '\"': string_append_formatted(out, capacity, (const uint8_t *)("\\\"")); break;
        case '\\': string_append_formatted(out, capacity, (const uint8_t *)("\\\\")); break;
        case '\n': string_append_formatted(out, capacity, (const uint8_t *)("\\n")); break;
        case '\t': string_append_formatted(out, capacity, (const uint8_t *)("\\t")); break;
        case '\r': string_append_formatted(out, capacity, (const uint8_t *)("\\r")); break;
        default:
            string_append_formatted(out, capacity, (const uint8_t *)("%c"), c);
        }
    }

    return out;
}
uint8_t* string_append_wrap(uint8_t *output, size_t capacity, const uint8_t *prefix, const uint8_t *value, const uint8_t *suffix){
    string_append_formatted(output, capacity, (const uint8_t *)("%s"), prefix);
    string_append_formatted(output, capacity, (const uint8_t *)("%s"), value);
    string_append_formatted(output, capacity, (const uint8_t *)("%s"), suffix);
    return output;
}





//=======================================================================================================================================

uint8_t* string_extract_filename_with_extension(uint8_t *inputPath) {
	uint8_t *fileNameWithExtension = NULL;
	if (string_is_empty(inputPath)) {
		return fileNameWithExtension;
	}

	fileNameWithExtension = string_substring_from_last_character(inputPath,
			'\\');  // for Windows paths
	if (!fileNameWithExtension) {
		fileNameWithExtension = string_substring_from_last_character(inputPath,
				'/');  // handle Unix-style paths too
	}
	fileNameWithExtension =
			(fileNameWithExtension) ? (fileNameWithExtension + 1) : (inputPath);
	return fileNameWithExtension;
}
uint8_t* string_extract_filename_without_extension(uint8_t *outputString,
		size_t outputStringTotalCapacity, uint8_t *inputPath) {
	if (!array_is_valid(outputString, outputStringTotalCapacity)
			|| string_is_empty(inputPath)) {
		return outputString ? outputString : NULL;
	}
	memset(outputString, 0, outputStringTotalCapacity);
	uint8_t *fileNameWithExtension = string_extract_filename_with_extension(
			inputPath);
	const uint8_t *dot = string_substring_from_last_character(
			fileNameWithExtension, '.');
	size_t length =
			dot ? (size_t) (dot - fileNameWithExtension) : strlen(
							(char*) fileNameWithExtension);
	strncpy((char*) outputString, (char*) fileNameWithExtension, length);
	return outputString;
}

bool cstr_is_numeric(const uint8_t *__this__) {
	size_t len = string_length(__this__);
    for (size_t i = 0; i < len; i++) {
    	if (!byte_is_decimal_char(__this__[i])) {
    		return false;
    	}
    }
    return true;
}
bool cstr_is_alphanumeric(const uint8_t *__this__){
	size_t len = string_length(__this__);
    for(size_t i = 0; i < len; i++) {
        char c = __this__[i];

        if(!(byte_is_decimal_char(c)
        		|| byte_is_lowercase_alphabetic(c)
				|| byte_is_uppercase_alphabetic(c)
				))
            return false;
    }
    return true;
}

































uint8_t* string_getMaximum(uint8_t *string1, uint8_t *string2) {
	return ((strcmp(string1, string2) > 0) ? (string1) : (string2));
}
uint8_t* string_getMinimum(uint8_t *string1, uint8_t *string2) {
	return ((strcmp(string1, string2) < 0) ? (string1) : (string2));
}


uint8_t* string_extractFileNameWithExtension(uint8_t *inputPath) {
	uint8_t *fileNameWithExtension = NULL;
	if (string_is_empty(inputPath)) {
		return fileNameWithExtension;
	}
	fileNameWithExtension = string_substring_from_last_character(inputPath,
			'\\');									// for Windows paths
	if (!fileNameWithExtension) {
		fileNameWithExtension = string_substring_from_last_character(inputPath,
				'/'); // handle Unix-style paths too
	}
	fileNameWithExtension =
			(fileNameWithExtension) ? (fileNameWithExtension + 1) : (inputPath);
	return fileNameWithExtension;
}
uint8_t* string_extractFileNameWithoutExtension(uint8_t *outputString,
		size_t outputStringTotalCapacity, uint8_t *inputPath) {
//	if (ARRAY_IS_NOT_VALID(outputString, outputStringTotalCapacity)
//			|| string_is_empty(inputPath)) {
//		return outputString ? outputString : NULL;
//	}
	memset(outputString, 0, outputStringTotalCapacity);
	uint8_t *fileNameWithExtension = string_extractFileNameWithExtension(
			inputPath);
	const uint8_t *dot = string_substring_from_last_character(
			fileNameWithExtension, '.');
	size_t length =
			dot ? (size_t) (dot - fileNameWithExtension) : strlen(
							(char*) fileNameWithExtension);
	//strncpy((char*)outputString,(char*) fileNameWithExtension, length);
	string_copy_range(outputString, outputStringTotalCapacity,
			fileNameWithExtension, 0, length);
	return outputString;
}




uint8_t* string_formatStringForTitleValue(uint8_t *outputString,
		size_t outputStringTotalCapacity, uint8_t *titleString,
		uint8_t *middleString, uint8_t *valueString) {
	if (!outputString || ((int64_t) outputStringTotalCapacity <= 0)
			|| string_is_empty(titleString) || string_is_empty(middleString)
			|| string_is_empty(valueString)) {
		return outputString ? outputString : NULL;
	}
	size_t titleStringLength = string_length(titleString);
	size_t valueStringLength = string_length(valueString);

	size_t middleStringLength = string_length(middleString);

	strcpy(outputString, titleString);
	while (titleStringLength + valueStringLength + middleStringLength
			< outputStringTotalCapacity) {
		strcat(outputString, middleString);
		titleStringLength += middleStringLength;
	}
	strcat(outputString, valueString);
	return outputString;
}

bool string_isNationalCode(const uint8_t *__this__) {
	size_t length = string_length(__this__);
	if (length != 10) {
		return false;
	}
	uint8_t buffer[] = "0000000000";
	int32_t i;
	int32_t reminder;
	int32_t sum = 0;

	memcpy(buffer + 10 - length, __this__, length);
	reminder = (buffer[9] - '0');

	for (i = 0; i < 9; i++) {
		sum += (buffer[i] - '0') * (10 - i);
	}

	sum = (sum % 11);

	if ((sum < 2) && (sum == reminder)) {
		return true;
	}
	return ((sum + reminder) == (11));
}
uint64_t string_convertHexStringToUint64(const uint8_t *const thisString) {
	if (string_is_empty(thisString) || !string_is_hex(thisString)) {
		return 0xffffffffffffffff;
	}
	uint64_t output = 0;
	uint8_t *p = (uint8_t*) thisString;

	while (*p != '\0') {
		if ('0' <= *p && *p <= '9') {
			output *= 16;
			output += ((*p + 0) - '0');
		} else if ('a' <= *p && *p <= 'f') {
			output *= 16;
			output += ((*p + 10) - 'a');
		} else if ('A' <= *p && *p <= 'F') {
			output *= 16;
			output += ((*p + 10) - 'A');
		} else {
			break;
		}
		p++;
	}
	return output;
}
//========================================================================================================================================
uint8_t*string_of_array(uint8_t*output, size_t output_total_capacity, bool hexformat_status, uint8_t*title, uint8_t*type, void *input_array, size_t input_array_length) {
#define ____debug____ //{ fprintf(stdout, "%ld, %s\n", __LINE__, output); }

	if (!array_is_valid(output, output_total_capacity) || string_is_empty(title) || !array_is_valid(input_array, input_array_length)) {
		return output ? output : NULL;
	}
	//----------------------------------------------------------
	memset(output, 0, output_total_capacity);
	//----------------------------------------------------------
	size_t element_size = primitive_type_get_size(type);
	if (element_size == 0) {
		return output;
	}

	//fprintf(stdout, "element_size: %zd\n", element_size);
	//----------------------------------------------------------
	uint8_t* format_string = (hexformat_status) ?
			primitive_type_get_hex_format_string(type)
			:
			primitive_type_get_dec_format_string(type);
//	fprintf(stdout, "format_string: %s\n", format_string);
	//----------------------------------------------------------
   	string_append_string(output, output_total_capacity, "%s", title);
   	//____debug____
    string_append_int64(output, output_total_capacity, (const uint8_t *)("[%zu] = {"), input_array_length);
   	//____debug____
    //----------------------------------------------------------
    const uint8_t *p = (const uint8_t *)input_array;
    //----------------------------------------------------------
    for (size_t i = 0; i < input_array_length; ++i) {
    	//-----------------------------------------------------------------------------------------------------
    	if (primitive_type_is_bool(type)) {
    		string_append_bool(output, output_total_capacity, "%s", (*(bool*)p));
//    		____debug____
    	} else if (primitive_type_is_int8(type)) {
    		string_append_int8(output, output_total_capacity, format_string, (*(int8_t*)p));
//    		____debug____
    	} else if (primitive_type_is_uint8(type)) {
    		string_append_int8(output, output_total_capacity, format_string, (*(uint8_t*)p));
//    		____debug____
    	} else if (primitive_type_is_int16(type)) {
    		string_append_int16(output, output_total_capacity, format_string, (*(int16_t*)p));
//    		____debug____
    	} else if (primitive_type_is_uint16(type)) {
    		string_append_int16(output, output_total_capacity, format_string, (*(uint16_t*)p));
//    		____debug____
    	} else if (primitive_type_is_int32(type)) {
    		string_append_int32(output, output_total_capacity, format_string, (*(int32_t*)p));
//    		____debug____
    	} else if (primitive_type_is_uint32(type)) {
    		string_append_int32(output, output_total_capacity, format_string, (*(uint32_t*)p));
//    		____debug____
    	} else if (primitive_type_is_long(type)) {
    		string_append_int32(output, output_total_capacity, format_string, (*(long*)p));
//    		____debug____
    	} else if (primitive_type_is_ulong(type)) {
    		string_append_int32(output, output_total_capacity, format_string, (*(unsigned long*)p));
//    		____debug____
    	} else if (primitive_type_is_int64(type)) {
    		string_append_int64(output, output_total_capacity, format_string, (*(int64_t*)p));
//    		____debug____
    	} else if (primitive_type_is_uint64(type)) {
    		string_append_int64(output, output_total_capacity, format_string, (*(uint64_t*)p));
//    		____debug____
    	} else if (primitive_type_is_float(type)) {
    		string_append_float(output, output_total_capacity, format_string, (*(float*)p));
//    		____debug____
    	} else if (primitive_type_is_double(type)) {
    		string_append_double(output, output_total_capacity, format_string, (*(double*)p));
//    		____debug____
    	} else if (primitive_type_is_longdouble(type)) {
    		string_append_double(output, output_total_capacity, format_string, (*(long double*)p));
//    		____debug____
    	} else if (primitive_type_is_size_t(type)) {
    		string_append_int64(output, output_total_capacity, format_string, (*(size_t*)p));
//    		____debug____
    	}
    	//-----------------------------------------------------------------------------------------------------
        p += element_size;
        //-----------------------------------------------------------------------------------------------------
        if (i < input_array_length - 1){
        	string_append_string(output, output_total_capacity, "%s", ", ");
        }
        //-----------------------------------------------------------------------------------------------------
    }
    string_append_string(output, output_total_capacity, (const uint8_t *)("%s"), (const uint8_t *)("};\n"));
//    ____debug____
    return output;
}



