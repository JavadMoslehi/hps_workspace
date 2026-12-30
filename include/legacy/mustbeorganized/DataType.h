#ifndef _DATA_TYPE_H
#define _DATA_TYPE_H
//=================================================================================================
#include <stdio.h>


#include "utils/uint8array.h"
//#include "StringLib.h"
//#include "Exception.h"
//=================================================================================================



//====================================================================================================================
#define DATA_TYPE_SIZE_OF_BITS(input) ((int)(sizeof(input) * 8))
#define DATA_TYPE_GET_VALID_BIT_NUMBER(input, bitNumber) ((int)(bitNumber % DATA_TYPE_SIZE_OF_BITS(input)))
#define DATA_TYPE_GET_BIT_VALUE(input, bitNumber) ((int)((input >> DATA_TYPE_GET_VALID_BIT_NUMBER(input, bitNumber)) & 1ULL))
//#define	DATA_TYPE_GET_BIT_VALUE(input, bitNumber)			((int)(1ULL & (input >> (DATA_TYPE_GET_VALID_BIT_NUMBER(input, bitNumber)))))
#define DATA_TYPE_SET_BIT_VALUE_TO_1(input, bitNumber) (input |= (1ULL << DATA_TYPE_GET_VALID_BIT_NUMBER(input, bitNumber)))
#define DATA_TYPE_SET_BIT_VALUE_TO_0(input, bitNumber) (input &= (~(1ULL << DATA_TYPE_GET_VALID_BIT_NUMBER(input, bitNumber))))
#define DATA_TYPE_REVERSE_BIT_VALUE(input, bitNumber) (input ^= (1ULL << DATA_TYPE_GET_VALID_BIT_NUMBER(input, bitNumber)))
//====================================================================================================================

//====================================================================================================================
#define STATIC_CAST(type)	(type)
//====================================================================================================================
void demo_macro_DATA_TYPE_GET_BIT_VALUE();
void demo_DATA_TYPE_SET_BIT_VALUE_TO_0();
void demo_DATA_TYPE_SET_BIT_VALUE_TO_1();
void demo_DATA_TYPE_REVERSE_BIT_VALUE();
//====================================================================================================================
int charArray_convertToHexString(char *outputHexString, char inputArray[], int inputArrayLength);
int unsignedCharArray_convertToHexString(unsigned char *outputHexString, unsigned char inputArray[], int inputArrayLength);
int unsignedCharArray_convertToCharacterString(unsigned char *outputCharString, unsigned char inputArray[], int inputArrayLength);
int charArray_convertToCharacterString(char *outputCharString, char inputArray[], int inputArrayLength);
void demo_unsignedCharArray_convertToString(unsigned char inputArray[], int inputArrayLength);
void demo_unsignedCharArray_convertToHexString();

