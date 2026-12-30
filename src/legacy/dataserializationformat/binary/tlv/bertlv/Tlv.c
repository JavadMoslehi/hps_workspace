//-----------------------------------------------------------------------------
//  File          : TLVUtil.c
//  Module        :
//  Description   : Utilities for TLV data structure data.
//  Author        : Pody
//  Notes         :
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
#include <mustbeorganized/libIntArray.h>
#include "Tlv.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>






//-----------------------------------------------------------------------------
// Defines
//-----------------------------------------------------------------------------

//----------------------------------------------------------------------------
// Constant
//----------------------------------------------------------------------------

//----------------------------------------------------------------------------
// Globals
//----------------------------------------------------------------------------

//----------------------------------------------------------------------------
// Generic API
//----------------------------------------------------------------------------


//*****************************************************************************
// Function        : WGet
// Description     : Get WORD value from buffer.
// Input           : buffer pointer
// Return          : WORD value
// Note            : N/A
// Globals Changed : N/A
//*****************************************************************************
static uint16_t getUnsignedShortFromArray(uint8_t inputArray[]) {
    return (uint16_t)((uint16_t)*(inputArray + 1) + (uint16_t)(*inputArray << 8));
}
//==================================================================================================
uint16_t tlv_getTotalLengthOfTlvFromThisUnsignedCharArrayAsTlv(uint8_t inputArray[]) {
	if (inputArray == NULL) {
        return 0;
    }
    return (uint16_t)
		(
			tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(inputArray)
		+
			tlv_getLengthOfLengthFromThisUnsignedCharArrayAsTlv(inputArray)
		+
			tlv_getValueOfLengthFromThisUnsignedCharArrayAsTlv(inputArray)
		);
}
uint16_t tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(uint8_t inputArray[]) {
    if (inputArray == NULL) {
        return 0;
    }
    return (uint16_t)(((*inputArray & 0x1F) == 0x1F) ? 2 : 1);
}
uint16_t tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(uint8_t inputArray[]) {
    if (inputArray == NULL) {
        return 0;
    }

    if ((*inputArray & 0x1F) != 0x1F) {//tag is 1 byte
        return (uint16_t)(*inputArray);
    }
    return getUnsignedShortFromArray(inputArray);//tag is 2 bytes
}
uint16_t tlv_getLengthOfLengthFromThisUnsignedCharArrayAsTlv(uint8_t inputArray[]) {
    uint8_t *pointer;
    if (inputArray == NULL) {
        return 0;
    }
	pointer = inputArray + tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(inputArray);
    if (*pointer & 0x80) {
        return (uint16_t)((*pointer & 0x7F) + 1);
    }
    return 1;
}
uint16_t tlv_getValueOfLengthFromThisUnsignedCharArrayAsTlv(uint8_t inputArray[]) {
    uint8_t* pointer;
    if (inputArray == NULL) {
        return 0;
    }
	pointer = inputArray + tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(inputArray);
    if ((*pointer & 0x80) == 0) {
        return *pointer;
    }
    else if (*pointer == 0x81) {
        return *(pointer + 1);
    }
    else if (*pointer == 0x82) {
        return getUnsignedShortFromArray(pointer + 1);
    }
    return 0xFFFF;
}
uint16_t tlv_getLengthOfValueFromThisUnsignedCharArrayAsTlv(uint8_t inputArray[]) {
	return tlv_getValueOfLengthFromThisUnsignedCharArrayAsTlv(inputArray);
}
uint16_t tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(uint8_t outputValue[], uint16_t* outputValueLength, uint8_t inputArray[]) {
	uint16_t valueLength = tlv_getValueOfLengthFromThisUnsignedCharArrayAsTlv(inputArray);
	*outputValueLength = valueLength;
	memmove(outputValue, inputArray + tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(inputArray) + tlv_getLengthOfLengthFromThisUnsignedCharArrayAsTlv(inputArray), tlv_getValueOfLengthFromThisUnsignedCharArrayAsTlv(inputArray));
	return valueLength;
}
//==================================================================================================
void tlv_convertUnsignedCharArrayAsTlvToPrimitiveTlv(Tlv* thisTlv, uint8_t inputArrayAsTlv[], uint16_t inputArrayAsTlvLength) {
	tlv_reset(thisTlv);
	
	tlv_setTag(thisTlv, tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(inputArrayAsTlv));
	tlv_setValue(thisTlv,
		inputArrayAsTlv
		+ tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(inputArrayAsTlv)
		+ tlv_getLengthOfLengthFromThisUnsignedCharArrayAsTlv(inputArrayAsTlv),
		tlv_getValueOfLengthFromThisUnsignedCharArrayAsTlv(inputArrayAsTlv));
}
//==================================================================================================
int32_t tlv_howManyTlvsIsExistInUnsignedCharArrayAsTlv(uint8_t inputArray[], int64_t inputArrayLength) {
	int64_t indexOfNextTlv = 0;
	uint16_t thisTlvLength = 0;
	int32_t tlvNumbers = 0;
	while (indexOfNextTlv < inputArrayLength) {
		thisTlvLength = tlv_getTotalLengthOfTlvFromThisUnsignedCharArrayAsTlv(inputArray + indexOfNextTlv);
		indexOfNextTlv += thisTlvLength;
		tlvNumbers++;
	}
	return tlvNumbers;
}
int32_t tlv_getIndexOfTlvInUnsignedCharArrayAsTlv(uint8_t outputTlv[], uint16_t* outputTlvLength, uint8_t inputArray[], int64_t inputArrayLength, int64_t index) {
	int32_t tlvs = tlv_howManyTlvsIsExistInUnsignedCharArrayAsTlv(inputArray, inputArrayLength);
	int32_t indexOfNextTlv = 0;
	uint16_t thisTlvLength = 0;
	if (0 <= index && index < tlvs) {

		for (int32_t i = 0; i < index; i++) {
			thisTlvLength = tlv_getTotalLengthOfTlvFromThisUnsignedCharArrayAsTlv(inputArray + indexOfNextTlv);
			indexOfNextTlv += thisTlvLength;
		}
		memmove(outputTlv, inputArray + indexOfNextTlv, tlv_getTotalLengthOfTlvFromThisUnsignedCharArrayAsTlv(inputArray + indexOfNextTlv));
		*outputTlvLength = tlv_getTotalLengthOfTlvFromThisUnsignedCharArrayAsTlv(inputArray + indexOfNextTlv);
		return index;
	}
	else {
		*outputTlvLength = 0;
		return -1;
	}
}
void tlv_getNextTlvInUnsignedCharArrayAsTlv(uint8_t outputTlvArray[], uint16_t* outputTlvArrayLength, uint8_t inputTlvArray[], int32_t inputTlvArrayLength) {
	if (inputTlvArray == NULL) {
		return;
	}
	uint16_t currentTlvTotalLength = tlv_getTotalLengthOfTlvFromThisUnsignedCharArrayAsTlv(inputTlvArray);
	uint16_t nextTlvTotalLength = tlv_getTotalLengthOfTlvFromThisUnsignedCharArrayAsTlv(inputTlvArray + currentTlvTotalLength);
	if (currentTlvTotalLength + nextTlvTotalLength <= inputTlvArrayLength) {
		memmove(outputTlvArray, inputTlvArray + currentTlvTotalLength, nextTlvTotalLength);
		*outputTlvArrayLength = nextTlvTotalLength;
		return;
	}
	else {
		*outputTlvArrayLength = 0;
	}
}
void test_tlv_unsignedCharArrayAsTlv_getNextTlv() {
	uint8_t inputArray[] = {
	0x70,	0x43,
					0x5F,0x20,	0x1A,	0x56,0x49,0x53,0x41,0x20,0x41,0x43,0x51,0x55,0x49,0x52,
										0x45,0x52,0x20,0x54,0x45,0x53,0x54,0x20,0x43,0x41,0x52,
										0x44,0x20,0x32,0x39,
					0x57,		0x11,	0x47,0x61,0x73,0x90,0x01,0x01,0x00,0x10,0xD1,0x01,0x22,
										0x01,0x11,0x43,0x87,0x80,0x89,
					0x9F,0x1F,	0x10,	0x31,0x31,0x34,0x33,0x38,0x30,0x30,0x37,
										0x38,0x30,0x30,0x30,0x30,0x30,0x30,0x30,
										/*
										70 EMV Proprietary Template
											5F20 Cardholder Name
												V I S A A C Q U I R E R T E S T C A R D 2 9
											57 Track 2 Equivalent Data
												4761739001010010D10122011143878089
											9F1F Track 1 Discretionary Data
												1 1 4 3 8 0 0 7 8 0 0 0 0 0 0 0
										*/
										//==============================================================================================
										0x70,	0x79,
														0x5F,0x24,	0x03,	0x20,0x12,0x01,
														0x5F,0x25,	0x03,	0x17,0x12,0x01,
														0x5A,		0x08,	0x11,0x03,0x85,0x50,0x00,0x00,0x00,0x50,
														0x5F,0x34,	0x01,	0x00,
														0x9F,0x07,	0x02,	0xFF,0x00,
														0x8E,		0x0A,	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x03,
														0x9F,0x0D,	0x05,	0xBC,0x70,0x24,0x98,0x00,
														0x9F,0x0E,	0x05,	0x00,0x00,0x98,0x00,0x00,
														0x9F,0x0F,	0x05,	0xBC,0x70,0x24,0x88,0x00,
														0x5F,0x28,	0x02,	0x03,0x64,
														0x9F,0x42,	0x02,	0x03,0x64,
														0x8C,		0x1B,	0x9F,0x02,0x06,0x9F,0x03,0x06,0x9F,0x1A,0x02,0x95,0x05,
																			0x5F,0x2A,0x02,0x9A,0x03,0x9C,0x01,0x9F,0x37,0x04,0x9F,
																			0x35,0x01,0x9F,0x34,0x03,
														0x8D,		0x09,	0x91,0x10,0x8A,0x02,0x95,0x05,0x9F,0x37,0x04,
														0x9F,0x4A,	0x01,	0x82,
														/*
															70 EMV Proprietary Template
																5F24 Application Expiration Date
																	201201
																5F25 Application Effective Date
																	171201
																5A Application Primary Account Number(PAN)
																	1103855000000050
																5F34 Application Primary Account Number(PAN) Sequence Number
																	00
																9F07 Application Usage Control
																	FF00
																8E Cardholder Verification Method(CVM) List
																	00000000000000000203
																9F0D Issuer Action Code � Default
																	BC70249800
																9F0E Issuer Action Code � Denial
																	0000980000
																9F0F Issuer Action Code � Online
																	BC70248800
																5F28 Issuer Country Code
																	0364
																9F42 Application Currency Code
																	0364
																8C Card Risk Management Data Object List 1 (CDOL1)
																	9F02069F03069F1A0295055F2A029A039C019F37049F35019F3403
																8D Card Risk Management Data Object List 2 (CDOL2)
																	91108A0295059F3704
																9F4A Static Data Authentication Tag List
																	82
														*/
														//==============================================================================================
														0x90,	0x00,
														/*
														90 Issuer Public Key Certificate
														*/
														//==============================================================================================
														0x6F,	0x48,
																		0x84,		0x07,	0xD3,0x64,0x00,0x00,0x01,0x00,0x01,
																		0xA5,		0x3D,
																							0x50,		0x05,	0x44,0x61,0x72,0x69,0x63,
																							0x87,		0x01,	0x01,
																							0x5F,0x2D,	0x02,	0x66,0x61,
																							0x9F,0x11,	0x01,	0x06,
																							0x9F,0x12,	0x0B,	0x50,0x72,0x65,0x66,0x65,0x72,0x20,0x4E,0x61,
																												0x6D,0x65,
																							0x9F,0x38,	0x08,	0xC7,0x05,0x9F,0x02,0x06,0x5F,0x2A,0x02,
																							0xBF,0x0C,	0x0E,
																												0x42,		0x03,	0x11,0x22,0x33,
																												0x9F,0x0A,	0x01,	0x01,
																												0x9F,0x4D,	0x02,	0x0B,0x0A,
																												/*
																												6F	48
																														84	07	D3640000010001
																														A5	3D
																																50		05	4461726963
																																87		01	01
																																5F2D	02	6661
																																9F11	01	06
																																9F12	0B	507265666572204E616D65
																																9F38	08	C7059F02065F2A02
																																BF0C	0E
																																			42		03	112233
																																			9F0A	01	01
																																			9F4D	02	0B0A
																												*/
																												//==============================================================================================
																												0x84,	0x07,	0xD3,0x64,0x00,0x00,0x01,0x00,0x01,
																												/*
																												84	07	D3640000010001
																												*/
																												//==============================================================================================
	};
	uint8_t outputTlv[512]={0};
	uint16_t outputTlvLength = 0;
	
	tlv_getNextTlvInUnsignedCharArrayAsTlv(outputTlv, &outputTlvLength, inputArray, ARRAY_LENGTH(inputArray));
	////unsignedCharArray_writeAsHexadecimal(stdout, outputTlv, outputTlvLength);
}

