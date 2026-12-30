//-----------------------------------------------------------------------------
//  File          : TLVUtil.h
//  Module        :
//  Description   : Header for TLVUtil.c
//  Author        : Pody
//  Notes         :
//
// ============================================================================
// | Naming conventions                                                       |
// | ~~~~~~~~~~~~~~~~~~                                                       |
// |        Struct define : Leading T                                         |
// |         Struct/Array : Leading s                                         |
// |             Constant : Leading K                                         |
// |      Global Variable : Leading g  (variable use outside one C file)      |
// |                                                                          |
// |   BYTE( 8 Bits) size : Leading b                                         |
// |   CHAR( 8 Bits) size : Leading c                                         |
// |   WORD(16 Bits) size : Leading w                                         |
// |  DWORD(32 Bits) size : Leading d                                         |
// |    int(32 Bits) size : Leading i                                         |
// | DDWORD(64 Bits) size : Leading dd                                        |
// |              Pointer : Leading p                                         |
// |                                                                          |
// |    Function argument : Leading a                                         |
// |       Local Variable : All lower case                                    |
// |                                                                          |
// | Examples:                                                                |
// |                Array : Leading s, (sb = arrary of byte, etc)             |
// |              Pointer : Leading p, (pb = pointer of byte, etc)            |
// ============================================================================
//
//  Date          Who         Action
//  ------------  ----------- -------------------------------------------------
//  XX Apr  2008  Pody        Initial Version.
//  25 Sept 2008  Lewis
//-----------------------------------------------------------------------------
#ifndef _TLV_H
#define _TLV_H
//==================================================================================================
#include <stdbool.h>
#include <stdint.h>



#include "mustbeorganized/DataType.h"

//-----------------------------------------------------------------------------
// Defines
//-----------------------------------------------------------------------------
#define TLV_MAXIMUM_LENGTH_OF_VALUE 512
#define TLV_MAXIMUM_LENGTH_OF_CHILD 50
//-----------------------------------------------------------------------------
//typedesf
//-----------------------------------------------------------------------------



//-----------------------------------------------------------------------------
// Globals
//----------------------------------------------------------------------------

typedef struct Tlv Tlv;


typedef struct Tlv {
	uint16_t tag;
	uint16_t length;
	uint8_t value[TLV_MAXIMUM_LENGTH_OF_VALUE];
	//---------------------------------------------------------------------------------------------
	Tlv* child[TLV_MAXIMUM_LENGTH_OF_CHILD];
	int16_t numberOfChild;
} Tlv;

//----------------------------------------------------------------------------
// API
//----------------------------------------------------------------------------

extern void insertUnsignedShortIntoArray(uint8_t*aDest, uint16_t aVal);

// TLV Related Func
uint16_t tlv_getTotalLengthOfTlvFromThisUnsignedCharArrayAsTlv(uint8_t inputArray[]);
uint16_t tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(uint8_t inputArray[]);
uint16_t tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(uint8_t inputArray[]);
uint16_t tlv_getLengthOfLengthFromThisUnsignedCharArrayAsTlv(uint8_t inputArray[]);
uint16_t tlv_getValueOfLengthFromThisUnsignedCharArrayAsTlv(uint8_t inputArray[]);
uint16_t tlv_getLengthOfValueFromThisUnsignedCharArrayAsTlv(uint8_t inputArray[]);
uint16_t tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(uint8_t outputValue[], uint16_t* outputValueLength, uint8_t inputArray[]);
void tlv_convertUnsignedCharArrayAsTlvToPrimitiveTlv(Tlv* thisTlv, uint8_t inputArrayAsTlv[], uint16_t inputArrayAsTlvLength);
int32_t tlv_howManyTlvsIsExistInUnsignedCharArrayAsTlv(uint8_t inputArray[], int64_t inputArrayLength);
int32_t tlv_getIndexOfTlvInUnsignedCharArrayAsTlv(uint8_t outputTlv[], uint16_t* outputTlvLength, uint8_t inputArray[], int64_t inputArrayLength, int64_t index);
void tlv_getNextTlvInUnsignedCharArrayAsTlv(uint8_t outputTlvArray[], uint16_t* outputTlvArrayLength, uint8_t inputTlvArray[], int32_t inputTlvArrayLength);
void test_tlv_unsignedCharArrayAsTlv_getNextTlv();
bool tlv_findTagFromThisUnsignedCharArrayAsTlv(uint8_t outputArray[], uint16_t* outputArrayLength, uint8_t inputArray[], int32_t inputArrayLength, uint16_t searchedTag);
void test_tlv_unsignedCharArrayAsTlv_findTag();