//====================================================================================================================
char char_convertToHexString(char *outputHexString, char inputCharacter);
char unsignedChar_convertToHexString(unsigned char *outputHexString, unsigned char inputCharacter);
char char_convertToDecimalString(char *outputDecimalString, char inputCharacter);
char unsignedChar_convertToDecimalString(unsigned char *outputDecimalString, unsigned char inputCharacter);
char char_convertToOctalString(char *outputOctalString, char inputCharacter);
char unsignedChar_convertToOctalString(unsigned char *outputOctalString, unsigned char inputCharacter);
char char_convertToCharacterString(char *outputCharacterString, char inputCharacter);
char unsignedChar_convertToCharacterString(unsigned char *outputCharacterString, unsigned char inputCharacter);
void demo_char_convertToString(char input);
void demo_unsignedChar_convertToString(unsigned char input);
//====================================================================================================================
char short_convertToHexString(char *outputHexString, short inputShort);
char unsignedShort_convertToHexString(unsigned char *outputHexString, unsigned short inputShort);
char short_convertToDecimalString(char *outputDecimalString, short inputShort);
char unsignedShort_convertToDecimalString(unsigned char *outputDecimalString, unsigned short inputShort);
char short_convertToOctalString(char *outputOctalString, short inputShort);
void demo_short_convertToString(short input);
char unsignedShort_convertToOctalString(unsigned char *outputOctalString, unsigned short inputShort);
void demo_unsignedShort_convertToString(unsigned short input);
//============================================================================================
char int_convertToHexString(char *outputHexString, int inputInteger);
char unsignedInt_convertToHexString(unsigned char *outputHexString, unsigned int inputInteger);
char int_convertToDecimalString(char *outputDecimalString, int inputInteger);
char unsignedInt_convertToDecimalString(unsigned char *outputDecimalString, unsigned int inputInteger);
char int_convertToOctalString(char *outputOctalString, int inputInteger);
void demo_int_convertToString(int inputVariable);
char unsignedInt_convertToOctalString(unsigned char *outputOctalString, unsigned int inputInteger);
void demo_unsignedInt_convertToString(unsigned int inputVariable);
//=====================================================================================================
char long_convertToHexString(char *outputHexString, long inputLong);
char unsignedLong_convertToHexString(unsigned char *outputHexString, unsigned long inputLong);
char long_convertToDecimalString(char *outputDecimalString, long inputLong);
char unsignedLong_convertToDecimalString(unsigned char *outputDecimalString, unsigned long inputLong);
char long_convertToOctalString(char *outputOctalString, int inputLong);
char unsignedLong_convertToOctalString(unsigned char *outputOctalString, unsigned int inputUnsignedLong);
void test_long_convertToString(long input);
void test_unsignedLong_convertToString(long input);
//=====================================================================================================
char longLong_convertToHexString(char *outputHexString, long long inputLongLong);
char unsignedLongLong_convertToHexString(unsigned char *outputHexString, unsigned long long inputLongLong);
char longLong_convertToDecimalString(char *outputDecimalString, long long inputLongLong);
char unsignedLongLong_convertToDecimalString(unsigned char *outputDecimalString, unsigned long long inputLongLong);
char longLong_convertToOctalString(char *outputOctalString, long long inputLongLong);
char unsignedLongLong_convertToOctalString(unsigned char *outputOctalString, unsigned long long inputUnsignedLongLong);
void test_longLong_convertToString(long long input);
void test_unsignedLongLong_convertToString(long long input);
//=====================================================================================================
char float_convertToScientificString(char *outputHexString, float inputFloat);
char float_convertToDecimalString(char *outputDecimalString, float inputFloat);
char float_convertToHexString(char *outputDecimalString, float inputFloat);
void test_float_convertToString(float input);
//=====================================================================================================
char double_convertToScientificString(char *outputScientificString, double inputDouble);
char double_convertToDecimalString(char *outputDecimalString, double inputDouble);
char double_convertToHexString(char *outputHexString, double inputDouble);
void test_double_convertToString(double input);
//=====================================================================================================
char longDouble_convertToScientificString(char *outputHexString, long double inputLongDouble);
char longDouble_convertToDecimalString(char *outputDecimalString, long double inputLongDouble);
char longDouble_convertToHexString(char *outputDecimalString, long double inputLongDouble);
void test_longDouble_convertToString(long double input);
//====================================================================================================================
int unsignedChar_getValidBitNumber(unsigned char *input, int bitNumber);
int unsignedShort_getValidBitNumber(unsigned short *input, int bitNumber);
int unsignedInt_getValidBitNumber(unsigned int *input, int bitNumber);
int unsignedLong_getValidBitNumber(unsigned long *input, int bitNumber);
int unsignedLongLong_getValidBitNumber(unsigned long long *input, int bitNumber);
void demo_bit_getValidBitNumberOfDataType();
//====================================================================================================================
int unsignedChar_getBitValue(unsigned char *input, int bitNumber);
int unsignedShort_getBitValue(unsigned short *input, int bitNumber);
int unsignedInt_getBitValue(unsigned int *input, int bitNumber);
int unsignedLong_getBitValue(unsigned long *input, int bitNumber);
int unsignedLongLong_getBitValue(unsigned long long *input, int bitNumber);