bool tlv_findTagFromThisUnsignedCharArrayAsTlv(uint8_t outputArray[], uint16_t* outputArrayLength, uint8_t inputArray[], int32_t inputArrayLength, uint16_t searchedTag) {
	int32_t totlaTlvArrays = tlv_howManyTlvsIsExistInUnsignedCharArrayAsTlv(inputArray, inputArrayLength);
	for (int32_t i = 0; i < totlaTlvArrays; i++) {
		uint8_t thisOutputArray[TLV_MAXIMUM_LENGTH_OF_VALUE];
		uint16_t thisOutputArrayLength = 0;

		tlv_getIndexOfTlvInUnsignedCharArrayAsTlv(thisOutputArray, &thisOutputArrayLength, inputArray, inputArrayLength, i);
		uint16_t thisTag = tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(thisOutputArray);

		if (searchedTag == thisTag) {//searchedTag == thisTag
			memmove(outputArray, thisOutputArray, thisOutputArrayLength);
			*outputArrayLength = thisOutputArrayLength;
			//fprintf(stdout, "===============================================================================================\n");
			return 1;
		}
		else {
			if (tlv_tag_isConstructed(thisTag) == true) {//if is Constructed go to childs
				
				if (true == tlv_findTagFromThisUnsignedCharArrayAsTlv(outputArray,
					outputArrayLength,
					thisOutputArray +
					tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(thisOutputArray) +
					tlv_getLengthOfLengthFromThisUnsignedCharArrayAsTlv(thisOutputArray),
					thisOutputArrayLength -
					tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(thisOutputArray) -
					tlv_getLengthOfLengthFromThisUnsignedCharArrayAsTlv(thisOutputArray),
					searchedTag)) {
					return true;
				}
			}
			else {//if is not constructed continue loop
				continue;
			}
			//fprintf(stdout, "===============================================================================================\n");
		}
		
	}
	*outputArrayLength = 0;//return false//not found tag
	return false;
}

void test_tlv_unsignedCharArrayAsTlv_findTag() {

	uint8_t inputArray[] = {
		0x70,	0x43,
						0x5F,0x20,	0x1A,	0x56,0x49,0x53,0x41,0x20,0x41,0x43,0x51,0x55,0x49,0x52,
											0x45,0x52,0x20,0x54,0x45,0x53,0x54,0x20,0x43,0x41,0x52,
											0x44,0x20,0x32,0x39,
						0x57,		0x11,	0x47,0x61,0x73,0x90,0x01,0x01,0x00,0x10,0xD1,0x01,0x22,
											0x01,0x11,0x43,0x87,0x80,0x89,
						0x9F,0x1F,	0x10,	0x31,0x31,0x34,0x33,0x38,0x30,0x30,0x37,
											0x38,0x30,0x30,0x30,0x30,0x30,0x30,0x30,
		/*
		70 EMV Proprietary Template
			5F20 Cardholder Name
				V I S A A C Q U I R E R T E S T C A R D 2 9
			57 Track 2 Equivalent Data
				4761739001010010D10122011143878089
			9F1F Track 1 Discretionary Data
				1 1 4 3 8 0 0 7 8 0 0 0 0 0 0 0
		*/
		//==============================================================================================
		0x70,	0x79,
						0x5F,0x24,	0x03,	0x20,0x12,0x01,
						0x5F,0x25,	0x03,	0x17,0x12,0x01,
						0x5A,		0x08,	0x11,0x03,0x85,0x50,0x00,0x00,0x00,0x50,
						0x5F,0x34,	0x01,	0x00,
						0x9F,0x07,	0x02,	0xFF,0x00,
						0x8E,		0x0A,	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x03,
						0x9F,0x0D,	0x05,	0xBC,0x70,0x24,0x98,0x00,
						0x9F,0x0E,	0x05,	0x00,0x00,0x98,0x00,0x00,
						0x9F,0x0F,	0x05,	0xBC,0x70,0x24,0x88,0x00,
						0x5F,0x28,	0x02,	0x03,0x64,
						0x9F,0x42,	0x02,	0x03,0x64,
						0x8C,		0x1B,	0x9F,0x02,0x06,0x9F,0x03,0x06,0x9F,0x1A,0x02,0x95,0x05,
											0x5F,0x2A,0x02,0x9A,0x03,0x9C,0x01,0x9F,0x37,0x04,0x9F,
											0x35,0x01,0x9F,0x34,0x03,
						0x8D,		0x09,	0x91,0x10,0x8A,0x02,0x95,0x05,0x9F,0x37,0x04,
						0x9F,0x4A,	0x01,	0x82,
		/*
			70 EMV Proprietary Template
				5F24 Application Expiration Date
					201201
				5F25 Application Effective Date
					171201
				5A Application Primary Account Number(PAN)
					1103855000000050
				5F34 Application Primary Account Number(PAN) Sequence Number
					00
				9F07 Application Usage Control
					FF00
				8E Cardholder Verification Method(CVM) List
					00000000000000000203
				9F0D Issuer Action Code � Default
					BC70249800
				9F0E Issuer Action Code � Denial
					0000980000
				9F0F Issuer Action Code � Online
					BC70248800
				5F28 Issuer Country Code
					0364
				9F42 Application Currency Code
					0364
				8C Card Risk Management Data Object List 1 (CDOL1)
					9F02069F03069F1A0295055F2A029A039C019F37049F35019F3403
				8D Card Risk Management Data Object List 2 (CDOL2)
					91108A0295059F3704
				9F4A Static Data Authentication Tag List
					82
		*/
		//==============================================================================================
		0x90,	0x00,
		/*
		90 Issuer Public Key Certificate
		*/
		//==============================================================================================
		0x6F,	0x48,
						0x84,		0x07,	0xD3,0x64,0x00,0x00,0x01,0x00,0x01,
						0xA5,		0x3D,
											0x50,		0x05,	0x44,0x61,0x72,0x69,0x63,
											0x87,		0x01,	0x01,
											0x5F,0x2D,	0x02,	0x66,0x61,
											0x9F,0x11,	0x01,	0x06,
											0x9F,0x12,	0x0B,	0x50,0x72,0x65,0x66,0x65,0x72,0x20,0x4E,0x61,
																0x6D,0x65,
											0x9F,0x38,	0x08,	0xC7,0x05,0x9F,0x02,0x06,0x5F,0x2A,0x02,
											0xBF,0x0C,	0x0E,
																0x42,		0x03,	0x11,0x22,0x33,
																0x9F,0x0A,	0x01,	0x01,
																0x9F,0x4D,	0x02,	0x0B,0x0A,
		/*
		6F	48
				84	07	D3640000010001
				A5	3D
						50		05	4461726963
						87		01	01
						5F2D	02	6661
						9F11	01	06
						9F12	0B	507265666572204E616D65
						9F38	08	C7059F02065F2A02
						BF0C	0E
									42		03	112233
									9F0A	01	01
									9F4D	02	0B0A
		*/
		//==============================================================================================
		0x84,	0x07,	0xD3,0x64,0x00,0x00,0x01,0x00,0x01,
		/*
		84	07	D3640000010001
		*/
		//==============================================================================================
	};
	
	uint8_t outputArray[TLV_MAXIMUM_LENGTH_OF_VALUE];
	uint16_t outputArrayLength = 0;
	//0x9F, 0x4D, 0x02, 0x0B, 0x0A,
	uint16_t searchTag[] = {
		0x5F24, 0x5F25, 0x5A, 0x5F34, 0x9F07, 0x8E, 0x9F0D, 0x9F0E, 0x9F0F,	0x5F28, 0x9F42, 0x8C, 0x8D,	0x9F4A, 0x9F4D };

	//tlv_findTagFromThisUnsignedCharArrayAsTlv(
	//	outputArray,
	//	&outputArrayLength,
	//	inputArray,
	//	ARRAY_LENGTH(inputArray),
	//	0x9F4D);




	for (int32_t i = 0; i < ARRAY_LENGTH(searchTag); i++) {
		tlv_findTagFromThisUnsignedCharArrayAsTlv(
			outputArray,
			&outputArrayLength,
			inputArray,
			ARRAY_LENGTH(inputArray),
			searchTag[i]);
	
		////unsignedCharArray_writeAsHexadecimal(stdout, outputArray, outputArrayLength);
		
		
		Tlv tlv = { 0 };
		tlv_convertUnsignedCharArrayAsTlvToPrimitiveTlv(&tlv, outputArray, outputArrayLength);
		tlv_writeAsHexaDecimal(stdout, &tlv);
		fprintf(stdout, "------------\n");
	}
}



//==================================================================================================
//*****************************************************************************
// Function        : TlvPtr
// Description     : Get var data pointer
// Input           : TLV pointer
// Return          : VAR ptr
// Note            : N/A
// Globals Changed : N/A
//*****************************************************************************
uint8_t* TlvVPtr(uint8_t inputArray[]) {
    if (inputArray == NULL) {
        return NULL;
    }
    return 
		inputArray
		+
		tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(inputArray)
		+
		tlv_getLengthOfLengthFromThisUnsignedCharArrayAsTlv(inputArray);
}
//*****************************************************************************
// Function        : TlvSeek
// Description     : Seek aTag from aTlvList
// Input           : TLV list pointer, list len, tag to be found
// Return          : NULL - err; pointer to found tag
// Note            : N/A
// Globals Changed : N/A
//*****************************************************************************
uint8_t* TlvSeek(uint8_t* aTlvList, uint16_t aLen, uint16_t aTag) {
    uint8_t* pb;
    if (aTlvList == NULL) {
        return NULL;
    }

    pb = aTlvList;
	while (pb < aTlvList + aLen) {
		if (tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(pb) == aTag) {
			return pb;
		}
		pb += tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(pb)
			+
			tlv_getLengthOfLengthFromThisUnsignedCharArrayAsTlv(pb)
			+
			tlv_getValueOfLengthFromThisUnsignedCharArrayAsTlv(pb);
	}
    return NULL;
}

