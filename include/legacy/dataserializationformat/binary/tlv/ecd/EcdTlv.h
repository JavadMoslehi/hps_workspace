#ifndef _ECDTLV_H
#define _ECDTLV_H

#include <mustbeorganized/Debug.h>
#include "mustbeorganized/DataType.h"
#include "c_core/types/bool.h"
#include "../../../../utils/strutils.h"
#include "../../../../utils/uint8array.h"

#define ECDTLV_MAXIMUM_LENGTH_OF_VALUE 1024
typedef struct {
    uint64_t tag;
    uint64_t length;
    uint8_t value[ECDTLV_MAXIMUM_LENGTH_OF_VALUE];
} EcdTlv;

// typedef struct {
//     uint64_t tag;
//     uint64_t length;
//     uint8_t* value;
//     size_t valueLength;
// } EcdTlv;
// EcdTlv* const ecdTlv_tag_reset(EcdTlv* const thisEcdTlv);
// EcdTlv* const ecdTlv_length_reset(EcdTlv* const thisEcdTlv);
// EcdTlv* const ecdTlv_value_reset(EcdTlv* const thisEcdTlv);
// EcdTlv* const ecdTlv_reset(EcdTlv* const thisEcdTlv);
// void ecdTlv_setTag(EcdTlv* const thisEcdTlv, uint64_t tag);
// uint64_t ecdTlv_getTag(EcdTlv* const thisEcdTlv);
// void ecdTlv_setLength(EcdTlv* const thisEcdTlv, uint64_t length);
// uint64_t ecdTlv_getLength(EcdTlv* const thisEcdTlv);
// void ecdTlv_setValue(EcdTlv* const thisEcdTlv, uint8_t* value, size_t valueLength);
// size_t ecdTlv_getValue(EcdTlv* const thisEcdTlv, uint8_t* outputValue, size_t outputValueTotalLength);
// EcdTlv* ecdTlv_ecdTlv(EcdTlv* thisEcdTlv, uint64_t tag, uint64_t length, uint8_t* value, size_t valueLength);
// uint8_t* ecdTlv_toString(EcdTlv* thisEcdTlv, uint8_t* outputString, size_t outputStringTotalLength);
// uint8_t* ecdTlv_toString(EcdTlv* thisEcdTlv, uint8_t* outputHexString, size_t outputHexStringTotalLength);
// uint8_t* ecdTlvArray_toString(EcdTlv thisEcdTlvArray[],int64_t thisEcdTlvArrayLength, uint8_t* outputHexString, size_t outputHexStringTotalLength);
// int64_t ecdTlvArray_setTagLengthValueAtIndex(EcdTlv thisEcdTlvArray[], int64_t thisEcdTlvArrayTotalLength, int64_t thisEcdTlvArrayIndex, uint64_t tag, uint64_t length, uint8_t* value, size_t valueLength);
// int64_t ecdTlvArray_setEcdTlvAtIndex(EcdTlv thisEcdTlvArray[], int64_t thisEcdTlvArrayTotalLength, int64_t thisEcdTlvArrayIndex, EcdTlv* inputEcdTlv);

EcdTlv* const ecdTlv_reset(EcdTlv* const thisEcdTlv);
void ecdTlv_setTag(EcdTlv* const thisEcdTlv, uint64_t tag);
uint64_t ecdTlv_getTag(EcdTlv* const thisEcdTlv);
void ecdTlv_setLength(EcdTlv* const thisEcdTlv, uint64_t length);
uint64_t ecdTlv_getLength(EcdTlv* const thisEcdTlv);
void ecdTlv_setValue(EcdTlv* const thisEcdTlv, uint8_t inputValue[], uint64_t inputValueLength);
size_t ecdTlv_getValue(EcdTlv* const thisEcdTlv, uint8_t outputValue[], uint64_t outputValueTotalLength);
EcdTlv* ecdTlv_ecdTlv(EcdTlv* thisEcdTlv, uint64_t tag, uint64_t length, uint8_t value[]);
uint8_t* ecdTlv_toString(EcdTlv* thisEcdTlv, uint8_t* outputHexString, size_t outputHexStringTotalLength);
uint8_t* ecdTlvArray_toString(EcdTlv thisEcdTlvArray[], size_t thisEcdTlvArrayLength, uint8_t* outputHexString, size_t outputHexStringTotalLength) ;
EcdTlv* ecdTlv_copy(EcdTlv* thisEcdTlv, EcdTlv* inputEcdTlv);
int32_t ecdTlv_compare(EcdTlv* thisEcdTlv, EcdTlv* inputEcdTlv);
bool ecdTlv_equals(EcdTlv* thisEcdTlv, EcdTlv* inputEcdTlv);
size_t ecdTlvArray_setTagLengthValueAtIndex(EcdTlv thisEcdTlvArray[], size_t thisEcdTlvArrayTotalLength, size_t thisEcdTlvArrayIndex, uint64_t tag, uint64_t length, uint8_t value[]);
size_t ecdTlvArray_setEcdTlvAtIndex(EcdTlv thisEcdTlvArray[], size_t thisEcdTlvArrayTotalLength, size_t thisEcdTlvArrayIndex, EcdTlv* inputEcdTlv);
size_t ecdTlvArray_resetIndex(EcdTlv thisEcdTlvArray[], size_t thisEcdTlvArrayTotalLength, size_t thisEcdTlvArrayIndex);
bool ecdTlv_parseAsciiStringByTagHexString(EcdTlv* thisEcdTlv, uint8_t* inputAsciiStringOfEcdTlv, size_t index, uint8_t* searchTagHexString);
size_t ecdTlvArray_parseHexStringOfEcdTlvByTagHexStringArray(EcdTlv thisEcdTlvArray[], size_t thisEcdTlvArrayTotalCapacity, uint8_t* inputHexStringOfEcdTlv, uint8_t* inputSearchTagHexStringArray[], size_t inputSearchTagHexStringArrayLength);
size_t ecdTlvArray_parseAsciiStringOfEcdTlvByTagHexStringArray(EcdTlv thisEcdTlvArray[], size_t thisEcdTlvArrayTotalCapacity, uint8_t* inputAsciiString, uint8_t* inputSearchTagHexStringArray[], size_t inputSearchTagHexStringArrayLength) ;
int64_t ecdTlvArray_findEcdTlvByTagValue(EcdTlv thisEcdTlvArray[], size_t thisEcdTlvArrayLength, uint64_t searchTagValue);
int64_t ecdTlvArray_findEcdTlvByTagHexString(EcdTlv thisEcdTlvArray[], size_t thisEcdTlvArrayLength, uint8_t* searchTagHexString);


#endif