int unsignedChar_setBitValueTo1(unsigned char *input, int bitNumber);
int unsignedShort_setBitValueTo1(unsigned short *input, int bitNumber);
int unsignedInt_setBitValueTo1(unsigned int *input, int bitNumber);
int unsignedLong_setBitValueTo1(unsigned long *input, int bitNumber);
int unsignedLongLong_setBitValueTo1(unsigned long long *input, int bitNumber);

int unsignedChar_setBitValueTo0(unsigned char *input, int bitNumber);
int unsignedShort_setBitValueTo0(unsigned short *input, int bitNumber);
int unsignedInt_setBitValueTo0(unsigned int *input, int bitNumber);
int unsignedLong_setBitValueTo0(unsigned long *input, int bitNumber);
int unsignedLongLong_setBitValueTo0(unsigned long long *input, int bitNumber);

int unsignedChar_inverseBitValue(unsigned char *input, int bitNumber);
int unsignedShort_inverseBitValue(unsigned short *input, int bitNumber);
int unsignedInt_inverseBitValue(unsigned int *input, int bitNumber);
int unsignedLong_inverseBitValue(unsigned long *input, int bitNumber);
int unsignedLongLong_inverseBitValue(unsigned long long *input, int bitNumber);

void demo_getBitValue();
void demo_setBitValueTo1();
void demo_setBitValueTo0();
void demo_inverseBitValue();
void demo_BitWiseFunctions();
//================================================================================================================================================

// void unsignedChar_setBitNumberTo1(unsigned char* thisVariable, int bitNumber);
// void unsignedChar_setBitNumberTo0(unsigned char* thisVariable, int bitNumber);
// void unsignedChar_inverseBit(unsigned char* thisVariable, int bitNumber);
// int unsignedChar_getBitNumber(unsigned char* thisVariable, int bitNumber);
// void test_unsignedChar_setBitNumberTo1(unsigned char* input);
// void test_unsignedChar_setBitNumberTo0(unsigned char* input);
// void test_unsignedChar_inverseBit(unsigned char* input);
// void test_unsignedChar_getBitNumber(unsigned char* input);
// void test_unsignedChar_bitWise();
////===========================================================================================
// void unsignedShort_setBitNumberTo1(unsigned short* thisVariable, int bitNumber);
// void unsignedShort_setBitNumberTo0(unsigned short* thisVariable, int bitNumber);
// void unsignedShort_inverseBit(unsigned short* thisVariable, int bitNumber);
// int unsignedShort_getBitNumber(unsigned short* thisVariable, int bitNumber);
// void test_unsignedShort_setBitNumberTo1(unsigned short* input);
// void test_unsignedShort_setBitNumberTo0(unsigned short* input);
// void test_unsignedShort_inverseBit(unsigned short* input);
// void test_unsignedShort_getBitNumber(unsigned short* input);
// void test_unsignedShort_bitWise();
////==========================================================================================
// void unsignedInt_setBitNumberTo1(unsigned int* thisVariable, int bitNumber);
// void unsignedInt_setBitNumberTo0(unsigned int* thisVariable, int bitNumber);
// void unsignedInt_inverseBit(unsigned int* thisVariable, int bitNumber);
// int unsignedInt_getBitNumber(unsigned int* thisVariable, int bitNumber);
// void test_unsignedInt_setBitNumberTo1(unsigned int* input);
// void test_unsignedInt_setBitNumberTo0(unsigned int* input);
// void test_unsignedInt_inverseBit(unsigned int* input);
// void test_unsignedInt_getBitNumber(unsigned int* input);
// void test_unsignedInt_bitWise();
////====================================================================================================================
// void unsignedLong_setBitNumberTo1(unsigned long* thisVariable, int bitNumber);
// void unsignedLong_setBitNumberTo0(unsigned long* thisVariable, int bitNumber);
// void unsignedLong_inverseBit(unsigned long* thisVariable, int bitNumber);
// int unsignedLong_getBitNumber(unsigned long* thisVariable, int bitNumber);
// void test_unsignedLong_setBitNumberTo1(unsigned long* input);
// void test_unsignedLong_setBitNumberTo0(unsigned long* input);
// void test_unsignedLong_inverseBit(unsigned long* input);
// void test_unsigedLong_getBitNumber(unsigned long* input);
// void test_unsigedLong_bitWise();
////=====================================================================================================================
// void unsignedLongLong_setBitNumberTo1(unsigned long long* thisVariable, int bitNumber);
// void unsignedLongLong_setBitNumberTo0(unsigned long long* thisVariable, int bitNumber);
// void unsignedLongLong_inverseBit(unsigned long long* thisVariable, int bitNumber);
// int unsignedLongLong_getBitNumber(unsigned long long* thisVariable, int bitNumber);
// void test_unsignedLongLong_setBitNumberTo1(unsigned long long* input);
// void test_unsignedLongLong_setBitNumberTo0(unsigned long long* input);
// void test_unsignedLongLong_inverseBit(unsigned long long* input);
// void test_unsignedLongLong_getBitNumber(unsigned long long* input);