bool tlv_tag_isConstructed(uint16_t inputTag) {
	uint8_t firstByteOfTag = (uint8_t)((inputTag > 0x00FF) ? (inputTag >> 8) : (inputTag));
	if (((firstByteOfTag & 0xFF) & 0x20) != 0) {
		return true;
	}
	return false;
}
uint16_t tlv_setTagLengthValueInUnsignedCharArrayAsTlv(uint8_t outputArray[], uint16_t* outputArrayLength, uint16_t inputTag, uint8_t inputValue[], uint16_t inputLength) {
    uint16_t lengthOfOutput = 0;
    // tag
    if (inputTag > 0x00FF) {
        outputArray[lengthOfOutput++] = (uint8_t)(inputTag >> 8);
        outputArray[lengthOfOutput++] = (uint8_t)(inputTag & 0x00FF);
    } else {
        outputArray[lengthOfOutput++] = (uint8_t)inputTag;
    }
    // length
    if (inputLength < 0x0080) {
        outputArray[lengthOfOutput++] = (uint8_t)inputLength;
    } else if (inputLength < 0x0100) {
        outputArray[lengthOfOutput++] = 0x81;
        outputArray[lengthOfOutput++] = (uint8_t)inputLength;
    } else {
        outputArray[lengthOfOutput++] = 0x82;
        outputArray[lengthOfOutput++] = (uint8_t)(inputLength >> 8);
        outputArray[lengthOfOutput++] = (uint8_t)(inputLength & 0x00FF);
    }
    // value
    //memcpy(outputArray + lengthOfOutput, inputValue, inputLength);
    memmove(outputArray + lengthOfOutput, inputValue, inputLength);
    lengthOfOutput += inputLength;

    *outputArrayLength = lengthOfOutput;
    return lengthOfOutput;
}
void tlv_getTagLengthValueFromUnsignedCharArrayAsTlv(uint16_t* outputTag, uint8_t outputValue[], uint16_t* outputValueLength, uint8_t inputArray[], uint16_t inputArrayLength) {
	
	*outputTag = tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(inputArray);
	tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(outputValue, outputValueLength, inputArray);
}
void test_tlv_unsignedCharArrayAsTlv_setTagLengthValue() {
	uint8_t inputArray[] = {
	0x6F,	0x48,
					0x84,	0x07,	0xD3,0x64,0x00,0x00,0x01,0x00,0x01,
					0xA5,	0x3D,
									0x50,		0x05,	0x44,0x61,0x72,0x69,0x63,
									0x87,		0x01,	0x01,
									0x5F,0x2D,	0x02,	0x66,0x61,
									0x9F,0x11,	0x01,	0x06,
									0x9F,0x12,	0x0B,	0x50,0x72,0x65,0x66,0x65,0x72,0x20,0x4E,0x61,0x6D,0x65,
									0x9F,0x38,	0x08,	0xC7,0x05,0x9F,0x02,0x06,0x5F,0x2A,0x02,
									0xBF,0x0C,	0x0E,
														0x42,		0x03,	0x11,0x22,0x33,
														0x9F,0x0A,	0x01,	0x01,
														0x9F,0x4D,	0x02,	0x0B,0x0A
	};
	///*
	//6F	48
	//	84	07	D3640000010001
	//	A5	3D
	//		50		05	4461726963
	//		87		01	01
	//		5F2D	02	6661
	//		9F11	01 06
	//		9F12	0B 507265666572204E616D65
	//		9F38	08
	//				C7		05
	//				9F02	06
	//				5F2A	02
	//		BF0C	0E
	//				42		03	112233
	//				9F0A	01	01
	//				9F4D	02	0B0A
	//*/
	////unsignedCharArray_writeAsHexadecimal(stdout, inputArray, ARRAY_LENGTH(inputArray));
	uint16_t tag = 0x6f;
	uint8_t value[512];
	uint16_t valueLength = 0;
	uint8_t output[512];
	uint16_t outputLength=0;
	{
		//============================================================================================================
		uint16_t tag1 = 0x84;
		uint8_t value1[] = { 0xD3, 0x64, 0x00, 0x00, 0x01, 0x00, 0x01 };
		uint8_t output1[512];
		uint16_t output1Length = 0;
		tlv_setTagLengthValueInUnsignedCharArrayAsTlv(output1, &output1Length, tag1, value1, ARRAY_LENGTH(value1));
		////unsignedCharArray_writeAsHexadecimal(stdout, output1, output1Length);
		//============================================================================================================
		{
			memcpy(value + valueLength, output1, output1Length);
			valueLength += output1Length;
		}
		//============================================================================================================
		uint16_t tag2 = 0xa5;
		uint8_t value2[512] = { 0 };
		uint16_t value2Length = 0;
		uint8_t output2[512];
		uint16_t output2Length = 0;
		{
			uint16_t tag2_1 = 0x50;
			uint8_t value2_1[] = { 0x44,0x61,0x72,0x69,0x63, };
			uint8_t output2_1[512];
			uint16_t output2_1Length;
			tlv_setTagLengthValueInUnsignedCharArrayAsTlv(output2_1, &output2_1Length, tag2_1, value2_1, ARRAY_LENGTH(value2_1));
			////unsignedCharArray_writeAsHexadecimal(stdout, output2_1, output2_1Length);
			//----------------------------------------------------------------------------------
			{
				memcpy(value2 + value2Length, output2_1, output2_1Length);
				value2Length += output2_1Length;
			}
			//----------------------------------------------------------------------------------
			uint16_t tag2_2 = 0x87;
			uint8_t value2_2[] = { 0x01, };
			uint8_t output2_2[512];
			uint16_t output2_2Length;
			tlv_setTagLengthValueInUnsignedCharArrayAsTlv(output2_2, &output2_2Length, tag2_2, value2_2, ARRAY_LENGTH(value2_2));
			////unsignedCharArray_writeAsHexadecimal(stdout, output2_2, output2_2Length);
			//----------------------------------------------------------------------------------
			{
				memcpy(value2 + value2Length, output2_2, output2_2Length);
				value2Length += output2_2Length;
			}
			//----------------------------------------------------------------------------------
			uint16_t tag2_3 = 0x5f2d;
			uint8_t value2_3[] = { 0x66,0x61, };
			uint8_t output2_3[512];
			uint16_t output2_3Length;
			tlv_setTagLengthValueInUnsignedCharArrayAsTlv(output2_3, &output2_3Length, tag2_3, value2_3, ARRAY_LENGTH(value2_3));
			////unsignedCharArray_writeAsHexadecimal(stdout, output2_3, output2_3Length);
			//----------------------------------------------------------------------------------
			{
				memcpy(value2 + value2Length, output2_3, output2_3Length);
				value2Length += output2_3Length;
			}
			//----------------------------------------------------------------------------------
			uint16_t tag2_4 = 0x9f11;
			uint8_t value2_4[] = { 0x06 };
			uint8_t output2_4[512];
			uint16_t output2_4Length;
			tlv_setTagLengthValueInUnsignedCharArrayAsTlv(output2_4, &output2_4Length, tag2_4, value2_4, ARRAY_LENGTH(value2_4));
			////unsignedCharArray_writeAsHexadecimal(stdout, output2_4, output2_4Length);
			//----------------------------------------------------------------------------------
			{
				memcpy(value2 + value2Length, output2_4, output2_4Length);
				value2Length += output2_4Length;
			}
			//----------------------------------------------------------------------------------
			uint16_t tag2_5 = 0x9f12;
			uint8_t value2_5[] = { 0x50, 0x72, 0x65, 0x66, 0x65, 0x72, 0x20, 0x4E, 0x61, 0x6D, 0x65, };
			uint8_t output2_5[512];
			uint16_t output2_5Length;
			tlv_setTagLengthValueInUnsignedCharArrayAsTlv(output2_5, &output2_5Length, tag2_5, value2_5, ARRAY_LENGTH(value2_5));
			////unsignedCharArray_writeAsHexadecimal(stdout, output2_5, output2_5Length);
			//----------------------------------------------------------------------------------
			{
				memcpy(value2 + value2Length, output2_5, output2_5Length);
				value2Length += output2_5Length;
			}
			//----------------------------------------------------------------------------------
			uint16_t tag2_6 = 0x9f38;
			uint8_t value2_6[] = { 0xC7, 0x05, 0x9F, 0x02, 0x06, 0x5F, 0x2A, 0x02, };
			uint8_t output2_6[512];
			uint16_t output2_6Length;
			tlv_setTagLengthValueInUnsignedCharArrayAsTlv(output2_6, &output2_6Length, tag2_6, value2_6, ARRAY_LENGTH(value2_6));
			////unsignedCharArray_writeAsHexadecimal(stdout, output2_6, output2_6Length);
			//----------------------------------------------------------------------------------
			{
				memcpy(value2 + value2Length, output2_6, output2_6Length);
				value2Length += output2_6Length;
			}
			//----------------------------------------------------------------------------------
			uint16_t tag2_7 = 0xbf0c;
			uint8_t value2_7[512] = { 0 };
			uint16_t value2_7Length = 0;
			uint8_t output2_7[512];
			uint16_t output2_7Length = 0;
			{
				uint16_t tag2_7_1 = 0x42;
				uint8_t value2_7_1[] = { 0x11, 0x22, 0x33, };
				uint8_t output2_7_1[512];
				uint16_t output2_7_1Length;
				tlv_setTagLengthValueInUnsignedCharArrayAsTlv(output2_7_1, &output2_7_1Length, tag2_7_1, value2_7_1, ARRAY_LENGTH(value2_7_1));
				////unsignedCharArray_writeAsHexadecimal(stdout, output2_7_1, output2_7_1Length);
				//----------------------------------------------------------------------------------
				{
					memcpy(value2_7 + value2_7Length, output2_7_1, output2_7_1Length);
					value2_7Length += output2_7_1Length;
				}
				//----------------------------------------------------------------------------------
				uint16_t tag2_7_2 = 0x9f0a;
				uint8_t value2_7_2[] = { 0x01 };
				uint8_t output2_7_2[512];
				uint16_t output2_7_2Length;
				tlv_setTagLengthValueInUnsignedCharArrayAsTlv(output2_7_2, &output2_7_2Length, tag2_7_2, value2_7_2, ARRAY_LENGTH(value2_7_2));
				////unsignedCharArray_writeAsHexadecimal(stdout, output2_7_2, output2_7_2Length);
				//----------------------------------------------------------------------------------
				{
					memcpy(value2_7 + value2_7Length, output2_7_2, output2_7_2Length);
					value2_7Length += output2_7_2Length;
				}
				//----------------------------------------------------------------------------------
				uint16_t tag2_7_3 = 0x9f4d;
				uint8_t value2_7_3[] = { 0x0B, 0x0A };
				uint8_t output2_7_3[512];
				uint16_t output2_7_3Length;
				tlv_setTagLengthValueInUnsignedCharArrayAsTlv(output2_7_3, &output2_7_3Length, tag2_7_3, value2_7_3, ARRAY_LENGTH(value2_7_3));
				////unsignedCharArray_writeAsHexadecimal(stdout, output2_7_3, output2_7_3Length);
				//----------------------------------------------------------------------------------
				{
					memcpy(value2_7 + value2_7Length, output2_7_3, output2_7_3Length);
					value2_7Length += output2_7_3Length;
				}
				//----------------------------------------------------------------------------------
				////unsignedCharArray_writeAsHexadecimal(stdout, value2_7, value2_7Length);
				//----------------------------------------------------------------------------------
				tlv_setTagLengthValueInUnsignedCharArrayAsTlv(output2_7, &output2_7Length, tag2_7, value2_7, value2_7Length);
				////unsignedCharArray_writeAsHexadecimal(stdout, output2_7, output2_7Length);
			}
			//----------------------------------------------------------------------------------
			{
				memcpy(value2 + value2Length, output2_7, output2_7Length);
				value2Length += output2_7Length;
			}
			//----------------------------------------------------------------------------------
		}
		tlv_setTagLengthValueInUnsignedCharArrayAsTlv(output2, &output2Length, tag2, value2, value2Length);
		////unsignedCharArray_writeAsHexadecimal(stdout, output2, output2Length);
		//============================================================================================================
		{
			memcpy(value + valueLength, output2, output2Length);
			valueLength += output2Length;
		}
		//============================================================================================================
		////unsignedCharArray_writeAsHexadecimal(stdout, value, valueLength);
	}
	fprintf(stdout, "\n\n");
	tlv_setTagLengthValueInUnsignedCharArrayAsTlv(output, &outputLength, tag, value, valueLength);
	////unsignedCharArray_writeAsHexadecimal(stdout, output, outputLength);
	if (memcmp(inputArray, output, outputLength) == 0) {
		fprintf(stdout, "equals\n");
	}
	else {
		fprintf(stdout, "not equals\n");
	}
}
//===================================================================================================
uint8_t* tlv_unsignedCharArrayAsTlv_seekTagOnTlvWithoutChild(uint8_t outputArray[], int32_t* outputArrayLength, uint8_t inputArray[], uint16_t inputArrayLength, uint16_t searchTag) {
	uint8_t* pointerOfBytes;
	if (inputArray == NULL) {
		return NULL;
	}

	pointerOfBytes = inputArray;
	while (pointerOfBytes < inputArray + inputArrayLength) {
		if (tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(pointerOfBytes) == searchTag) {
			uint16_t totalLength = tlv_getTotalLengthOfTlvFromThisUnsignedCharArrayAsTlv(pointerOfBytes);
			memmove(outputArray, pointerOfBytes, totalLength);
			*outputArrayLength = totalLength;
			return pointerOfBytes;
		}
		pointerOfBytes += tlv_getTotalLengthOfTlvFromThisUnsignedCharArrayAsTlv(pointerOfBytes);
	}
	return NULL;
}
void test_tlv_unsignedCharArrayAsTlv_seekTagOnTlvWithoutChild(){
	uint8_t outputArray[50] = { 0 };
	int32_t outputArrayLength = 0;

	uint8_t inputArray[] = {
		0x5F,0x24,	0x03,	0x20,0x12,0x01,
		0x5F,0x25,	0x03,	0x17,0x12,0x01,
		0x5A,		0x08,	0x11,0x03,0x85,0x50,0x00,0x00,0x00,0x50,
		0x5F,0x34,	0x01,	0x00,
		0x9F,0x07,	0x02,	0xFF,0x00,
		0x8E,		0x0A,	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x03,
		0x9F,0x0D,	0x05,	0xBC,0x70,0x24,0x98,0x00,
		0x9F,0x0E,	0x05,	0x00,0x00,0x98,0x00,0x00,
		0x9F,0x0F,	0x05,	0xBC,0x70,0x24,0x88,0x00,
		0x5F,0x28,	0x02,	0x03,0x64,
		0x9F,0x42,	0x02,	0x03,0x64,
		0x8C,		0x1B,	0x9F,0x02,0x06,0x9F,0x03,0x06,0x9F,0x1A,0x02,0x95,0x05,
							0x5F,0x2A,0x02,0x9A,0x03,0x9C,0x01,0x9F,0x37,0x04,0x9F,
							0x35,0x01,0x9F,0x34,0x03,
		0x8D,		0x09,	0x91,0x10,0x8A,0x02,0x95,0x05,0x9F,0x37,0x04,
		0x9F,0x4A,	0x01,	0x82,
	};
	uint16_t searchTag[] = {
		0x70, 0x5F24, 0x5F25, 0x5A, 0x5F34, 0x9F07, 0x8E, 0x9F0D, 0x9F0E, 0x9F0F,	0x5F28, 0x9F42, 0x8C, 0x8D,	0x9F4A, };

	for (int32_t i = 0; i < ARRAY_LENGTH(searchTag); i++) {
		tlv_unsignedCharArrayAsTlv_seekTagOnTlvWithoutChild(outputArray, &outputArrayLength, inputArray, ARRAY_LENGTH(inputArray), searchTag[i]);
		////unsignedCharArray_writeAsHexadecimal(stdout, outputArray, outputArrayLength);
		fprintf(stdout, "-------------------\n");
	}
}
//===================================================================================================
void tlv_reset(Tlv* thisTlv) {
	thisTlv->tag = 0;
	thisTlv->length = 0;
	memset(thisTlv->value, 0, sizeof(thisTlv->value));
	tlv_child_reset(thisTlv);
}
void tlv_child_reset1(Tlv* thisTlv) {
	int32_t i;
	for (i = 0; i < TLV_MAXIMUM_LENGTH_OF_CHILD; i++) {
		thisTlv->child[i] = NULL;
	}
	thisTlv->numberOfChild = 0;
}
void tlv_child_reset(Tlv* thisTlv) {
	int32_t i;
	switch (thisTlv->numberOfChild) {
	case 0:
		for (i = 0; i < TLV_MAXIMUM_LENGTH_OF_CHILD; i++) {
			thisTlv->child[i] = NULL;
		}
		break;
	default:
		for (i = 0; i < thisTlv->numberOfChild; i++) {
			free(thisTlv->child[i]);
			thisTlv->child[i] = NULL;
		}
		break;
	}
	thisTlv->numberOfChild = 0;
}
Tlv* tlv_new1() {
	Tlv* tlv = (Tlv*)malloc(sizeof(Tlv));
	if (tlv == NULL) {
		return NULL;
	}
	tlv_reset(tlv);
	//tlv_child_reset(tlv);
	return tlv;
}
Tlv* tlv_new() {
	Tlv* tlv = (Tlv*)malloc(sizeof(Tlv));
	if (tlv == NULL) {
		return NULL;
	}
	tlv->numberOfChild = 0;
	tlv_reset(tlv);
	//tlv_child_reset(tlv);
	return tlv;
}
void tlv_delete1(Tlv* thisTlv) {
	if (thisTlv != NULL) {
		tlv_reset(thisTlv);
		//tlv_child_reset(thisTlv);
		for (int32_t i = 0; i < thisTlv->numberOfChild; i++) {
			free(thisTlv->child[i]);
		}
		free(thisTlv);
	}
}
void tlv_delete(Tlv* thisTlv) {
	if (thisTlv != NULL) {
		tlv_reset(thisTlv);
		free(thisTlv);
	}
}
uint8_t tlv_hasChild(Tlv* thisTlv) {
	if (thisTlv != NULL) {
		return tlv_tag_isConstructed(thisTlv->tag);
	}
	return 0;
}
void tlv_setTag(Tlv* thisTlv, uint16_t tag) {
	if (thisTlv != NULL) {
		thisTlv->tag = tag;
	}
}
uint16_t tlv_getTag(Tlv* thisTlv) {
	if (thisTlv != NULL) {
		return thisTlv->tag;
	}
	return 0;
}
uint16_t tlv_getLength(Tlv* thisTlv) {
	if (thisTlv != NULL) {
		return thisTlv->length;
	}
	return 0;
}
void tlv_setLength(Tlv* thisTlv, uint16_t length) {
	if (thisTlv != NULL) {
		thisTlv->length = length;
	}
}
void tlv_setValue(Tlv* thisTlv, uint8_t inputValue[], uint16_t inputValueLength) {
	if (thisTlv != NULL) {
		memset(thisTlv->value, 0, TLV_MAXIMUM_LENGTH_OF_VALUE);
		memmove(thisTlv->value, inputValue, inputValueLength);
		tlv_setLength(thisTlv, inputValueLength);
	}
}
uint16_t tlv_getValue(Tlv* thisTlv, uint8_t outputValue[], uint16_t* outputValueLength) {
	if (thisTlv != NULL) {
		uint16_t outputLength = tlv_getLength(thisTlv);
		memmove(outputValue, thisTlv->value, outputLength);
		*outputValueLength = outputLength;
		return outputLength;
	}
	return 0;
}
void tlv_setTlv(Tlv* thisTlv, uint16_t inputTag, uint8_t inputValue[], uint16_t inputValueLength) {
	if (thisTlv != NULL) {
		tlv_setTag(thisTlv, inputTag);
		tlv_setValue(thisTlv, inputValue, inputValueLength);
		tlv_child_reset(thisTlv);
	}
}
int32_t tlv_getNumberOfChild(Tlv* thisTlv) {
	if (thisTlv != NULL) {
		return thisTlv->numberOfChild;
	}
	return 0;
}
void tlv_child_setTlv(Tlv* thisTlv, uint16_t inputTag, uint8_t inputValue[], uint16_t inputValueLength) {
	if (thisTlv->numberOfChild < TLV_MAXIMUM_LENGTH_OF_CHILD) {
		if ((thisTlv->child[thisTlv->numberOfChild] = tlv_new()) != NULL) {
			//////unsignedCharArray_writeAsHexadecimal(stdout, inputValue, inputValueLength);
			memset(thisTlv->child[thisTlv->numberOfChild], 0, sizeof(Tlv));
			tlv_setTlv(thisTlv->child[thisTlv->numberOfChild], inputTag, inputValue, inputValueLength);
			thisTlv->numberOfChild++;
		}
	}
}
////complete these two functions 
//Tlv* tlv_createParrentTlv(uint16_t inputTag, uint8_t inputValue[], uint16_t inputValueLength) {
//	Tlv* parrentTlv = NULL;
//	if (parrentTlv = (Tlv*)malloc(sizeof(Tlv))) {
//		parrentTlv->tag = inputTag;
//		parrentTlv->length = inputValueLength;
//		memset(parrentTlv->value, NULL, TLV_MAXIMUM_LENGTH_OF_VALUE);
//		memmove(parrentTlv->value, inputValue, inputValueLength);
//		parrentTlv->numberOfChild = 0;
//
//		//for (int i = 0; i < TLV_MAXIMUM_LENGTH_OF_CHILD; i++) {
//		//	//memset(thisTlv->child[i], NULL, TLV_MAXIMUM_LENGTH_OF_CHILD);
//		//	memset(thisTlv->child, NULL, TLV_MAXIMUM_LENGTH_OF_CHILD);
//		//}
//		//thisTlv->numberOfChild = 0;		
//	}
//	return parrentTlv;
//}
//Tlv* tlv_addChildTlv(Tlv* parrentTlv, uint16_t inputTag, uint8_t inputValue[], uint16_t inputValueLength) {
//	Tlv* childTlv = NULL;
//	if (parrentTlv->numberOfChild < TLV_MAXIMUM_LENGTH_OF_CHILD) {
//		if (!(childTlv = tlv_createParrentTlv(inputTag, inputValue, inputValueLength))) {
//			return NULL;
//		}
//		parrentTlv->child[parrentTlv->numberOfChild++] = childTlv;
//	}
//	return childTlv;
//}