bool tlv_tag_isConstructed(uint16_t aTag);
uint16_t tlv_setTagLengthValueInUnsignedCharArrayAsTlv(uint8_t outputArray[], uint16_t* outputArrayLength, uint16_t inputTag, uint8_t inputValue[], uint16_t inputLength);
void tlv_getTagLengthValueFromUnsignedCharArrayAsTlv(uint16_t* outputTag, uint8_t outputValue[], uint16_t* outputValueLength, uint8_t inputArray[], uint16_t inputArrayLength);
void test_tlv_unsignedCharArrayAsTlv_setTagLengthValue();
uint8_t* tlv_unsignedCharArrayAsTlv_seekTagOnTlvWithoutChild(uint8_t outputArray[], int32_t* outputArrayLength, uint8_t inputArray[], uint16_t inputArrayLength, uint16_t searchTag);
void test_tlv_unsignedCharArrayAsTlv_seekTagOnTlvWithoutChild();
//===================================================================================================
void tlv_reset(Tlv* thisTlv);
void tlv_child_reset(Tlv* thisTlv);
Tlv* tlv_new();
void tlv_delete(Tlv* thisTlv);
uint8_t tlv_hasChild(Tlv* thisTlv);
void tlv_setTag(Tlv* thisTlv, uint16_t tag);
uint16_t tlv_getTag(Tlv* thisTlv);
uint16_t tlv_getLength(Tlv* thisTlv);
void tlv_setLength(Tlv* thisTlv, uint16_t length);
void tlv_setValue(Tlv* thisTlv, uint8_t inputValue[], uint16_t inputValueLength);
uint16_t tlv_getValue(Tlv* thisTlv, uint8_t outputValue[], uint16_t* outputValueLength);
void tlv_setTlv(Tlv* thisTlv, uint16_t inputTag, uint8_t inputValue[], uint16_t inputValueLength);
int32_t tlv_getNumberOfChild(Tlv* thisTlv);
void tlv_child_setTlv(Tlv* thisTlv, uint16_t inputTag, uint8_t inputValue[], uint16_t inputValueLength);
int32_t tlv_parseUnsingedCharArrayAsTlvs(Tlv outputTlv[], int32_t* outputTlvLength, uint8_t inputArrayAsTlv[], int32_t inputArrayAsTlvLength);
void tlv_writeAsHexaDecimal(FILE* inputStream, Tlv* thisTlv);
void tlv_child_parse(Tlv* thisTlv);
void test_tlv_unsignedCharArrayAsTlv_parse();
bool tlv_findTag(Tlv* thisTlv, Tlv* outputTlv, uint16_t inputTag);

void tlv_findTagsListFromThisUnsignedCharArrayAsTlv(Tlv outputTlvs[], int32_t* outputTlvsLength, uint8_t inputTlvArray[], int32_t inputTlvArrayLength, uint16_t inputTagsArray[], int32_t inputTagsArrayLength);
void test_tlv_unsignedCharArrayAsTlv_findTagsList();


Tlv* tlvArray_new(int32_t length);
void tlvArray_delete(Tlv* thisArray);
void tlvArray_reset(Tlv thisTlvArray[], int32_t thisTlvArrayLength);

void test_tlv_findTag();
void test_tlv_findTlvOfTag();
int8_t* tlv_convertToHexString(Tlv* thisTlv, int8_t* outputString);
int8_t* tlv_convertTagValueToHexString(Tlv* thisTlv, int8_t* outputHexString);
bool tlv_getHexStringOfTagInThisUnsignedCharArrayAsTlv(int8_t* outputHexString, uint8_t inputArray[], int32_t inputArrayLength, uint16_t searchedTag);
void test_tlv_unsignedCharArrayAsTlv_getHexStringOfTag();










int32_t tlvArray_findFirstElementByTag(Tlv* outputTlv, Tlv thisTlvArray[], int32_t thisTlvArrayLength, uint16_t searchTag);
int32_t tlvArray_findLastElementByTag(Tlv* outputTlv, Tlv thisTlvArray[], int32_t thisTlvArrayLength, uint16_t searchTag);
bool tlv_equals(Tlv* thisTlv, Tlv* tlv);
void test_tlvArray_findElementByTagAndEquals();
//===================================================================================================
int32_t tlv_howManyTlsIsExistInUnsignedCharArrayAsTl(uint8_t inputArray[], int32_t inputArrayLength);
uint16_t tlv_getTotalLengthOfTlInUnsignedCharArrayAsTl(uint8_t inputArray[]);
int32_t tlv_getIndexOfTlInUnsignedCharArrayAsTl(uint8_t outputTl[], uint16_t* outputTlLength, uint8_t inputArray[], int32_t inputArrayLength, int64_t index);
void tlv_parseUnsingedCharArrayAsTls(Tlv outputTlvs[], int32_t* outputTlvsLength, uint8_t inputArrayAsTls[], int32_t inputArrayAsTlsLength);
void test_tlv_parseUnsingedCharArrayAsTls();

void test_tlv_convertTagValueToHexString();



#endif