//=========================================================================================================================
int number_isEven(long long input);
void demo_number_isEven();
//=========================================================================================================================
int number_getNumberOfByteOfValue(long long input);
void demo_number_getNumberOfByteOfValue();
//====================================================================================================================

//=====================================================================================================================

//============================================================================================
int unsignedLongLong_convertToUnsignedCharArray(unsigned char outputArray[], int *outputArrayLength, unsigned long long input);
int unsignedLong_convertToUnsignedCharArray(unsigned char outputArray[], int *outputArrayLength, unsigned long input);
int unsignedInt_convertToUnsignedCharArray(unsigned char outputArray[], int *outputArrayLength, unsigned int input);
int unsignedShort_convertToUnsignedCharArray(unsigned char outputArray[], int *outputArrayLength, unsigned short input);
int unsignedChar_convertToUnsignedCharArray(unsigned char outputArray[], int *outputArrayLength, unsigned char input);

int longLong_convertToCharArray(char outputArray[], int *outputArrayLength, long long input);
int long_convertToCharArray(char outputArray[], int *outputArrayLength, long input);
int int_convertToCharArray(char outputArray[], int *outputArrayLength, int input);
int short_convertToCharArray(char outputArray[], int *outputArrayLength, short input);
int char_convertToCharArray(char outputArray[], int *outputArrayLength, char input);

int unsignedLongLong_convertToUnsignedShortArray(unsigned short outputArray[], int *outputArrayLength, unsigned long long input);
int unsignedLong_convertToUnsignedShortArray(unsigned short outputArray[], int *outputArrayLength, unsigned long input);
int unsignedInt_convertToUnsignedShortArray(unsigned short outputArray[], int *outputArrayLength, unsigned int input);
int unsignedShort_convertToUnsignedShortArray(unsigned short outputArray[], int *outputArrayLength, unsigned short input);

int longLong_convertToShortArray(short outputArray[], int *outputArrayLength, long long input);
int long_convertToShortArray(short outputArray[], int *outputArrayLength, long input);
int int_convertToShortArray(short outputArray[], int *outputArrayLength, int input);
int short_convertToShortArray(short outputArray[], int *outputArrayLength, short input);

int unsignedLongLong_convertToUnsignedIntArray(unsigned int outputArray[], int *outputArrayLength, unsigned long long input);
int unsignedLong_convertToUnsignedIntArray(unsigned int outputArray[], int *outputArrayLength, unsigned long input);
int unsignedInt_convertToUnsignedIntArray(unsigned int outputArray[], int *outputArrayLength, unsigned int input);

int longLong_convertToIntArray(int outputArray[], int *outputArrayLength, long long input);
int long_convertToIntArray(int outputArray[], int *outputArrayLength, long input);
int int_convertToIntArray(int outputArray[], int *outputArrayLength, long input);

int unsignedLongLong_convertToUnsignedLongArray(unsigned long outputArray[], int *outputArrayLength, unsigned long long input);
int unsignedLong_convertToUnsignedLongArray(unsigned long outputArray[], int *outputArrayLength, unsigned long input);

int longLong_convertToLongArray(long outputArray[], int *outputArrayLength, long long input);
int long_convertToLongArray(unsigned long outputArray[], int *outputArrayLength, long input);

int unsignedLongLong_convertToUnsignedLongLongArray(unsigned long long outputArray[], int *outputArrayLength, unsigned long long input);