int32_t tlv_parseUnsingedCharArrayAsTlvs(Tlv outputTlv[], int32_t* outputTlvLength, uint8_t inputArrayAsTlv[], int32_t inputArrayAsTlvLength) {
	
	int32_t tlvs = tlv_howManyTlvsIsExistInUnsignedCharArrayAsTlv(inputArrayAsTlv, inputArrayAsTlvLength);
	for (int32_t i = 0; i < tlvs; i++) {
		uint8_t outputTlvArray[TLV_MAXIMUM_LENGTH_OF_VALUE] = { 0 };
		uint16_t outputTlvArrayLength = 0;
		tlv_getIndexOfTlvInUnsignedCharArrayAsTlv(outputTlvArray, &outputTlvArrayLength, inputArrayAsTlv, inputArrayAsTlvLength, i);
		{
			uint16_t tag = 0;
			uint8_t value[TLV_MAXIMUM_LENGTH_OF_VALUE] = { 0 };
			uint16_t valueLength = 0;
			tlv_getTagLengthValueFromUnsignedCharArrayAsTlv(&tag, value, &valueLength, outputTlvArray, outputTlvArrayLength);
			tlv_setTlv(&outputTlv[i], tag, value, valueLength);
		}		
		if (tlv_hasChild(&outputTlv[i]) == true) {
			//fprintf(stdout, "%hX is constructed\n", tlv_getTag(&outputTlv[i]));
			tlv_child_parse(&outputTlv[i]);
		}
		else {
			//fprintf(stdout, "%hX is not constructed\n", tlv_getTag(&outputTlv[i]));
		}
	}
	*outputTlvLength = tlvs;
	return tlvs;
}
void tlv_writeAsHexaDecimal(FILE* inputStream, Tlv* thisTlv) {
	fprintf(inputStream, "{tag: 0x%02hX\n", thisTlv->tag);
	fprintf(inputStream, "length: 0x%02hX\n", thisTlv->length);
	fprintf(inputStream, "value: ");
	//////unsignedCharArray_writeAsHexadecimal(inputStream, thisTlv->value, thisTlv->length);
	for (int32_t i = 0; i < thisTlv->length; i++) {
			fprintf(inputStream, "0x%02hhX, ", thisTlv->value[i]);
	}
	fprintf(inputStream, "\n");
	fprintf(inputStream, "numberOfChild: %d\n", thisTlv->numberOfChild);
	for (int32_t i = 0; i < thisTlv->numberOfChild; i++) {
		//fprintf(inputStream, "child tag[%d]: 0x%02hX\n", i, thisTlv->child[i]->tag);
		//fprintf(inputStream, "child length[%d]: 0x%02hX\n", i, thisTlv->child[i]->length);
		//fprintf(inputStream, "child value[%d]: ", i);
		//////unsignedCharArray_writeAsHexadecimal(inputStream, thisTlv->child[i]->value, thisTlv->child[i]->length);
		fprintf(stdout, "child %d: [\n", i);
		tlv_writeAsHexaDecimal(inputStream, thisTlv->child[i]);
		fprintf(inputStream, "]\n");
	}
	fprintf(inputStream, "}\n");	
}

void tlv_writeAsHexaDecimal2(FILE* inputStream, Tlv* thisTlv) {
	fprintf(inputStream, "{tag: %02hX, ", thisTlv->tag);
	fprintf(inputStream, "length: %02hX, ", thisTlv->length);
	fprintf(inputStream, "value: ");
	//////unsignedCharArray_writeAsHexadecimal(inputStream, thisTlv->value, thisTlv->length);
	for (int32_t i = 0; i < thisTlv->length; i++) {
			fprintf(inputStream, "%02hhX", thisTlv->value[i]);
	}
	fprintf(inputStream, ", ");
	fprintf(inputStream, "numberOfChild: %d, ", thisTlv->numberOfChild);
	for (int32_t i = 0; i < thisTlv->numberOfChild; i++) {
		//fprintf(inputStream, "child tag[%d]: 0x%02hX\n", i, thisTlv->child[i]->tag);
		//fprintf(inputStream, "child length[%d]: 0x%02hX\n", i, thisTlv->child[i]->length);
		//fprintf(inputStream, "child value[%d]: ", i);
		//////unsignedCharArray_writeAsHexadecimal(inputStream, thisTlv->child[i]->value, thisTlv->child[i]->length);
		fprintf(stdout, "child %d: [", i);
		tlv_writeAsHexaDecimal2(inputStream, thisTlv->child[i]);
		fprintf(inputStream, "]");
	}
	fprintf(inputStream, "}\n");
		
}
void tlv_child_parse(Tlv* thisTlv) {
	//parse childs
	{
		int32_t childTlvs = tlv_howManyTlvsIsExistInUnsignedCharArrayAsTlv(thisTlv->value, thisTlv->length);
		//fprintf(stdout, "tlv_getNumberOfChild: %d\n", tlv_getNumberOfChild(&outputTlv[i]));//must be deleted
		for (int32_t j = 0; j < childTlvs; j++) {
			//fprintf(stdout, "tlv_getIndexOfTlvInUnsignedCharArrayAsTlv: %d\n", j);
			uint16_t childTag = 0;
			uint8_t childOutputTlvArray[TLV_MAXIMUM_LENGTH_OF_VALUE] = { 0 };
			uint16_t childOutputTlvArrayLength = 0;
			tlv_getIndexOfTlvInUnsignedCharArrayAsTlv(childOutputTlvArray, &childOutputTlvArrayLength, thisTlv->value, thisTlv->length, j);
			//////unsignedCharArray_writeAsHexadecimal(stdout, childOutputTlvArray, childOutputTlvArrayLength);//must be deleted
			//fprintf(stdout, "\n\n");//must be deleted

			{
				uint16_t tag = 0;
				uint8_t value[TLV_MAXIMUM_LENGTH_OF_VALUE] = { 0 };
				uint16_t valueLength = 0;
				tlv_getTagLengthValueFromUnsignedCharArrayAsTlv(&tag, value, &valueLength, childOutputTlvArray, childOutputTlvArrayLength);
				tlv_child_setTlv(thisTlv, tag, value, valueLength);
			}
			if (tlv_hasChild(thisTlv->child[j]) == true) {
				tlv_child_parse(thisTlv->child[j]);
			}
		}
	}
}

Tlv* tlvArray_new(int32_t length) {
	Tlv* tlv = (Tlv*)malloc(length * sizeof(Tlv));
	if (tlv == NULL) {
		return NULL;
	}
	tlvArray_reset(tlv, length);
	return tlv;
}
void tlvArray_delete(Tlv* thisArray) {
	free(thisArray);
}
void tlvArray_reset(Tlv thisTlvArray[], int32_t thisTlvArrayLength) {
	int32_t i;
	for (i = 0; i < thisTlvArrayLength; i++) {
		tlv_reset(&thisTlvArray[i]);
	}
}

void test_tlv_unsignedCharArrayAsTlv_parse() {
	uint8_t inputArray[] = {
	0x70,	0x43,
					0x5F,0x20,	0x1A,	0x56,0x49,0x53,0x41,0x20,0x41,0x43,0x51,0x55,0x49,0x52,
										0x45,0x52,0x20,0x54,0x45,0x53,0x54,0x20,0x43,0x41,0x52,
										0x44,0x20,0x32,0x39,
					0x57,		0x11,	0x47,0x61,0x73,0x90,0x01,0x01,0x00,0x10,0xD1,0x01,0x22,
										0x01,0x11,0x43,0x87,0x80,0x89,
					0x9F,0x1F,	0x10,	0x31,0x31,0x34,0x33,0x38,0x30,0x30,0x37,
										0x38,0x30,0x30,0x30,0x30,0x30,0x30,0x30,
	/*
	70 EMV Proprietary Template
		5F20 Cardholder Name
			V I S A A C Q U I R E R T E S T C A R D 2 9
		57 Track 2 Equivalent Data
			4761739001010010D10122011143878089
		9F1F Track 1 Discretionary Data
			1 1 4 3 8 0 0 7 8 0 0 0 0 0 0 0
	*/
	//==============================================================================================
	0x70,	0x79,
					0x5F,0x24,	0x03,	0x20,0x12,0x01,
					0x5F,0x25,	0x03,	0x17,0x12,0x01,
					0x5A,		0x08,	0x11,0x03,0x85,0x50,0x00,0x00,0x00,0x50,
					0x5F,0x34,	0x01,	0x00,
					0x9F,0x07,	0x02,	0xFF,0x00,
					0x8E,		0x0A,	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x03,
					0x9F,0x0D,	0x05,	0xBC,0x70,0x24,0x98,0x00,
					0x9F,0x0E,	0x05,	0x00,0x00,0x98,0x00,0x00,
					0x9F,0x0F,	0x05,	0xBC,0x70,0x24,0x88,0x00,
					0x5F,0x28,	0x02,	0x03,0x64,
					0x9F,0x42,	0x02,	0x03,0x64,
					0x8C,		0x1B,	0x9F,0x02,0x06,0x9F,0x03,0x06,0x9F,0x1A,0x02,0x95,0x05,
										0x5F,0x2A,0x02,0x9A,0x03,0x9C,0x01,0x9F,0x37,0x04,0x9F,
										0x35,0x01,0x9F,0x34,0x03,
					0x8D,		0x09,	0x91,0x10,0x8A,0x02,0x95,0x05,0x9F,0x37,0x04,
					0x9F,0x4A,	0x01,	0x82,
	/*
		70 EMV Proprietary Template
			5F24 Application Expiration Date
				201201
			5F25 Application Effective Date
				171201
			5A Application Primary Account Number(PAN)
				1103855000000050
			5F34 Application Primary Account Number(PAN) Sequence Number
				00
			9F07 Application Usage Control
				FF00
			8E Cardholder Verification Method(CVM) List
				00000000000000000203
			9F0D Issuer Action Code � Default
				BC70249800
			9F0E Issuer Action Code � Denial
				0000980000
			9F0F Issuer Action Code � Online
				BC70248800
			5F28 Issuer Country Code
				0364
			9F42 Application Currency Code
				0364
			8C Card Risk Management Data Object List 1 (CDOL1)
				9F02069F03069F1A0295055F2A029A039C019F37049F35019F3403
			8D Card Risk Management Data Object List 2 (CDOL2)
				91108A0295059F3704
			9F4A Static Data Authentication Tag List
				82
	*/
	//==============================================================================================
	0x90,	0x00,
	/*
	90 Issuer Public Key Certificate
	*/
	//==============================================================================================
	0x6F,	0x48,
					0x84,		0x07,	0xD3,0x64,0x00,0x00,0x01,0x00,0x01,
					0xA5,		0x3D,
										0x50,		0x05,	0x44,0x61,0x72,0x69,0x63,
										0x87,		0x01,	0x01,
										0x5F,0x2D,	0x02,	0x66,0x61,
										0x9F,0x11,	0x01,	0x06,
										0x9F,0x12,	0x0B,	0x50,0x72,0x65,0x66,0x65,0x72,0x20,0x4E,0x61,
															0x6D,0x65,
										0x9F,0x38,	0x08,	0xC7,0x05,0x9F,0x02,0x06,0x5F,0x2A,0x02,
										0xBF,0x0C,	0x0E,
															0x42,		0x03,	0x11,0x22,0x33,
															0x9F,0x0A,	0x01,	0x01,
															0x9F,0x4D,	0x02,	0x0B,0x0A,
	/*
	6F	48
			84	07	D3640000010001
			A5	3D
					50		05	4461726963
					87		01	01
					5F2D	02	6661
					9F11	01	06
					9F12	0B	507265666572204E616D65
					9F38	08	C7059F02065F2A02
					BF0C	0E
								42		03	112233
								9F0A	01	01
								9F4D	02	0B0A
	*/
	//==============================================================================================
	0x84,	0x07,	0xD3,0x64,0x00,0x00,0x01,0x00,0x01,
	/*
	84	07	D3640000010001
	*/
	//==============================================================================================
	};
	Tlv outputTlv[100] = { 0 };
	int32_t outputTlvLength = 0;
	int32_t tlvs = tlv_parseUnsingedCharArrayAsTlvs(outputTlv, &outputTlvLength, inputArray, ARRAY_LENGTH(inputArray));
	for (int32_t i = 0; i < tlvs; i++) {
		fprintf(stdout, "===============================================================================\n");
		tlv_writeAsHexaDecimal(stdout, &outputTlv[i]);
		fprintf(stdout, "===============================================================================\n");
	}
}
bool tlv_findTag(Tlv* thisTlv, Tlv* outputTlv, uint16_t inputTag) {
	if (thisTlv != NULL) {
		//============================================================================================================
		tlv_reset(outputTlv);
		//============================================================================================================
		if (thisTlv->tag == inputTag) {
			tlv_setTag(outputTlv, thisTlv->tag);
			tlv_setValue(outputTlv, thisTlv->value, thisTlv->length);
			return true;
		}
		//============================================================================================================
		if (tlv_hasChild(thisTlv) == true) {
			int32_t j = 0;
			while (thisTlv->child[j] != NULL) {
				if (tlv_findTag(thisTlv->child[j], outputTlv, inputTag) == true) {
					return true;
				}
				j++;
			}
		}
		//============================================================================================================
		return false;
		//============================================================================================================
	}
	//============================================================================================================
	return false;
}
void test_tlv_findTag() {
	uint8_t inputArray[] = {
	0x70,	0x43,
					0x5F,0x20,	0x1A,	0x56,0x49,0x53,0x41,0x20,0x41,0x43,0x51,0x55,0x49,0x52,
										0x45,0x52,0x20,0x54,0x45,0x53,0x54,0x20,0x43,0x41,0x52,
										0x44,0x20,0x32,0x39,
					0x57,		0x11,	0x47,0x61,0x73,0x90,0x01,0x01,0x00,0x10,0xD1,0x01,0x22,
										0x01,0x11,0x43,0x87,0x80,0x89,
					0x9F,0x1F,	0x10,	0x31,0x31,0x34,0x33,0x38,0x30,0x30,0x37,
										0x38,0x30,0x30,0x30,0x30,0x30,0x30,0x30,
										/*
										70 EMV Proprietary Template
											5F20 Cardholder Name
												V I S A A C Q U I R E R T E S T C A R D 2 9
											57 Track 2 Equivalent Data
												4761739001010010D10122011143878089
											9F1F Track 1 Discretionary Data
												1 1 4 3 8 0 0 7 8 0 0 0 0 0 0 0
										*/
										//==============================================================================================
										0x70,	0x79,
														0x5F,0x24,	0x03,	0x20,0x12,0x01,
														0x5F,0x25,	0x03,	0x17,0x12,0x01,
														0x5A,		0x08,	0x11,0x03,0x85,0x50,0x00,0x00,0x00,0x50,
														0x5F,0x34,	0x01,	0x00,
														0x9F,0x07,	0x02,	0xFF,0x00,
														0x8E,		0x0A,	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x03,
														0x9F,0x0D,	0x05,	0xBC,0x70,0x24,0x98,0x00,
														0x9F,0x0E,	0x05,	0x00,0x00,0x98,0x00,0x00,
														0x9F,0x0F,	0x05,	0xBC,0x70,0x24,0x88,0x00,
														0x5F,0x28,	0x02,	0x03,0x64,
														0x9F,0x42,	0x02,	0x03,0x64,
														0x8C,		0x1B,	0x9F,0x02,0x06,0x9F,0x03,0x06,0x9F,0x1A,0x02,0x95,0x05,
																			0x5F,0x2A,0x02,0x9A,0x03,0x9C,0x01,0x9F,0x37,0x04,0x9F,
																			0x35,0x01,0x9F,0x34,0x03,
														0x8D,		0x09,	0x91,0x10,0x8A,0x02,0x95,0x05,0x9F,0x37,0x04,
														0x9F,0x4A,	0x01,	0x82,
														/*
															70 EMV Proprietary Template
																5F24 Application Expiration Date
																	201201
																5F25 Application Effective Date
																	171201
																5A Application Primary Account Number(PAN)
																	1103855000000050
																5F34 Application Primary Account Number(PAN) Sequence Number
																	00
																9F07 Application Usage Control
																	FF00
																8E Cardholder Verification Method(CVM) List
																	00000000000000000203
																9F0D Issuer Action Code � Default
																	BC70249800
																9F0E Issuer Action Code � Denial
																	0000980000
																9F0F Issuer Action Code � Online
																	BC70248800
																5F28 Issuer Country Code
																	0364
																9F42 Application Currency Code
																	0364
																8C Card Risk Management Data Object List 1 (CDOL1)
																	9F02069F03069F1A0295055F2A029A039C019F37049F35019F3403
																8D Card Risk Management Data Object List 2 (CDOL2)
																	91108A0295059F3704
																9F4A Static Data Authentication Tag List
																	82
														*/
														//==============================================================================================
														0x90,	0x00,
														/*
														90 Issuer Public Key Certificate
														*/
														//==============================================================================================
														0x6F,	0x48,
																		0x84,		0x07,	0xD3,0x64,0x00,0x00,0x01,0x00,0x01,
																		0xA5,		0x3D,
																							0x50,		0x05,	0x44,0x61,0x72,0x69,0x63,
																							0x87,		0x01,	0x01,
																							0x5F,0x2D,	0x02,	0x66,0x61,
																							0x9F,0x11,	0x01,	0x06,
																							0x9F,0x12,	0x0B,	0x50,0x72,0x65,0x66,0x65,0x72,0x20,0x4E,0x61,
																												0x6D,0x65,
																							0x9F,0x38,	0x08,	0xC7,0x05,0x9F,0x02,0x06,0x5F,0x2A,0x02,
																							0xBF,0x0C,	0x0E,
																												0x42,		0x03,	0x11,0x22,0x33,
																												0x9F,0x0A,	0x01,	0x01,
																												0x9F,0x4D,	0x02,	0x0B,0x0A,
																												/*
																												6F	48
																														84	07	D3640000010001
																														A5	3D
																																50		05	4461726963
																																87		01	01
																																5F2D	02	6661
																																9F11	01	06
																																9F12	0B	507265666572204E616D65
																																9F38	08	C7059F02065F2A02
																																BF0C	0E
																																			42		03	112233
																																			9F0A	01	01
																																			9F4D	02	0B0A
																												*/
																												//==============================================================================================
																												0x84,	0x07,	0xD3,0x64,0x00,0x00,0x01,0x00,0x01,
																												/*
																												84	07	D3640000010001
																												*/
																												//==============================================================================================
	};

	Tlv outputTlv[20] = { 0 };
	int32_t outputTlvLength = 0;
	tlv_parseUnsingedCharArrayAsTlvs(outputTlv, &outputTlvLength, inputArray, ARRAY_LENGTH(inputArray));

	Tlv foundTlvByTag;
	uint16_t searchedTag = 0x0000;
	int8_t outputHexString[1000 + 1] = { 0 };

	searchedTag = 0x008e;
	for (int32_t i = 0; i < outputTlvLength; i++) {
		tlv_reset(&foundTlvByTag);
		tlv_findTag(&outputTlv[i], &foundTlvByTag, searchedTag);
		tlv_writeAsHexaDecimal(stdout, &foundTlvByTag);
		tlv_convertToHexString(&foundTlvByTag, outputHexString);
		fprintf(stdout, "%s\n", outputHexString);
	}
}