int longLong_convertToLongLongArray(long long outputArray[], int *outputArrayLength, long long input);

void test_type_convertToArray();
//=================================================================================================================================
unsigned int char_getNumberOfDigitsOfValue(char input);
unsigned int unsignedChar_getNumberOfDigitsOfValue(unsigned char input);
unsigned int short_getNumberOfDigitsOfValue(short input);
unsigned int unsignedShort_getNumberOfDigitsOfValue(unsigned short input);
unsigned int int_getNumberOfDigitsOfValue(int input);
unsigned int unsignedInt_getNumberOfDigitsOfValue(unsigned int input);
unsigned int long_getNumberOfDigitsOfValue(long input);
unsigned int unsignedLong_getNumberOfDigitsOfValue(unsigned long input);
unsigned int longLong_getNumberOfDigitsOfValue(long long input);
unsigned int unsignedLongLong_getNumberOfDigitsOfValue(unsigned long long input);
void test_getNumberOfDigitsOfValue();
//=================================================================================================================================
unsigned long long unsignedLongLong_changeEndianness(unsigned long long input);
unsigned int unsignedInt_changeEndianness(unsigned int input);
unsigned short unsignedshort_changeEndianness(unsigned short input);
void test_changeEndianness();
//=================================================================================================================================

//=================================================================================================================================


//=================================================================================================================================





//=================================================================================================================================

//=================================================================================================================================






//=================================================================================================================================

//=================================================================================================================================



//=================================================================================================================================

//=================================================================================================================================


//=================================================================================================================================

//=================================================================================================================================
unsigned long long string_splittedCountsByCharacter( char * inputString, const char deliminatorCharacter);
void demo_string_splittedCountsByCharacter();
char *string_splittedIndexByCharacter(char *outputString, unsigned long long outputStringTotalLength, const char *inputString, unsigned long long index, const char sepratorCharacter);
void demo_string_splittedIndexByCharacter();
//=================================================================================================================================

//=================================================================================================================================
unsigned char string_startsWithFromIndex(const char *thisString, const char *prefixString, int fromIndex);
unsigned char string_startsWith(const char *thisString, const char *prefixString);
void demo_string_startsWith();
unsigned char string_endsWithFromIndex(const char *thisString, const char *suffixString, int fromIndex);
unsigned char string_endsWith(const char *thisString, const char *suffixString);
void demo_string_endsWith();
//=================================================================================================================================
void demo_types();
//=================================================================================================================================
int char_swap(char *input1, char *input2);
int unsignedChar_swap(unsigned char *input1, unsigned char *input2);
int short_swap(short *input1, short *input2);
int unsignedShort_swap(unsigned short *input1, unsigned short *input2);
int int_swap(int *input1, int *input2);
int unsignedInt_swap(unsigned int *input1, unsigned int *input2);
int long_swap(long *input1, long *input2);
int unsignedLong_swap(unsigned long *input1, unsigned long *input2);
int longLong_swap(long long *input1, long long *input2);
int unsignedLongLong_swap(unsigned long long *input1, unsigned long long *input2);
int string_swap(char *string1, int string1TotalLength, char *string2, int string2TotalLength);
void demo_swap();
//=================================================================================================================================
static unsigned char bcd2BYTE(unsigned char aBcd);
void unsignedLongToBcd(unsigned char *aDest, unsigned long aVal);
unsigned long bcdToUnsignedLong(unsigned char *aDest, unsigned int aLen);
void insertUnsignedShortIntoArray(unsigned char *thisArray, unsigned short inputValue);

//=================================================================================================================================
int int_generateRandomNumber(unsigned int inputFloor, unsigned int inputCeil);
void demo_int_generateRandomNumber();
//=================================================================================================================================


//=================================================================================================================================



//=================================================================================================================================
//=================================================================================================================================
//=================================================================================================================================
//=================================================================================================================================
//=================================================================================================================================
//=================================================================================================================================
//=================================================================================================================================
//=================================================================================================================================
//=================================================================================================================================
//=================================================================================================================================
//=================================================================================================================================
//=================================================================================================================================
#endif