void tlv_findTagsListFromThisUnsignedCharArrayAsTlv(Tlv outputTlvs[], int32_t* outputTlvsLength, uint8_t inputTlvArray[], int32_t inputTlvArrayLength, uint16_t inputTagsArray[], int32_t inputTagsArrayLength) {

	int32_t numberOfOutputTlvs = 0;
	if (inputTlvArray == NULL) {
		*outputTlvsLength = 0;
		return;
	}
	if (inputTlvArrayLength == 0) {
		*outputTlvsLength = 0;
		return;
	}
	//================================================================================================================
	if (inputTagsArray == NULL) {
		*outputTlvsLength = 0;
		return;
	}
	if (inputTagsArrayLength == 0) {
		*outputTlvsLength = 0;
		return;
	}
	//================================================================================================================
	if (outputTlvs == NULL) {
		*outputTlvsLength = 0;
		return;
	}
	//================================================================================================================
#define TLV_ARRAY_MAXIMUM_LENGTH	100
	Tlv* outputParsedTlvs = (Tlv*)malloc(TLV_ARRAY_MAXIMUM_LENGTH * sizeof(Tlv));//Tlv outputParsedTlvs[ARRAY_LENGTH(TLV_ARRAY_MAXIMUM_LENGTH)];
	int32_t outputParsedTlvsLength = 0;
	if (outputParsedTlvs == NULL) {
		return;
	}
	else {
		for (int32_t i = 0; i < TLV_ARRAY_MAXIMUM_LENGTH; i++) {
			tlv_reset(&outputParsedTlvs[i]);
		}
		//============================================================================================================
		tlv_parseUnsingedCharArrayAsTlvs(outputParsedTlvs, &outputParsedTlvsLength, inputTlvArray, inputTlvArrayLength);
		for (int32_t i = 0; i < outputParsedTlvsLength; i++) {
			for (int32_t j = 0; j < inputTagsArrayLength; j++) {
				Tlv foundTlv = { 0 };
				fprintf(stdout, "i: %d, j: %d\n", i, j);
				if (tlv_findTag(&outputParsedTlvs[i], &foundTlv, inputTagsArray[j]) == true) {
					//tlv_writeAsHexaDecimal(stdout, &foundTlv);

					//memcpy(&outputTlvs[numberOfOutputTlvs++], &foundTlv, sizeof(foundTlv));
					outputTlvs[numberOfOutputTlvs++] = foundTlv;
					//fprintf(stdout, "Found\n");//return
				}
				else {
					//fprintf(stdout, "Not found\n");
				}
				//fprintf(stdout, "-------------------------\n");
			}
			//fprintf(stdout, "==============================================\n");
		}
		//============================================================================================================
		free(outputParsedTlvs);
		*outputTlvsLength = numberOfOutputTlvs;
	}
}
void test_tlv_unsignedCharArrayAsTlv_findTagsList() {
	uint8_t inputArray[] = {
		0x70,	0x43,
					0x5F,0x20,	0x1A,	0x56,0x49,0x53,0x41,0x20,0x41,0x43,0x51,0x55,0x49,0x52,
										0x45,0x52,0x20,0x54,0x45,0x53,0x54,0x20,0x43,0x41,0x52,
										0x44,0x20,0x32,0x39,
					0x57,		0x11,	0x47,0x61,0x73,0x90,0x01,0x01,0x00,0x10,0xD1,0x01,0x22,
										0x01,0x11,0x43,0x87,0x80,0x89,
					0x9F,0x1F,	0x10,	0x31,0x31,0x34,0x33,0x38,0x30,0x30,0x37,
										0x38,0x30,0x30,0x30,0x30,0x30,0x30,0x30,
										/*
										70 EMV Proprietary Template
											5F20 Cardholder Name
												V I S A A C Q U I R E R T E S T C A R D 2 9
											57 Track 2 Equivalent Data
												4761739001010010D10122011143878089
											9F1F Track 1 Discretionary Data
												1 1 4 3 8 0 0 7 8 0 0 0 0 0 0 0
										*/
										//==============================================================================================
										0x70,	0x79,
														0x5F,0x24,	0x03,	0x20,0x12,0x01,
														0x5F,0x25,	0x03,	0x17,0x12,0x01,
														0x5A,		0x08,	0x11,0x03,0x85,0x50,0x00,0x00,0x00,0x50,
														0x5F,0x34,	0x01,	0x00,
														0x9F,0x07,	0x02,	0xFF,0x00,
														0x8E,		0x0A,	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x03,
														0x9F,0x0D,	0x05,	0xBC,0x70,0x24,0x98,0x00,
														0x9F,0x0E,	0x05,	0x00,0x00,0x98,0x00,0x00,
														0x9F,0x0F,	0x05,	0xBC,0x70,0x24,0x88,0x00,
														0x5F,0x28,	0x02,	0x03,0x64,
														0x9F,0x42,	0x02,	0x03,0x64,
														0x8C,		0x1B,	0x9F,0x02,0x06,0x9F,0x03,0x06,0x9F,0x1A,0x02,0x95,0x05,
																			0x5F,0x2A,0x02,0x9A,0x03,0x9C,0x01,0x9F,0x37,0x04,0x9F,
																			0x35,0x01,0x9F,0x34,0x03,
														0x8D,		0x09,	0x91,0x10,0x8A,0x02,0x95,0x05,0x9F,0x37,0x04,
														0x9F,0x4A,	0x01,	0x82,
														/*
															70 EMV Proprietary Template
																5F24 Application Expiration Date
																	201201
																5F25 Application Effective Date
																	171201
																5A Application Primary Account Number(PAN)
																	1103855000000050
																5F34 Application Primary Account Number(PAN) Sequence Number
																	00
																9F07 Application Usage Control
																	FF00
																8E Cardholder Verification Method(CVM) List
																	00000000000000000203
																9F0D Issuer Action Code � Default
																	BC70249800
																9F0E Issuer Action Code � Denial
																	0000980000
																9F0F Issuer Action Code � Online
																	BC70248800
																5F28 Issuer Country Code
																	0364
																9F42 Application Currency Code
																	0364
																8C Card Risk Management Data Object List 1 (CDOL1)
																	9F02069F03069F1A0295055F2A029A039C019F37049F35019F3403
																8D Card Risk Management Data Object List 2 (CDOL2)
																	91108A0295059F3704
																9F4A Static Data Authentication Tag List
																	82
														*/
														//==============================================================================================
														0x90,	0x00,
														/*
														90 Issuer Public Key Certificate
														*/
														//==============================================================================================
														0x6F,	0x48,
																		0x84,		0x07,	0xD3,0x64,0x00,0x00,0x01,0x00,0x01,
																		0xA5,		0x3D,
																							0x50,		0x05,	0x44,0x61,0x72,0x69,0x63,
																							0x87,		0x01,	0x01,
																							0x5F,0x2D,	0x02,	0x66,0x61,
																							0x9F,0x11,	0x01,	0x06,
																							0x9F,0x12,	0x0B,	0x50,0x72,0x65,0x66,0x65,0x72,0x20,0x4E,0x61,
																												0x6D,0x65,
																							0x9F,0x38,	0x08,	0xC7,0x05,0x9F,0x02,0x06,0x5F,0x2A,0x02,
																							0xBF,0x0C,	0x0E,
																												0x42,		0x03,	0x11,0x22,0x33,
																												0x9F,0x0A,	0x01,	0x01,
																												0x9F,0x4D,	0x02,	0x0B,0x0A,
																												/*
																												6F	48
																														84	07	D3640000010001
																														A5	3D
																																50		05	4461726963
																																87		01	01
																																5F2D	02	6661
																																9F11	01	06
																																9F12	0B	507265666572204E616D65
																																9F38	08	C7059F02065F2A02
																																BF0C	0E
																																			42		03	112233
																																			9F0A	01	01
																																			9F4D	02	0B0A
																												*/
																												//==============================================================================================
																												0x84,	0x07,	0xD3,0x64,0x00,0x00,0x01,0x00,0x01,
																												/*
																												84	07	D3640000010001
																												*/
																												//==============================================================================================
	};
	uint16_t inputTagsListArray[] = { 0x5F34, 0x82, 0x84, 0x9F08, 0x9F10, 0x9F26, 0x9F27, 0x9F36 };
	//Tlv outputTlvs[8] = { 0 };
	Tlv* outputTlvs = (Tlv*)malloc(ARRAY_LENGTH(inputTagsListArray) * sizeof(Tlv));//Tlv outputTlvs[ARRAY_LENGTH(inputTagsListArray)];
	int32_t outputTlvsLength = 0;
	if (outputTlvs == NULL) {
		return;
	}
	else {
		for (int32_t i = 0; i < ARRAY_LENGTH(inputTagsListArray); i++) {
			tlv_reset(&outputTlvs[i]);
		}
		//============================================================================================================
		tlv_findTagsListFromThisUnsignedCharArrayAsTlv(outputTlvs, &outputTlvsLength, inputArray, ARRAY_LENGTH(inputArray), inputTagsListArray, ARRAY_LENGTH(inputTagsListArray));
		fprintf(stdout, "\n");
		for (int32_t i = 0; i < outputTlvsLength; i++) {
			tlv_writeAsHexaDecimal(stdout, &outputTlvs[i]);
		}
		//============================================================================================================
		free(outputTlvs);
		//============================================================================================================
	}
}


void test_tlv_findTlvOfTag() {
	uint8_t inputArray[] = {
	0x70,	0x43,
					0x5F,0x20,	0x1A,	0x56,0x49,0x53,0x41,0x20,0x41,0x43,0x51,0x55,0x49,0x52,
										0x45,0x52,0x20,0x54,0x45,0x53,0x54,0x20,0x43,0x41,0x52,
										0x44,0x20,0x32,0x39,
					0x57,		0x11,	0x47,0x61,0x73,0x90,0x01,0x01,0x00,0x10,0xD1,0x01,0x22,
										0x01,0x11,0x43,0x87,0x80,0x89,
					0x9F,0x1F,	0x10,	0x31,0x31,0x34,0x33,0x38,0x30,0x30,0x37,
										0x38,0x30,0x30,0x30,0x30,0x30,0x30,0x30,
	/*
	70 EMV Proprietary Template
		5F20 Cardholder Name
			V I S A A C Q U I R E R T E S T C A R D 2 9
		57 Track 2 Equivalent Data
			4761739001010010D10122011143878089
		9F1F Track 1 Discretionary Data
			1 1 4 3 8 0 0 7 8 0 0 0 0 0 0 0
	*/
	//==============================================================================================
	0x70,	0x79,
					0x5F,0x24,	0x03,	0x20,0x12,0x01,
					0x5F,0x25,	0x03,	0x17,0x12,0x01,
					0x5A,		0x08,	0x11,0x03,0x85,0x50,0x00,0x00,0x00,0x50,
					0x5F,0x34,	0x01,	0x00,
					0x9F,0x07,	0x02,	0xFF,0x00,
					0x8E,		0x0A,	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x03,
					0x9F,0x0D,	0x05,	0xBC,0x70,0x24,0x98,0x00,
					0x9F,0x0E,	0x05,	0x00,0x00,0x98,0x00,0x00,
					0x9F,0x0F,	0x05,	0xBC,0x70,0x24,0x88,0x00,
					0x5F,0x28,	0x02,	0x03,0x64,
					0x9F,0x42,	0x02,	0x03,0x64,
					0x8C,		0x1B,	0x9F,0x02,0x06,0x9F,0x03,0x06,0x9F,0x1A,0x02,0x95,0x05,
										0x5F,0x2A,0x02,0x9A,0x03,0x9C,0x01,0x9F,0x37,0x04,0x9F,
										0x35,0x01,0x9F,0x34,0x03,
					0x8D,		0x09,	0x91,0x10,0x8A,0x02,0x95,0x05,0x9F,0x37,0x04,
					0x9F,0x4A,	0x01,	0x82,
	/*
		70 EMV Proprietary Template
			5F24 Application Expiration Date
				201201
			5F25 Application Effective Date
				171201
			5A Application Primary Account Number(PAN)
				1103855000000050
			5F34 Application Primary Account Number(PAN) Sequence Number
				00
			9F07 Application Usage Control
				FF00
			8E Cardholder Verification Method(CVM) List
				00000000000000000203
			9F0D Issuer Action Code � Default
				BC70249800
			9F0E Issuer Action Code � Denial
				0000980000
			9F0F Issuer Action Code � Online
				BC70248800
			5F28 Issuer Country Code
				0364
			9F42 Application Currency Code
				0364
			8C Card Risk Management Data Object List 1 (CDOL1)
				9F02069F03069F1A0295055F2A029A039C019F37049F35019F3403
			8D Card Risk Management Data Object List 2 (CDOL2)
				91108A0295059F3704
			9F4A Static Data Authentication Tag List
				82
	*/
	//==============================================================================================
	0x90,	0x00,
	/*
	90 Issuer Public Key Certificate
	*/
	//==============================================================================================
	0x6F,	0x48,
					0x84,		0x07,	0xD3,0x64,0x00,0x00,0x01,0x00,0x01,
					0xA5,		0x3D,
										0x50,		0x05,	0x44,0x61,0x72,0x69,0x63,
										0x87,		0x01,	0x01,
										0x5F,0x2D,	0x02,	0x66,0x61,
										0x9F,0x11,	0x01,	0x06,
										0x9F,0x12,	0x0B,	0x50,0x72,0x65,0x66,0x65,0x72,0x20,0x4E,0x61,
															0x6D,0x65,
										0x9F,0x38,	0x08,	0xC7,0x05,0x9F,0x02,0x06,0x5F,0x2A,0x02,
										0xBF,0x0C,	0x0E,
															0x42,		0x03,	0x11,0x22,0x33,
															0x9F,0x0A,	0x01,	0x01,
															0x9F,0x4D,	0x02,	0x0B,0x0A,
	/*
	6F	48
			84	07	D3640000010001
			A5	3D
					50		05	4461726963
					87		01	01
					5F2D	02	6661
					9F11	01	06
					9F12	0B	507265666572204E616D65
					9F38	08	C7059F02065F2A02
					BF0C	0E
								42		03	112233
								9F0A	01	01
								9F4D	02	0B0A
	*/
	//==============================================================================================
	0x84,	0x07,	0xD3,0x64,0x00,0x00,0x01,0x00,0x01,
	/*
	84	07	D3640000010001
	*/
	//==============================================================================================
	};

	//------------------------------------------------------------------------------------
	Tlv outputTlv[100] = { 0 };
	int32_t outputTlvLength = 0;
	fprintf(stdout, "==========================================================================\n");
	tlv_parseUnsingedCharArrayAsTlvs(outputTlv, &outputTlvLength, inputArray, ARRAY_LENGTH(inputArray));
	for (int32_t i = 0; i < outputTlvLength; i++) {
		fprintf(stdout, "===============================================================================\n");
		tlv_writeAsHexaDecimal(stdout, &outputTlv[i]);
		fprintf(stdout, "===============================================================================\n");
	}
	fprintf(stdout, "===============================================================================\n");

	uint16_t tagsList[] = {
		0x70,	0x5f20, 0x57,	0x9f1f,	0x70,	0x5F24,	0x5F25,	0x5A,	0x5F34,	0x9F07,
		0x8E,	0x9F0D, 0x9F0E,	0x9F0F, 0x5F28, 0x9F42, 0x8C,	0x8D,	0x9F4A,	0x90,
		0x6F,	0x84,	0xA5,	0x50,	0x87,	0x5F2D, 0x9F11,	0x9F12,	0x9F38,	0xBF0C,
		0x42,	0x9F0A,	0x9F4D,	0x84, };

	Tlv foundTlvByTags = { 0 };

	for (int32_t i = 0; i < outputTlvLength; i++) {
		for (int32_t j = 0; j < ARRAY_LENGTH(tagsList); j++) {
			fprintf(stdout, "i: %d, j: %d\n", i, j);
			if (tlv_findTag(&outputTlv[i], &foundTlvByTags, tagsList[j]) == true) {
				tlv_writeAsHexaDecimal(stdout, &foundTlvByTags);
				fprintf(stdout, "Found\n");//return
			}
			else {
				fprintf(stdout, "Not found\n");
			}
			fprintf(stdout, "==============================================\n");
		}
	}
}
int8_t* tlv_convertToHexString(Tlv* thisTlv, int8_t* outputHexString) {
	if (thisTlv != NULL) {
		//============================================================================================================
		int8_t hexString[2000 + 1] = { 0 };
		//============================================================================================================
		if (tlv_getTag(thisTlv) > 0xFF) {
			unsignedShort_convertToHexString(hexString + strlen(hexString), tlv_getTag(thisTlv));
		}
		else {
			unsignedChar_convertToHexString(hexString + strlen(hexString), tlv_getTag(thisTlv));
		}
		//============================================================================================================
		if (tlv_getLength(thisTlv) > 0xFF) {
			unsignedShort_convertToHexString(hexString + strlen(hexString), tlv_getLength(thisTlv));
		}
		else {
			unsignedChar_convertToHexString(hexString + strlen(hexString), tlv_getLength(thisTlv));
		}
		//============================================================================================================
		unsignedCharArray_convertToHexString(hexString + strlen(hexString), thisTlv->value, tlv_getLength(thisTlv));
		//============================================================================================================
		strcpy(outputHexString, hexString);
		//============================================================================================================
		return outputHexString;
	}
	return NULL;
}

bool tlv_getHexStringOfTagInThisUnsignedCharArrayAsTlv(int8_t* outputHexString, uint8_t inputArray[], int32_t inputArrayLength, uint16_t searchedTag) {
	Tlv outputTlv[20] = { 0 };
	int32_t outputTlvLength = 0;
	tlv_parseUnsingedCharArrayAsTlvs(outputTlv, &outputTlvLength, inputArray, inputArrayLength);
	for (int32_t i = 0; i < outputTlvLength; i++) {
		Tlv foundTlvByTag;
		tlv_reset(&foundTlvByTag);
		if (tlv_findTag(&outputTlv[i], &foundTlvByTag, searchedTag) == true) {
			tlv_convertToHexString(&foundTlvByTag, outputHexString);
			return true;
		}
		tlv_convertToHexString(&foundTlvByTag, outputHexString);
	}
	return false;
}
void test_tlv_unsignedCharArrayAsTlv_getHexStringOfTag() {
	uint8_t inputArray[] = {
	0x70,	0x43,
					0x5F,0x20,	0x1A,	0x56,0x49,0x53,0x41,0x20,0x41,0x43,0x51,0x55,0x49,0x52,
										0x45,0x52,0x20,0x54,0x45,0x53,0x54,0x20,0x43,0x41,0x52,
										0x44,0x20,0x32,0x39,
					0x57,		0x11,	0x47,0x61,0x73,0x90,0x01,0x01,0x00,0x10,0xD1,0x01,0x22,
										0x01,0x11,0x43,0x87,0x80,0x89,
					0x9F,0x1F,	0x10,	0x31,0x31,0x34,0x33,0x38,0x30,0x30,0x37,
										0x38,0x30,0x30,0x30,0x30,0x30,0x30,0x30,
										/*
										70 EMV Proprietary Template
											5F20 Cardholder Name
												V I S A A C Q U I R E R T E S T C A R D 2 9
											57 Track 2 Equivalent Data
												4761739001010010D10122011143878089
											9F1F Track 1 Discretionary Data
												1 1 4 3 8 0 0 7 8 0 0 0 0 0 0 0
										*/
										//==============================================================================================
										0x70,	0x79,
														0x5F,0x24,	0x03,	0x20,0x12,0x01,
														0x5F,0x25,	0x03,	0x17,0x12,0x01,
														0x5A,		0x08,	0x11,0x03,0x85,0x50,0x00,0x00,0x00,0x50,
														0x5F,0x34,	0x01,	0x00,
														0x9F,0x07,	0x02,	0xFF,0x00,
														0x8E,		0x0A,	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x03,
														0x9F,0x0D,	0x05,	0xBC,0x70,0x24,0x98,0x00,
														0x9F,0x0E,	0x05,	0x00,0x00,0x98,0x00,0x00,
														0x9F,0x0F,	0x05,	0xBC,0x70,0x24,0x88,0x00,
														0x5F,0x28,	0x02,	0x03,0x64,
														0x9F,0x42,	0x02,	0x03,0x64,
														0x8C,		0x1B,	0x9F,0x02,0x06,0x9F,0x03,0x06,0x9F,0x1A,0x02,0x95,0x05,
																			0x5F,0x2A,0x02,0x9A,0x03,0x9C,0x01,0x9F,0x37,0x04,0x9F,
																			0x35,0x01,0x9F,0x34,0x03,
														0x8D,		0x09,	0x91,0x10,0x8A,0x02,0x95,0x05,0x9F,0x37,0x04,
														0x9F,0x4A,	0x01,	0x82,
														/*
															70 EMV Proprietary Template
																5F24 Application Expiration Date
																	201201
																5F25 Application Effective Date
																	171201
																5A Application Primary Account Number(PAN)
																	1103855000000050
																5F34 Application Primary Account Number(PAN) Sequence Number
																	00
																9F07 Application Usage Control
																	FF00
																8E Cardholder Verification Method(CVM) List
																	00000000000000000203
																9F0D Issuer Action Code � Default
																	BC70249800
																9F0E Issuer Action Code � Denial
																	0000980000
																9F0F Issuer Action Code � Online
																	BC70248800
																5F28 Issuer Country Code
																	0364
																9F42 Application Currency Code
																	0364
																8C Card Risk Management Data Object List 1 (CDOL1)
																	9F02069F03069F1A0295055F2A029A039C019F37049F35019F3403
																8D Card Risk Management Data Object List 2 (CDOL2)
																	91108A0295059F3704
																9F4A Static Data Authentication Tag List
																	82
														*/
														//==============================================================================================
														0x90,	0x00,
														/*
														90 Issuer Public Key Certificate
														*/
														//==============================================================================================
														0x6F,	0x48,
																		0x84,		0x07,	0xD3,0x64,0x00,0x00,0x01,0x00,0x01,
																		0xA5,		0x3D,
																							0x50,		0x05,	0x44,0x61,0x72,0x69,0x63,
																							0x87,		0x01,	0x01,
																							0x5F,0x2D,	0x02,	0x66,0x61,
																							0x9F,0x11,	0x01,	0x06,
																							0x9F,0x12,	0x0B,	0x50,0x72,0x65,0x66,0x65,0x72,0x20,0x4E,0x61,
																												0x6D,0x65,
																							0x9F,0x38,	0x08,	0xC7,0x05,0x9F,0x02,0x06,0x5F,0x2A,0x02,
																							0xBF,0x0C,	0x0E,
																												0x42,		0x03,	0x11,0x22,0x33,
																												0x9F,0x0A,	0x01,	0x01,
																												0x9F,0x4D,	0x02,	0x0B,0x0A,
																												/*
																												6F	48
																														84	07	D3640000010001
																														A5	3D
																																50		05	4461726963
																																87		01	01
																																5F2D	02	6661
																																9F11	01	06
																																9F12	0B	507265666572204E616D65
																																9F38	08	C7059F02065F2A02
																																BF0C	0E
																																			42		03	112233
																																			9F0A	01	01
																																			9F4D	02	0B0A
																												*/
																												//==============================================================================================
																												0x84,	0x07,	0xD3,0x64,0x00,0x00,0x01,0x00,0x01,
																												/*
																												84	07	D3640000010001
																												*/
																												//==============================================================================================
	};
	int8_t output[1000] = { 0 };
	tlv_getHexStringOfTagInThisUnsignedCharArrayAsTlv(output, inputArray, ARRAY_LENGTH(inputArray), 0x9F4D);
	fprintf(stdout, "%s\n", output);
}




int32_t tlvArray_findFirstElementByTag(Tlv* outputTlv, Tlv thisTlvArray[], int32_t thisTlvArrayLength, uint16_t searchTag) {
	int32_t i;
	for (i = 0; i < thisTlvArrayLength; i++) {
		if (tlv_getTag(&thisTlvArray[i]) == searchTag) {
			memmove(outputTlv, &thisTlvArray[i], sizeof(Tlv));
			//f = outputTlvs[i];
			return i;
		}
	}
	return -1;
}
int32_t tlvArray_findLastElementByTag(Tlv* outputTlv, Tlv thisTlvArray[], int32_t thisTlvArrayLength, uint16_t searchTag) {
	int32_t i;
	for (i = thisTlvArrayLength; i >= 0; i--) {
		//if (thisTlvArray[i].tag == searchTag) {
		if (tlv_getTag(&thisTlvArray[i]) == searchTag) {
			memmove(outputTlv, &thisTlvArray[i], sizeof(Tlv));
			//f = outputTlvs[i];
			return i;
		}
	}
	return -1;
}
bool tlv_equals(Tlv* thisTlv, Tlv* tlv) {
	if (thisTlv == NULL && tlv == NULL) {
		return true;
	}
	//==================================================
	if (thisTlv == NULL || tlv == NULL) {
		return false;
	}
	//==================================================
	if (thisTlv == tlv) {
		return true;
	}
	//==================================================
	return (memcmp(thisTlv, tlv, sizeof(*thisTlv)) == 0) ? true : false;
}

void test_tlvArray_findElementByTagAndEquals() {
	uint8_t inputArray[] = {

	0x70,	0x43,
					0x5F,0x20,	0x1A,	0x56,0x49,0x53,0x41,0x20,0x41,0x43,0x51,0x55,0x49,0x52,
										0x45,0x52,0x20,0x54,0x45,0x53,0x54,0x20,0x43,0x41,0x52,
										0x44,0x20,0x32,0x39,
					0x57,		0x11,	0x47,0x61,0x73,0x90,0x01,0x01,0x00,0x10,0xD1,0x01,0x22,
										0x01,0x11,0x43,0x87,0x80,0x89,
					0x9F,0x1F,	0x10,	0x31,0x31,0x34,0x33,0x38,0x30,0x30,0x37,
										0x38,0x30,0x30,0x30,0x30,0x30,0x30,0x30,
										/*
										70 EMV Proprietary Template
											5F20 Cardholder Name
												V I S A A C Q U I R E R T E S T C A R D 2 9
											57 Track 2 Equivalent Data
												4761739001010010D10122011143878089
											9F1F Track 1 Discretionary Data
												1 1 4 3 8 0 0 7 8 0 0 0 0 0 0 0
										*/
										//==============================================================================================
										0x70,	0x79,
														0x5F,0x24,	0x03,	0x20,0x12,0x01,
														0x5F,0x25,	0x03,	0x17,0x12,0x01,
														0x5A,		0x08,	0x11,0x03,0x85,0x50,0x00,0x00,0x00,0x50,
														0x5F,0x34,	0x01,	0x00,
														0x9F,0x07,	0x02,	0xFF,0x00,
														0x8E,		0x0A,	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x02,0x03,
														0x9F,0x0D,	0x05,	0xBC,0x70,0x24,0x98,0x00,
														0x9F,0x0E,	0x05,	0x00,0x00,0x98,0x00,0x00,
														0x9F,0x0F,	0x05,	0xBC,0x70,0x24,0x88,0x00,
														0x5F,0x28,	0x02,	0x03,0x64,
														0x9F,0x42,	0x02,	0x03,0x64,
														0x8C,		0x1B,	0x9F,0x02,0x06,0x9F,0x03,0x06,0x9F,0x1A,0x02,0x95,0x05,
																			0x5F,0x2A,0x02,0x9A,0x03,0x9C,0x01,0x9F,0x37,0x04,0x9F,
																			0x35,0x01,0x9F,0x34,0x03,
														0x8D,		0x09,	0x91,0x10,0x8A,0x02,0x95,0x05,0x9F,0x37,0x04,
														0x9F,0x4A,	0x01,	0x82,
														/*
															70 EMV Proprietary Template
																5F24 Application Expiration Date
																	201201
																5F25 Application Effective Date
																	171201
																5A Application Primary Account Number(PAN)
																	1103855000000050
																5F34 Application Primary Account Number(PAN) Sequence Number
																	00
																9F07 Application Usage Control
																	FF00
																8E Cardholder Verification Method(CVM) List
																	00000000000000000203
																9F0D Issuer Action Code � Default
																	BC70249800
																9F0E Issuer Action Code � Denial
																	0000980000
																9F0F Issuer Action Code � Online
																	BC70248800
																5F28 Issuer Country Code
																	0364
																9F42 Application Currency Code
																	0364
																8C Card Risk Management Data Object List 1 (CDOL1)
																	9F02069F03069F1A0295055F2A029A039C019F37049F35019F3403
																8D Card Risk Management Data Object List 2 (CDOL2)
																	91108A0295059F3704
																9F4A Static Data Authentication Tag List
																	82
														*/
														//==============================================================================================
														0x90,	0x00,
														/*
														90 Issuer Public Key Certificate
														*/
														//==============================================================================================
														0x6F,	0x48,
																		0x84,		0x07,	0xD3,0x64,0x00,0x00,0x01,0x00,0x01,
																		0xA5,		0x3D,
																							0x50,		0x05,	0x44,0x61,0x72,0x69,0x63,
																							0x87,		0x01,	0x01,
																							0x5F,0x2D,	0x02,	0x66,0x61,
																							0x9F,0x11,	0x01,	0x06,
																							0x9F,0x12,	0x0B,	0x50,0x72,0x65,0x66,0x65,0x72,0x20,0x4E,0x61,
																												0x6D,0x65,
																							0x9F,0x38,	0x08,	0xC7,0x05,0x9F,0x02,0x06,0x5F,0x2A,0x02,
																							0xBF,0x0C,	0x0E,
																												0x42,		0x03,	0x11,0x22,0x33,
																												0x9F,0x0A,	0x01,	0x01,
																												0x9F,0x4D,	0x02,	0x0B,0x0A,
																												/*
																												6F	48
																														84	07	D3640000010001
																														A5	3D
																																50		05	4461726963
																																87		01	01
																																5F2D	02	6661
																																9F11	01	06
																																9F12	0B	507265666572204E616D65
																																9F38	08	C7059F02065F2A02
																																BF0C	0E
																																			42		03	112233
																																			9F0A	01	01
																																			9F4D	02	0B0A
																												*/
																												//==============================================================================================
																												0x84,	0x07,	0xD3,0x64,0x00,0x00,0x01,0x00,0x01,
																												/*
																												84	07	D3640000010001
																												*/
																												//==============================================================================================
	};

	uint16_t inputTagsListArray[] = { 0x5F34, 0x82, 0x84, 0x9F08, 0x9F10, 0x9F26, 0x9F27, 0x9F36 };
	Tlv* outputTlvs = tlvArray_new(ARRAY_LENGTH(inputTagsListArray));//Tlv outputTlvs[ARRAY_LENGTH(inputTagsListArray)];
	int32_t outputTlvsLength = 0;
	if (outputTlvs == NULL) {
		return;
	}
	else {
		tlvArray_reset(outputTlvs, ARRAY_LENGTH(inputTagsListArray));
		//============================================================================================================
		tlv_findTagsListFromThisUnsignedCharArrayAsTlv(outputTlvs, &outputTlvsLength, inputArray, ARRAY_LENGTH(inputArray), inputTagsListArray, ARRAY_LENGTH(inputTagsListArray));
		fprintf(stdout, "\n");
		for (int32_t i = 0; i < outputTlvsLength; i++) {
			tlv_writeAsHexaDecimal(stdout, &outputTlvs[i]);
		}
		//============================================================================================================
		fprintf(stdout, "\n\n\n\n\n");
		Tlv firstTlv = { 0 };
		int32_t firstTlvIndex = tlvArray_findFirstElementByTag(&firstTlv, outputTlvs, outputTlvsLength, 0x84);
		fprintf(stdout, "firstTlvIndex: %d\n", firstTlvIndex);
		tlv_writeAsHexaDecimal(stdout, &firstTlv);
		//============================================================================================================
		fprintf(stdout, "\n\n\n\n\n");
		Tlv lastTlv = { 0 };
		int32_t lastTlvIndex = tlvArray_findLastElementByTag(&lastTlv, outputTlvs, outputTlvsLength, 0x84);
		fprintf(stdout, "lastTlvIndex: %d\n", lastTlvIndex);
		tlv_writeAsHexaDecimal(stdout, &lastTlv);
		//========================================================================================================
		if (tlv_equals(NULL, NULL)) {
			fprintf(stdout, "equals\n");
		}
		else {
			fprintf(stdout, "not equals\n");
		}
		//========================================================================================================
		if (tlv_equals(NULL, &lastTlv)) {
			fprintf(stdout, "equals\n");
		}
		else {
			fprintf(stdout, "not equals\n");
		}
		//========================================================================================================
		if (tlv_equals(&firstTlv, NULL)) {
			fprintf(stdout, "equals\n");
		}
		else {
			fprintf(stdout, "not equals\n");
		}
		//========================================================================================================
		if (tlv_equals(&firstTlv, &lastTlv)) {
			fprintf(stdout, "equals\n");
		}
		else {
			fprintf(stdout, "not equals\n");
		}
		//============================================================================================================
		free(outputTlvs);
		//============================================================================================================
	}
}

//=====================================================================================================================
int32_t tlv_howManyTlsIsExistInUnsignedCharArrayAsTl(uint8_t inputArray[], int32_t inputArrayLength) {
	
	int32_t i = 0;
	int32_t tlsNumber = 0;
	do {
		//valueOfTag = tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(inputArray + i);
		//valueOfLength = tlv_getValueOfLengthFromThisUnsignedCharArrayAsTlv(inputArray + i);
		//fprintf(stdout, "%hX %hX\n", valueOfTag, valueOfLength);

		i += tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(inputArray + i) + tlv_getLengthOfLengthFromThisUnsignedCharArrayAsTlv(inputArray + i);
		tlsNumber++;
	} while (i < inputArrayLength);
	return tlsNumber;
}
uint16_t tlv_getTotalLengthOfTlInUnsignedCharArrayAsTl(uint8_t inputArray[]) {
	if (inputArray == NULL) {
		return 0;
	}
	return (uint16_t)(tlv_getLengthOfTagFromThisUnsignedCharArrayAsTlv(inputArray) + tlv_getLengthOfLengthFromThisUnsignedCharArrayAsTlv(inputArray));
}
int32_t tlv_getIndexOfTlInUnsignedCharArrayAsTl(uint8_t outputTl[], uint16_t* outputTlLength, uint8_t inputArray[], int32_t inputArrayLength, int64_t index) {
	int32_t tls = tlv_howManyTlsIsExistInUnsignedCharArrayAsTl(inputArray, inputArrayLength);
	int32_t indexOfNextTlv = 0;
	uint16_t thisTlvLength = 0;
	if (0 <= index && index < tls) {

		for (int32_t i = 0; i < index; i++) {
			thisTlvLength = tlv_getTotalLengthOfTlInUnsignedCharArrayAsTl(inputArray + indexOfNextTlv);
			indexOfNextTlv += thisTlvLength;
		}
		memmove(outputTl, inputArray + indexOfNextTlv, tlv_getTotalLengthOfTlInUnsignedCharArrayAsTl(inputArray + indexOfNextTlv));
		*outputTlLength = tlv_getTotalLengthOfTlInUnsignedCharArrayAsTl(inputArray + indexOfNextTlv);
		return index;
	}
	else {
		*outputTlLength = 0;
		return -1;
	}
}

void tlv_parseUnsingedCharArrayAsTls(Tlv outputTlvs[], int32_t* outputTlvsLength, uint8_t inputArrayAsTls[], int32_t inputArrayAsTlsLength) {
	int32_t temporary = 0;
	//================================================================================================================
	uint8_t outputArray[TLV_MAXIMUM_LENGTH_OF_VALUE] = { 0 };
	uint16_t outputArrayLength = 0;
	while (tlv_getIndexOfTlInUnsignedCharArrayAsTl(outputArray, &outputArrayLength, inputArrayAsTls, inputArrayAsTlsLength, temporary) != -1) {
		//////unsignedCharArray_writeAsHexadecimal(stdout, outputArray, outputArrayLength);
		tlv_reset(&outputTlvs[temporary]);
		tlv_setTag(&outputTlvs[temporary], tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(outputArray));
		tlv_setLength(&outputTlvs[temporary], tlv_getValueOfLengthFromThisUnsignedCharArrayAsTlv(outputArray));
		temporary++;
	}
	*outputTlvsLength = temporary;
}
void test_tlv_parseUnsingedCharArrayAsTls() {
	uint8_t pdol[] = { 0x9F, 0x33, 0x03, 0x5F, 0x2A, 0x02, 0x9F, 0x1A, 0x02 };//0xCA, 0x88

	Tlv outputTlvs[10] = { 0 };
	int32_t outputTlvsLength = 0;
	tlv_parseUnsingedCharArrayAsTls(outputTlvs, &outputTlvsLength, pdol, ARRAY_LENGTH(pdol));
	for (int32_t i = 0; i < outputTlvsLength; i++)	{
		tlv_writeAsHexaDecimal(stdout, &outputTlvs[i]);
	}
}

//=====================================================================================================================


