#include "Main.h"
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
static Debug debug = DEBUG_INIT(DEBUG_MAIN_ENABLED, debugSenderSTDIN);
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
#define ARRAY_SET_BIT_VALUE_TO_1(inputArray, bitNumber)    \
    (inputArray[(bitNumber / (sizeof(inputArray) * 8))] |= \
     ((1ULL << (bitNumber % (sizeof(inputArray) * 8)))))
#define ARRAY_SET_BIT_VALUE_TO_0(inputArray, bitNumber)    \
    (inputArray[(bitNumber / (sizeof(inputArray) * 8))] &= \
     (~(1ULL << (bitNumber % (sizeof(inputArray) * 8)))))
#define ARRAY_GET_BIT_VALUE(inputArray, bitNumber)        \
    (inputArray[(bitNumber / (sizeof(inputArray) * 8))] & \
     ((1ULL << (bitNumber % (sizeof(inputArray) * 8)))))
#define ARRAY_GET_REVERSE_BIT_VALUE(inputArray, bitNumber) \
    (inputArray[(bitNumber / (sizeof(inputArray) * 8))] ^= \
     ((1ULL << (bitNumber % (sizeof(inputArray) * 8)))))
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================



char char_revereseDigits(char input) {
	char digitsRreverseOfInput = 0;
	char remainder;
	while (input != 0) {
		remainder = input % 10;
		digitsRreverseOfInput = digitsRreverseOfInput * 10 + remainder;
		input /= 10;
	}
	return digitsRreverseOfInput;
}
unsigned char unsignedChar_revereseDigits(unsigned char input) {
	unsigned char digitsRreverseOfInput = 0;
	char remainder;
	while (input != 0) {
		remainder = input % 10;
		digitsRreverseOfInput = digitsRreverseOfInput * 10 + remainder;
		input /= 10;
	}
	return digitsRreverseOfInput;
}
short short_revereseDigits(short input) {
	short digitsRreverseOfInput = 0;
	char remainder;
	while (input != 0) {
		remainder = input % 10;
		digitsRreverseOfInput = digitsRreverseOfInput * 10 + remainder;
		input /= 10;
	}
	return digitsRreverseOfInput;
}
unsigned short unsignedShort_revereseDigits(unsigned short input) {
	unsigned short digitsRreverseOfInput = 0;
	char remainder;
	while (input != 0) {
		remainder = input % 10;
		digitsRreverseOfInput = digitsRreverseOfInput * 10 + remainder;
		input /= 10;
	}
	return digitsRreverseOfInput;
}
int int_revereseDigits(int input) {
	int digitsRreverseOfInput = 0;
	char remainder;
	while (input != 0) {
		remainder = input % 10;
		digitsRreverseOfInput = digitsRreverseOfInput * 10 + remainder;
		input /= 10;
	}
	return digitsRreverseOfInput;
}
unsigned int unsignedInt_revereseDigits(unsigned int input) {
	unsigned int digitsRreverseOfInput = 0;
	char remainder;
	while (input != 0) {
		remainder = input % 10;
		digitsRreverseOfInput = digitsRreverseOfInput * 10 + remainder;
		input /= 10;
	}
	return digitsRreverseOfInput;
}
long long_revereseDigits(long input) {
	long digitsRreverseOfInput = 0;
	char remainder;
	while (input != 0) {
		remainder = input % 10;
		digitsRreverseOfInput = digitsRreverseOfInput * 10 + remainder;
		input /= 10;
	}
	return digitsRreverseOfInput;
}
unsigned long unsignedLong_revereseDigits(unsigned long input) {
	unsigned long digitsRreverseOfInput = 0;
	char remainder;
	while (input != 0) {
		remainder = input % 10;
		digitsRreverseOfInput = digitsRreverseOfInput * 10 + remainder;
		input /= 10;
	}
	return digitsRreverseOfInput;
}
long long longLong_revereseDigits(long long input) {
	long digitsRreverseOfInput = 0;
	char remainder;
	while (input != 0) {
		remainder = input % 10;
		digitsRreverseOfInput = digitsRreverseOfInput * 10 + remainder;
		input /= 10;
	}
	return digitsRreverseOfInput;
}
unsigned long long unsignedLongLong_revereseDigits(unsigned long long input) {
	unsigned long long digitsRreverseOfInput = 0;
	char remainder;
	while (input != 0) {
		remainder = input % 10;
		digitsRreverseOfInput = digitsRreverseOfInput * 10 + remainder;
		input /= 10;
	}
	return digitsRreverseOfInput;
}
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
//=========================================================================================================================================================================================================================
int unsignedCharArray_getUnsignedLongLongFromIndexToIndex(unsigned long long *output, unsigned char inputArray[], int inputArrayLength, int fromIndex, int toIndex) {
	if (output == NULL) {
		return -1;  // there is no output
	}
	if (inputArray == NULL) {
		return -2;  // there is no inputArray
	}
	if (inputArrayLength <= 0) {
		return -3;  // inputArrayLength is 0 and there is no element for
					// processing
	}
	if (fromIndex < 0 || fromIndex > inputArrayLength - 1) {
		return -4;  // fromIndex is out of array bound
	}
	if (toIndex < 0 || toIndex > inputArrayLength - 1) {
		return -5;  // toIndex is out of array bound
	}
	if (fromIndex > toIndex) {
		return -6;  // lowwer bound of array is larger than upper bound array
	}
	int lengthWhichBeReadFromArray = toIndex - fromIndex + 1;
	if (lengthWhichBeReadFromArray > sizeof(*output)) {
		return -7;  // the size of output is not enough
	}
	int forwardIndex = fromIndex;
	int backwardIndex = toIndex;
	while (forwardIndex <= toIndex) { //(forwardIndex <= toIndex) is true but (forwardIndex <=
									  // backwardIndex) is false
		(*(output)) |= ((unsigned long long) (*(inputArray + backwardIndex)) << (forwardIndex * 8));
		forwardIndex++;
		backwardIndex--;
	}
	return 0;
}
//=======================================================================================================================================================

// int tlv_getValueOfTagFromUnsigndeCharArray(unsigned int* outputTag, unsigned
// char inputArray[], int inputArrayLength) {
//	if (outputTag == NULL) {
//		return -1;//There is no outputTag
//	}
//	if (inputArray == NULL) {
//		return -2;//There is no inputArray
//	}
//	if (inputArrayLength == 0) {
//		return -3;//inputArray has no element because inputArrayLength
// witch passed to function is zero
//	}
//	int i = 0;
//
//	if ((*(inputArray + i) & 0x1F) != 0x1F) {
//		;
//	}
//	else {
//		do {
//			i++;
//			if (((*(inputArray + i)) & 0x80) != 0x80) {
//				break;
//			}
//		} while (1);
//	}
//
//	int forwardingIndex = 0;
//	int backwardingIndex = i;
//	while (forwardingIndex <= i) {
//		(*(outputTag)) |= ((*(inputArray + backwardingIndex)) <<
//(forwardingIndex * 8)); 		forwardingIndex++;
// backwardingIndex--;
//	}
//	return 0;
// }
void Byte2Srt(unsigned char *input, unsigned char *output, int len) {
	int i = 0;
	unsigned char k = 0;
	for (i = 0; i < len; i += 1) {
		k = (input[i] >> 4) & 0x0f;
		output[2 * i] = k < 10 ? (k + 0x30) : (k - 10 + 'A');
		k = (input[i] & 0x0f);
		output[2 * i + 1] = k < 10 ? (k + 0x30) : (k - 10 + 'A');
	}
}
int tlv_getLengthOfTagFromUnsigndeCharArray(unsigned int *outputTagLength, unsigned char inputArray[], int inputArrayLength) {
	if (outputTagLength == NULL) {
		return -1;  // There is no outputTag
	}
	if (inputArray == NULL) {
		return -2;  // There is no inputArray
	}
	if (inputArrayLength == 0) {
		return -3;  // inputArray has no element because inputArrayLength witch
					// passed to function is zero
	}
	int i = 0;

	if ((*(inputArray + i) & 0x1F) != 0x1F) {
		i++;
	} else {
		do {
			i++;
			if (((*(inputArray + i)) & 0x80) != 0x80) {
				i++;
				break;
			}

		} while (1);
	}

	*outputTagLength = i;
	return 0;
}
int tlv_getValueOfTagFromUnsigndeCharArray(unsigned int *outputTag, unsigned char inputArray[], int inputArrayLength) {
	unsigned int outputTagLength = 0;
	int result = tlv_getLengthOfTagFromUnsigndeCharArray(&outputTagLength, inputArray, inputArrayLength);
	if (result != 0) {
		return result;
	}
	int forwardingIndex = 0;
	int backwardingIndex = (outputTagLength - 1);
	while (forwardingIndex <= (outputTagLength - 1)) {
		(*(outputTag)) |= ((*(inputArray + backwardingIndex)) << (forwardingIndex * 8));
		forwardingIndex++;
		backwardingIndex--;
	}
	return result;
}
//================================================================================================================================================
/*
 For the length part, the rules are about like this (for more details see the
 above references) : If the upper bit of the first length byte is zero(length[0]
 & 0x80 == 0), then the remaining seven bits encode the length value(length[0] &
 0x7F).

 If the upper bit of the first length byte is one(length[0] & 0x80 ==
 0x80), then the remaining seven bits encode the number of remaining bytes of the
 length part(length[0] & 0x07F). The remaining bytes represent the length value
 as unsigned integer with MSB first.
 */
int tlv_getLengthOfLengthFromUnsigndeCharArray(unsigned int *outputLengthOfLength, unsigned char inputArray[], int inputArrayLength) {
	if (outputLengthOfLength == NULL) {
		return -1;  // There is no outputTag
	}
	if (inputArray == NULL) {
		return -2;  // There is no inputArray
	}
	if (inputArrayLength == 0) {
		return -3;  // inputArray has no element because inputArrayLength witch
					// passed to function is zero
	}
	int i = 0;
	if ((*(inputArray + i) & 0x80) == 0x00) {
		i++;
	} else if ((*(inputArray + i) & 0x80) == 0x80) {
		i = (unsigned int) ((*(inputArray + i) & 0x7F) + 1);
	}
	*outputLengthOfLength = i;
	return 0;
}
int tlv_getValueOfLengthFromUnsigndeCharArray(unsigned int *outputValueOfLength, unsigned char inputArray[], int inputArrayLength) {
	unsigned int outputLengthOfLength = 0;
	int result = tlv_getLengthOfLengthFromUnsigndeCharArray(&outputLengthOfLength, inputArray, inputArrayLength);
	if (result != 0) {
		return result;
	}

	if ((*inputArray & 0x80) == 0) {
		*outputValueOfLength = *inputArray;
	} else if (*inputArray == 0x81) {
		*outputValueOfLength = *(inputArray + 1);
	} else if (*inputArray == 0x82) {
		unsigned short v = 0;
		unsignedCharArray_getUnsignedShortFromIndex(&v, inputArray, inputArrayLength, 0);
		*outputValueOfLength = v;
	}
	*outputValueOfLength = 0xFFFF;
	return result;
}
//===================================================================================================
long long string_convertHexStringToLongLong(const char *inputString) {
	long long output = 0;
	while (*inputString != '\0') {
		if ('0' <= *inputString && *inputString <= '9') {
			output *= 16;
			output += ((*inputString + 0) - '0');
		} else if ('a' <= *inputString && *inputString <= 'f') {
			output *= 16;
			output += ((*inputString + 10) - 'a');
		} else if ('A' <= *inputString && *inputString <= 'F') {
			output *= 16;
			output += ((*inputString + 10) - 'A');
		} else {
			break;
		}
		inputString++;
	}
	return output;
}

long long string_convertDecimalStringToLongLong(const char *inputString) {
	long long output = 0;
	while (*inputString != '\0') {
		if (*inputString > '9' || *inputString < '0') {
			break;
		}
		output *= 10;
		output += (*inputString - '0');
		inputString++;
	}
	return output;
}
unsigned long long string_convertDecimalStringToUnsignedLongLong(const char *inputString) {
	unsigned long long output = 0;
	while (*inputString != '\0') {
		if (*inputString > '9' || *inputString < '0') {
			break;
		}
		output *= 10;
		output += (*inputString - '0');
		inputString++;
	}
	return output;
}
//------------------------------------------
long string_convertDecimalStringToLong(const char *inputString) {
	return (long) string_convertDecimalStringToLongLong(inputString);
}
unsigned long string_convertDecimalStringToUnsignedLong(const char *inputString) {
	return (unsigned long) string_convertDecimalStringToUnsignedLongLong(inputString);
}
long string_convertHexStringToLong(const char *inputString) {
	return (long) string_convertHexStringToLongLong(inputString);
}
unsigned long string_convertHexStringToUnsingedLong(const char *inputString) {
	return (unsigned long) string_convertHexStringToUint64((const uint8_t *)(inputString));
}
//------------------------------------------
int string_convertDecimalStringToInt(const char *inputString) {
	return (int) string_convertDecimalStringToLongLong(inputString);
}
unsigned int string_convertDecimalStringToUnsignedInt(const char *inputString) {
	return (unsigned int) string_convertDecimalStringToUnsignedLongLong(inputString);
}
int string_convertHexStringToInt(const char *inputString) {
	return (int) string_convertHexStringToLongLong(inputString);
}
unsigned int string_convertHexStringToUnsingedInt(const char *inputString) {
	return (unsigned int) string_convertHexStringToUint64((const uint8_t *)(inputString));
}
//------------------------------------------
short string_convertDecimalStringToShort(const char *inputString) {
	return (short) string_convertDecimalStringToLongLong(inputString);
}
unsigned short string_convertDecimalStringToUnsignedShort(const char *inputString) {
	return (unsigned short) string_convertDecimalStringToUnsignedLongLong(inputString);
}
short string_convertHexStringToShort(const char *inputString) {
	return (short) string_convertHexStringToLongLong(inputString);
}
unsigned short string_convertHexStringToUnsingedShort(const char *inputString) {
	return (unsigned short) string_convertHexStringToUint64((const uint8_t *)(inputString));
}
//------------------------------------------
char string_convertDecimalStringToChar(const char *inputString) {
	return (char) string_convertDecimalStringToLongLong(inputString);
}
unsigned char string_convertDecimalStringToUnsignedChar(const char *inputString) {
	return (unsigned char) string_convertDecimalStringToUnsignedLongLong(inputString);
}
char string_convertHexStringToChar(const char *inputString) {
	return (char) string_convertHexStringToLongLong(inputString);
}
unsigned char string_convertHexStringToUnsingedChar(const char *inputString) {
	return (unsigned char) string_convertHexStringToUint64((const uint8_t *)(inputString));
}
void demo_string_convertToNumber() {
	char decimalString[] = "18446744073709551615";
	char hexString[] = "FECDAB9876543210";

	char charVariable = string_convertDecimalStringToChar(decimalString);
	fprintf(stdout, "%hhd\n", charVariable);
	charVariable = string_convertHexStringToChar(hexString);
	fprintf(stdout, "%hhx\n", charVariable);

	unsigned char unsignedCharVariable = string_convertDecimalStringToUnsignedChar(decimalString);
	fprintf(stdout, "%hhd\n", unsignedCharVariable);
	unsignedCharVariable = string_convertHexStringToUnsingedChar(hexString);
	fprintf(stdout, "%hhxXn", charVariable);

	long long longLong = string_convertDecimalStringToLongLong(decimalString);
	fprintf(stdout, "%lld\n", longLong);
	longLong = string_convertHexStringToLongLong(hexString);
	fprintf(stdout, "%llX\n", longLong);

	unsigned long long unsignedLongLong = string_convertDecimalStringToUnsignedLongLong(decimalString);
	fprintf(stdout, "%lld\n", unsignedLongLong);
	unsignedLongLong = string_convertHexStringToUint64((const uint8_t *)(hexString));
	fprintf(stdout, "%llX\n", unsignedLongLong);
}

//========================================================================================================================

void _StrRev(char *_InStr, char *_OutStr) {
	char _Str[32] = { 0 };
	unsigned int i;
	for (i = 0; i < strlen(_InStr); i++) {
		_Str[i] = _InStr[strlen(_InStr) - i - 1];
	}
	_Str[strlen(_InStr)] = '\0';
	strcpy(_OutStr, _Str);
}
//===================================================================================================

/** Pad the string str to length abs(len) by the character chr.
 * It is right padded if len>0 and left padded otherwise.
 * The function returns the length of the resulted padded string, strlen(str).
 * \param str (I/O) The original input string; the padded output string replaces
 * it \param len (I) Number of characters in the padded string. The negative
 * value indicates left padding, the positive value provides right padding. It
 * is the absolute value abs(len) that is the real length of resulting string
 * \param chr (I) Pad character
 * \pre
 *    - str!=0
 *    - len!=0
 * \return
 *    - the length of the result string strlen(str)
 * \sa Header: pri\\pri.h
 * \sa Source: pri\\fmt.c
 * \test tcab0024.c
 */
size_t fmtPad_convertedByMe(char *thisString, int len, char chr) {
	typedef enum {
		PAD_DIRECTION_LEFT = 'l', PAD_DIRECTION_RIGHT = 'r',
	} PadDirection;

	uint8_t padDirection = PAD_DIRECTION_RIGHT;
	if (len < 0) {  // left pad?
		padDirection = PAD_DIRECTION_LEFT;
		len = -len;
	}
	thisString[len] = '\0';

	size_t thisStringLength = strlen(thisString);
	if (thisStringLength >= len) {
		return thisStringLength;  // string is long enough - nothing to pad
	}

	uint8_t *pointerToStartOfPadding = (uint8_t *)(thisString); // ptr will pont to the start of padding
	if (padDirection == PAD_DIRECTION_LEFT)
		memmove(thisString + len - thisStringLength, thisString, thisStringLength); // left padding: move characters to the right
	else
		pointerToStartOfPadding += thisStringLength; // right padding: move the padding
													 // pointer to the end of the string

	memset(pointerToStartOfPadding, chr, (int) len - thisStringLength); // now pad thisStringLength characters chr starting from ptr
	return strlen(thisString);
}
void revAString(char strg[]) {
	int g, numb;
	int tmpry = 0;

	for (numb = 0; strg[numb] != 0; numb++)
		;
	for (g = 0; g < numb / 2; g++) {
		tmpry = strg[g];
		strg[g] = strg[numb - 1 - g];
		strg[numb - 1 - g] = tmpry;
	}
	for (g = 0; g < numb; g++)
		putchar(strg[g]);
	printf(" \n ");
}
//=====================================================================================================================================================================

//=====================================================================================================================================================================

//=========================================================================

// void unsignedCharArray_generateRandomNumber(unsigned char outputArray[], int
// outputArrayLength, unsigned int seed) {
//	//srand((unsigned int)time(NULL));
//	srand(seed);
//	int i = 0;
//	for ( i = 0; i < outputArrayLength; i++){
//		outputArray[i] = rand();
//	}
// }

// typedef struct {
//	unsigned short tag;
//	unsigned short length;
// }Tl;
// void tl_setTag(Tl* thisTl, unsigned short tag) {
//	thisTl->tag = tag;
// }
// unsigned short tl_getTag(Tl* thisTl) {
//	return thisTl->tag;
// }
// void tl_setLength(Tl* thisTl, unsigned short length) {
//	thisTl->length = length;
// }
// unsigned short tl_getLength(Tl* thisTl) {
//	return thisTl->length;
// }
// unsigned char tl_unsignedCharArrayAsTl_tag_getLength(unsigned char
// inputArray[], int inputArrayLength) {
//	if (inputArray == NULL) {
//		return 0;
//	}
//
//	unsigned char tagLength = 0;
//	int i = 0;
//	//for (i = 0; i < inputArrayLength; i++) {
//	//	tagLength++;
//	//	if ((inputArray[i] & 0x80) == 0x80) {
//	//		//fprintf(stdout, "tag has one more bytes\n");
//	//	}
//	//	else {
//	//		break;
//	//	}
//	//}
//
//	do {
//		tagLength++;
//		if ((inputArray[i++] & 0x80) == 0x80) {
//			//fprintf(stdout, "tag has one more bytes\n");
//		}
//		else {
//			//fprintf(stdout, "tag has no one more bytes\n");
//			break;
//		}
//	} while (1);
//
//	return tagLength;
// }
// unsigned long long tl_unsignedCharArrayAsTl_tag_getValue(unsigned char
// inputArray[], int inputArrayLength) {
//	if (inputArray == NULL) {
//		return 0;
//	}
//
//	unsigned long long outputTagValue = 0;
//	switch (tl_unsignedCharArrayAsTl_tag_getLength(inputArray,
// inputArrayLength)) { 	case 1: 		outputTagValue =
// *inputArray;
////*(&inputArray[0]); 		break; 	case 2: 		outputTagValue =
// unsignedCharArray_getUnsignedShortFromIndex(inputArray, inputArrayLength, 0);
//		break;
//	case 4:
//		outputTagValue =
// unsignedCharArray_getUnsignedIntFromIndex(inputArray, inputArrayLength, 0);
//		break;
//	case 8:
//		outputTagValue =
// unsignedCharArray_getUnsignedLongLongFromIndex(inputArray, inputArrayLength,
// 0); 		break; 	default: 		break;
//	}
//	return outputTagValue;
//  }
////=====================================================================================================================
// long unsignedCharArray_convertDecimalArrayToLong(unsigned char inputArray[],
// int inputArrayLength)
// {
// 	int i;
// 	long number = 0;
//
// 	// inputArray[0] --> MSB, inputArray[len-1] --> LSB
//
// 	for (i = 0; i < inputArrayLength; i++)
// 	{
// 		number += inputArray[i] * int_powTo(10, inputArrayLength - 1 -
// i);
// 	}
// 	return number;
// }
////====================================================================================================
unsigned char unsignedChar_powTo(unsigned char x, unsigned char y) {
	unsigned char i;
	unsigned char p = 1;
	for (i = 0; i < y; i++)
		p *= x;
	return p;
}
int int_powTo(int x, int y) {
	int i;
	int p = 1;
	for (i = 0; i < y; i++)
		p *= x;
	return p;
}
unsigned char unsignedChar_convertBitArrayToUnsignedChar(unsigned char inputBitArray[], int lengthOfInputBitArray) {
	int i;
	unsigned char num = 0;
	for (i = 0; i < lengthOfInputBitArray; i++) {
		num += (unsigned char) (inputBitArray[lengthOfInputBitArray - 1 - i] * unsignedChar_powTo(2, i));
	}
	return num;
}
void shlArray(unsigned char inputArray[], int inputArrayLength, int nShift) {
	int i;
	int next;
	int carry;
	while ((nShift--) != 0) {
		carry = 0;
		// next = 0;
		for (i = inputArrayLength - 1; i >= 0; --i) {
			if ((inputArray[i] & 0x80) != 0)
				next = 1;
			else
				next = 0;

			inputArray[i] = (unsigned char) (carry | ((unsigned char) (inputArray[i] << 1)));
			carry = next;
		}
	}
}
// int convertBitArrayToInteger(unsigned char* bit, int len) {
//	int i;
//	int num = 0;
//
//	for (i = 0; i < len; i++)
//		num += (int)(bit[len - 1 - i] * int_powTo(2, i));
//	return num;
// }
// long convertBitArrayToLong(unsigned char* bit, int len) {
//	int i;
//	long num = 0;
//
//	for (i = 0; i < len; i++) {
//		num += (long)(bit[len - 1 - i] * int_powTo(2, i));
//	}
//	return num;
// }
//=====================================================================================================
/*
 float:			4
 double:			8
 long double:	16
 */
void unsignedChar_printUnsignedCharArray(unsigned char *inputArray, int inputArrayLength) {
	int i;
	for (i = 0; i < inputArrayLength; i++) {
		fprintf(stdout, "%02X ", inputArray[i]);
	}
	puts("");
}
//========================================================================================
// int string_insertCharAt(unsigned char* thisString, int thisStringTotalLength,
//                         long long index, unsigned char inputCharacter) {
//     if (index >= 0 && index < thisStringTotalLength) {
//         // int i ;
//         // for (i = (thisStringTotalLength - 1); i >= index; i--) {
//         // thisString[i + 1] = thisString[i];
//         //}
//
//         memmove(thisString + index + 1, thisString + index,
//                 (thisStringTotalLength - 1));
//         thisString[index] = (unsigned char)inputCharacter;
//         thisString[strlen(thisString + 1)] = '\0';
//         return 0;
//     } else {
//         return -1;
//     }
// }
// int string_insertStringAt(unsigned char* thisString, int
// thisStringTotalLength,         int index, unsigned char* inputString) {
//     // if (index >= 0 && index < thisStringTotalLength) {
//     //	//int i ;
//     //	//for (i = (thisStringTotalLength - 1); i >= index; i--) {
//     //		//thisString[i + 1] = thisString[i];
//     //	//}
//     //	memmove(thisString + index + strlen(inputString), thisString +
//     index,
//     //(thisStringTotalLength - 1));
//     //	//strcpy(&thisString[index], inputString);
//     //	memmove(&thisString + index, inputString, strlen(inputString));
//     //	//thisString[strlen(thisString) + index + strlen(inputString)] =
//     '\0';
//     //	memset()
//     //	return 0;
//     // }
//     // else {
//     //	return -1;
//     // }
//     return 0;
// }
// inserts into thisString[] at position pos
void string_insertStringAt(uint8_t *thisString, int64_t thisStringTotalCapacity, int64_t thisStringIndex, const uint8_t *const insertString) {
	// if(!thisString || thisStringTotalCapacity<= 0 || thisStringIndex<0|| !insertString )
	size_t thisStringLength = string_length(thisString);
	size_t insertStringLength = string_length(insertString);
	size_t i;

	// Make room for the inserted string
	for (i = thisStringLength; i >= thisStringIndex; i--) {
		if (*(thisString + i)) {
			*(thisString + i + insertStringLength) = *(thisString + i);
		}
	}

	// Insert the new string
	for (i = 0; i < insertStringLength; i++) {
		*(thisString + thisStringIndex + i) = *(insertString + i);
	}
}

void string_append(char thisString[], int thisStringTotalSize, const char inputString[], int index) {
	if (index >= 0 && index < ((thisStringTotalSize - 1) - strlen(inputString))) {
		char buf[10000] = { 0 }; // 100 so that it's big enough. fill with zeros
		// or you could use malloc() to allocate sufficient space
		// e.g. char *buf = (char*)malloc(strlen(thisString) +
		// strlen(inputString) + 2); to fill with zeros: memset(buf, 0, 100);

		strncpy(buf, thisString, index);  // copy at most first index characters
		int len = string_length((const uint8_t *)(buf));
		strcpy(buf + len, inputString);  // copy all of inputString[] at the end
		len += strlen(inputString); // increase the length by length of inputString[]
		strcpy(buf + len, thisString + index);  // copy the rest

		strcpy(thisString, buf);  // copy it back to thisString
								  // Note that thisString[] must be big enough,
								  // or else segfault. deallocate buf[] here, if
								  // used malloc() e.g. free(buf);
	}
}
//=================================================================================================================================

// char* string_splitStringByCharacterAndIndex(char* outputString, char*
// inputString, char sepratorCharacter, int index)
//{
//	char* p1;
//	char* p2;
//	int i;
//
//	p1 = inputString;
//
//	for (i = 0; i < index; i++)
//	{
//		if ((p2 = strchr(p1, sepratorCharacter)) == 0)
//		{
//			return 0;
//		}
//		p1 = p2 + 1;
//	}
//
//	if ((p2 = strchr(p1, sepratorCharacter)) == 0)
//	{
//		strcpy(outputString, p1);
//	}
//	else
//	{
//		int len = (int)(p2 - p1);
//		strncpy(outputString, p1, len);
//		outputString[len] = '\0';
//	}
//	return outputString;
// }

// int string_splitStringByCharacterDeliminator(char* outputStringArray[], int
// outputStringArrayLength, int outputStringArrayTotalLength, char* thisString,
// char inputDeliminatorCharcater) {
//	int indexOfThisString = 0;
//	int tokenNumber = 0;
//	int indexOfTokenNumber = 0;
//	while (indexOfThisString < string_length(thisString)) {
//		fprintf(stdout, "%c\n", thisString[indexOfThisString]);
//		if (tokenNumber < outputStringArrayLength) {
//			//// if inputDeliminatorCharcater or NULL found, assign
// NULL
// into outputStringArray[ctr] 			if
// (thisString[indexOfThisString]
// == inputDeliminatorCharcater || thisString[indexOfThisString] == '\0') {
//				outputStringArray[tokenNumber][indexOfTokenNumber]
//=
//'\0'; 				tokenNumber++;//for next tokenNumber
// indexOfTokenNumber = 0;//for next token, init indexOfTokenNumber to 0
//			}
//			else {
//				if (indexOfTokenNumber <
//(outputStringArrayTotalLength
//- 1)) {
// outputStringArray[tokenNumber][indexOfTokenNumber] =
// thisString[indexOfThisString];
// indexOfTokenNumber++;
//				}
//			}
//			//=====================================================================================================================
//			indexOfThisString++;
//			//=====================================================================================================================
//		}
//		else {
//			break;
//		}
//	}
//	return tokenNumber;
// }

//=================================================================================================================================

unsigned long long string_convertStringAsDecimalBaseToUnsignedLongLong(char *thisString) {
	char *pointerToString;
	return strtoull(thisString, &pointerToString, 10);
}
//=================================================================================================================================
//==========================================================================================

/*
 int unsignedChar_setBitNumberTo1(unsigned char* inputUnsignedChar, unsigned char
 bitNumber) { unsigned char temporary = (1 << ((8 - (bitNumber % 8)) % 8));//this
 line only set bit number to 1 *inputUnsignedChar |= temporary;
 }
 int unsignedChar_setBitNumberTo0(unsigned char* inputUnsignedChar, unsigned char
 bitNumber) { unsigned char temporary = (0 << ((8 - (bitNumber % 8)) % 8));//this
 line only set bit number to 0 *inputUnsignedChar |= temporary;
 }
 int unsignedCharArray_setBitNumberTo1(unsigned char* inputUnsignedCharArray, int
 inputUnsignedCharArrayLength, unsigned char bitNumber) { unsigned char
 temporary; if (bitNumber < 1 || bitNumber > inputUnsignedCharArrayLength * 8) {
 return -1;
 } else {
 temporary = (1 << ((8 - (bitNumber % 8)) % 8));//this line only
 set bit number to 1 inputUnsignedCharArray[(bitNumber - 1) / 8] |= temporary;
 return 0;
 }
 }
 */

// void unsingedCharArray_print(unsigned char inputArray[], int
// inputArrayLength) {
//	for (int i = 0; i < inputArrayLength; ++i) {
//		printf("%02X ", inputArray[i]);
//	}
//	printf("\n");
// }
int number_toString(char *inputNumericString) {
	int i;
	int sign;
	int offset;
	int number;

	if (inputNumericString[0] == '-') {  // Handle negative integers
		sign = -1;
	}

	if (sign == -1) {  // Set starting position to convert
		offset = 1;
	} else {
		offset = 0;
	}

	number = 0;

	for (i = offset; inputNumericString[i] != '\0'; i++) {
		number = number * 10 + inputNumericString[i] - '0';
	}

	if (sign == -1) {
		number = -number;
	}

	return number;
}
//=================================================================================================================================

//=================================================================================================================================

void common_trimLeft(char *szText, char trimchar) {
	char *szOrig = szText;
	while ((*szText) == trimchar) {
		szText++;
	}
	strcpy(szOrig, szText);
}
void common_PadLeft(char *szData, int nLength, char cPad) {
	int nDataLength = strlen(szData);
	if (nDataLength < nLength) {
		char *szTemp = (char*) malloc(nLength + 1);
		if (szTemp == NULL) {
			return;
		}
		memset(szTemp, cPad, STATIC_CAST(int) (nLength) - nDataLength);
		strcpy(szTemp + (nLength - nDataLength), szData);
		strcpy(szData, STATIC_CAST(char*) szTemp);
		free(szTemp);
	}
}

void common_ConvertString2Amount(char *szText, unsigned long *pAmount) {
	*pAmount = 0;
	while (*szText) {
		*pAmount *= 10;
		*pAmount += *szText - '0';
		++szText;
	}
}
void common_ConvertAmount2String(unsigned long amount, char *szText) {
	char szTemp[30] = { 0 };
	int nTempIndex = 28;
	szTemp[nTempIndex] = '0';
	do {
		szTemp[nTempIndex] = (amount % 10) + '0';
		nTempIndex--;
		amount /= 10;
	} while (amount);
	strcpy(szText, szTemp + nTempIndex + 1);
}
char* common_RevStr(const char *pStr, char *buffer) {
	int i, len = strlen(pStr);
	for (i = 0; i < len; i++) {
		buffer[len - i - 1] = pStr[i];
	}
	buffer[len] = '\0';
	return buffer;
}

// char* string_splitStringByCharacterAndIndex_1(char* outputString, char*
// inputString, int index, char sepratorCharacter) {
//	char* p1;
//	char* p2;
//	int i;
//
//	p1 = inputString;
//
//	for (i = 0; i < index; i++) {
//		if ((p2 = strchr(p1, sepratorCharacter)) == 0) {
//			return 0;
//		}
//		p1 = p2 + 1;
//	}
//
//	if ((p2 = strchr(p1, sepratorCharacter)) == 0) {
//		strcpy(outputString, p1);
//	}
//	else {
//		int len = (int)(p2 - p1);
//		strncpy(outputString, p1, len);
//		outputString[len] = '\0';
//	}
//
//
//	return outputString;
// }
//

char* pv_readParam(char *p, int index, char *buffer) {
	char *p1;
	char *p2;
	int i;

	p1 = p;

	for (i = 0; i < index; i++) {
		if ((p2 = strchr(p1, '\\')) == 0) {
			return 0;
		}
		p1 = p2 + 1;
	}

	if ((p2 = strchr(p1, '\\')) == 0) {
		strcpy(buffer, p1);
	} else {
		int len = (int) (p2 - p1);
		strncpy(buffer, p1, len);
		buffer[len] = '\0';
	}
	return buffer;
}

unsigned char pv_hex2bin(char *pHex, char *pBin) {
	int i;
	int len = strlen(pHex);
	char ch;

	for (i = 0; i < len; i++) {
		ch = -1;
		if ('0' <= pHex[i] && pHex[i] <= '9')
			ch = pHex[i] - '0';
		else if ('A' <= pHex[i] && pHex[i] <= 'F')
			ch = 10 + (pHex[i] - 'A');
		else if ('a' <= pHex[i] && pHex[i] <= 'f')
			ch = 10 + (pHex[i] - 'a');
		else
			return false;

		if (0 == (i % 2)) {
			pBin[i / 2] = ch * 16;
		} else {
			pBin[i / 2] += ch;
		}
	}
	return true;
}
char* pv_readParam2(char *p, char *buffer) {
	char *p1, *p2;

	if (!p)
		return 0;
	p1 = p;

	if ((p2 = strchr(p1, '|'))) {
		int len = (int) (p2 - p1);
		strncpy(buffer, p1, len);
		buffer[len] = '\0';
		return p2 + 1;
	} else {
		strcpy(buffer, p1);
		return 0;
	}
}

//=========================================================================================================

// char *string_tokenize(char *outputTokens, char *inputString, const char
// *deliminatorString)
// {
// 	static char *lastPosition = 0;
// 	if (!inputString && !lastPosition)
// 		return 0;
//
// 	if (!deliminatorString)
// 		return 0;
//
// 	if (inputString)
// 		lastPosition = inputString;
//
// 	int delim_len = strlen(deliminatorString);
// 	char *startPositions = lastPosition;
// 	int count = 0;
//
// 	while (*lastPosition != '\0')
// 	{
// 		unsigned char isFound = false;
// 		for (int y = 0; y < delim_len; y++)
// 		{
// 			if (*(deliminatorString + y) == *lastPosition)
// 				isFound = true;
// 		}
// 		lastPosition++;
// 		if (isFound)
// 			break;
// 		count++;
// 	}
//
// 	if (*lastPosition == '\0')
// 		lastPosition = 0;
//
// 	// added to remove empty ones=======================================
// 	if (!count)
// 		return string_tokenize(outputTokens, NULL, deliminatorString);
// 	//==================================================================
// 	int i;
// 	for (i = 0; i < count; i++)
// 	{
// 		outputTokens[i] = *(startPositions + i);
// 	}
// 	outputTokens[count] = '\0';
// 	return outputTokens;
// }

//==================================================================================================

//------------------------------------------------------------------------------------------------------------------------------------------------------

//------------------------------------------------------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------------------------------------------------------------
char* string_replaceFirstByCharacter(char *outputString, const char *inputString, char newCharacter, char oldCharacter) {
	return outputString;
}
char* string_replaceAllByCharacter(char *outputString, const char *inputString, char newCharacter, char oldCharacter) {
	return outputString;
}
char* string_replaceFirstByString(char *outputString, const char *inputString, char *newCharacter, char *oldCharacter) {
	return outputString;
}
char* string_replaceAllByString(char *outputString, const char *inputString, char *newString, char *oldString) {
	return outputString;
}
//-------------------------------------------------------------------------------------------------------------------------------------------------------

// char *string_removeSubCharacter(char *inputString, char subCharacter)
// {
// 	return NULL;
// }
// char *string_removeSubString(char *inputString, char *subString)
// {
// 	return NULL;
// }
// char *string_removeAllSubCharacter(char *inputString, char subCharacter)
// {
// 	return NULL;
// }
// char *string_removeAllSubString(char *inputString, char *subString)
// {
// 	return NULL;
// }

//-------------------------------------------------------------------------------------------------------------------------------------------------------
char* string_repeat(char *outputString, char *inputString, unsigned long long count) {
	if (inputString == NULL) {
		return NULL;
	}
	if (((long long) count) < 0) {
		fprintf(stderr, "count can not be less than zero");
		return NULL;
	}
	if (count == 0) {
		return NULL;
	} else if (count == 1) {
		strcpy(outputString, inputString);
		return outputString;
	} else {
		while (count != 0) {
			// strncat(outputString, inputString, strlen(inputString));
		}
		return outputString;
	}
}
void Remove_AllOccurrence(char *str, char ch) {
	int i, j, len;

	len = strlen(str);

	for (i = 0; i < len; i++) {
		if (str[i] == ch) {
			for (j = i; j < len; j++) {
				str[j] = str[j + 1];
			}
			len--;
			i--;
		}
	}
}
//------------------------------------------------------------------------------------------------------------------------------------------------------

char* StrStr(char *str, char *substr) {
	while (*str) {
		char *begin = str;
		char *pattern = substr;
		while (*str && *pattern && *str == *pattern) {
			str++;
			pattern++;
		}
		if (!*pattern)
			return begin;
		str = begin + 1;
	}
	return NULL;
}

int string_toSignedInt(const char *const inputString) {
	return 0;
}

unsigned long long string_indexOfNonDecimalNumber(char *inputString) {
	long long index = 0;

	while (*(inputString + index)) {
		// fprintf(stdout, "%c\n", *(inputString + index));
		if (!isdigit(*(inputString + index))) {
			return index;
		}
		index++;
	}
	return index;
}

unsigned char unsignedChar_convertFromIntegerToBcd(unsigned char input) {
	unsigned char c1 = input / 10;
	unsigned char c2 = input % 10;
	unsigned char output = c1 * 16 + c2;
	return output;
}
unsigned char unsignedChar_convertFromBcdToInteger(unsigned char input) {
	unsigned char output = ((((input) >> 4) & 0xf) * 10 + ((input) & 0xf));
	return output;
}
//----------------------------------------------------------------------------------------------------------------------------------------------
#define BULK_COMMIDITY_INFORMATION_MAXIMUM_BARCODE_LENGTH 10
#define BULK_COMMIDITY_INFORMATION_MAXIMUM_MANUAL_CODE_LENGTH 4
#define BULK_COMMIDITY_INFORMATION_MAXIMUM_NAME_LENGTH 30

typedef struct {
	char barcode[BULK_COMMIDITY_INFORMATION_MAXIMUM_BARCODE_LENGTH + 1];
	char mannualCode[BULK_COMMIDITY_INFORMATION_MAXIMUM_MANUAL_CODE_LENGTH + 1];
	char name[BULK_COMMIDITY_INFORMATION_MAXIMUM_NAME_LENGTH + 1];
} BulkCommidityInformation;

BulkCommidityInformation bulkCommidityInformation[] = { { "5468789301", "1111", "Roghan" }, { "5468989876", "2222", "Morgh" }, { "1234989821", "3333", "Tokhme Morgh" }, { "8896989888", "4444", "Makaroni" }, { "3763131636", "5555", "Shir" }, { "5546334485", "6666", "Panir" }, };

const char* const bulkCommidityInformation_getName(int index) {
	if ((0 <= index) && (index <= (ARRAY_LENGTH(bulkCommidityInformation) - 1))) {
		if (strlen(&bulkCommidityInformation->name[index]) > 0) {
			return &bulkCommidityInformation->name[index];
		}
	}
	return NULL;
}
const char* const bulkCommidityInformation_getManualCode(int index) {
	if ((0 <= index) && (index <= (ARRAY_LENGTH(bulkCommidityInformation) - 1))) {
		if (strlen(&bulkCommidityInformation->mannualCode[index]) > 0) {
			return &bulkCommidityInformation->mannualCode[index];
		}
	}
	return NULL;
}
const char* const bulkCommidityInformation_getBarcode(int index) {
	if ((0 <= index) && (index <= (ARRAY_LENGTH(bulkCommidityInformation) - 1))) {
		if (strlen(&bulkCommidityInformation->barcode[index]) > 0) {
			return &bulkCommidityInformation->barcode[index];
		}
	}
	return NULL;
}

int bulkCommidityInformation_findBarcode(const char *const inputBarcode) {
	int i;
	for (i = 0; i < ARRAY_LENGTH(bulkCommidityInformation); i++) {
		if (strcmp(inputBarcode, &bulkCommidityInformation->barcode[i]) == 0) {
			return i;
		}
	}
	return -1;
}
int bulkCommidityInformation_findManualcode(const char *const inputManualCode) {
	int i;
	for (i = 0; i < ARRAY_LENGTH(bulkCommidityInformation); i++) {
		if (strcmp(inputManualCode, &bulkCommidityInformation->mannualCode[i]) == 0) {
			return i;
		}
	}
	return -1;
}
int bulkCommidityInformation_findName(const char *const inputName) {
	int i;
	for (i = 0; i < ARRAY_LENGTH(bulkCommidityInformation); i++) {
		if (strcmp(inputName, &bulkCommidityInformation->name[i]) == 0) {
			return i;
		}
	}
	return -1;
}
const char* const bulkCommidityInformation_findBarcodeByManualCode(const char *const inputManualCode) {
	int i = bulkCommidityInformation_findManualcode(inputManualCode);
	if (i != -1) {
		return bulkCommidityInformation_getBarcode(i);
	}
	return NULL;
}
const char* const bulkCommidityInformation_findBarcodeByName(const char *const inputName) {
	int i = bulkCommidityInformation_findName(inputName);
	if (i != -1) {
		return bulkCommidityInformation_getBarcode(i);
	}
	return NULL;
}
const char* const bulkCommidityInformation_findManualCodeByBarcode(const char *const inputBarcode) {
	int i = bulkCommidityInformation_findBarcode(inputBarcode);
	if (i != -1) {
		return bulkCommidityInformation_getBarcode(i);
	}
	return NULL;
}
const char* const bulkCommidityInformation_findManualCodeByName(const char *const inputName) {
	int i = bulkCommidityInformation_findName(inputName);
	if (i != -1) {
		return bulkCommidityInformation_getManualCode(i);
	}
	return NULL;
}

const char* const bulkCommidityInformation_findNameByBarcode(const char *const inputBarcode) {
	int i = bulkCommidityInformation_findBarcode(inputBarcode);
	if (i != -1) {
		return bulkCommidityInformation_getName(i);
	}
	return NULL;
}
const char* const bulkCommidityInformation_findNameByManualCode(const char *const inputManualCode) {
	int i = bulkCommidityInformation_findManualcode(inputManualCode);
	if (i != -1) {
		return bulkCommidityInformation_getName(i);
	}
	return NULL;
}

unsigned char bulkCommidityInformation_isExist(const char *const inputBarcode, const char *const inputManualCode, const char *const inputName) {
	if (inputBarcode) {
		if (strlen(inputBarcode) > 0) {
			if (bulkCommidityInformation_findBarcode(inputBarcode) != -1) {
				return 1;
			}
		}
	}
	if (inputManualCode) {
		if (strlen(inputManualCode) > 0) {
			if (bulkCommidityInformation_findManualcode(inputManualCode) != -1) {
				return 1;
			}
		}
	}
	if (inputName) {
		if (strlen(inputName) > 0) {
			if (bulkCommidityInformation_findName(inputName) != -1) {
				return 1;
			}
		}
	}
	return 0;
}

typedef struct {
	char name[20 + 1];
	int age;
} Student;
Student* student_reset(Student *thisStudent) {
	if (!thisStudent) {
		return NULL;
	}
	memset(thisStudent, 0, sizeof(Student));
	return thisStudent;
}
Student* student_student(Student *thisStudent, char *name, int age) {
	strncpy(thisStudent->name, name, sizeof(thisStudent->name) - 1);
	thisStudent->age = age;
	return thisStudent;
}
Student* student_copy(Student *thisStudent, Student *inputStudent) {
	if (!thisStudent)
		return NULL;
	if (!inputStudent) {
		return thisStudent;
	}
	memcpy(thisStudent, inputStudent, sizeof(Student));
	return thisStudent;
}
unsigned char student_isEmpty(Student *thisStudent) {
	// if (!thisStudent) return 1;
	// if ((thisStudent->age > 0) || (strlen(thisStudent->name) > 0)) {
	//     return 0;
	// }
	// return 1;

	if (!thisStudent) {
		return 0;
	}
	return (thisStudent->age <= 0) && (strlen(thisStudent->name) == 0);
}
unsigned char student_hasContain(Student *thisStudent) {
	if (!thisStudent) {
		// fprintf(stdout, "student_hasContain() 1\n");
		return 0;
	}
	if ((thisStudent->age > 0) || (strlen(thisStudent->name) > 0)) {
		// fprintf(stdout, "student_hasContain() 2\n");
		return 1;
	}
	// fprintf(stdout, "student_hasContain() 3\n");
	return 0;
}
char* const student_toString(const Student *const thisStudent, char *const outputString) {
	if (!thisStudent)
		return NULL;
	if (!outputString)
		return NULL;
	sprintf(outputString, "Student[[name: %s], [age: %d]]", thisStudent->name, thisStudent->age);
	return outputString;
}
Student* studentArray_reset(Student studentArray[], long long studentArrayLength) {
	long long i;
	for (i = 0; i < studentArrayLength; i++) {
		student_reset(&studentArray[i]);
	}
	return studentArray;
}
long long studentArray_setStudentAtIndex(Student studentArray[], long long studentArrayLength, long long index, char *name, int age) {
	if (!studentArray) {
		return -1;
	}
	if (studentArrayLength <= 0) {
		return -2;
	}
	if (index < 0) {
		return -3;
	}
	if (index > (studentArrayLength - 1)) {
		return -4;
	} else {
		student_reset(&studentArray[index]);
		student_student(&studentArray[index], name, age);
	}
	return index;
}
long long studentArray_shiftToLeftFromIndex(Student studentArray[], long long studentArrayLength, long long index) {
	if (!studentArray) {
		return -1;
	}
	if (studentArrayLength <= 0) {
		return -2;
	}
	if (index < 0) {
		return -3;
	}
	long long currentIndex;
	if (index > (studentArrayLength - 1)) {
		return -4;
	} else if (index == (studentArrayLength - 1)) {
		student_reset(&studentArray[index]);
		return index;
	} else {
		for (currentIndex = index; currentIndex < (studentArrayLength - 1);
				currentIndex++) {
			// if (!student_isEmpty(&studentArray[currentIndex])) {
			////student_reset(&studentArray[currentIndex]);
			student_copy(&studentArray[currentIndex], &studentArray[currentIndex + 1]);
			//}
		}
		student_reset(&studentArray[currentIndex]);
	}
	return currentIndex;
}
long long studentArray_deleteIndex(Student studentArray[], long long studentArrayLength, long long index) {
	if (!studentArray) {
		return -1;
	}
	if (studentArrayLength <= 0) {
		return -2;
	}
	if (index < 0) {
		return -3;
	}
	if (index > (studentArrayLength - 1)) {
		return -4;
	} else if (index <= (studentArrayLength - 1)) {
		student_reset(&studentArray[index]);
	}
	return index;
}
long long couponCommodityArray_sortByNotEmptyObject(Student studentArray[], long long studentArrayLength) {
	if (!studentArray) {
		return -1;
	}
	if (studentArrayLength <= 0) {
		return -2;
	}
	long long indexOfHasContain;
	for (indexOfHasContain = 0; indexOfHasContain < studentArrayLength;
			indexOfHasContain++) {
		// fprintf(stdout, "=================i: %lld=================\n", i);
		// student_write(stdout, studentArray, studentArrayLength);
		if (student_isEmpty(&studentArray[indexOfHasContain])) {
			// fprintf(stdout, "2\n");
			long long indexOfEmpties;
			for (indexOfEmpties = indexOfHasContain + 1;
					indexOfEmpties < studentArrayLength; indexOfEmpties++) {
				if (student_isEmpty(&studentArray[indexOfEmpties])) {
					// fprintf(stdout, "3\n");
					continue;
				} else {
					// fprintf(stdout, "4\n");
					break;
				}
			}
			// fprintf(stdout, "5, j: %lld\n", j);
			if (indexOfEmpties >= studentArrayLength) {
				// return j;
				return indexOfHasContain;
			}
			if (indexOfEmpties < studentArrayLength) {
				// fprintf(stdout, "6\n");
				// fprintf(stdout, "copy index %lld to %lld\n", j, i);
				student_copy(&studentArray[indexOfHasContain], &studentArray[indexOfEmpties]);
				student_reset(&studentArray[indexOfEmpties]);
			}
		}
	}
	return indexOfHasContain;
}
void student_write(FILE *inputFileStream, Student studentArray[], long long studentArrayLength) {
	long long i;
	for (i = 0; i < studentArrayLength; i++) {
		char str[50];
		fprintf(stdout, "student[%lld]: %s\n", i, student_toString(&studentArray[i], str));
	}
}
//----------------------------------------------------------------------------------------------------------------------------------------------

char* const faraSms_convertusernameToTrack2(char *outputTrack2String, long long outputTrack2StringTotalLength, const char *const inputUsername) {
	fmtPad_convertedByMe(outputTrack2String + string_length((const uint8_t *)(outputTrack2String)), 8, '0');
	fprintf(stdout, "outputTrack2String: %s\n", outputTrack2String);

	strcpy(outputTrack2String + string_length((const uint8_t *)(outputTrack2String)), inputUsername);
	fprintf(stdout, "outputTrack2String: %s\n", outputTrack2String);

	strcpy(outputTrack2String + string_length((const uint8_t *)(outputTrack2String)), "=");
	fprintf(stdout, "outputTrack2String: %s\n", outputTrack2String);

	fmtPad_convertedByMe(outputTrack2String + string_length((const uint8_t *)(outputTrack2String)), outputTrack2StringTotalLength - string_length((const uint8_t *)(outputTrack2String)) - 1, '0');
	fprintf(stdout, "outputTrack2String: %s\n", outputTrack2String);

	return outputTrack2String;
}

//================================================================================================

//----------------------------------------------------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------------------------------------------------------

#include <setjmp.h>
jmp_buf jumpPoint;

void functionB() {
	fprintf(stdout, "function B executed\n\n");
	longjmp(jumpPoint, 1);

	fprintf(stdout, "Never reach here\n");
}
void functionA() {
	fprintf(stdout, "function A executed\n\n");
	functionB();
}

void demo_longJump() {
	fprintf(stdout, "MainStart\n\n");
	if (setjmp(jumpPoint)) {
		fprintf(stdout, "function b jumped to main successfully\n\n");
	} else {
		functionA();
	}
}

void mustBeArranged() {
	fprintf(stdout, "============================================\n");
	{
		// void uint8_t_setBitNumberTo1(uint8_t *thisInput, size_t bitNumber) {
		// 	if (bitNumber < sizeof(*thisInput) * 8) {
		// 		*(thisInput) |= (1ULL << bitNumber);
		// 	}
		// }

		// uint8_t input = 0;
		// uint8_t_setBitNumberTo1(&input, 0);
		// fprintf(stdout, "input: %hhx\n", input);
		// input = 0;
		// uint8_t_setBitNumberTo1(&input, 7);
		// fprintf(stdout, "input: %hhx\n", input);

		// void uint8_t_setBitNumberTo0(uint8_t *thisInput, size_t bitNumber) {
		// 	if (bitNumber < sizeof(*thisInput) * 8) {
		// 		*(thisInput) &= ~(1ULL << bitNumber);
		// 	}
		// }

		// input = 0b11111111;
		// uint8_t_setBitNumberTo0(&input, 0);
		// fprintf(stdout, "input: %hhx\n", input);
		// input = 0b11110111;
		// uint8_t_setBitNumberTo0(&input, 2);
		// fprintf(stdout, "input: %hhx\n", input);
	}
	fprintf(stdout, "============================================\n");
	{
		typedef enum {
			WEEK_DAY_SATURDAY = 0x00000001, WEEK_DAY_SUNDAY = 0x00000002, WEEK_DAY_MONDAY = 0x00000004, WEEK_DAY_THUESDAY = 0x00000008, WEEK_DAY_WEDNEDDAY = 0x00000010, WEEK_DAY_THURSDAY = 0x00000020, WEEK_DAY_FRIDAY = 0x00000040,
		} WeekDay;
		WeekDay yourTurnDay = WEEK_DAY_MONDAY | WEEK_DAY_THURSDAY;
		if ((yourTurnDay & WEEK_DAY_MONDAY) || (yourTurnDay & WEEK_DAY_THURSDAY)) {
			fprintf(stdout, "It is your turn\n");
		} else {
			fprintf(stdout, "It is not your turn\n");
		}
	}
	fprintf(stdout, "============================================\n");
	{
		// int inputArray[] = {2, 20, 5, 15, 0, 4, 9, 7};
		// int inputArrayLength = ARRAY_LENGTH(inputArray);
		// intArray_writeAsDecimal(stdout, inputArray, inputArrayLength);
		// sort_bubbleByAscending(inputArray, inputArrayLength);
		// intArray_writeAsDecimal(stdout, inputArray, inputArrayLength);
		// sort_bubbleByDescending(inputArray, inputArrayLength);
		// intArray_writeAsDecimal(stdout, inputArray, inputArrayLength);
	}
	fprintf(stdout, "============================================\n");
	{
		// int inputArray[]= {16, 20, 18, 19, 17};
		// size_t inputArrayLength = ARRAY_LENGTH(inputArray);
		// intArray_writeAsDecimal(stdout, inputArray, inputArrayLength);
		// sort_selection(inputArray, inputArrayLength);
		// intArray_writeAsDecimal(stdout, inputArray, inputArrayLength);
	}
	fprintf(stdout, "============================================\n");
	{
		// // merge sort
		// int inputArray1[] = {1, 4, 9, 16, 19};
		// size_t inputArray1Length = ARRAY_LENGTH(inputArray1);
		// int inputArray2[] = {3, 7, 8, 10, 18, 15};
		// size_t inputArray2Length = ARRAY_LENGTH(inputArray2);
		// int outputArrayMerged[50];
		// size_t outputArrayMergedLength;

		// sort_merge(outputArrayMerged, &outputArrayMergedLength, inputArray1,
		//            inputArray1Length, inputArray2, inputArray2Length);

		// fprintf(stdout, "inputArray1Length: %llu\n", inputArray1Length);
		// fprintf(stdout, "inputArray2Length: %llu\n", inputArray2Length);
		// fprintf(stdout, "inputArray1Length + inputArray2Length: %llu\n",
		// inputArray1Length + inputArray2Length); fprintf(stdout,
		// "outputArrayMergedLength: %llu\n", outputArrayMergedLength);

		// intArray_writeAsDecimal(stdout, inputArray1, inputArray1Length);
		// intArray_writeAsDecimal(stdout, inputArray2, inputArray2Length);
		// intArray_writeAsDecimal(stdout, outputArrayMerged,
		// outputArrayMergedLength);
	}
	fprintf(stdout, "============================================\n");
	{
		// int inputArray[] = {2, 20, 5, 15, 0, 4, 9, 7};
		// int inputArrayLength = ARRAY_LENGTH(inputArray);
		// intArray_writeAsDecimal(stdout, inputArray, inputArrayLength);
		// sort_bubbleByAscending(inputArray, inputArrayLength);
		// intArray_writeAsDecimal(stdout, inputArray, inputArrayLength);
		// sort_bubbleByDescending(inputArray, inputArrayLength);
		// intArray_writeAsDecimal(stdout, inputArray, inputArrayLength);
	}
	fprintf(stdout, "============================================\n");
	{
		//    	unsigned short strTrimLeft(char* io_lpszText, unsigned char
		//    i_byChar)
		//    	{
		//    		signed short Index = 0, wLen;
		//
		//    		memset(g_szTempBuffer, 0, sizeof(g_szTempBuffer));
		//
		//    		wLen = strlen((char*) io_lpszText);
		//    		if (!wLen)
		//    			return 0;
		//
		//    		while (io_lpszText[Index] == i_byChar)
		//    		{
		//    			Index++;
		//    			if (Index > wLen)
		//    				return 0;
		//    		}
		//
		//    		if (Index == wLen)
		//    		{
		//    			io_lpszText[0] = NULL;
		//    			return Index;
		//    		}
		//
		//    		strcpy(g_szTempBuffer, io_lpszText + Index);
		//    		memset(io_lpszText, 0, wLen);
		//    		memcpy(io_lpszText, g_szTempBuffer, wLen - Index);
		//    		io_lpszText[wLen - Index] = 0;
		//
		//    		return Index;
		//    	}
		//
		//    	void strTrimRight(char* io_lpszText, unsigned char i_byChar)
		//    	{
		//    		signed short Index = 0, wLen;
		//
		//    		memset(g_szTempBuffer, 0, sizeof(g_szTempBuffer));
		//
		//    		wLen = strlen((char*) io_lpszText);
		//    		if (!wLen)
		//    			return;
		//
		//    		Index = wLen - 1;
		//    		while (io_lpszText[Index] == i_byChar)
		//    		{
		//    			Index--;
		//    			if (Index <= 0)
		//    				return;
		//    		}
		//
		//    		Index++;
		//    		strncpy(g_szTempBuffer, io_lpszText, Index);
		//    		g_szTempBuffer[Index] = 0;
		//    		memset(io_lpszText, 0, wLen);
		//    		strcpy(io_lpszText, g_szTempBuffer);
		//    	}
		//
		//    	void strTrimSpace(char* io_lpszText)
		//    	{
		//    		strTrimLeft(io_lpszText, ' ');
		//    		strTrimRight(io_lpszText, ' ');
		//    	}
	}
	fprintf(stdout, "============================================\n");
	{
		// int search_linear(int inputArray[], int inputArrayLength, int key) {
		// 	int i;
		// 	for (i = 0; i < inputArrayLength; ++i) {
		// 		if (inputArray[i] == key) {
		// 			return i;
		// 		}
		// 	}
		// 	return -1;
		// }
		// int inputArray[] = {987, 564, 258, 963, 345, 124, 5, 7, 9, 4, 1, 6,
		// }; int key = 963; fprintf(stdout, "index of element %d: %d\n", key,
		// search_linear(inputArray, ARRAY_LENGTH(inputArray), key)); key =6;
		// fprintf(stdout, "index of element %d: %d\n", key,
		// search_linear(inputArray, ARRAY_LENGTH(inputArray), key));
		//  key = 255;
		// fprintf(stdout, "index of element %d: %d\n", key,
		// search_linear(inputArray, ARRAY_LENGTH(inputArray), key));
	}
	fprintf(stdout, "============================================\n");
	{
		// int search_binary(const int thisArray[], const int thisArrayLength,
		// int searchKey, int low, int high) { 	int middle; 	while (low <=
		// high) { 		middle = (low + high) / 2; 		if
		// (searchKey
		// ==
		// thisArray[middle]) { 			return middle; } else if
		// (searchKey < thisArray[middle]){ 			high = middle -
		// 1; 		} else { 			low = middle + 1;
		// 		}
		// 	}
		// 	return -1;
		// }
	}
}

//=====================================================================================================================================
bool encoding_isIranSystem(const int8_t *const thisString) {
	if (!string_has_content((const uint8_t *)((char*) thisString))) {
		return false;
	}
	uint8_t *p = (uint8_t*) thisString;
	while (*p) {
		uint8_t c = (uint8_t) *p;
		if ((0x80 <= c && c <= 0xAF) || (0xE0 <= c && c <= 0xFE) || (0x20 <= c && c <= 0x2F) || (0x3A <= c && c <= 0x40) || (0x5B <= c && c <= 0x60) || (0x7B <= c && c <= 0x7E)
		// others characters are .,... point in ascii, ...
		) {
			// nothing
		} else {
			return false;
		}
		p++;
	}
	return true;
}
//--------------------------------------------------------------------------------------------------------------------------------------

int sort_bubbleByDescending(int inputArray[], size_t inputArrayLength) {
	int i;
	int step;
	for (step = 0; step < inputArrayLength - 1; step++) {
		for (i = 0; i < inputArrayLength - step - 1; i++) {
			if (inputArray[i] < inputArray[i + 1]) {
				int_swap(&inputArray[i], &inputArray[i + 1]);
			}
		}
	}
	return 0;
}
int sort_bubbleByAscending(int inputArray[], size_t inputArrayLength) {
	int i;
	int step;
	for (step = 0; step < inputArrayLength - 1; step++) {
		for (i = 0; i < inputArrayLength - step - 1; i++) {
			if (inputArray[i] > inputArray[i + 1]) {
				int_swap(&inputArray[i], &inputArray[i + 1]);
			}
		}
	}
	return 0;
}
size_t sort_merge(int outputArrayMerged[], size_t *outputArrayMergedLength, int inputArray1[], size_t inputArray1Length, int inputArray2[], size_t inputArray2Length) {
	size_t i = 0;  // int inputArray1Iterator = 0;
	size_t j = 0;  // int inputArray2Iterator = 0;
	size_t k = 0;  // int outputArrayMergedIterator = 0;
	while ((i < inputArray1Length) && (j < inputArray2Length)) {
		if (inputArray1[i] < inputArray2[j]) {
			outputArrayMerged[k] = inputArray1[i];
			i++;
		} else {
			outputArrayMerged[k] = inputArray2[j];
			j++;
		}
		k++;
	}
	size_t t = 0;
	for (t = i; t < inputArray1Length; t++) {
		outputArrayMerged[k] = inputArray1[t];
		k++;
	}
	for (t = j; t < inputArray2Length; t++) {
		outputArrayMerged[k] = inputArray2[t];
		k++;
	}
	*outputArrayMergedLength = k;
	return k;
}
int sort_selection(int inputArray[], size_t inputArrayLength) {
	int indexOfMinimumElement;
	size_t i = 0;
	size_t j;
	for (i = 0; i < inputArrayLength - 1; i++) {
		indexOfMinimumElement = i;
		for (j = i + 1; j < inputArrayLength; j++) {
			if (inputArray[j] < inputArray[indexOfMinimumElement]) {
				indexOfMinimumElement = j;
			}
		}
		if (indexOfMinimumElement != i) {
			int_swap(&inputArray[i], &inputArray[indexOfMinimumElement]);
		}
	}
	return 0;
}
int32_t* sort_insertion(int32_t thisArray[], size_t thisArrayLength) {
	if (!thisArray) {
		return NULL;
	}
	if ((int64_t) thisArrayLength <= 0) {
		return thisArray;
	}
	size_t i;
	for (i = 0; i < thisArrayLength; ++i) {
		size_t j;
		int32_t key = thisArray[i];
		for (j = i - 1; j >= 0; j--) {
			if (thisArray[j] > key) {
				thisArray[j + 1] = thisArray[j];
			} else {
				break;
			}
		}
		thisArray[j + 1] = key;
	}
	return thisArray;
}
// must be check, it is not correct
void uint8_t_setBitNumberTo1(uint8_t *thisInput, size_t bitNumber) {
	if (bitNumber < sizeof(uint8_t) * 8) {
		*(thisInput) |= (1ULL << bitNumber);
	}
}
// must be check, it is not correct
void uint8_t_setBitNumberTo0(uint8_t *thisInput, size_t bitNumber) {
	if (bitNumber < sizeof(uint8_t) * 8) {
		*(thisInput) &= ~(1ULL << bitNumber);
	}
}


//--------------------------------------------------------------------------------------------------------------------------------------
#define LEFT_PADDED		1
#define RIGHT_PADDED	2
#define F_PADDED		1
#define SPACE_PADDED	' '
#define ZERO_PADDED		0

char GetDigit(char ch){
	if ((ch >= '0' && ch <= '9') || (ch == '='))
		return ch - '0';
	if ( ch >= 'A' && ch <= 'F')
		return 10 + ch - 'A';
	if ( ch >= 'a' && ch <= 'f')
		return 10 + ch - 'a';
	if (ch == '=')
		return 0x0d;
	return 0;
}
void  str2bcd(uint8_t *str, uint8_t*output, int len, char padLeft, unsigned char padVal) {
	int start = (((len & 0x0001) == 1) && padLeft == LEFT_PADDED) ? 1 : 0;
	int i = 0;
	memset(output, 0, (len + 1) >> 1);
	for (i = start; i < len + start; i++){
		output[i >> 1] |= GetDigit(str[i - start]) << ((i & 1) == 1 ? 0 : 4);

	}
	if (len & 0x01) {
		if (padVal == F_PADDED) {
			output[(len >> 1)] |= 0x0F;
		}
	}
}
//--------------------------------------------------------------------------------------------------------------------------------------
typedef struct LinkedList LinkedList;
typedef struct LinkedList {
	int *data;
	LinkedList *next;
} LinkedList;

LinkedList *start = NULL;

void linkedList_create(size_t nodes) {
	int i;
	LinkedList *n;
	LinkedList *temp;
	for (i = 0; i < nodes; i++) {
		n = (LinkedList*) malloc(sizeof(LinkedList) * 1);
		if (!n)
			return;
		fprintf(stdout, "Enter data\n");
		int data = 0;
		fscanf(stdin, "%d", &data);
		fprintf(stdout, "data: %d\n", data);
		n->data = &data;
		n->next = NULL;
		if (start == NULL) {
			start = n;
		} else {
			temp = start;
			while (temp->next != NULL) {
				temp = temp->next;
			}
			temp->next = n;
		}
	}
	free(n);
}
void linkedList_insert() {
	LinkedList *n = (LinkedList*) malloc(sizeof(LinkedList) * 1);
	if (!n)
		return;
	fprintf(stdout, "Enter data\n");
	int data = 0;
	fscanf(stdin, "%d", &data);
	n->data = &data;
	n->next = NULL;
	if (start == NULL) {
		start = n;
	} else {
		n->next = start;
	}
	free(n);
}
void linkedList_delete() {
	if (start == NULL) {
		fprintf(stdout, "No nodes are exists...\n");
	} else {
		LinkedList *temp = start;
		start = temp->next;
		free(temp);
		fprintf(stdout, "Node was deleted...\n");
	}
}
void linkedList_traverse() {
	LinkedList *temp = start;
	fprintf(stdout, "Content of the list...\n");
	if (start == NULL) {
		fprintf(stdout, "Empty list...\n");
		return;
	} else {
		while (temp != NULL) {
			fprintf(stdout, "temp->data: %d, ", *temp->data);
			temp = temp->next;
		}

		temp = start;
		start = temp->next;
		free(temp);
		fprintf(stdout, "Node was deleted...\n");
	}
}
size_t linkedList_count(LinkedList *linkedList) {
	size_t c = 0;
	while (linkedList != NULL) {
		c++;
		linkedList = linkedList->next;
	}
	return c;
}
void linkedListDemo() {
	while (true) {
		fprintf(stdout, "1. Create a list\n");
		fflush(stdout);
		fprintf(stdout, "2. Insert\n");
		fflush(stdout);
		fprintf(stdout, "3. Delete\n");
		fflush(stdout);
		fprintf(stdout, "4. Traverse\n");
		fflush(stdout);
		fprintf(stdout, "5. Count\n");
		fflush(stdout);
		fprintf(stdout, "6. Exit\n");
		fflush(stdout);
		fprintf(stdout, "Enter your choice\n");
		fflush(stdout);
		int userNumber = 0;
		fscanf(stdin, "%d", &userNumber);
		fflush(stdin);
		fprintf(stdout, "userNumber: %d\n", userNumber);
		fflush(stdout);
		switch (userNumber) {
		case 1:
			if (start == NULL) {
				fprintf(stdout, "Enter number of nodes:\n");
				// fflush(stdout);
				int nodes = 0;
				fscanf(stdin, "%d", &nodes);
				// fflush(stdin);
				fprintf(stdout, "nodes: %d\n", nodes);
				// fflush(stdout);
				linkedList_create(nodes);
			} else {
				fprintf(stdout, "List is already created\n");
				// fflush(stdout);
			}
			break;
		case 2:
			linkedList_insert();
			break;
		case 3:
			linkedList_delete();
			break;
		case 4:
			linkedList_traverse();
			break;
		case 5:
			fprintf(stdout, "count: %zu\n", linkedList_count(start));
			fflush(stdout);
			break;
		case 6:
			return;

		default:
			break;
		}
	}
}

//--------------------------------------------------------------------------------------------------------------------------------------
void uint64ToHex(uint64_t value, char *hexString) {
	int i;
	for (i = 0; i < 16; i++) {
		int nibble = (value >> (60 - 4 * i)) & 0xF;
		hexString[i] = nibble < 10 ? '0' + nibble : 'a' + (nibble - 10);
	}
	hexString[16] = '\0';  // Add null terminator at the end
}
int iSplitStr(const char *pcStr, int iStr1Len, char *pcStr1, char *pcStr2) {
	int iPos, iAdd;
	int iLen = strlen(pcStr);

	// �Ҳ��λ��
	for (iPos = 0, iAdd = 0; iPos < iLen;) {
		if (iAdd >= iStr1Len) {
			break;
		}

		if (((unsigned char) pcStr[iPos]) >= 0x81) {
			if (((unsigned char) pcStr[iPos + 1]) < 0x40) {
				// 18030�ֿ�
				iPos += 4;
				iAdd += 2;
				if (iAdd > iStr1Len) {
					iPos -= 4;
					break;
				}
			} else {
				// GBK ����
				iPos += 2;
				iAdd += 2;
				if (iAdd > iStr1Len) {
					iPos -= 2;
					break;
				}
			}
		} else {
			// ASC �ַ�
			iPos++;
			iAdd += 1;
		}
	}

	if (iPos <= 0) {
		return -1;
	}

	// ����ֳ��Ȳ�ֵ��ַ���
	memcpy(pcStr1, pcStr, iPos);
	pcStr1[iPos] = 0;

	if (iPos < iLen) {
		// ��ֺ�ʣ�µ��ַ���
		memcpy(pcStr2, &pcStr[iPos], iLen - iPos);
		pcStr2[iLen - iPos] = 0;
	}

	return 0;
}
int IntToBcd(unsigned long intDat, unsigned char *bcdDat, unsigned short intLen) {
	int i = 0;
	unsigned long temp = 0;

	for (i = intLen - 1; i >= 0; i--) {
		temp = intDat % 100;
		bcdDat[i] = ((temp / 10) << 4) + ((temp % 10) & 0x0F);
		intDat /= 100;
	}

	return 0;
}
signed long long BcdToLongLong(unsigned char *pucBcd, unsigned char ucBcdLen) {
	unsigned char i;
	signed long long llValue = 0;
	for (i = 0; i < ucBcdLen; i++) {
		llValue *= 10;
		llValue += (pucBcd[i] >> 4) & 0x0F;
		llValue *= 10;
		llValue += (pucBcd[i]) & 0x0F;
	}

	return llValue;
}
//============================================================================================================================================
void encoding_convertToIranSystem(int8_t *utf8Text) {
	size_t length = string_length((const uint8_t *)(utf8Text));
	size_t i;
	for (i = 0; i < length; i++) {
		if ((uint8_t)utf8Text[i] >= 180 && (uint8_t)utf8Text[i] <= 219) {
			utf8Text[i] = utf8Text[i] - 96;
		} else if ((uint8_t)utf8Text[i] >= 220 && (uint8_t)utf8Text[i] <= 252) {
			utf8Text[i] = utf8Text[i] - 160;
		}
	}
}
void encoding_convertToIranSystem_test() {
	char persianText[] = "سلام دنیا";
	printf("Original Text: %s\n", persianText);
	debug_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("persianText: %s, string_length(persianText): %llu"), persianText, string_length((const uint8_t *)(persianText)));

	encoding_convertToIranSystem((int8_t *)(persianText));

	printf("Converted Text: %s\n", persianText);
	debug_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("persianText: %s, string_length(persianText): %llu"), persianText, string_length((const uint8_t *)(persianText)));
	debug_uint8Array_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("persianText: "), (int8_t *)(persianText), string_length((const uint8_t *)(persianText)), NULL);
}
void encoding_convertToUTF8_1(int8_t *text) {
	int length = strlen((const char *)(text));
	uint8_t utf8[4];  // UTF-8 can have up to 4 bytes per character

	for (int i = 0; i < length; i++) {
		uint16_t code = (uint8_t)text[i];
		if (code >= 0x0600 && code <= 0x06FF) {
			utf8[0] = 0xD8 + ((text[i] >> 8) & 0x07);
			utf8[1] = 0x80 + (text[i] & 0x3F);
			utf8[2] = 0;
			utf8[3] = 0;
			printf("utf8: %s", utf8);
			printf("utf8: %X%X%X%x\n", utf8[0], utf8[1], utf8[2], utf8[3]);
		}
	}
}
void encoding_convertToUTF8(char *text) {
	int length = strlen(text);
	unsigned char utf8[4];  // UTF-8 can have up to 4 bytes per character

	for (int i = 0; i < length; i++) {
		uint16_t code = (uint8_t)text[i];
		if (code >= 0x0600 && code <= 0x06FF) {
			utf8[0] = 0xD8 + ((code & 0x03C0) >> 6);
			utf8[1] = 0x80 + (code & 0x03F);
			utf8[2] = 0x00;
			utf8[3] = 0x00;
			printf("utf8: %s", utf8);
			printf("utf8: %X%X%X%x\n", utf8[0], utf8[1], utf8[2], utf8[3]);
		}
	}
}
//--------------------------------------------------------------------------------------------------------------------------------------
int64_t string_convertDecimalStringToNumber(char *__this__) {
	if (string_is_empty((const uint8_t *)(__this__))) {
		return 0xFFFFFFFFFFFFFFFF;
	}
	int64_t output = 0;
	int64_t i = 0;
	int64_t sign = 1;

	// Handle negative numbers
	if ((*(__this__ + 0)) == '-') {
		sign = -1;
		i = 1;
	}

	// Iterate through each character of the string
	for (; (*(__this__ + i)) != '\0'; i++) {
		output = output * 10 + ((*(__this__ + i)) - '0');
	}

	return sign * output;
}

//=========================================================================================================
typedef enum {
	MOBILE_PHONE_OPERATOR_TYPE_START = 0, MOBILE_PHONE_OPERATOR_TYPE_MCI, MOBILE_PHONE_OPERATOR_TYPE_MTN, MOBILE_PHONE_OPERATOR_TYPE_RIGHTEL, MOBILE_PHONE_OPERATOR_TYPE_END,
} MobilePhoneOperatorType;

uint8_t *mciNormalAmounts[] = { (uint8_t *)("11111"), (uint8_t *)("22222"), (uint8_t *)("666666666") };
uint8_t *mciTopupAmounts[] = { (uint8_t *)("33333"), (uint8_t *)("44444"), };
// uint8_t mciNormalAmounts[][12 + 1] = {
//     "11111",
//     "22222",
//     "666666666"};
// uint8_t mciTopupAmounts[][12 + 1] = {
//     "33333",
//     "44444",
// };

uint8_t *mtnNormalAmounts[] = { (uint8_t *)("55555"), (uint8_t *)("66666"), };
uint8_t *mtnTopupAmounts[] = { (uint8_t *)("77777"), (uint8_t *)("88888"), };
uint8_t *rightelNormalAmounts[] = { (uint8_t *)("99999"), (uint8_t *)("AAAAA"), };
uint8_t *rightelTopupAmounts[] = { (uint8_t *)("BBBBB"), (uint8_t *)("CCCCC"), };

typedef struct {
	MobilePhoneOperatorType mobilePhoneOperatorType;
	uint8_t **normalAmountsArray;
	uint8_t **topupAmountsArray;
} MobilePhoneOperatorInformation;
MobilePhoneOperatorInformation* mobilePhoneOperatorInformation_reset(MobilePhoneOperatorInformation *__this__) {
	if (__this__) {
		__this__->mobilePhoneOperatorType = MOBILE_PHONE_OPERATOR_TYPE_START;
		__this__->normalAmountsArray = NULL;
		__this__->topupAmountsArray = NULL;
	}
	return __this__;
}
MobilePhoneOperatorInformation* mobilePhoneOperatorInformation_init(MobilePhoneOperatorInformation *__this__, MobilePhoneOperatorType mobilePhoneOperatorType, uint8_t *normalAmounts[], uint8_t *topupAmounts[]) {
	if (__this__) {
		mobilePhoneOperatorInformation_reset(__this__);
		__this__->mobilePhoneOperatorType = mobilePhoneOperatorType;
		__this__->normalAmountsArray = normalAmounts ? normalAmounts : NULL;
		__this__->topupAmountsArray = topupAmounts ? topupAmounts : NULL;
	}
	return __this__;
}
bool mobilePhoneOperatorInformation_isInitied(MobilePhoneOperatorInformation *__this__) {
	// if (__this__) {
	//     if (__this__->mobilePhoneOperatorType != MOBILE_PHONE_OPERATOR_TYPE_START && __this__->mobilePhoneOperatorType != MOBILE_PHONE_OPERATOR_TYPE_END) {
	//         if (__this__->normalAmountsArray != NULL && __this__->topupAmountsArray != NULL) {
	//             return true;
	//         }
	//     }
	// }
	// return false;

	return (__this__) && (__this__->mobilePhoneOperatorType != MOBILE_PHONE_OPERATOR_TYPE_START && __this__->mobilePhoneOperatorType != MOBILE_PHONE_OPERATOR_TYPE_END) && (__this__->normalAmountsArray != NULL && __this__->topupAmountsArray != NULL);
}
MobilePhoneOperatorType mobilePhoneOperatorInformation_getMobilePhoneOperator(MobilePhoneOperatorInformation *__this__) {
	return __this__ ? __this__->mobilePhoneOperatorType : MOBILE_PHONE_OPERATOR_TYPE_START;
}

uint8_t* mobilePhoneOperatorInformation_getNormalAmountAtIndex(MobilePhoneOperatorInformation *__this__, size_t index) {
	if (mobilePhoneOperatorInformation_isInitied(__this__) && ((0 <= (int64_t) index) && ((int64_t) index < ARRAY_LENGTH(__this__->normalAmountsArray)))) {
		return __this__->normalAmountsArray[index];
	}
	return NULL;
}
uint8_t* mobilePhoneOperatorInformation_getTopupAmountAtIndex(MobilePhoneOperatorInformation *__this__, size_t index) {
	if (mobilePhoneOperatorInformation_isInitied(__this__) && ((0 <= (int64_t) index) && ((int64_t) index < ARRAY_LENGTH(__this__->topupAmountsArray)))) {
		return __this__->normalAmountsArray[index];
	}
	return NULL;
}

//=================================================================================================
const uint8_t* getCardBankName(const uint8_t *cardOrPan) {
	if (cardOrPan != NULL && strlen((const char *)(cardOrPan)) > 5) {
		char sixFirstDigit[6 + 1];
		strncpy(sixFirstDigit, (const char *)(cardOrPan), 6);
		sixFirstDigit[6] = '\0';
		if (strcmp(sixFirstDigit, "16606") == 0) {
			return (const uint8_t *)("بانک مرکزی");
		}
		if (strcmp(sixFirstDigit, "502806") == 0 || strcmp(sixFirstDigit, "504706") == 0) {
			return (const uint8_t *)("بانک شهر");
		} else if (strcmp(sixFirstDigit, "502908") == 0) {
			return (const uint8_t *)("بانک توسعه تعاون");
		} else if (strcmp(sixFirstDigit, "502938") == 0) {
			return (const uint8_t *)("بانک دی");
		} else if (strcmp(sixFirstDigit, "589210") == 0) {
			return (const uint8_t *)("بانک سپه");
		} else if (strcmp(sixFirstDigit, "589463") == 0) {
			return (const uint8_t *)("بانک رفاه");
		} else if (strcmp(sixFirstDigit, "603769") == 0) {
			return (const uint8_t *)("بانک صادرات ایران");
		} else if (strcmp(sixFirstDigit, "603770") == 0 || strcmp(sixFirstDigit, "639217") == 0) {
			return (const uint8_t *)("بانک کشاورزی");
		} else if (strcmp(sixFirstDigit, "603799") == 0) {
			return (const uint8_t *)("بانک ملی");
		} else if (strcmp(sixFirstDigit, "610433") == 0) {
			return (const uint8_t *)("بانک ملت");
		} else if (strcmp(sixFirstDigit, "621986") == 0) {
			return (const uint8_t *)("بانک سامان");
		} else if (strcmp(sixFirstDigit, "636214") == 0 || strcmp(sixFirstDigit, "186214") == 0) {
			return (const uint8_t *)("بانک آینده");
		} else if (strcmp(sixFirstDigit, "622106") == 0 || strcmp(sixFirstDigit, "627884") == 0 || strcmp(sixFirstDigit, "639194") == 0) {
			return (const uint8_t *)("بانک پارسیان");
		} else if (strcmp(sixFirstDigit, "627353") == 0 || strcmp(sixFirstDigit, "585983") == 0) {
			return (const uint8_t *)("بانک تجارت");
		} else if (strcmp(sixFirstDigit, "627381") == 0) {
			return (const uint8_t *)("بانک سپه (انصار سابق)");
		} else if (strcmp(sixFirstDigit, "627412") == 0) {
			return (const uint8_t *)("بانک اقتصاد نوین");
		} else if (strcmp(sixFirstDigit, "627488") == 0 || strcmp(sixFirstDigit, "502910") == 0) {
			return (const uint8_t *)("بانک کارآفرین");
		} else if (strcmp(sixFirstDigit, "627648") == 0 || strcmp(sixFirstDigit, "207177") == 0) {
			return (const uint8_t *)("بانک توسعه صادرات");
		} else if (strcmp(sixFirstDigit, "627760") == 0) {
			return (const uint8_t *)("پست بانک");
		} else if (strcmp(sixFirstDigit, "627961") == 0) {
			return (const uint8_t *)("بانک صنعت و معدن");
		} else if (strcmp(sixFirstDigit, "628023") == 0) {
			return (const uint8_t *)("بانک مسکن");
		} else if (strcmp(sixFirstDigit, "639346") == 0) {
			return (const uint8_t *)("بانک سینا");
		} else if (strcmp(sixFirstDigit, "639347") == 0 || strcmp(sixFirstDigit, "502229") == 0) {
			return (const uint8_t *)("بانک پاسارگارد");
		} else if (strcmp(sixFirstDigit, "639607") == 0) {
			return (const uint8_t *)("بانک سرمایه");
		} else if (strcmp(sixFirstDigit, "628157") == 0) {
			return (const uint8_t *)("اعتباری توسعه");
		} else if (strcmp(sixFirstDigit, "606373") == 0) {
			return (const uint8_t *)("مهر ایران");
		} else if (strcmp(sixFirstDigit, "505416") == 0) {
			return (const uint8_t *)("بانک گردشگری");
		} else if (strcmp(sixFirstDigit, "505785") == 0) {
			return (const uint8_t *)("بانک ایران زمین");
		} else if (strcmp(sixFirstDigit, "639599") == 0 || strcmp(sixFirstDigit, "639591") == 0) {
			return (const uint8_t *)("بانک قوامین");
		} else if (strcmp(sixFirstDigit, "636795") == 0) {
			return (const uint8_t *)("بانک مرکزی");
		} else if (strcmp(sixFirstDigit, "639370") == 0) {
			return (const uint8_t *)("بانک سپه (مهر سابق)");
		} else if (strcmp(sixFirstDigit, "505801") == 0) {
			return (const uint8_t *)("اعتباری کوثر");
		} else if (strcmp(sixFirstDigit, "606256") == 0) {
			return (const uint8_t *)("اعتباری ملل");
		} else if (strcmp(sixFirstDigit, "636949") == 0) {
			return (const uint8_t *)("بانک سپه (حکمت سابق)");
		} else if (strcmp(sixFirstDigit, "504172") == 0) {
			return (const uint8_t *)("بانک رسالت");
		} else if (strcmp(sixFirstDigit, "505809") == 0 || strcmp(sixFirstDigit, "585947") == 0) {
			return (const uint8_t *)("بانک خاورمیانه");
		} else if (strcmp(sixFirstDigit, "507677") == 0) {
			return (const uint8_t *)("موسسه اعتباری نور");
		} else if (strcmp(sixFirstDigit, "300033") == 0) {
			return (const uint8_t *)("ایساکو");
		}
		return (const uint8_t *)("سایر");
	} else {
		return (const uint8_t *)("سایر");
	}
	return (const uint8_t *)("");
}

#define BANK_NAME_MAXIMUM_LENGTH 50
#define BANK_BIN_MAXIMUM_LENGTH 6
#define BANK_BIN_MAXIMUM_COUNT 10

// typedef struct {
//     uint8_t name[BANK_NAME_MAXIMUM_LENGTH];
//     uint8_t bins[BANK_BIN_MAXIMUM_COUNT][BANK_BIN_MAXIMUM_LENGTH + 1];
// } Bank;
typedef struct {
	uint8_t name[BANK_NAME_MAXIMUM_LENGTH];
	uint8_t **bins;
	size_t binsLength;
} Bank;

const uint8_t* country_banks_getBankName(const Transaction *const __this__, size_t countryId) {
	if (!__this__ /*|| string_is_empty(__this__->track2)*/) {
		return NULL;
	}
	//===========================================================================================
	uint8_t cardOrPan[MAGNETIC_CARD_MAXIMUM_LENGTH_OF_PAN + 1] = { 0 };
	// transaction_customer_getCardNumber(__this__, cardOrPan, ARRAY_LENGTH(cardOrPan));
	//===========================================================================================
	char sixFirstDigit[6 + 1] = { 0 };
	strncpy(sixFirstDigit, (const char *)(cardOrPan), 6);
	//===========================================================================================
	uint8_t *output = NULL;
	if (strcmp(sixFirstDigit, "16606") == 0 || strcmp(sixFirstDigit, "636795") == 0) {
		// output = STRING_RESOURCE_BANKE_MARKAZI;
	} else if (strcmp(sixFirstDigit, "502806") == 0 || strcmp(sixFirstDigit, "504706") == 0) {
		// output = STRING_RESOURCE_BANKE_SHAR;
	} else if (strcmp(sixFirstDigit, "502908") == 0) {
		// output = STRING_RESOURCE_BANKE_TOSEE_TAVON;
	} else if (strcmp(sixFirstDigit, "502938") == 0) {
		// output = STRING_RESOURCE_BANKE_DEY;
	} else if (strcmp(sixFirstDigit, "589210") == 0) {
		// output = STRING_RESOURCE_BANKE_SEPAH;
	} else if (strcmp(sixFirstDigit, "589463") == 0) {
		// output = STRING_RESOURCE_BANKE_REFAH;
	} else if (strcmp(sixFirstDigit, "603769") == 0) {
		// output = STRING_RESOURCE_BANKE_SADERAT;
	} else if (strcmp(sixFirstDigit, "603770") == 0 || strcmp(sixFirstDigit, "639217") == 0 || strcmp(sixFirstDigit, "505809") == 0 || strcmp(sixFirstDigit, "585947") == 0) {
		// output = STRING_RESOURCE_BANKE_KESHAVARZI;
	} else if (strcmp(sixFirstDigit, "603799") == 0) {
		// output = STRING_RESOURCE_BANKE_MELLI;
	} else if (strcmp(sixFirstDigit, "610433") == 0) {
		// output = STRING_RESOURCE_BANKE_MELLAT;
	} else if (strcmp(sixFirstDigit, "621986") == 0) {
		// output = STRING_RESOURCE_BANKE_SAMAN;
	} else if (strcmp(sixFirstDigit, "636214") == 0 || strcmp(sixFirstDigit, "186214") == 0) {
		// output = STRING_RESOURCE_BANKE_AYANDEH;
	} else if (strcmp(sixFirstDigit, "622106") == 0 || strcmp(sixFirstDigit, "627884") == 0 || strcmp(sixFirstDigit, "639194") == 0) {
		// output = STRING_RESOURCE_BANKE_PARSIAN;
	} else if (strcmp(sixFirstDigit, "627353") == 0 || strcmp(sixFirstDigit, "585983") == 0) {
		// output = STRING_RESOURCE_BANKE_TEJARAT;
	} else if (strcmp(sixFirstDigit, "627381") == 0) {
		// output = STRING_RESOURCE_BANKE_SEPAH_ANSAR_E_SABEGH;
	} else if (strcmp(sixFirstDigit, "627412") == 0) {
		// output = STRING_RESOURCE_BANKE_EGHTESADE_NOVIN;
	} else if (strcmp(sixFirstDigit, "627488") == 0 || strcmp(sixFirstDigit, "502910") == 0) {
		// output = STRING_RESOURCE_BANKE_KAR_AFARIN;
	} else if (strcmp(sixFirstDigit, "627648") == 0 || strcmp(sixFirstDigit, "207177") == 0) {
		// output = STRING_RESOURCE_BANKE_TOSEE_SADERAT;
	} else if (strcmp(sixFirstDigit, "627760") == 0) {
		// output = STRING_RESOURCE_BANKE_POST_BANK;
	} else if (strcmp(sixFirstDigit, "627961") == 0) {
		// output = STRING_RESOURCE_BANKE_SANAT_VA_MADAN;
	} else if (strcmp(sixFirstDigit, "628023") == 0) {
		// output = STRING_RESOURCE_BANKE_MASKAN;
	} else if (strcmp(sixFirstDigit, "639346") == 0) {
		// output = STRING_RESOURCE_BANKE_SINA;
	} else if (strcmp(sixFirstDigit, "639347") == 0 || strcmp(sixFirstDigit, "502229") == 0) {
		// output = STRING_RESOURCE_BANKE_PASARGAD;
	} else if (strcmp(sixFirstDigit, "639607") == 0) {
		// output = STRING_RESOURCE_BANKE_SARMAYEH;
	} else if (strcmp(sixFirstDigit, "628157") == 0) {
		// output = STRING_RESOURCE_BANKE_ETEBARIYE_TOSEE;
	} else if (strcmp(sixFirstDigit, "606373") == 0) {
		// output = STRING_RESOURCE_BANKE_MEHR_IRAN;
	} else if (strcmp(sixFirstDigit, "505416") == 0) {
		// output = STRING_RESOURCE_BANKE_GARDESHGARI;
	} else if (strcmp(sixFirstDigit, "505785") == 0) {
		// output = STRING_RESOURCE_BANKE_IRAN_ZAMIN;
	} else if (strcmp(sixFirstDigit, "639599") == 0 || strcmp(sixFirstDigit, "639591") == 0) {
		// output = STRING_RESOURCE_BANKE_GHAVAMIN;
	} else if (strcmp(sixFirstDigit, "639370") == 0) {
		// output = STRING_RESOURCE_BANKE_SEPAH_MEHR_E_SABEGH;
	} else if (strcmp(sixFirstDigit, "505801") == 0) {
		// output = STRING_RESOURCE_BANKE_ETEBARIYE_KOSAR;
	} else if (strcmp(sixFirstDigit, "606256") == 0) {
		// output = STRING_RESOURCE_BANKE_ETEBARIYE_MELLAL;
	} else if (strcmp(sixFirstDigit, "636949") == 0) {
		// output = STRING_RESOURCE_BANKE_SEPAH_HEKMAT_E_SABEGH;
	} else if (strcmp(sixFirstDigit, "504172") == 0) {
		// output = STRING_RESOURCE_BANKE_RESALAT;
	} else if (strcmp(sixFirstDigit, "507677") == 0) {
		// output = STRING_RESOURCE_BANKE_ETEBARIYE_NOOR;
	} else if (strcmp(sixFirstDigit, "300033") == 0) {
		// output = STRING_RESOURCE_BANKE_ISACO;
	}
	return output;
}

//=======================================================================================================================================
static const char cardBins[][6 + 1] = { "603799",  // 1 Melli
"603769",  // 2 saderat
"610433",  // 3 mellat
"589210",  // 4 sepah
"627353",  // 5 tejarat
"585983",  // 6 tejarat
"627488",  // 7 karafarin
"603770",  // 8 keshavarzi
"639217",  // 9 keshavarzi
"627884",  // 10 parsian
"622106",  // 11 parsian
"628023",  // 12 maskan
"589463",  // 13 refah
"502229",  // 14 pasargad
"639347",  // 15 pasargad
"627412",  // 16 EN
"627381",  // 17 ansar
"621986",  // 18 saman
"639346",  // 19
"504706",  // 20
"502806",  // 21
"639607",  // 22
"627760",  // 23
"606373",  // 24
"636214",  // 25
"627961",  // 26
"502938",  // 27
"628157",  // 28
"627648",  // 29
"207177",  // 30
"504172",  // 31
"502908",  // 32
"505785",  // 33
"505416",  // 34
"636949",  // 35
"639599",  // 36 Sepah (Ghavamin sabegh)
"639591",  // 37 Sepah (Ghavamin sabegh)
"505809",  // 38
"585947",  // 39
"505801",  // 40
"606256",  // 41
"300033",  // 42
"581874",  // 43
"507677",  // 44 Moasseye noor
"186214",  // 45
"636795",  // 46
"16606",   // 47
"639370",  // 48 mehr eghtesad
"", };

static const char stringsResourceBankName[][24] = {

"\xf6\x90\xa4\xfe\x90\x20\xfc\xf3\xf5\x20\xed\xf7\x91\x93",          // 1 Melli
"\x96\x90\xa4\xa2\x91\xac\x20\xed\xf7\x91\x93",                     // 2 saderat
"\x96\xf3\xf5\x20\xed\xf7\x91\x93",                                  // 3 mellat
"\xf9\x95\xa8\x20\xed\xf7\x91\x93",                                  // 4 sepah
"\x96\xa4\x91\x9b\x97\x20\xed\xf7\x91\x93",                         // 5 tejarat
"\x96\xa4\x91\x9b\x97\x20\xed\xf7\x91\x93",                         // 6 tejarat
"\xf6\xfe\xa4\xea\x8d\xa4\x91\xee\x20\xed\xf7\x91\x93",           // 7 karafarin
"\xfd\xa5\xa4\xf8\x91\xaa\xee\x20\xed\xf7\x91\x93",              // 8 keshavarzi
"\xfd\xa5\xa4\xf8\x91\xaa\xee\x20\xed\xf7\x91\x93",              // 9 keshavarzi
"\xf6\x91\xfe\xa8\xa4\x91\x95\x20\xed\xf7\x91\x93",                // 10 parsian
"\xf6\x91\xfe\xa8\xa4\x91\x95\x20\xed\xf7\x91\x93",                // 11 parsian
"\xf6\xee\xa8\xf5\x20\xed\xf7\x91\x93",                             // 12 maskan
"\xf9\x91\xea\xa4\x20\xed\xf7\x91\x93",                              // 13 refah
"\xa2\x91\xf0\xa4\x91\xa8\x91\x95\x20\xed\xf7\x91\x93",           // 14 pasargad
"\xa2\x91\xf0\xa4\x91\xa8\x91\x95\x20\xed\xf7\x91\x93",           // 15 pasargad
"\xf6\xfe\xf8\xf7\x20\xa2\x91\xac\x97\xec\x90",                      // 16 EN
"\x28\xeb\x93\x91\xa8\x20\xa4\x91\xac\xf7\x90\x29\xf9\x95\xa8", // 17 Sepah (ansar sabegh)
"\xf6\x91\xf5\x91\xa8\x20\xed\xf7\x91\x93",                          // 18 Saman
"\x91\xf7\xfe\xa8\x20\xed\xf7\x91\x93",                              // 19 Sina
"\xa4\xfa\xaa\x20\xed\xf7\x91\x93",                                  // 20
"\xa4\xfa\xaa\x20\xed\xf7\x91\x93",                                  // 21
"\xf9\xfe\x91\xf5\xa4\xa8\x20\xed\xf7\x91\x93",                   // 22 Sarmayeh
"\xf6\x90\xa4\xfe\x90\x20\xed\xf7\x91\x93\x20\x96\xa8\x95", // 23 Post bank iran
"\xf6\x90\xa4\xfe\x90\x20\xa4\xfa\xf5\x20\xed\xf7\x91\x93",          // 24
"\xf9\xa2\xf7\xfe\x8d\x20\xed\xf7\x91\x93",                         // 25 Ayande
"\xf6\xa2\xe3\xf5\x20\xf8\x20\x96\xe3\xf7\xac",             // 26 sanaeto maedan
"\xfd\xa2\x20\xed\xf7\x91\x93",                                      // 27 Day
"\xf9\xe3\xa8\xf8\x97\x20\xfd\xa4\x91\x93\x97\xe4\x90",    // 28 Etebariye tosee
"\x96\x90\xa4\xa2\x91\xac\x20\xf9\xe3\xa8\xf8\x97",          // 29 toese saderat
"\x96\x90\xa4\xa2\x91\xac\x20\xf9\xe3\xa8\xf8\x97",          // 30 toese saderat
"\x96\xf3\x91\xa8\xa4\x20\xed\xf7\x91\x93",                        // 31 Resalat
"\xf6\xf8\x91\xe3\x97\x20\xf9\xe3\xa8\xf8\x97",               // 32 toese taavon
"\xf6\xfe\xf5\xa5\x20\xf6\x90\xa4\xfe\x90",                      // 33 iranzamin
"\xfd\xa4\xf0\xaa\xa2\xa4\xf0\x20\xed\xf7\x91\x93",                  // 34
"\x28\xeb\x93\x91\xa8\x20\x96\xf5\xee\x9f\x29\xf9\x95\xa8", // 35 Sepah(hekmate Sabegh)
"\x28\xeb\x93\x91\xa8\x20\xf6\xfe\xf5\x90\xf8\xec\x29\xf9\x95\xa8", // 36 Sepah (Ghavamin sabegh)
"\x28\xeb\x93\x91\xa8\x20\xf6\xfe\xf5\x90\xf8\xec\x29\xf9\x95\xa8", // 37 Sepah (Ghavamin sabegh)
"\xf9\xf7\x91\xfe\xf5\xa4\xf8\x91\xa1\x20\xed\xf7\x91\x93",  // 38 Khavaremiyane
"\xf9\xf7\x91\xfe\xf5\xa4\xf8\x91\xa1\x20\xed\xf7\x91\x93",  // 39 Khavaremiyane
"\x28\xeb\x93\x91\xa8\x20\xa4\x99\xf8\xee\x29\xf9\x95\xa8", // 40 Sepah (kowsar sabegh)
"\xf1\xf3\xf5\x20\x20\xf9\xa8\xa8\xf8\xf5",                          // 41 melal
"\xa4\xfe\x95\xa8\x20\xf6\x91\xf0\xa4\x91\x97\xa8",                  // 42
"\xf2\x8e\xf8\xa5\xf7\xf8\x20\xf6\x90\xa4\xfe\x90",         // 43 Iran venezuela
"\xa4\xf8\xf7\x20\x2e\xe1\x90\x20\xf9\xa8\xa8\xf8\xf5", // 44 Mossaye etebariye noor
"\xf9\xa2\xf7\xfe\x8d\x20\xed\xf7\x91\x93",                         // 45 Ayande
"\xfd\xa5\xee\xa4\xf5\x20\xed\xf7\x91\x93",                   // 46 Bank markazi
"\xfd\xa5\xee\xa4\xf5\x20\xed\xf7\x91\x93",                   // 47 Bank markazi
"" };
#define BANK_NAME_MAXIMUM_LENGTH 50
#define BANK_BINS_CAPACITY 10
typedef struct {
	uint8_t name[BANK_NAME_MAXIMUM_LENGTH + 1];
	uint8_t *bins[BANK_BINS_CAPACITY];
	size_t binsLength;
} BankIdentificationNumbers;
BankIdentificationNumbers* bankIdentificationNumbers_reset(BankIdentificationNumbers *__this__) {
	if (__this__) {
		memset(__this__->name, 0, sizeof(__this__->name));
		for (size_t i = 0; i < BANK_BINS_CAPACITY; i++) {
			__this__->bins[i] = NULL;
		}
	}
	__this__->binsLength = 0;
	return __this__;
}
void bankIdentificationNumbers_setName(BankIdentificationNumbers *__this__, uint8_t *name) {
	if (__this__ && string_has_content(name)) {
		memset(__this__->name, 0, sizeof(__this__->name));
		strncpy((char *)(__this__->name), (const char *)(name), STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(__this__->name, name));
	}
}
uint8_t* bankIdentificationNumbers_getName(BankIdentificationNumbers *__this__) {
	return __this__->name;
}

uint8_t* bankIdentificationNumbers_getBin(BankIdentificationNumbers *__this__, size_t index) {
	uint8_t *p = NULL;
	if ((__this__) && ((0 <= (int64_t) index) && ((int64_t) index < BANK_BINS_CAPACITY))) {
		p = __this__->bins[index];
	}
	return p;
}
BankIdentificationNumbers* bankIdentificationNumbers_bankIdentificationNumbers(BankIdentificationNumbers *__this__, uint8_t *name, uint8_t *bins[], size_t binsLength) {
	if (__this__) {
		bankIdentificationNumbers_reset(__this__);
		bankIdentificationNumbers_setName(__this__, name);
	}
	return __this__;
}


//=========================================================================================================================================
typedef enum {
	STRING_ID_BEGIN, STRING_ID_HELLO, STRING_ID_BYE, STRING_ID_END,
} StringContentId;

// StringResourceId

typedef struct {
	uint8_t *persianString;
	uint8_t *englishString;
	uint8_t *portugueseString;
} StringContent;
// StringResourceContent

#define STRING_CONTENT_INITI(persianString, englishString, portugueseString) \
    {persianString, englishString, portugueseString}

bool stringContent_isValidStringContentId(StringContentId stringContentId) {
	return ((STRING_ID_BEGIN < stringContentId) && (stringContentId < STRING_ID_END));
}
uint8_t* stringContent_getPersianString(StringContent *__this__) {
	uint8_t *p = NULL;
	if (__this__) {
		p = __this__->persianString;
	}
	return p;
}
uint8_t* stringContent_getEnglishString(StringContent *__this__) {
	uint8_t *p = NULL;
	if (__this__) {
		p = __this__->englishString;
	}
	return p;
}
uint8_t* stringContent_getPortugueseString(StringContent *__this__) {
	uint8_t *p = NULL;
	if (__this__) {
		p = __this__->portugueseString;
	}
	return p;
}

typedef struct {
	StringContentId stringId;
	StringContent stringContent;
} StringResoure;

#define STRING_RESOURCE_INIT(stringId, persianString, englishString, portugueseString) \
    {                                                                                  \
        stringId, { persianString, englishString, portugueseString }                   \
    }

int32_t stringResoure_findIndexByStringId(StringResoure __thisArray__[], size_t __thisArrayLength__, int32_t inputStringId) {
	int32_t foundIndex = -1;
	if (!__thisArray__ || (int64_t) __thisArrayLength__ <= 0 || inputStringId < 0) {
		return foundIndex;
	}
	size_t i;
	for (i = 0; i < __thisArrayLength__; i++) {
		if (__thisArray__[i].stringId == inputStringId) {
			foundIndex = i;
			break;
		}
	}
	return foundIndex;
}
StringContent stringResoure_getStringContenByStringId(StringResoure __thisArray__[], size_t __thisArrayLength__, int32_t inputStringId) {
	StringContent output = STRING_CONTENT_INITI(NULL, NULL, NULL);
	int32_t foundIndex = -1;
	if (stringContent_isValidStringContentId(inputStringId) && ((foundIndex = stringResoure_findIndexByStringId(__thisArray__, __thisArrayLength__, inputStringId)) != -1)) {
		output = __thisArray__[foundIndex].stringContent;
	}
	return output;
}
//=========================================================================================================================================


typedef struct {
	union {
		int8_t **int8_t_type;
		uint8_t **uint8_t_type;
		int16_t **int16_t_type;
		uint16_t **uint16_t_type;
		int32_t **int32_t_type;
		uint32_t **uint32_t_type;
		int64_t **int64_t_type;
		uint32_t **uint64_t_type;
		float_t **float_t_type;
		double_t **double_t_type;

	} __array__;

	size_t __arrayLength__;

} PointerArray;

PointerArray* pointerArray_reset(PointerArray *__this__) {
	if (__this__) {
		__this__->__array__.int8_t_type = NULL;
		// __this__->__array__.uint8_t_type = NULL;
		// __this__->__array__.int16_t_type = NULL;
		// __this__->__array__.uint16_t_type = NULL;
		// __this__->__array__.int32_t_type = NULL;
		// __this__->__array__.uint32_t_type = NULL;
		// __this__->__array__.int64_t_type = NULL;
		// __this__->__array__.uint64_t_type = NULL;
		// __this__->__array__.float_t_type = NULL;
		// __this__->__array__.double_t_type = NULL;
		__this__->__arrayLength__ = 0;
	}
	return __this__;
}


#include <math.h>


size_t pointerArray_getLength(PointerArray *__this__) {
	return __this__ ? __this__->__arrayLength__ : 0;
}

// PointerArray* pointerArray_int8_t_getIndex(PointerArray* __this__, size_t index) {
//     int8_t* output = NULL;
//     if (__this__ && ((0 < (int64_t)index) && ((int64_t)index < (int64_t)__this__->__arrayLength__))) {
//         output = (__this__->__array__.int8_t_type + index);
//     }
//     return output;
// }
// PointerArray* pointerArray_uint8_t_getIndex(PointerArray* __this__, size_t index) {
//     uint8_t* output = NULL;
//     if (__this__ && ((0 < (int64_t)index) && ((int64_t)index < (int64_t)__this__->__arrayLength__))) {
//         output = (__this__->__array__.uint8_t_type + index);
//     }
//     return output;
// }
// PointerArray* pointerArray_int16_t_getIndex(PointerArray* __this__, size_t index) {
//     int16_t* output = NULL;
//     if (__this__ && ((0 < (int64_t)index) && ((int64_t)index < (int64_t)__this__->__arrayLength__))) {
//         output = (__this__->__array__.int16_t_type + index);
//     }
//     return output;
// }
// PointerArray* pointerArray_uint16_t_getIndex(PointerArray* __this__, size_t index) {
//     uint16_t* output = NULL;
//     if (__this__ && ((0 < (int64_t)index) && ((int64_t)index < (int64_t)__this__->__arrayLength__))) {
//         output = (__this__->__array__.uint16_t_type + index);
//     }
//     return output;
// }
// PointerArray* pointerArray_int32_t_getIndex(PointerArray* __this__, size_t index) {
//     int32_t* output = NULL;
//     if (__this__ && ((0 < (int64_t)index) && ((int64_t)index < (int64_t)__this__->__arrayLength__))) {
//         output = (__this__->__array__.int32_t_type + index);
//     }
//     return output;
// }
// PointerArray* pointerArray_uint32_t_getIndex(PointerArray* __this__, size_t index) {
//     uint32_t* output = NULL;
//     if (__this__ && ((0 < (int64_t)index) && ((int64_t)index < (int64_t)__this__->__arrayLength__))) {
//         output = (__this__->__array__.uint32_t_type + index);
//     }
//     return output;
// }
// PointerArray* pointerArray_int64_t_getIndex(PointerArray* __this__, size_t index) {
//     int64_t* output = NULL;
//     if (__this__ && ((0 < (int64_t)index) && ((int64_t)index < (int64_t)__this__->__arrayLength__))) {
//         output = (__this__->__array__.int64_t_type + index);
//     }
//     return output;
// }
// PointerArray* pointerArray_uint64_t_getIndex(PointerArray* __this__, size_t index) {
//     uint64_t* output = NULL;
//     if (__this__ && ((0 < (int64_t)index) && ((int64_t)index < (int64_t)__this__->__arrayLength__))) {
//         output = (__this__->__array__.uint64_t_type + index);
//     }
//     return output;
// }
// PointerArray* pointerArray_float_t_getIndex(PointerArray* __this__, size_t index) {
//     float_t* output = NULL;
//     if (__this__ && ((0 < (int64_t)index) && ((int64_t)index < (int64_t)__this__->__arrayLength__))) {
//         output = (__this__->__array__.float_t_type + index);
//     }
//     return output;
// }
// PointerArray* pointerArray_double_t_getIndex(PointerArray* __this__, size_t index) {
//     double_t* output = NULL;
//     if (__this__ && ((0 < (int64_t)index) && ((int64_t)index < (int64_t)__this__->__arrayLength__))) {
//         output = (__this__->__array__.double_t_type + index);
//     }
//     return output;
// }

//=========================================================================================================================================

int va_args_getCount(int terminator, ...) {
	int count = 0;
	int current;
	//==========================================================
	va_list args;
	va_start(args, terminator);  // Start the variable argument list
	// Loop through the arguments until the terminator value is encountered
	while ((current = va_arg(args, int))) {
		count++;
	}
	va_end(args);  // End the variable argument list
	//==========================================================
	return count;
}

#define UINT64_T_ARE_EQUAL(...) uint64_t_areEqual(__VA_ARGS__)

int uint64_t_areEqual(int first, ...) {
	int equal = 1;  // Initialize as true

	va_list args;
	va_start(args, first);

	int current = first;
	int next;

	while ((next = va_arg(args, int)) != 0) {
		if (current != next) {
			equal = 0;
			break;
		}
	}

	va_end(args);

	return equal;
}
//=========================================================================================================================================

//=========================================================================================================================================
typedef struct {
	uint8_t dataTime[14 + 1];
	uint8_t title[100 + 1];
	uint8_t operationType1[1 + 1];
	uint8_t operationType1Amount[12 + 1];
	uint8_t operationType2[1 + 1];
	uint8_t operationType2Amount[12 + 1];
	uint8_t rfu[6 + 1];
} TheLastTransaction;
TheLastTransaction* theLastTransaction_reset(TheLastTransaction *__this__) {
	OPERATOR_TERNARY_CONDITIONAL(__this__, memset(__this__, 0, sizeof(TheLastTransaction)), NULL);
	return __this__;
}

void theLastTransaction_setDateTime(TheLastTransaction *__this__, uint8_t *dateTime) {
	if (__this__ && string_has_content(dateTime)) {
		memset(__this__->dataTime, 0, sizeof(__this__->dataTime));
		strncpy((char *)(__this__->dataTime), (const char *)(dateTime), STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(__this__->dataTime, dateTime));
	}
}
uint8_t* theLastTransaction_getDateTime(TheLastTransaction *__this__) {
	return OPERATOR_TERNARY_CONDITIONAL(__this__, __this__->dataTime, NULL);
}

void theLastTransaction_setTitle(TheLastTransaction *__this__, uint8_t *title) {
	if (__this__ && string_has_content(title)) {
		memset(__this__->title, 0, sizeof(__this__->title));
		strncpy((char *)(__this__->title), (const char *)(title), STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(__this__->title, title));
	}
}
uint8_t* theLastTransaction_getTitle(TheLastTransaction *__this__) {
	return OPERATOR_TERNARY_CONDITIONAL(__this__, __this__->title, NULL);
}

void theLastTransaction_setOperationType1(TheLastTransaction *__this__, uint8_t *operationType1) {
	if (__this__ && string_has_content(operationType1)) {
		memset(__this__->operationType1, 0, sizeof(__this__->operationType1));
		strncpy((char *)(__this__->operationType1), (const char *)(operationType1), STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(__this__->operationType1, operationType1));
	}
}
uint8_t* theLastTransaction_getOperationType1(TheLastTransaction *__this__) {
	return OPERATOR_TERNARY_CONDITIONAL(__this__, __this__->operationType1, NULL);
}

void theLastTransaction_setOperationType1Amount(TheLastTransaction *__this__, uint8_t *operationType1Amount) {
	if (__this__ && string_has_content(operationType1Amount)) {
		memset(__this__->operationType1Amount, 0, sizeof(__this__->operationType1Amount));
		strncpy((char *)(__this__->operationType1Amount), (const char *)(operationType1Amount), STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(__this__->operationType1Amount, operationType1Amount));
	}
}
uint8_t* theLastTransaction_getOperationType1Amount(TheLastTransaction *__this__) {
	return OPERATOR_TERNARY_CONDITIONAL(__this__, __this__->operationType1Amount, NULL);
}

void theLastTransaction_setOperationType2(TheLastTransaction *__this__, uint8_t *operationType2) {
	if (__this__ && string_has_content(operationType2)) {
		memset(__this__->operationType2, 0, sizeof(__this__->operationType2));
		strncpy((char *)(__this__->operationType2), (const char *)(operationType2), STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(__this__->operationType2, operationType2));
	}
}
uint8_t* theLastTransaction_getOperationType2(TheLastTransaction *__this__) {
	return OPERATOR_TERNARY_CONDITIONAL(__this__, __this__->operationType2, NULL);
}
void theLastTransaction_setOperationType2Amount(TheLastTransaction *__this__, uint8_t *operationType2Amount) {
	if (__this__ && string_has_content(operationType2Amount)) {
		memset(__this__->operationType2Amount, 0, sizeof(__this__->operationType2Amount));
		strncpy((char *)(__this__->operationType2Amount), (const char *)(operationType2Amount), STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(__this__->operationType2Amount, operationType2Amount));
	}
}
uint8_t* theLastTransaction_getOperationType2Amount(TheLastTransaction *__this__) {
	return OPERATOR_TERNARY_CONDITIONAL(__this__, __this__->operationType2Amount, NULL);
}
void theLastTransaction_setRFU(TheLastTransaction *__this__, uint8_t *rfu) {
	if (__this__ && string_has_content(rfu)) {
		memset(__this__->rfu, 0, sizeof(__this__->rfu));
		strncpy((char *)(__this__->rfu), (const char *)(rfu), STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(__this__->rfu, rfu));
	}
}
uint8_t* theLastTransaction_getRFU(TheLastTransaction *__this__) {
	return OPERATOR_TERNARY_CONDITIONAL(__this__, __this__->rfu, NULL);
}

size_t theLastTransaction_parseHexString(TheLastTransaction outputTheLastTransactionArray[], size_t outputTheLastTransactionArrayTotalCapacity, uint8_t *inputHexString) {
	size_t outputTheLastTransactionArrayRealLength = 0;
	if (!outputTheLastTransactionArray || ((int64_t) outputTheLastTransactionArrayTotalCapacity <= 0) || string_is_empty(inputHexString)) {
		return outputTheLastTransactionArrayRealLength;
	}

	uint8_t asciiString[(10 * 1024) + 1] = { 0 };
	string_convert_hexstring_to_asciistring(asciiString, ARRAY_LENGTH(asciiString), inputHexString);
	fprintf(stdout, "%s\n", asciiString);
	size_t asciiStringTraverser = 0;
	for (size_t i = 0; string_has_content(asciiString + asciiStringTraverser);
			i++) {
		if (outputTheLastTransactionArrayTotalCapacity > 0) {
			//============================================================================================================================================================================
			strncpy((char *)((outputTheLastTransactionArray + i)->dataTime), (const char *)(asciiString + asciiStringTraverser), sizeof((outputTheLastTransactionArray + i)->dataTime) - 1);
			asciiStringTraverser += sizeof((outputTheLastTransactionArray + i)->dataTime) - 1;
			//============================================================================================================================================================================
			uint8_t stringLength[2 + 1] = { 0 };
			strncpy((char *)(stringLength), (const char *)(asciiString + asciiStringTraverser), sizeof(stringLength) - 1);
			asciiStringTraverser += sizeof(stringLength) - 1;
			strncpy((char *)((outputTheLastTransactionArray + i)->title), (const char *)(asciiString + asciiStringTraverser), atoi((const char *)(stringLength)));
			asciiStringTraverser += atoi((const char *)(stringLength));
			//============================================================================================================================================================================
			strncpy((char *)((outputTheLastTransactionArray + i)->operationType1), (const char *)(asciiString + asciiStringTraverser), sizeof((outputTheLastTransactionArray + i)->operationType1) - 1);
			asciiStringTraverser += sizeof((outputTheLastTransactionArray + i)->operationType1) - 1;
			//============================================================================================================================================================================
			strncpy((char *)((outputTheLastTransactionArray + i)->operationType1Amount), (const char *)(asciiString + asciiStringTraverser), sizeof((outputTheLastTransactionArray + i)->operationType1Amount) - 1);
			asciiStringTraverser += sizeof((outputTheLastTransactionArray + i)->operationType1Amount) - 1;
			//============================================================================================================================================================================
			strncpy((char *)((outputTheLastTransactionArray + i)->operationType2), (const char *)(asciiString + asciiStringTraverser), sizeof((outputTheLastTransactionArray + i)->operationType2) - 1);
			asciiStringTraverser += sizeof((outputTheLastTransactionArray + i)->operationType2) - 1;
			//============================================================================================================================================================================
			strncpy((char *)((outputTheLastTransactionArray + i)->operationType2Amount), (const char *)(asciiString + asciiStringTraverser), sizeof((outputTheLastTransactionArray + i)->operationType2Amount) - 1);
			asciiStringTraverser += sizeof((outputTheLastTransactionArray + i)->operationType2Amount) - 1;
			//============================================================================================================================================================================
			strncpy((char *)((outputTheLastTransactionArray + i)->rfu), (const char *)(asciiString + asciiStringTraverser), sizeof((outputTheLastTransactionArray + i)->rfu) - 1);
			asciiStringTraverser += sizeof((outputTheLastTransactionArray + i)->rfu) - 1;
			//============================================================================================================================================================================
			outputTheLastTransactionArrayTotalCapacity--;
			outputTheLastTransactionArrayRealLength++;
			//============================================================================================================================================================================
		} else {
			break;
		}
	}
	return outputTheLastTransactionArrayRealLength;
}

uint8_t* theLastTransaction_toString(TheLastTransaction *__this__, uint8_t *outputString, size_t outputStringTotalCapacity, bool simpleFormatStatus) {
	uint8_t *completeFormatString = (uint8_t *)("TheLastTransaction[dateTime: %s], [title: %s], [operationType1: %s], [operationType1Amount: %s], [operationType2: %s], [operationType2Amount: %s], [rfu: %s]");
	uint8_t *simpleFormatString = (uint8_t *)("%s%s%s%s%s%s%s");
	if (!__this__ || !outputString || ((int64_t) outputStringTotalCapacity <= 0)) {
		return OPERATOR_TERNARY_CONDITIONAL(outputString, outputString, NULL);
	}
	uint8_t *formatString = OPERATOR_TERNARY_CONDITIONAL(simpleFormatStatus, simpleFormatString, completeFormatString);
	sprintf((char *)(outputString), (const char *)(formatString), __this__->dataTime, __this__->title, __this__->operationType1, __this__->operationType1Amount, __this__->operationType2, __this__->operationType2Amount, __this__->rfu);
	return outputString;
}

//=========================================================================================================================================

// Convert a single hexadecimal character to its integer value
int hexToInt(char hex) {
	if (hex >= '0' && hex <= '9') {
		return hex - '0';
	} else if (hex >= 'A' && hex <= 'F') {
		return hex - 'A' + 10;
	} else if (hex >= 'a' && hex <= 'f') {
		return hex - 'a' + 10;
	} else {
		// Invalid hexadecimal character
		return -1;
	}
}

// Convert a hexadecimal string to Iran System encoding
char* hexStringToIranSystem(const char *hexString) {
	size_t length = strlen(hexString);
	size_t byteLength = length / 2;
	char *iranSystemString = malloc(byteLength + 1); // Add 1 for null terminator
	if (!iranSystemString) {
		return NULL;  // Memory allocation failed
	}

	for (size_t i = 0; i < byteLength; i++) {
		int highNibble = hexToInt(hexString[i * 2]);
		int lowNibble = hexToInt(hexString[i * 2 + 1]);
		if (highNibble == -1 || lowNibble == -1) {
			free(iranSystemString);
			return NULL;  // Invalid hexadecimal string
		}
		int decimalValue = (highNibble << 4) | lowNibble;
		// Mapping to Iran System encoding (example mapping)
		iranSystemString[i] = decimalValue + 0x600; // Adding an offset, adjust as per your mapping
	}
	iranSystemString[byteLength] = '\0';  // Null terminate the string
	return iranSystemString;
}

//=========================================================================================================================================

void asciiToHex(const char *ascii, char *hex) {
	while (*ascii) {
		sprintf(hex, "%02X", *ascii++);
		hex += 2;
	}
	*hex = '\0';  // Null-terminate the result
}
//=========================================================================================================================================

// from tianu

short BcdToAsc(unsigned char *pucBcd, char *pcAsc, unsigned short usLen) {
	unsigned short i;
	unsigned char ucTmp;
	for (i = 0; i < usLen; i++) {
		ucTmp = pucBcd[i] >> 4;
		pcAsc[(i * 2) + 0] = (ucTmp > 9) ? (ucTmp - 10 + 'A') : (ucTmp + '0');
		ucTmp = pucBcd[i] & 0xF;
		pcAsc[(i * 2) + 1] = (ucTmp > 9) ? (ucTmp - 10 + 'A') : (ucTmp + '0');
	}
	return 0;
}

short AscToBcd(char *pcAsc, unsigned char *pucBcd, unsigned short usLen) {
	unsigned char ucAsc;
	unsigned char ucByte = 0;
	unsigned short usCnt;

	for (usCnt = 0; usCnt < usLen; usCnt++) {
		ucAsc = pcAsc[usCnt];
		if (((ucAsc >= '0') && (ucAsc <= '9')) || ((ucAsc >= 'A') && (ucAsc <= 'F')) || ((ucAsc >= 'a') && (ucAsc <= 'f'))) {
			if ((usLen - usCnt) % 2) {
				ucByte += ucAsc & 0x0F;
				if (((ucAsc & 0xF0) == 0x40) || ((ucAsc & 0xF0) == 0x60)) {
					ucByte += 0x09;
				}
				*pucBcd++ = ucByte;
			} else {
				ucByte = (ucAsc << 4);
				if (((ucAsc & 0xF0) == 0x40) || ((ucAsc & 0xF0) == 0x60)) {
					ucByte += 0x90;
				}
			}
		} else {
			return -1;
		}
	}

	return 0;
}
// from tianu

//==========================================================================================================================================================================
//==========================================================================================================================================================================
//==========================================================================================================================================================================
//==========================================================================================================================================================================
//==========================================================================================================================================================================
//==========================================================================================================================================================================
//==========================================================================================================================================================================
//==========================================================================================================================================================================
//==========================================================================================================================================================================

#define MAX_FIELD_COUNT 128
#define MAX_FIELD_SIZE 100

typedef struct {
	char *fields[MAX_FIELD_COUNT];  // Pointers to field values
} ISO8583Message;

// Function to initialize the ISO8583 message
void init_iso8583(ISO8583Message *msg) {
	for (int i = 0; i < MAX_FIELD_COUNT; i++) {
		msg->fields[i] = NULL;
	}
}

// Function to set a field in the ISO8583 message
int set_field(ISO8583Message *msg, int field, const char *value) {
	if (field < 1 || field > MAX_FIELD_COUNT) {
		return -1;  // Invalid field number
	}
	if (msg->fields[field - 1]) {
		free(msg->fields[field - 1]);  // Free existing field value
	}
	msg->fields[field - 1] = strdup(value);  // Set new field value
	return 0;
}

// Function to pack the ISO8583 message into a buffer
int pack_iso8583(const ISO8583Message *msg, char *buffer, size_t buffer_size) {
	size_t offset = 0;

	// Placeholder for Message Type Indicator (MTI)
	const char *mti = "0200";
	if (offset + 4 > buffer_size)
		return -1;
	strncpy(buffer + offset, mti, 4);
	offset += 4;

	// Bitmap (simplified representation)
	char bitmap[MAX_FIELD_COUNT / 8] = { 0 };

	for (int i = 1; i < MAX_FIELD_COUNT; i++) {
		if (msg->fields[i] != NULL) {
			bitmap[i / 8] |= (1 << (7 - (i % 8)));
			if (offset + strlen(msg->fields[i]) + 3 > buffer_size)
				return -1;
			sprintf(buffer + offset, "%02d%s", (int) strlen(msg->fields[i]), msg->fields[i]);
			offset += 2 + strlen(msg->fields[i]);
		}
	}

	// Copy bitmap to buffer
	if (offset + sizeof(bitmap) > buffer_size)
		return -1;
	memcpy(buffer + 4, bitmap, sizeof(bitmap));
	offset += sizeof(bitmap);

	return offset;  // Total length of packed message
}

// Function to free resources allocated for the ISO8583 message
void free_iso8583(ISO8583Message *msg) {
	for (int i = 0; i < MAX_FIELD_COUNT; i++) {
		if (msg->fields[i]) {
			free(msg->fields[i]);
		}
	}
}
//==========================================================================================================================================================================
//==========================================================================================================================================================================
//==========================================================================================================================================================================
//==========================================================================================================================================================================
//==========================================================================================================================================================================
//==========================================================================================================================================================================
//==========================================================================================================================================================================
//==========================================================================================================================================================================
//==========================================================================================================================================================================
uint8_t* uint8Array_concat(uint8_t __thisArray__[], size_t __thisArrayLength__, uint8_t inputArray[], size_t inputArrayLength) {
	uint8_t *resultArray = realloc(__thisArray__, __thisArrayLength__ + inputArrayLength);
	if (!resultArray) {
		free(__thisArray__);
		return NULL;
	}

	memmove(resultArray + __thisArrayLength__, inputArray, inputArrayLength); // dest is after "a" data, source is b with b_size
	return resultArray;
}

void print_storage_info(const int *next, const int *prev, int ints) {
	if (next) {
		printf("%s location: %p. Size: %d ints (%ld bytes).\n", (
				next != prev ? "New" : "Old"), (void*) next, ints, ints * sizeof(int));
	} else {
		printf("Allocation failed.\n");
	}
}

// MustBeArranged==============MustBeArranged==============MustBeArranged==============MustBeArranged==============
// MustBeArranged==============MustBeArranged==============MustBeArranged==============MustBeArranged==============
// MustBeArranged==============MustBeArranged==============MustBeArranged==============MustBeArranged==============
// MustBeArranged==============MustBeArranged==============MustBeArranged==============MustBeArranged==============
// MustBeArranged==============MustBeArranged==============MustBeArranged==============MustBeArranged==============
// MustBeArranged==============MustBeArranged==============MustBeArranged==============MustBeArranged==============
// MustBeArranged==============MustBeArranged==============MustBeArranged==============MustBeArranged==============
// MustBeArranged==============MustBeArranged==============MustBeArranged==============MustBeArranged==============

bool string_isFormatInHexadecimal(uint8_t *thisString) {
	if (string_is_empty(thisString)) {
		fprintf(stdout, "%s(), %d\n", __func__, __LINE__);
		return false;
	}
	//-----------------------------------------------------------------------
	int64_t startIndexOfContent = 0;
	int64_t endIndexOfContent = string_length(thisString) - 1;
	//-----------------------------------------------------------------------
	// Handling whitespaces--------------------------------------------------
	while (startIndexOfContent < string_length(thisString) && thisString[startIndexOfContent] == ' ') {
		fprintf(stdout, "%s(), %d\n", __func__, __LINE__);
		startIndexOfContent++;
	}
	while (endIndexOfContent >= 0 && thisString[endIndexOfContent] == ' ') {
		fprintf(stdout, "%s(), %d\n", __func__, __LINE__);
		endIndexOfContent--;
	}
	if (startIndexOfContent > endIndexOfContent) {
		fprintf(stdout, "%s(), %d\n", __func__, __LINE__);
		return false;
	}
	//-----------------------------------------------------------------------

	// Optional 0x or 0X prefix
	if ((*(thisString + startIndexOfContent + 0) == '0') && ((*(thisString + startIndexOfContent + 1) == 'x') || (*(thisString + startIndexOfContent + 1) == 'X'))) {
		startIndexOfContent += 2;
		// Ensure there is at least one hexadecimal digit after the prefix
		if (string_is_empty(thisString + startIndexOfContent)) {
			fprintf(stdout, "%s(), %d\n", __func__, __LINE__);
			fprintf(stdout, "%C\n", thisString[startIndexOfContent]);
			return false;
		}
	}
	//------------------------------------------------------------------------
	// if string is of length 1 and the only character is not a digit--------
	if ((startIndexOfContent == endIndexOfContent) && !char_is_hex(thisString[startIndexOfContent])) {
		fprintf(stdout, "%s(), %d\n", __func__, __LINE__);
		fprintf(stdout, "%C\n", thisString[startIndexOfContent]);
		uint8_t outputString[5000] = { 0 };
		string_copy_range(outputString, ARRAY_LENGTH(outputString), thisString, startIndexOfContent, endIndexOfContent - startIndexOfContent);
		fprintf(stdout, "outputString: %s\n", outputString);
		return false;
	}
	//=================================================================================
	// if string is of length 1 and the only character is not a digit--------
	// If the 1st char is not '+', '-', '.' or digit
	if ((thisString[startIndexOfContent] != '.') && (thisString[startIndexOfContent] != '+') && (thisString[startIndexOfContent] != '-') && (!char_is_hex(thisString[startIndexOfContent]))) {
		fprintf(stdout, "%s(), %d\n", __func__, __LINE__);
		fprintf(stdout, "%C\n", thisString[startIndexOfContent]);
		return false;
	}
	//=================================================================================
	size_t i = startIndexOfContent;
	size_t j = endIndexOfContent;
	//=================================================================================
	// To check if a '.' or 'e' is found in given string. We use this flag to make sure that either of them appear only once.
	bool flagDotOrE = false;
	for (; startIndexOfContent <= endIndexOfContent;
			startIndexOfContent++) {
		//=================================================================================
		// If any of the char does not belong to {digit, +, -, ., e}
		if ((thisString[startIndexOfContent] != 'e') && (thisString[startIndexOfContent] != '.') && (thisString[startIndexOfContent] != '+') && (thisString[startIndexOfContent] != '-') && (!char_is_hex(thisString[startIndexOfContent]))) {
			fprintf(stdout, "%s(), %d\n", __func__, __LINE__);
			fprintf(stdout, "%C\n", thisString[startIndexOfContent]);
			uint8_t outputString[5000] = { 0 };
			string_copy_range(outputString, ARRAY_LENGTH(outputString), thisString, i, startIndexOfContent - i);
			fprintf(stdout, "outputString: %s\n", outputString);
			return false;
		}
		//=================================================================================
		if (thisString[startIndexOfContent] == '.') {
			// checks if the char 'e' has already occurred before '.' If yes, return 0.
			if (flagDotOrE == true) {
				fprintf(stdout, "%s(), %d\n", __func__, __LINE__);
				fprintf(stdout, "%C\n", thisString[startIndexOfContent]);
				uint8_t outputString[5000] = { 0 };
				string_copy_range(outputString, ARRAY_LENGTH(outputString), thisString, i, j - i);
				fprintf(stdout, "outputString: %s\n", outputString);
				string_copy_range(outputString, ARRAY_LENGTH(outputString), thisString, startIndexOfContent, endIndexOfContent - startIndexOfContent);
				fprintf(stdout, "outputString: %s\n", outputString);
				return false;
			}

			// If '.' is the last character.
			if (startIndexOfContent + 1 > string_length(thisString)) {
				fprintf(stdout, "%s(), %d\n", __func__, __LINE__);
				fprintf(stdout, "%C\n", thisString[startIndexOfContent]);
				uint8_t outputString[5000] = { 0 };
				string_copy_range(outputString, ARRAY_LENGTH(outputString), thisString, i, j - i);
				fprintf(stdout, "outputString: %s\n", outputString);
				string_copy_range(outputString, ARRAY_LENGTH(outputString), thisString, startIndexOfContent, endIndexOfContent - startIndexOfContent);
				fprintf(stdout, "outputString: %s\n", outputString);
				return false;
			}
			//=================================================================================
			// if '.' is not followed by a digit.
			if (!char_is_hex(thisString[startIndexOfContent + 1])) {
				fprintf(stdout, "%s(), %d\n", __func__, __LINE__);
				fprintf(stdout, "%C\n", thisString[startIndexOfContent]);
				uint8_t outputString[5000] = { 0 };
				string_copy_range(outputString, ARRAY_LENGTH(outputString), thisString, i, j - i);
				fprintf(stdout, "outputString: %s\n", outputString);
				string_copy_range(outputString, ARRAY_LENGTH(outputString), thisString, startIndexOfContent, endIndexOfContent - startIndexOfContent);
				fprintf(stdout, "outputString: %s\n", outputString);
				return false;
			}
			//=================================================================================
		} else if (thisString[startIndexOfContent] == 'e') {
			// set flagDotOrE = 1 when e is encountered.
			flagDotOrE = true;
			//=================================================================================
			// if there is no digit before 'e'.
			if (!char_is_hex(thisString[startIndexOfContent - 1])) {
				fprintf(stdout, "%s(), %d\n", __func__, __LINE__);
				fprintf(stdout, "%C\n", thisString[startIndexOfContent]);
				uint8_t outputString[5000] = { 0 };
				string_copy_range(outputString, ARRAY_LENGTH(outputString), thisString, i, j - i);
				fprintf(stdout, "outputString: %s\n", outputString);
				string_copy_range(outputString, ARRAY_LENGTH(outputString), thisString, startIndexOfContent, endIndexOfContent - startIndexOfContent);
				fprintf(stdout, "outputString: %s\n", outputString);
				return false;
			}
			//=================================================================================

			// If 'e' is the last Character
			if (startIndexOfContent + 1 > string_length(thisString)) {
				fprintf(stdout, "%s(), %d\n", __func__, __LINE__);
				fprintf(stdout, "%C\n", thisString[startIndexOfContent]);
				uint8_t outputString[5000] = { 0 };
				string_copy_range(outputString, ARRAY_LENGTH(outputString), thisString, i, j - i);
				fprintf(stdout, "outputString: %s\n", outputString);
				string_copy_range(outputString, ARRAY_LENGTH(outputString), thisString, startIndexOfContent, endIndexOfContent - startIndexOfContent);
				fprintf(stdout, "outputString: %s\n", outputString);
				return false;
			}

			// if e is not followed either by '+', '-' or a digit

			if (thisString[startIndexOfContent + 1] != '+' && thisString[startIndexOfContent + 1] != '-' && (!char_is_hex(thisString[startIndexOfContent + 1]))) {
				fprintf(stdout, "%s(), %d\n", __func__, __LINE__);
				fprintf(stdout, "%C\n", thisString[startIndexOfContent]);
				uint8_t outputString[5000] = { 0 };
				string_copy_range(outputString, ARRAY_LENGTH(outputString), thisString, i, j - i);
				fprintf(stdout, "outputString: %s\n", outputString);
				string_copy_range(outputString, ARRAY_LENGTH(outputString), thisString, startIndexOfContent, endIndexOfContent - startIndexOfContent);
				fprintf(stdout, "outputString: %s\n", outputString);
				return false;
			}
		}
		//=================================================================================
	}
	// fprintf(stdout, "%s(), %d\n", __func__, __LINE__);
	/* If the string skips all above cases, then it is numeric*/

	fprintf(stdout, "start of string content-----------------------------\n");
	uint8_t outputString[5000] = { 0 };
	string_copy_from_index_to_index(outputString, ARRAY_LENGTH(outputString), thisString, i, j);
	fprintf(stdout, "outputString: %s\n", outputString);
	string_copy_from_index_to_index(outputString, ARRAY_LENGTH(outputString), thisString, startIndexOfContent, endIndexOfContent);
	fprintf(stdout, "outputString: %s\n", outputString);
	fprintf(stdout, "end of string content-----------------------------\n");

	return true;
}
static void string_isFormatInHexadecimal_test(uint8_t *inputHexString) {
	if (string_isFormatInHexadecimal(inputHexString)) {
		fprintf(stdout, "(%s) is hex format\n", inputHexString);
	} else {
		fprintf(stdout, "(%s) is not hex format\n", inputHexString);
	}
	// assert(string_isFormatInHexadecimal(NULL) == false);
}

// tested successfully, but you can change input arguments to get output hex string
void string_isFormatInHexadecimal_demo() {
	fprintf(stdout, "============================================================================\n");
	string_isFormatInHexadecimal_test(NULL);
	fprintf(stdout, "============================================================================\n");
	string_isFormatInHexadecimal_test((uint8_t *)(""));
	fprintf(stdout, "============================================================================\n");
	string_isFormatInHexadecimal_test((uint8_t *)("             "));
	fprintf(stdout, "============================================================================\n");
	string_isFormatInHexadecimal_test((uint8_t *)("   0x1A3F      "));
	fprintf(stdout, "============================================================================\n");
	string_isFormatInHexadecimal_test((uint8_t *)("1A3F"));
	fprintf(stdout, "============================================================================\n");
	string_isFormatInHexadecimal_test((uint8_t *)("0x1A3G"));
	fprintf(stdout, "============================================================================\n");
	string_isFormatInHexadecimal_test((uint8_t *)("0x"));
	fprintf(stdout, "============================================================================\n");
	string_isFormatInHexadecimal_test((uint8_t *)("   0xLK  "));
	fprintf(stdout, "============================================================================\n");
	string_isFormatInHexadecimal_test((uint8_t *)("    h      "));
	fprintf(stdout, "============================================================================\n");
	string_isFormatInHexadecimal_test((uint8_t *)("    00011123456710101AK      "));
	fprintf(stdout, "============================================================================\n");
	string_isFormatInHexadecimal_test((uint8_t *)("    0x.      "));
	fprintf(stdout, "============================================================================\n");
	string_isFormatInHexadecimal_test((uint8_t *)("    .145      "));
	fprintf(stdout, "============================================================================\n");
	string_isFormatInHexadecimal_test((uint8_t *)("                         asjkfgberglkbvkjb      "));
	fprintf(stdout, "============================================================================\n");
	string_isFormatInHexadecimal_test((uint8_t *)("      @#$%^&*(){}![]-_+=            "));
	fprintf(stdout, "============================================================================\n");
	string_isFormatInHexadecimal_test((uint8_t *)("      0123456789ABCDEFabcedf                          "));
	fprintf(stdout, "============================================================================\n");
	string_isFormatInHexadecimal_test((uint8_t *)("      +1.23                          "));
	fprintf(stdout, "============================================================================\n");
	string_isFormatInHexadecimal_test((uint8_t *)("      -1.23                          "));
	fprintf(stdout, "============================================================================\n");
	string_isFormatInHexadecimal_test((uint8_t *)("                 +1.23e5  "));
	fprintf(stdout, "============================================================================\n");
	string_isFormatInHexadecimal_test((uint8_t *)("                 -1.23e5  "));
	fprintf(stdout, "============================================================================\n");
	string_isFormatInHexadecimal_test((uint8_t *)("                 +A.BC  "));
	fprintf(stdout, "============================================================================\n");
	string_isFormatInHexadecimal_test((uint8_t *)("                 -A.BC  "));
	fprintf(stdout, "============================================================================\n");
	string_isFormatInHexadecimal_test((uint8_t *)("                 +A.BCeDF  "));
	fprintf(stdout, "============================================================================\n");
	string_isFormatInHexadecimal_test((uint8_t *)("                 -A.BCeDF  "));
	fprintf(stdout, "============================================================================\n");
	string_isFormatInHexadecimal_test((uint8_t *)("-A.BCeDF"));
	fprintf(stdout, "============================================================================\n");
}

int string_extractHexString(char *outputString, int outputStringLength, const char *inputString) {
	if (outputString == NULL)
		return -1;
	if (outputStringLength <= 0)
		return -2;
	if (inputString == NULL)
		return -3;
	char *pointerToCharacter = NULL;
	for (pointerToCharacter = (char*) inputString;
			(*(pointerToCharacter)) != '\0'; pointerToCharacter++) {
		if (char_is_hex(*pointerToCharacter) == false) {
			break;
		}
	}
	// strncpy(outputString, inputString, (int)(pointerToCharacter - inputString));
	string_copy_range((uint8_t *)(outputString), outputStringLength, (const uint8_t *)(inputString), 0, (int) (pointerToCharacter - inputString));
	return 0;
}
void string_extractHexString_demo() {
	char inputString[] = "010123ABCLKJH56789";
	// char inputString[] = " 0010123ABCLKJH56789     ";
	// char inputString[] = "   -A.BCeDF    ";
	// char inputString[] = "   asjkfgberglkbvkjb    ";
	// char inputString[] = "  .145    ";
	// char inputString[] = "  0x.     ";
	// char inputString[] = "  00011123456710101A   ";
	// char inputString[] = "   0xLK      ";
	// char inputString[] = " 0x1A3G       ";
	// char inputString[] = " 0x ";
	// char inputString[] = "         0x1A3F";

	char outputString[30] = { 0 };
	string_extractHexString(outputString, ARRAY_LENGTH(outputString), inputString);
	fprintf(stdout, "outputString: %s\n", outputString);
}
//====================================================================================================================

bool string_isDecimalString(char *thisString) {
	int i = 0;
	int j = string_length((const uint8_t *)(thisString)) - 1;

	// Handling whitespaces
	while (i < string_length((const uint8_t *)(thisString)) && thisString[i] == ' ')
		i++;
	while (j >= 0 && thisString[j] == ' ')
		j--;

	if (i > j)
		return false;

	// if string is of length 1 and the only
	// character is not a digit
	if (i == j && !(thisString[i] >= '0' && thisString[i] <= '9'))
		return false;

	// If the 1st char is not '+', '-', '.' or digit
	if ((thisString[i] != '.') && (thisString[i] != '+') && (thisString[i] != '-') && (!(thisString[i] >= '0' && thisString[i] <= '9'))) {
		return false;
	}

	// To check if a '.' or 'e' is found in given
	// string. We use this flag to make sure that
	// either of them appear only once.
	unsigned char flagDotOrE = false;

	for (; i <= j; i++) {
		// If any of the char does not belong to
		// {digit, +, -, ., e}
		if (thisString[i] != 'e' && thisString[i] != '.' && thisString[i] != '+' && thisString[i] != '-' && (!(thisString[i] >= '0' && thisString[i] <= '9'))) {
			return false;
		}

		if (thisString[i] == '.') {
			// checks if the char 'e' has already
			// occurred before '.' If yes, return 0.
			if (flagDotOrE == true)
				return false;

			// If '.' is the last character.
			if (i + 1 > string_length((const uint8_t *)(thisString)))
				return false;

			// if '.' is not followed by a digit.
			if (!(thisString[i + 1] >= '0' && thisString[i + 1] <= '9'))
				return false;
		}

		else if (thisString[i] == 'e') {
			// set flagDotOrE = 1 when e is encountered.
			flagDotOrE = true;

			// if there is no digit before 'e'.
			if (!(thisString[i - 1] >= '0' && thisString[i - 1] <= '9'))
				return false;

			// If 'e' is the last Character
			if (i + 1 > string_length((const uint8_t *)(thisString)))
				return false;

			// if e is not followed either by
			// '+', '-' or a digit
			if (thisString[i + 1] != '+' && thisString[i + 1] != '-' && (thisString[i + 1] >= '0' && thisString[i] <= '9'))
				return false;
		}
	}

	/* If the string skips all above cases, then it is numeric*/
	return true;
}

void demo_string_isDecimalOrHex() {
	char *inputString[] = { "+1.23", "-1.23", "+1.23e5", "-1.23e5",

	"+A.BC", "-A.BC", "+A.BCeDF", "-A.BCeDF", };
	for (int i = 0; i < ARRAY_LENGTH(inputString); i++) {
		fprintf(stdout, "string_isDecimalString(%s): %d\n", inputString[i], string_isDecimalString(inputString[i]));
	}
}

//====================================================================================================================

int string_extractDecimalString(char *outputString, int outputStringLength, const char *inputString) {
//	if (outputString == NULL)
//		return -1;
//	if (outputStringLength <= 0)
//		return -2;
//	if (inputString == NULL)
//		return -3;
//	char *pointerToCharacter = NULL;
//	for (pointerToCharacter = (char*) inputString;
//			(*(pointerToCharacter)) != '\0'; pointerToCharacter++) {
//		if (uint8_is_decimal_char(*pointerToCharacter) == false) {
//			break;
//		}
//	}
//	// strncpy(outputString, inputString, (int)(pointerToCharacter - inputString));
//	string_copy_range(outputString, outputStringLength, inputString, 0, (int) (pointerToCharacter - inputString));
	return 0;
}
int string_extractBinaryString(char *outputString, int outputStringLength, const char *inputString) {
//	if (outputString == NULL)
//		return -1;
//	if (outputStringLength <= 0)
//		return -2;
//	if (inputString == NULL)
//		return -3;
//	char *pointerToCharacter = NULL;
//	for (pointerToCharacter = (char*) inputString;
//			(*(pointerToCharacter)) != '\0'; pointerToCharacter++) {
//		if (uint8_is_binary_char(*pointerToCharacter) == false) {
//			break;
//		}
//	}
//	// strncpy(outputString, inputString, (int)(pointerToCharacter - inputString));
//	string_copy_range(outputString, outputStringLength, inputString, 0, (int) (pointerToCharacter - inputString));
	return 0;
}
void demo_string_extract() {
	char inputString[] = "010123ABCLKJH56789";
	char outputString[30] = { 0 };

	fprintf(stdout, "inputString, %s\n", inputString);
	string_extractBinaryString(outputString, ARRAY_LENGTH(outputString), inputString);
	fprintf(stdout, "outputString: %s\n", outputString);
	string_extractDecimalString(outputString, ARRAY_LENGTH(outputString), inputString);
	fprintf(stdout, "outputString: %s\n", outputString);
	string_extractHexString(outputString, ARRAY_LENGTH(outputString), inputString);
	fprintf(stdout, "outputString: %s\n", outputString);
}

char* string_convertHexStringToBinaryString(char *outputBinaryString, char *inputHexString) {
	long int hexStringCounter = 0;
	int i = 0;
	while (inputHexString[hexStringCounter] != '\0') {
		switch (inputHexString[hexStringCounter]) {
		case '0':
			strcpy(outputBinaryString + i, "0000");
			break;
		case '1':
			strcpy(outputBinaryString + i, "0001");
			break;
		case '2':
			strcpy(outputBinaryString + i, "0010");
			break;
		case '3':
			strcpy(outputBinaryString + i, "0011");
			break;
		case '4':
			strcpy(outputBinaryString + i, "0100");
			break;
		case '5':
			strcpy(outputBinaryString + i, "0101");
			break;
		case '6':
			strcpy(outputBinaryString + i, "0110");
			break;
		case '7':
			strcpy(outputBinaryString + i, "0111");
			break;
		case '8':
			strcpy(outputBinaryString + i, "1000");
			break;
		case '9':
			strcpy(outputBinaryString + i, "1001");
			break;
		case 'a':
		case 'A':
			strcpy(outputBinaryString + i, "1010");
			break;
		case 'b':
		case 'B':
			strcpy(outputBinaryString + i, "1011");
			break;
		case 'c':
		case 'C':
			strcpy(outputBinaryString + i, "1100");
			break;
		case 'd':
		case 'D':
			strcpy(outputBinaryString + i, "1101");
			break;
		case 'e':
		case 'E':
			strcpy(outputBinaryString + i, "1110");
			break;
		case 'f':
		case 'F':
			strcpy(outputBinaryString + i, "1111");
			break;
		default:
			outputBinaryString[i] = '\0';
			return outputBinaryString;
		}
		hexStringCounter++;
		i += 4;
	}
	return outputBinaryString;
}

void demo_string_convertHexStringToBinaryString() {
	char inputHexString[100] = "A54CBGKOPXZ";
	char outputBinaryString[1000];
	fprintf(stdout, "input Hex string:%s\n", inputHexString);
	// fprintf(stdout, "Enter a hexadecimal string To Convet it into Binary:\n");
	// fscanf(stdin, "%s", inputHexString);
	string_convertHexStringToBinaryString(outputBinaryString, inputHexString);
	fprintf(stdout, "Binary Number is: %s\n", outputBinaryString);
}
// MustBeArranged==============MustBeArranged==============MustBeArranged==============MustBeArranged==============
// MustBeArranged==============MustBeArranged==============MustBeArranged==============MustBeArranged==============
// MustBeArranged==============MustBeArranged==============MustBeArranged==============MustBeArranged==============
// MustBeArranged==============MustBeArranged==============MustBeArranged==============MustBeArranged==============
// MustBeArranged==============MustBeArranged==============MustBeArranged==============MustBeArranged==============
// MustBeArranged==============MustBeArranged==============MustBeArranged==============MustBeArranged==============
// MustBeArranged==============MustBeArranged==============MustBeArranged==============MustBeArranged==============
// MustBeArranged==============MustBeArranged==============MustBeArranged==============MustBeArranged==============

size_t boolArray_convertBoolArrayToUint8Array(uint8_t outputArray[], const size_t outputArrayTotalCapacity, bool inputArray[], const size_t inputArrayLength) {
	size_t outputArrayRealLength = 0;
//	if (ARRAY_IS_NOT_VALID(outputArray, outputArrayTotalCapacity)) {
//		fprintf(stdout, "%d, outputArray is not Valid\n", __LINE__);
//		return outputArrayRealLength;
//	}
//	if (ARRAY_IS_NOT_VALID(inputArray, inputArrayLength)) {
//		fprintf(stdout, "%d, inputArray is not Valid\n", __LINE__);
//		return outputArrayRealLength;
//	}
	if (outputArrayTotalCapacity < inputArrayLength / 8) {
		fprintf(stdout, "%d, ((%zu) < (%zu / 8))\n", __LINE__, outputArrayTotalCapacity, inputArrayLength);
		return outputArrayRealLength;
	}
	size_t inputArrayIndex = 0;
	size_t outputArrayIndex = 0;
	size_t outputArrayTotalCapacityTemporary = outputArrayTotalCapacity;
	for (inputArrayIndex = 0; inputArrayIndex < inputArrayLength;
			++inputArrayIndex) {
		// if (outputArrayTotalCapacity <= 0) {
		//     break;
		// }
		// outputArrayRealLength = inputArrayIndex / 8;
		// if (inputArray[inputArrayIndex] == 1) {
		//     unsignedChar_setBitValueTo1(&outputArray[outputArrayRealLength], 7 - (inputArrayIndex % 8));
		// } else {
		//     unsignedChar_setBitValueTo0(&outputArray[outputArrayRealLength], 7 - (inputArrayIndex % 8));
		// }
		// outputArrayRealLength++;
		// outputArrayTotalCapacity--;

		fprintf(stdout, "--------------------------------------------------------------inputArrayIndex %zu: %s--------------------------------------------------------------\n", inputArrayIndex, bool_to_string(inputArray[inputArrayIndex]));
		if ((0 < inputArrayIndex) && ((inputArrayIndex % 8) == 0)) {
			outputArrayIndex++;
			outputArrayTotalCapacityTemporary--;
		}
		if (outputArrayTotalCapacityTemporary <= 0) {
			fprintf(stdout, "%d, outputArrayIndex: %zu, outputArrayTotalCapacityTemporary: %zu\n", __LINE__, outputArrayIndex, outputArrayTotalCapacityTemporary);
			break;
		}
		fprintf(stdout, "%d, outputArrayIndex: %zu, outputArrayTotalCapacityTemporary: %zu\n", __LINE__, outputArrayIndex, outputArrayTotalCapacityTemporary);
		if (bitwise_uint8Array_setBit(outputArray, outputArrayTotalCapacity, inputArrayIndex, inputArray[inputArrayIndex]) != inputArrayIndex) {
			break;
		}

		fprintf(stdout, "--------------------------------------------------------------inputArrayIndex %zu: %s--------------------------------------------------------------\n", inputArrayIndex, bool_to_string(inputArray[inputArrayIndex]));
	}
	// outputArrayRealLength = (((inputArrayIndex-1) / 8) == 0) ? ++outputArrayRealLength:outputArrayRealLength;
	outputArrayRealLength = outputArrayIndex + 1; //((inputArrayIndex % 8) == 0) ? (inputArrayIndex / 8) : ((inputArrayIndex / 8) + 1);
	fprintf(stdout, "after for loop, inputArrayIndex: %zu, outputArrayIndex: %zu, outputArrayRealLength: %zu\n", inputArrayIndex, outputArrayIndex, outputArrayRealLength);
	return outputArrayRealLength;
}
int uint8Array_convertByteArrayToBoolArray(unsigned char outputBitArray[], int outputBitArrayLength, unsigned char inputByteArray[], int inputByteArrayLength) {
	if (outputBitArray == NULL) {
		return -1;
	}
	if (outputBitArrayLength == 0) {
		return -2;
	}
	if (inputByteArray == NULL) {
		return -3;
	}
	if (inputByteArrayLength == 0) {
		return -4;
	}
	if (outputBitArrayLength < inputByteArrayLength * 8) {
		return -5;
	}
	int inputByteArrayIndex = 0;
	int outputBitArrayIndex = 0;
	unsigned char bitNumber;
	for (inputByteArrayIndex = 0; inputByteArrayIndex < inputByteArrayLength;
			inputByteArrayIndex++) {
		// fprintf(stdout, "inputByteArrayIndex: %d\n", inputByteArrayIndex);
		for (bitNumber = 0; bitNumber < 8; bitNumber++) {
			outputBitArray[outputBitArrayIndex] = unsignedChar_getBitValue(&inputByteArray[inputByteArrayIndex], 7 - bitNumber);
			outputBitArrayIndex++;
		}
	}
	return 0;
}
void array_convertByteArrayToBitArrayAndViceVersa_demo() {
	int result;
	char byteArray[] = { 0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF, };
	int byteArrayLength = ARRAY_LENGTH(byteArray);
	char bitArray[16 * 8] = { 0 };
	int bitArrayLength = ARRAY_LENGTH(bitArray);
	fprintf(stdout, "byteArray: ");
	////unsignedCharArray_writeAsHexadecimal(stdout, byteArray, byteArrayLength);
	fprintf(stdout, "------------------convert byte array to bit array-------------------\n");
	result = unsignedCharArray_convertByteArrayToBitArray((unsigned char *)(bitArray), bitArrayLength, (unsigned char *)(byteArray), byteArrayLength);
	fprintf(stdout, "bitArray: ");
	// ////unsignedCharArray_writeAsHexadecimal(stdout, bitArray, bitArrayLength);
	//unsignedCharArray_writeAsDecimal(stdout, bitArray, bitArrayLength);
	fprintf(stdout, "------------------convert bit array to byte  array-------------------\n");
	memset(byteArray, 0, sizeof(byteArray));
	result = unsignedCharArray_convertBitArrayToByteArray((unsigned char *)(byteArray), byteArrayLength, (unsigned char *)(bitArray), bitArrayLength);
	fprintf(stdout, "byteArray: ");
	////unsignedCharArray_writeAsHexadecimal(stdout, byteArray, byteArrayLength);
}

//========================================must be developed========================================
//========================================must be developed========================================
//========================================must be developed========================================
//========================================must be developed========================================
//========================================must be developed========================================
uint64_t number_getLength(uint64_t inputNumber, uint64_t base) {
	uint64_t numberLength = 0;
	while (inputNumber) {
		numberLength++;
		inputNumber /= base;
	}
	return numberLength;
}
uint8_t number_toDecimal(uint8_t *dec, uint64_t inputNumber, uint8_t len) {
	uint64_t base = 10;
	// normally len is the length of the acceptor
	// if len is large, destination is zero padded from left
	if (!len) { // calculate len to be equal to the number of decimal digits in num
		len = number_getLength(inputNumber, base);
		if (!len) {
			len = 1;  // zero should be converted to "0"
		}
	}
	uint8_t ret;  // to be returned: number of characters processed
	ret = len;    // number of bytes processed is returned
	uint8_t currentIndex = len;
	dec[currentIndex] = 0;
	while (currentIndex--) {  // fill dec from right to left
		dec[currentIndex] = (uint8_t) ((inputNumber % base) + '0');
		inputNumber /= base;
	}
	if (!inputNumber) {  // error: len too small
		return 0;
	}
	return ret;
}
// int32_t number_toBcd(unsigned char* bin, card num, int len) {
//     int32_t ret;
//     uint8_t dec[ISO_8583_MAXIMUM_BUFFER_LENGTH];
//     //=============================================================================================================================
//     //=============================================================================================================================
//     memset(dec, 0, ((len * 2) + 1));
//     //=============================================================================================================================
//     ret = number_toDecimal(dec, num, (len * 2));
//     if (ret > 0) {
//         return -1;
//     }
//     //=============================================================================================================================
//     fmtPad(dec, -(len * 2), '0');
//     //=============================================================================================================================
//     ret = hex2bin(bin, dec, len);
//       if (ret > 0) {
//         return -1;
//     }
//     //=============================================================================================================================
//     return ret;
// }

//========================================must be developed========================================
//========================================must be developed========================================
//========================================must be developed========================================
//========================================must be developed========================================
//========================================must be developed========================================

// inline size_t uit8Array_convertLengthToInputMultiple(size_t inputLength, size_t inputMultiple) {
//     size_t outputLength =
//         (((stringLength) % 2) == 1)
//             ? (((stringLength) % 2) == 1)
//             : (((stringLength) % 2) == 1);
//     return outputLength;
// }


//void* memory_move(void *dest, const void *src, size_t n) {
//	uint8_t *d = dest;
//	const uint8_t *s = src;
//	debug_sendToFileStream(true, __FILE__, __func__, __LINE__, NULL, "*s: %p, *d: %p, s+n: %p, n: %d", s, d, s + n, n);
//
//	// If the destination is after the source, move backward to prevent overlap issues.
//	if (s < d && d < s + n) {
//		d += n - 1;
//		s += n - 1;
//		debug_sendToFileStream(true, __FILE__, __func__, __LINE__, NULL, "*s: %p, *d: %p, s+n: %p", s, d, s + n);
//		while (n--) {
//			*d-- = *s--;  // move backward
//			debug_sendToFileStream(true, __FILE__, __func__, __LINE__, NULL, "*s: %02X, *d: %02X, s: %p, d: %p", *s, *d, s, d);
//		}
//	} else { // Otherwise, move forward and copy n bytes from source to destination.
//		fprintf(stdout, "2\n");
//		while (n--) {
//			*d++ = *s++;  // move forward
//			debug_sendToFileStream(true, __FILE__, __func__, __LINE__, NULL, "*s: %02X, *d: %02X", *s, *d);
//		}
//	}
//	return dest;
//}

size_t uint8Array_deleteIndex(uint8_t __thisArray__[], size_t __thisArrayLength__, size_t index) {
	size_t i;
	if (index >= 0 && index < __thisArrayLength__) {
		// Copy next element value to current element
		for (i = index; i < __thisArrayLength__ - 1; ++i) {
			__thisArray__[i] = __thisArray__[i + 1];
		}
		memset(&__thisArray__[i], 0, sizeof(__thisArray__[i]));
		return 0;
	} else {
		return -1;
	}
}

// size_t uint8Array_deleteFromIndexToLength(uint8_t __thisArray__[], size_t __thisArrayLength__, size_t fromIndex, size_t length) {
//     uint8array_make_space_range(__thisArray__,__thisArrayLength__,__thisArrayLength__,fromIndex,length,0x00);
//     size_t i;
//     if (index >= 0 && index < __thisArrayLength__) {
//         // Copy next element value to current element
//         for (i = index; i < __thisArrayLength__ - 1; ++i) {
//             __thisArray__[i] = __thisArray__[i + 1];
//         }
//         memset(&__thisArray__[i], 0, sizeof(__thisArray__[i]));
//         return 0;
//     } else {
//         return -1;
//     }
// }



size_t menuTitles_get(uint8_t *__thisArray__[], size_t __thisArrayLength__) {
	fprintf(stdout, "__thisArrayLength__: %zu\n", __thisArrayLength__);
	uint8_t g = 1;
	size_t __thisArrayRealLength__ = 0;
	//===========================================================================================================================
	if (g == 1) {
		const uint8_t *menuTitles1[] = { (const uint8_t *)("hello"), (const uint8_t *)("How are you"), (const uint8_t *)("Are you good?"), };
		__thisArrayRealLength__ = (uint8_t) ARRAY_LENGTH(menuTitles1);
		memmove(__thisArray__, menuTitles1, sizeof(menuTitles1));
	} else if (g == 2) {
		const uint8_t *menuTitles2[] = { (const uint8_t *)("Purchase"), (const uint8_t *)("Balance"), (const uint8_t *)("Bill"), (const uint8_t *)("Topup"), };
		__thisArrayRealLength__ = (uint8_t) ARRAY_LENGTH(menuTitles2);
		memmove(__thisArray__, menuTitles2, sizeof(menuTitles2));
	} else {
		const uint8_t *menuTitles2[] = { (const uint8_t *)("More"), };
		__thisArrayRealLength__ = (uint8_t) ARRAY_LENGTH(menuTitles2);
		memmove(__thisArray__, menuTitles2, sizeof(menuTitles2));
	}
	//===========================================================================================================================
	return __thisArrayRealLength__;
}
void menuTitles_get_demo() {
	uint8_t *menuTitles[8] = { NULL };
	size_t menuTitlesLength = menuTitles_get(menuTitles, ARRAY_LENGTH(menuTitles));
	for (size_t i = 0; i < menuTitlesLength; i++) {
		fprintf(stdout, "%s\n", menuTitles[i]);
	}
}
//=============================================================================================================================================================================
#define MAX_FIELD_LEN 256
#define NUM_FIELDS 128  // Maximum number of data elements (128-bit bitmap)

typedef struct {
	char mti[5];                                 // Message Type Indicator (MTI)
	unsigned char bitmap[16];                       // 128-bit bitmap (16 bytes)
	char data_elements[NUM_FIELDS][MAX_FIELD_LEN];  // Data elements
} ISO8583MessageNEW;
void set_bit(unsigned char *bitmap, int field) {
	bitmap[(field - 1) / 8] |= (1 << (7 - ((field - 1) % 8)));
}

int is_bit_set(unsigned char *bitmap, int field) {
	return (bitmap[(field - 1) / 8] & (1 << (7 - ((field - 1) % 8)))) != 0;
}
void hex_to_binary(char *hex, char *binary, int len) {
	for (int i = 0; i < len; i++) {
		unsigned char byte = hex[i];
		for (int j = 0; j < 8; j++) {
			binary[i * 8 + j] = (byte & (1 << (7 - j))) ? '1' : '0';
		}
	}
}
int ISO8583MessageNEW_pack(ISO8583MessageNEW *msg, char *packed_message) {
	char *ptr = packed_message;

	// Pack MTI
	strncpy(ptr, msg->mti, 4);
	ptr += 4;

	// Pack Bitmap
	memcpy(ptr, msg->bitmap, 16);
	ptr += 16;

	// Pack Data Elements
	for (int i = 1; i <= NUM_FIELDS; i++) {
		if (is_bit_set(msg->bitmap, i)) {
			int len = strlen(msg->data_elements[i]);
			memcpy(ptr, msg->data_elements[i], len);
			ptr += len;
		}
	}

	return (ptr - packed_message);  // Return total length of packed message
}
int ISO8583MessageNEW_unpack(char *packed_message, ISO8583MessageNEW *msg) {
	char *ptr = packed_message;

	// Unpack MTI
	strncpy(msg->mti, ptr, 4);
	msg->mti[4] = '\0';
	ptr += 4;

	// Unpack Bitmap
	memcpy(msg->bitmap, ptr, 16);
	ptr += 16;

	// Unpack Data Elements
	for (int i = 1; i <= NUM_FIELDS; i++) {
		if (is_bit_set(msg->bitmap, i)) {
			int len = strlen(ptr);  // Assuming null-terminated for simplicity
			strncpy(msg->data_elements[i], ptr, len);
			msg->data_elements[i][len] = '\0';
			ptr += len;
		}
	}

	return 0;  // Success
}
//==========================================================================================================================================================

//==========================================================================================================================================================
/*
 int64_t algorithm_binarySearch_do(uint8_t* inputSortedArray, size_t inputSortedArrayLength, uint8_t element) {
 size_t lowerBound = 0;
 size_t upperBound = inputSortedArrayLength - 1;
 int64_t midPoint = -1;
 int64_t index = -1;
 size_t comparisons = 0;
 while (lowerBound <= upperBound) {
 // printf("Comparison %d\n" , (comparisons +1) );
 // printf("lowerBound : %d, inputSortedArray[%d] = %d\n",lowerBound,lowerBound, inputSortedArray[lowerBound]);
 // printf("upperBound : %d, inputSortedArray[%d] = %d\n",upperBound,upperBound, inputSortedArray[upperBound]);
 comparisons++;

 // compute the mid point
 // midPoint = (lowerBound + upperBound) / 2;
 midPoint = lowerBound + ((upperBound - lowerBound) / 2);

 // element found
 if (inputSortedArray[midPoint] == element) {
 index = midPoint;
 break;
 } else {
 // if element is larger
 if (inputSortedArray[midPoint] < element) {
 // element is in upper half
 lowerBound = midPoint + 1;
 } else {// element is smaller
 // element is in lower half
 upperBound = midPoint - 1;
 }
 }
 }
 // printf("Total comparisons made: %d\n" , comparisons);
 return index;
 }
 */

//==========================================================================================================================================================
void f0(uint8_t *input) {
	fprintf(stdout, "input: %s\n", input);
}
typedef void (*Function)(uint8_t *input);

Function f1(uint8_t *input) {
	return f0;
}

//==========================================================================================================================================================


typedef void(*Function2)(int);

void fnBuy1(int input) {
	fprintf(stdout, "in funtion %s() input: %d\n", __func__, input);
}
void fnBuy2(int input) {
	fprintf(stdout, "in funtion %s() input: %d\n", __func__, input);
}




//==========================================================================================================================================================
//bool uint8_t_isEqual(const void *const a, const void *const b) {
//	// return (*(uint8_t*)a == *(uint8_t*)b) ? true : false;
//	return (*(uint8_t*) a == *(uint8_t*) b);
//}
//bool int8_t_isEqual(const void *const a, const void *const b) {
//	return (*(int8_t*) a == *(int8_t*) b) ? true : false;
//}
//bool uint16_t_isEqual(const void *const a, const void *const b) {
//	return (*(uint16_t*) a == *(uint16_t*) b) ? true : false;
//}
//bool int16_t_isEqual(const void *const a, const void *const b) {
//	return (*(int16_t*) a == *(int16_t*) b) ? true : false;
//}
//bool uint32_t_isEqual(const void *const a, const void *const b) {
//	return (*(uint32_t*) a == *(uint32_t*) b) ? true : false;
//}
//bool int32_t_isEqual(const void *const a, const void *const b) {
//	return (*(int32_t*) a == *(int32_t*) b) ? true : false;
//}
//bool uint64_t_isEqual(const void *const a, const void *const b) {
//	return (*(uint64_t*) a == *(uint64_t*) b) ? true : false;
//}
//bool int64_t_isEqual(const void *const a, const void *const b) {
//	return (*(int64_t*) a == *(int64_t*) b) ? true : false;
//}
//
//int64_t int8_t_compare(const void *const thisObject, const void *const inputObject) {
//	int8_t a = *(const int8_t*) thisObject;
//	int8_t b = *(const int8_t*) inputObject;
//	return ((a > b) - (a < b));  // Returns 1 if a > b, -1 if a < b, 0 if equal
//}
//int64_t uint8_t_compare(const void *const thisObject, const void *const inputObject) {
//	uint8_t a = *(const uint8_t*) thisObject;
//	uint8_t b = *(const uint8_t*) inputObject;
//	return ((a > b) - (a < b));  // Returns 1 if a > b, -1 if a < b, 0 if equal
//}
//int64_t int16_t_compare(const void *const thisObject, const void *const inputObject) {
//	int16_t a = *(const int16_t*) thisObject;
//	int16_t b = *(const int16_t*) inputObject;
//	return ((a > b) - (a < b));  // Returns 1 if a > b, -1 if a < b, 0 if equal
//}
//int64_t uint16_t_compare(const void *const thisObject, const void *const inputObject) {
//	uint16_t a = *(const uint16_t*) thisObject;
//	uint16_t b = *(const uint16_t*) inputObject;
//	return ((a > b) - (a < b));  // Returns 1 if a > b, -1 if a < b, 0 if equal
//}
//int64_t int32_t_compare(const void *const thisObject, const void *const inputObject) {
//	int32_t a = *(const int32_t*) thisObject;
//	int32_t b = *(const int32_t*) inputObject;
//	return ((a > b) - (a < b));  // Returns 1 if a > b, -1 if a < b, 0 if equal
//}
//int64_t uint32_t_compare(const void *const thisObject, const void *const inputObject) {
//	uint32_t a = *(const uint32_t*) thisObject;
//	uint32_t b = *(const uint32_t*) inputObject;
//	return ((a > b) - (a < b));  // Returns 1 if a > b, -1 if a < b, 0 if equal
//}
//int64_t int64_t_compare(const void *const thisObject, const void *const inputObject) {
//	int64_t a = *(const int64_t*) thisObject;
//	int64_t b = *(const int64_t*) inputObject;
//	return ((a > b) - (a < b));  // Returns 1 if a > b, -1 if a < b, 0 if equal
//}
//int64_t uint64_t_compare(const void *const thisObject, const void *const inputObject) {
//	uint64_t a = *(const uint64_t*) thisObject;
//	uint64_t b = *(const uint64_t*) inputObject;
//	return ((a > b) - (a < b));  // Returns 1 if a > b, -1 if a < b, 0 if equal
//}
//==========================================================================================================================================================

void shiftElements(void *inputArray, size_t insertIndex, size_t inputArrayLength, size_t elementSize) {
	if (inputArray == NULL || inputArrayLength <= insertIndex || elementSize == 0) {
		return;  // Invalid parameters
	}

	// Calculate the byte offset for the source and destination
	uint8_t *pointerToArray = (uint8_t*) inputArray;
	size_t bytesToMove = (inputArrayLength - insertIndex) * elementSize;

	// Start shifting from the end to avoid overwriting elements
	for (size_t i = bytesToMove; i > 0; i--) {
		pointerToArray[(insertIndex + i) * elementSize - 1] = pointerToArray[insertIndex * elementSize + i - 1];
	}
}
//bool uint8_t_isSpace(uint8_t inputCharacter) {
//	bool result = false;
//	switch (inputCharacter) {
//	//case '\0':  // Null
//	case ' ':   // Space
//	case '\t':  // Horizontal tab
//	case '\n':  // Newline
//	case '\v':  // Vertical tab
//	case '\f':  // Form feed
//	case '\r':  // Carriage return
//		result = true;
//		break;
//	default:
//		break;
//	}
//	return result;
//}

//bool string_isSpace(const uint8_t *const __this__) {
//	bool result = true;
//	uint8_t *p = (uint8_t*) __this__;
//	if (string_is_empty(p)) {
//		return result;
//	}
//	while (*p) {
//		if (!uint8_t_isSpace(*p)) {
//
//			result = false;
//			break;
//		}
//		p++;
//	}
//	return result;
//}








//typedef struct {
//	uint8_t id[8+1];
//	uint8_t name[50+1];
//} P;
//
//void p_setId(uint8_t* id, uint8_t*inputId) {
//	strcpy(i)
//}


#define clearBuffer(array)   memset(array, 0, (size_t)sizeof(array))
#define lengthOfBuffer(array)   ((size_t)sizeof(array))

void fffff(uint8_t *p) {
	int i = 0;
	fprintf(stdout, "lengthOfBuffer: {%zd}\n", lengthOfBuffer(p));
	fprintf(stdout, "p: {%s}\n", p);
	fprintf(stdout, "start{");
	for ( i = 0; i < 100; i++) {
		fprintf(stdout, "%02X", *(p+i));
	}
	fprintf(stdout, "}end\n");
	clearBuffer(p);
	fprintf(stdout, "p: {%s}\n", p);
	fprintf(stdout, "start{");
	for ( i = 0; i < 100; i++) {
		fprintf(stdout, "%02X", *(p+i));
	}
	fprintf(stdout, "}end\n");
}


//uint8_t* string_addFormatString(uint8_t* outputString, size_t outputStringTotalCapacity, uint8_t*formatString, void* object, size_t objectSize) {
//	if (ARRAY_IS_NOT_VALID(outputString, outputStringTotalCapacity) || string_length(formatString) || (!object || objectSize <= 0)) {
//		return outputString ? outputString : NULL;
//	}
//	sprintf(outputString + string_length(outputString))
//}

#define TRANSACTION_LENGTH_OF_AMOUNT  ((int)(12))
#define TRANSACTION_LENGTH_OF_STAN  ((int)(6))
#define TRANSACTION_LENGTH_OF_NAME  ((int)(30))

typedef struct {
	uint8_t name[TRANSACTION_LENGTH_OF_NAME+1];
	uint8_t amount[TRANSACTION_LENGTH_OF_AMOUNT+1];
	uint8_t stan[TRANSACTION_LENGTH_OF_STAN+1];
} Transaction45656;


bool debug_fileIsOn(uint8_t* files, uint8_t* thisFile) {
//	if (string_is_empty(files) || string_is_empty(thisFile)) {
//		return false;
//	}
	if (string_is_empty(files) ) {
		fprintf(stdout, "%d\n", __LINE__);
		return false;
	}
	if (string_is_empty(thisFile)) {
		fprintf(stdout, "%d\n", __LINE__);
		return false;
	}
	uint8_t fileNameWithoutExtension[DEBUG_MAXIMUM_BUFFER_LENGTH + 1] = { 0 };
	string_extractFileNameWithoutExtension(fileNameWithoutExtension, ARRAY_LENGTH(fileNameWithoutExtension), thisFile);
	return string_has_content(string_substring_from_first_string(files, fileNameWithoutExtension));
}

#define debug_canBeDebugTheFile(files, fileName) debug_fileIsOn(files, fileName)


typedef struct {
    //bool enabled;
    uint8_t* files;
    //uint8_t files[100];
    DebugSender sender;
    struct {
        bool file;
        bool function;
        bool line;
    } locationStatus;
    struct {
        bool date;
        bool time;
    } dateTimeStatus;
    struct {
        void* pointer;
        size_t size;
    } object;
} Debug123;

#define DEBUG_INITIALIZE_123(filesVal, senderVal, fileStatus, functionStatus, lineStatus, dateStatus, timeStatus, objectPtr, objectSizeVal) \
    { .files = (uint8_t*)(filesVal), \
      .sender = senderVal, \
      .locationStatus = { .file = fileStatus, .function = functionStatus, .line = lineStatus }, \
      .dateTimeStatus = { .date = dateStatus, .time = timeStatus }, \
      .object = { .pointer = objectPtr, .size = objectSizeVal } }


#define filesss "PosAgentMainMenu"

int str_split(uint8_t* Output[], size_t OutputElementCapacity, size_t OutputCapacity, const uint8_t* Input, char Spliter) {
    size_t inputLen;
    if (!Input || (inputLen = strlen((const char*)Input)) == 0) {
        return -1;
    }
    size_t i = 0;
    size_t start = 0;
    size_t outIndex = 0;

    for (i = 0; i <= inputLen; i++) {
        if (Input[i] == Spliter || Input[i] == '\0') {
            size_t tokenLen = i - start;

            if (outIndex >= OutputCapacity || tokenLen >= OutputElementCapacity) {
                // Either too many tokens or token too long
                return -1;
            }

            memcpy(Output[outIndex], Input + start, tokenLen);
            Output[outIndex][tokenLen] = '\0'; // null-terminate
            outIndex++;

            start = i + 1;
        }
    }

    return (int)outIndex;
}

char* multiplyStrings(const char* num1, const char* num2) {
    if (num1[0] == '0' || num2[0] == '0') {
        char* zero = malloc(2);
        strcpy(zero, "0");
        return zero;
    }

    int n = strlen(num1);
    int m = strlen(num2);
    int* result = calloc(n + m, sizeof(int));  // store digits

    // multiply each digit (grade-school method)
    for (int i = n - 1; i >= 0; --i) {
        int d1 = num1[i] - '0';
        for (int j = m - 1; j >= 0; --j) {
            int d2 = num2[j] - '0';
            int sum = result[i + j + 1] + d1 * d2;
            result[i + j + 1] = sum % 10;
            result[i + j] += sum / 10;
        }
    }

    // convert result[] to string
    int idx = 0;
    while (idx < n + m && result[idx] == 0) idx++; // skip leading zeros

    int len = n + m - idx;
    char* product = malloc(len + 1);
    for (int k = 0; k < len; k++) {
        product[k] = result[idx + k] + '0';
    }
    product[len] = '\0';

    free(result);
    return product;
}


// Compare two numeric strings (ignores leading zeros)
int string_compare_strings(const char* a, const char* b) {
    while (*a == '0') a++;
    while (*b == '0') b++;
    int la = strlen(a), lb = strlen(b);
    if (la != lb) return la > lb ? 1 : -1;
    return strcmp(a, b);
}


uint8_t* const string_addDecimalNumericStrings(uint8_t *const outputDecimalNumericString, size_t outputDecimalNumericStringTotalLength, const uint8_t *const inputDecimalNumericStringAmount1, const uint8_t *const inputDecimalNumericStringAmount2) {
	if (!outputDecimalNumericString || ((int64_t) outputDecimalNumericStringTotalLength <= 0)) {
		return outputDecimalNumericString ? outputDecimalNumericString : (uint8_t* const ) NULL;
	}
	if (string_is_empty(inputDecimalNumericStringAmount1) && string_is_empty(inputDecimalNumericStringAmount2)) {
		return outputDecimalNumericString;
	} else if (string_has_content(inputDecimalNumericStringAmount1) && string_is_empty(inputDecimalNumericStringAmount2)) {
		if (string_is_decimal((const int8_t *)(inputDecimalNumericStringAmount1))) {
			return (uint8_t* const) string_copy(outputDecimalNumericString, outputDecimalNumericStringTotalLength, inputDecimalNumericStringAmount1);
		} else {
			return outputDecimalNumericString;
		}
	} else if (string_is_empty(inputDecimalNumericStringAmount1) && string_has_content(inputDecimalNumericStringAmount2)) {
		if (string_is_decimal((const int8_t *)(inputDecimalNumericStringAmount2))) {
			return (uint8_t* const ) string_copy(outputDecimalNumericString, outputDecimalNumericStringTotalLength, inputDecimalNumericStringAmount2);
		} else {
			return outputDecimalNumericString;
		}
	}
	//==============================================================================================================================================================
	size_t inputAmount1Length = string_length(inputDecimalNumericStringAmount1);
	size_t inputAmount2Length = string_length(inputDecimalNumericStringAmount2);
	//==============================================================================================================================================================
	size_t outputDecimalNumericStringLength = 0;
	if (inputAmount1Length == inputAmount2Length) {
		outputDecimalNumericStringLength = inputAmount1Length;
	} else {
		// outputDecimalNumericStringLength = ((inputAmount1Length > inputAmount2Length) ? inputAmount1Length : inputAmount2Length);
		outputDecimalNumericStringLength = OPERATOR_MAXIMUM_OF_2_ARGUMENTS(inputAmount1Length, inputAmount2Length);
	}
	//==============================================================================================================================================================
	outputDecimalNumericStringLength++;  // for null terminalated
	//==============================================================================================================================================================
	if (outputDecimalNumericStringLength > outputDecimalNumericStringTotalLength - 1) {
		return (uint8_t* const ) NULL;
	} else {
		memset(outputDecimalNumericString, 0, outputDecimalNumericStringTotalLength);
		memset(outputDecimalNumericString, '0', outputDecimalNumericStringLength - 1);
	}
	//==============================================================================================================================================================
	uint8_t *amount1 = (uint8_t*) malloc((outputDecimalNumericStringLength + 1) * sizeof(uint8_t));
	if (!amount1) {
		return (uint8_t* const ) 0;
	}
	uint8_t *amount2 = (uint8_t*) malloc((outputDecimalNumericStringLength + 1) * sizeof(uint8_t));
	if (!amount2) {
		free(amount1);
		return (uint8_t* const ) 0;
	}
	//==============================================================================================================================================================
	memset(amount1, 0, (outputDecimalNumericStringLength + 1));
	memset(amount1, '0', outputDecimalNumericStringLength);
	strncpy((char *)(amount1 + (string_length(amount1) - inputAmount1Length)), (const char *)(inputDecimalNumericStringAmount1), inputAmount1Length);
	//==============================================================================================================================================================
	memset(amount2, 0, (outputDecimalNumericStringLength + 1));
	memset(amount2, '0', outputDecimalNumericStringLength);
	strncpy((char *)(amount2 + (string_length(amount2) - inputAmount2Length)), (const char *)(inputDecimalNumericStringAmount2), inputAmount2Length);
	//==============================================================================================================================================================
	uint64_t i = 0;
	uint64_t nLastTen = 0;
	for (i = 0; i < (outputDecimalNumericStringLength); i++) {
		uint64_t nT = (amount1[(outputDecimalNumericStringLength - 1) - i] - '0') + (amount2[(outputDecimalNumericStringLength - 1) - i] - '0') + nLastTen;
		outputDecimalNumericString[(outputDecimalNumericStringLength - 1) - i] = nT % 10 + '0';
		nLastTen = (nT / 10);
	}
	outputDecimalNumericString[outputDecimalNumericStringLength] = '\0';
	//==============================================================================================================================================================
	free(amount1);
	free(amount2);
	//==============================================================================================================================================================
	return (uint8_t* const ) outputDecimalNumericString;
}


// Multiply string by single digit (0-9)
char* string_multiply_string_Digit(const char* num, int digit) {
    if (digit == 0) return strdup("0");
    int n = strlen(num);
    char* res = calloc(n + 2, 1);
    int carry = 0;
    for (int i = n - 1; i >= 0; i--) {
        int prod = (num[i] - '0') * digit + carry;
        res[i + 1] = (prod % 10) + '0';
        carry = prod / 10;
    }
    res[0] = carry + '0';
    // trim leading zero
    int start = (res[0] == '0') ? 1 : 0;
    char* trimmed = strdup(res + start);
    free(res);
    return trimmed;
}


// Subtract b from a (a >= b), both are numeric strings
char* string_subtract_strings(const char* a, const char* b) {
    int la = strlen(a), lb = strlen(b);
    int maxLen = la > lb ? la : lb;
    char* res = calloc(maxLen + 1, 1);
    int carry = 0;
    int i = la - 1, j = lb - 1, k = maxLen - 1;

    while (i >= 0 || j >= 0) {
        int da = (i >= 0 ? a[i] - '0' : 0) - carry;
        int db = (j >= 0 ? b[j] - '0' : 0);
        if (da < db) {
            da += 10;
            carry = 1;
        } else {
            carry = 0;
        }
        res[k--] = (da - db) + '0';
        i--; j--;
    }

    // remove leading zeros
    int start = 0;
    while (res[start] == '0' && start < maxLen - 1) start++;
    char* trimmed = strdup(res + start);
    free(res);
    return trimmed;
}

// Long division: quotient = num1 / num2, remainder returned by pointer
char* string_divide_strings(const char* num1, const char* num2, char** remainderOut) {
    if (strcmp(num2, "0") == 0) {
        fprintf(stderr, "Division by zero!\n");
        exit(1);
    }

    int len1 = strlen(num1);
    char* quotient = calloc(len1 + 1, 1);
    char* remainder = strdup("0");

    int qpos = 0;
    for (int i = 0; i < len1; i++) {
        // append next digit
        int remLen = strlen(remainder);
        char* newRem = calloc(remLen + 2, 1);
        strcpy(newRem, remainder);
        free(remainder);
        newRem[remLen] = num1[i];
        newRem[remLen + 1] = '\0';
        remainder = newRem;

        // find max digit (0..9)
        int digit = 0;
        for (int d = 9; d >= 1; d--) {
            char* tmp = string_multiply_string_Digit(num2, d);
            if (string_compare_strings(remainder, tmp) >= 0) {
                digit = d;
                char* newRem2 = string_subtract_strings(remainder, tmp);
                free(remainder);
                remainder = newRem2;
                free(tmp);
                break;
            }
            free(tmp);
        }
        quotient[qpos++] = digit + '0';
    }

    quotient[qpos] = '\0';

    // trim leading zeros in quotient
    int start = 0;
    while (quotient[start] == '0' && start < qpos - 1) start++;
    char* qTrim = strdup(quotient + start);
    free(quotient);

    *remainderOut = remainder;
    return qTrim;
}


//=============================================================================================================================

typedef int (*op_t)(int, int);


int add(int a, int b)    { return a + b; }
int sub(int a, int b)    { return a - b; }
int mul(int a, int b)    { return a * b; }
int divide(int a, int b) { return (b == 0) ? 0 : (a / b); }


op_t get_operation(char op)
{
    switch (op) {
        case '+': return add;
        case '-': return sub;
        case '*': return mul;
        case '/': return divide;
        default:  return NULL;
    }
}


void pack_sep_0700(bytearray_t* ba);
void unpack_sep_0710(bytearray_t* ba);
//-------------------------------------------------------------------
typedef void(*routine_3_t)(uint8_t* data);
typedef struct {
	routine_3_t clbk;
} callback_t;
void callback_set(callback_t*__this__, routine_3_t clbk) {
	if (__this__) {
		__this__->clbk=clbk;
	}
}
routine_3_t callback_get(callback_t*__this__) {
	return __this__ ? __this__->clbk : 0;
}
void p1(uint8_t* data){
	fprintf(stdout,"%s(),: data: %s\n", __func__, data);
}
void p2(uint8_t* data){
	fprintf(stdout,"%s(),: data: %s\n", __func__, data);
}

//===========================================================================================

//===========================================================================================
//
//byte_buffer_t(packet_t, 128);
//byte_buffer_decl(packet_t,packet);
//byte_buffer_impl(packet_t,packet);
//byte_buffer_algo(packet_t,packet);

uint8_t inc(uint8_t x){ return x+1; }
int even(uint8_t x){ return (x%2)==0; }
//===========================================================================================

//void byte_buffer_sample(void) {
//	debug_conditional_define(true);
//
//	uint8_t arr[128] = { 0 };
//	size_t arr_len = 0;
//
//
//	packet_t buf;
//
//	packet_init(&buf,NULL,0);
//	packet_print_hex(&buf);
//
//	packet_push(&buf,5);
//	packet_print_hex(&buf);
//
//
//	packet_push(&buf,1);
//	packet_print_hex(&buf);
//
//	packet_push(&buf,8);
//	packet_print_hex(&buf);
//
//	packet_push(&buf,2);
//	packet_print_hex(&buf);
//
//
//	packet_sort(&buf);
//	packet_print_hex(&buf);
//
//	packet_map(&buf,inc);
//	packet_print_hex(&buf);
//
//	packet_filter(&buf,even);
//	packet_print_hex(&buf);
//
//
//	long pos=packet_binary_search(&buf,6);
//	printf("pos=%ld\n",pos);
//}









void cstrview_sample(void){
    uint8_t bufmem[256];
    cstrbuffer_t b;
    cstrbuffer_init(&b, bufmem, sizeof(bufmem));
    cstrbuffer_append_cstr(&b, (const uint8_t *)("Hello"));
    cstrbuffer_append_char(&b, ' ');
    cstrbuffer_append_cstr(&b, (const uint8_t *)("World!"));
    printf("buffer: [%s]\n", cstrbuffer_cstr(&b));

    // View test
    cstrview_t v = cstrbuffer_view(&b);
    printf("view.len = %zu, starts_with(\"He\") = %d\n",
           v.len,
           cstrview_starts_with(v, cstrview_from_cstr((const uint8_t *)("He"))));

    // Builder test
    uint8_t buildmem[512];
    cstrbuilder_t bld;
    cstrbuilder_init(&bld, buildmem, sizeof(buildmem));
    cstrbuilder_append_line(&bld, (const uint8_t *)("line 1"));
    bld.indent = 1;
    cstrbuilder_append_line(&bld, (const uint8_t *)("indented line"));
    printf("builder result:\n%s", cstrbuilder_cstr(&bld));



    //---------------------------------------------------------------------------
    {
		uint8_t *p = (uint8_t*)"alpha;beta;gamma;delta";
		fprintf(stdout, "p: %s\n", p);
		cstrview_t text = cstrview_from_cstr(p);
		cstrview_tokenizer_t tok;
		cstrview_tokenizer_init(&tok, text, (const uint8_t *)(";"));

		cstrview_t tokv;
		while (cstrview_tokenizer_next(&tok, &tokv)) {
			printf("[%.*s]\n", (int)tokv.len, tokv.data);
		}
		fprintf(stdout, "p: %s\n", p);
    }

    ///=================================================================================
    {
		cstrview_t text = cstrview_from_cstr((const uint8_t *)("  \"hello world\" , foo , bar   ,  \"x\\\"y\" "));

		cstrview_tokenizer_t tok;
		cstrview_tokenizer_init_adv(
			&tok,
			text,
			(const uint8_t *)(","),
			1,  // trim
			1,  // quotes
			1   // escape
		);

		cstrview_t tokv;
		while (cstrview_tokenizer_next_adv(&tok, &tokv)) {
			printf("[%.*s]\n", (int)tokv.len, tokv.data);
		}
    }
}









enum {
	TERMID_LENGTH = 8,
};
cstrfixed_t(terminalid, TERMID_LENGTH, CSTR_POLICY_DECIMAL_NUMBER);
cstrfixed_implement_methods(terminalid, TERMID_LENGTH, CSTR_POLICY_DECIMAL_NUMBER);





void cstrfixed_sample(void) {
	{
		terminalid_t tid1;
		tid1 = terminalid_init("abc120058956");
		fprintf(stdout, "tid1: %s\n", terminalid_to_cstr(&tid1));
		tid1 = terminalid_init("12956abc");
		fprintf(stdout, "tid1: %s\n", terminalid_to_cstr(&tid1));
		tid1 = terminalid_init("012");
		fprintf(stdout, "tid1: %s\n", terminalid_to_cstr(&tid1));
		terminalid_push(&tid1, '5');
		fprintf(stdout, "tid1: %s\n", terminalid_to_cstr(&tid1));
		terminalid_clear(&tid1);
		fprintf(stdout, "tid1: %s\n", terminalid_to_cstr(&tid1));
		terminalid_append(&tid1, "9999");
		fprintf(stdout, "tid1: %s\n", terminalid_to_cstr(&tid1));
		bool result = terminalid_ends_with(&tid1, "9999");
		fprintf(stdout, "result: %s\n", bool_to_string(result));//		tid1 = terminalid_init("98765432109876543210");
//		fprintf(stdout, "%s\n", terminalid_to_cstr(&tid1));
//		terminalid_t tid2;
//		terminalid_copy(&tid2, terminalid_to_cstr(&tid1));
//		fprintf(stdout, "%s\n", terminalid_to_cstr(&tid1));
//		fprintf(stdout, "%s\n", terminalid_to_cstr(&tid2));


	}
}

//-------------------------------------------------------------------
int main() {

// 	//    unsigned char input = 127;
// 	//     unsigned char output = unsignedChar_convertFromIntegerToBcd(127);
// 	//     fprintf(stdout, "in put: %d\n", input);
// 	//     fprintf(stdout, "output: %d\n", output);
// 	// fprintf(stdout, "input: %X\n", input);
// 	// fprintf(stdout, "output: %X\n", output);
// 	// fprintf(stdout, "output: %d\n",
// 	// unsignedChar_convertFromBcdToInteger(output));
// 	fprintf(stdout, "==================================\n");
// 	// bitParserTest_demo1();
// 	fprintf(stdout, "==================================\n");
// 	// char string[] = "123456789";
// 	// char* p = NULL;
// 	// p = string;
// 	// while (*p != '\0') {
// 	//     fprintf(stdout, "%c\n", *p);
// 	//     p++;
// 	// }
// 	fprintf(stdout, "==================================\n");

// 	// fprintf(stdout, "%s\n",
// 	//         bulkCommidityInformation_findNameByManualCode("1111"));
// 	// fprintf(stdout, "%d\n",
// 	//         bulkCommidityInformation_isExist("5468789301", NULL, NULL));
// 	// fprintf(stdout, "%d\n",
// 	//         bulkCommidityInformation_isExist(NULL, "1111", NULL));
// 	// fprintf(stdout, "%d\n",
// 	//         bulkCommidityInformation_isExist(NULL, NULL, "Roghan"));

// 	// char str[50];
// 	//
// 	//
// 	// Student student1;
// 	// student_student(&student1,"Javad", 34);
// 	// fprintf(stdout, "student1: %s\n", student_toString(&student1, str));
// 	//
// 	// Student student2;
// 	// student_student(&student2, "Ali", 31);
// 	// fprintf(stdout, "student2: %s\n", student_toString(&student2, str));
// 	//
// 	// student_copy(&student1, &student2);
// 	// fprintf(stdout, "student1: %s\n", student_toString(&student1, str));
// 	// fprintf(stdout, "student2: %s\n", student_toString(&student2, str));

// 	//{
// 	//	Student student[] = {
// 	//		{"behrokh", 58},
// 	//		{NULL, 0},
// 	//		{"Reza", 38},
// 	//		{NULL, 0},
// 	//		{"Javad", 34},
// 	//		{NULL, 0},
// 	//		{"Ali", 30},
// 	//		{NULL, 0},
// 	//		{"Amir", 29},
// 	//		{NULL, 0},
// 	//		{"Mab", 34},
// 	//	};
// 	//	student_write(stdout, student, ARRAY_LENGTH(student));
// 	//	fprintf(stdout, "==================================\n");
// 	//	studentArray_shiftToLeftFromIndex(student, ARRAY_LENGTH(student), 0);
// 	//	student_write(stdout, student, ARRAY_LENGTH(student));
// 	//	fprintf(stdout, "==================================\n");
// 	//}

// 	//{
// 	//	Student student[] = {
// 	//		{"behrokh", 58},
// 	//		{NULL, 0},
// 	//		{"Reza", 38},
// 	//		{NULL, 0},
// 	//		{"Javad", 34},
// 	//		{NULL, 0},
// 	//		{"Ali", 30},
// 	//		{NULL, 0},
// 	//		{"Amir", 29},
// 	//		{NULL, 0},
// 	//		{"Mab", 34},
// 	//	};
// 	//	student_write(stdout, student, ARRAY_LENGTH(student));
// 	//	fprintf(stdout, "==================================\n");
// 	//	studentArray_shiftToLeftFromIndex(student, ARRAY_LENGTH(student),
// 	// ARRAY_LENGTH(student) - 1); 	student_write(stdout, student,
// 	// ARRAY_LENGTH(student)); 	fprintf(stdout,
// 	//"==================================\n");
// 	//}

// 	// {
// 	//     Student student[] = {
// 	//         {"behrokh", 58}, {"\0", 0}, {"Reza", 38}, {"\0", 0}, {"\0", 0},
// 	//         {"Javad", 34},   {"\0", 0}, {"\0", 0},    {"\0", 0}, {"Ali", 30},
// 	//         {"\0", 0},       {"\0", 0}, {"\0", 0},    {"\0", 0}, {"Amir",
// 	//         29},
// 	//         {"\0", 0},       {"\0", 0}, {"\0", 0},    {"\0", 0}, {"\0", 0},
// 	//         {"Mab", 34},     {"\0", 0}, {"\0", 0},    {"\0", 0}, {"\0", 0},
// 	//         {"\0", 0},       {"\0", 0},
// 	//     };
// 	//     student_write(stdout, student, ARRAY_LENGTH(student));
// 	//     // long long k;
// 	//     //  for (k = 0; k < ARRAY_LENGTH(student); k++) {
// 	//     //	long long deletedIndex = studentArray_deleteIndex(student,
// 	//     //  ARRAY_LENGTH(student), k); 	fprintf(stdout, "k: %lld,
// 	//     deletedIndex:
// 	//     //%lld\n", k, deletedIndex);
// 	//     //  }
// 	//     long long newCount = couponCommodityArray_sortByNotEmptyObject(
// 	//         student, ARRAY_LENGTH(student));
// 	//     fprintf(stdout, "newCount: %lld\n", newCount);
// 	//     student_write(stdout, student, ARRAY_LENGTH(student));
// 	//     studentArray_deleteIndex(student, ARRAY_LENGTH(student), 0);
// 	//     newCount = couponCommodityArray_sortByNotEmptyObject(
// 	//         student, ARRAY_LENGTH(student));
// 	//     fprintf(stdout, "newCount: %lld\n", newCount);
// 	//     student_write(stdout, student, ARRAY_LENGTH(student));
// 	//     for (size_t i = 0; i < ARRAY_LENGTH(student); i++) {
// 	//     fprintf(stdout, "isEmptyResul: %d\n", student_isEmpty(&student[i]));
// 	//     }

// 	//     fprintf(stdout, "==================================\n");

// 	//     // fprintf(stdout, "firstIndex: %d\n", firstIndex);

// 	//     // long long i;
// 	//     // for (i = 0; i < ARRAY_LENGTH(student); i++) {
// 	//     //	fprintf(stdout, "=================i: %lld=================\n",
// 	//     // i); 	student_write(stdout, student, ARRAY_LENGTH(student));
// 	//     if
// 	//     //(student_isEmpty(&student[i])) { 		fprintf(stdout, "2\n");
// 	//     // long long j; 		for (j = i + 1; j <
// 	//     // ARRAY_LENGTH(student); j++) { 			if
// 	//     // (student_isEmpty(&student[j])) {
// 	//     // fprintf(stdout, "3\n"); 				continue;
// 	//     //			}
// 	//     //			else {
// 	//     //				fprintf(stdout, "4\n");
// 	//     //				break;
// 	//     //			}
// 	//     //		}
// 	//     //		fprintf(stdout, "5, j: %lld\n", j);
// 	//     //		if (j >= ARRAY_LENGTH(student)) {
// 	//     //			goto lbl;//return j;
// 	//     //		}
// 	//     //		if (j < ARRAY_LENGTH(student)) {
// 	//     //			fprintf(stdout, "6\n");
// 	//     //			fprintf(stdout, "copy index %lld to %lld\n", j,
// 	//     // i); 			student_copy(&student[i], &student[j]);
// 	//     //			student_reset(&student[j]);
// 	//     //		}
// 	//     //
// 	//     //	}
// 	//     // }

// 	//     // lbl:
// 	// }

// 	// fprintf(stdout, "==================================\n");
// 	// char username[] = "54167117";
// 	// char track2[38] = {0};

// 	// // fmtPad_convertedByMe(track2 + string_length(track2), 8, '0');
// 	// // fprintf(stdout, "track2: %s\n", track2);

// 	// // strcpy(track2 + string_length(track2), username);
// 	// // fprintf(stdout, "track2: %s\n", track2);

// 	// // strcpy(track2 + string_length(track2), "=");
// 	// // fprintf(stdout, "track2: %s\n", track2);

// 	// // fmtPad_convertedByMe(track2 + string_length(track2), sizeof(track2) -
// 	// string_length(track2) - 1, '0');
// 	// // fprintf(stdout, "track2: %s\n", track2);
// 	// faraSms_convertusernameToTrack2(track2, ARRAY_LENGTH(track2), username);
// 	// fprintf(stdout, "track2: %s\n", track2);

// 	// 0000000054167117=00000000000000000000
// 	// 0000000054167117=00000000000000000
// 	// fprintf(stdout, "==================================\n");
// 	// deviderTest_demo1();
// 	// deviderTest_demo2();

// 	// char hexString[] = "48656C6C6F20776F726C64";
// 	// char asciiString[500 + 1] = {0};
// 	// int result;
// 	// result = string_convertHexStringToAsciiString2(
// 	//     asciiString, ARRAY_LENGTH(asciiString), hexString);
// 	// fprintf(stdout, "result: %d\n", result);
// 	// fprintf(stdout, "asciiString: %s\n", asciiString);

// 	// memset(asciiString, 0, sizeof(asciiString));
// 	// memcpy(asciiString, "\x48\x65\x6C\x6C\x6F\x20\x77\x6F\x72\x6C\x64",
// 	// strlen("\x48\x65\x6C\x6C\x6F\x20\x77\x6F\x72\x6C\x64")); fprintf(stdout,
// 	// "asciiString: %s\n", asciiString);

// 	// fprintf(stdout, "==================================\n");
// 	// {
// 	//     char string[] = "\x48\x65\x6C\x6C\x6F\x20\x77\x6F\x72\x6C\x64";
// 	//     for (size_t i = 0; i < strlen(string); i++) {
// 	//     fprintf(stdout, "%d, %c\n", string[i], string[i]);
// 	//     }
// 	// }
// 	// fprintf(stdout, "==================================\n");
// 	// {
// 	//     char inputString[] =
// 	//         "A2A2E4208120F6E8F8A420";  //"48656C6C6F20776F726C64";
// 	//     char outputString[50 + 1] = {0};
// 	//     unsigned long long i;
// 	//     for (i = 0; i < strlen(inputString); i++) {
// 	//     char temp[2 + 1] = {0};
// 	//     strncpy(temp, inputString + (i * 2), 2);
// 	//     fprintf(stdout, "temp: %s\n", temp);
// 	//     unsigned char character =
// 	//     string_convertHexStringToUnsingedChar(temp); if (character == 0) {
// 	//         break;
// 	//     }
// 	//     fprintf(stdout, "character: %c\n", character);
// 	//     outputString[i] = (char)character;
// 	//     fprintf(stdout, "outputString[%d]: %c\n", i, outputString[i]);

// 	//     // memcpy(&outputString[i], &intValue, 1);
// 	//     //  strncat(&outputString[i], temp, strlen(temp));
// 	//     //  fprintf(stdout, "outputString[%d]: %s\n", i, outputString[i]);
// 	//     }
// 	//     fprintf(stdout, "\n\noutputString: %s\n", outputString);
// 	// }
// 	// fprintf(stdout, "==================================\n");
// 	// {
// 	//     char* inputString = "48656C6C6F20776F726C64";
// 	//     char outputString[50 + 1] = {0};

// 	//     char charTemp[4 + 1];
// 	//     char tempString1[2 + 1];
// 	//     int i;
// 	//     //---------------------------------------------------------------------------
// 	//     i = 0;
// 	//     //--------------------------------------------------------------------------
// 	//     i = (i * 2);
// 	//     memset(tempString1, 0, sizeof(tempString1));
// 	//     strncpy(tempString1, inputString + i, 2);

// 	//     memset(charTemp, 0, sizeof(charTemp));
// 	//     strcpy(charTemp, "\\");
// 	//     strcat(charTemp, "x");
// 	//     strncat(charTemp, tempString1, strlen(tempString1));
// 	//     fprintf(stdout, "charTemp: %s\n", charTemp);

// 	//     // strcpy(outputString + strlen(outputString), charTemp);
// 	//     memcpy(&outputString[0], charTemp, strlen(charTemp));
// 	//     fprintf(stdout, "outputString: %s\n", outputString);
// 	//     //---------------------------------------------------------------------------
// 	//     i++;
// 	//     //---------------------------------------------------------------------------
// 	//     i = (i * 2);
// 	//     memset(tempString1, 0, sizeof(tempString1));
// 	//     strncpy(tempString1, inputString + i, 2);

// 	//     memset(charTemp, 0, sizeof(charTemp));
// 	//     strcpy(charTemp, "\\");
// 	//     strcat(charTemp, "x");
// 	//     strncat(charTemp, tempString1, strlen(tempString1));
// 	//     fprintf(stdout, "charTemp: %s\n", charTemp);
// 	//     // strcat(outputString + strlen(outputString), charTemp);
// 	//     memcpy(&outputString[1], charTemp, strlen(charTemp));
// 	//     fprintf(stdout, "outputString: %s\n", outputString);
// 	//     //---------------------------------------------------------------------------
// 	//     fprintf(stdout, "outputString[0]: %c\n", outputString[0]);
// 	//     fprintf(stdout, "outputString[1]: %c\n", outputString[1]);
// 	// }

// 	fprintf(stdout, "==================================\n");

// 	// 1. A2A2E4208120F6E8F8A420
// 	// to \xA2\xA2\xE4\x20\x81\x20\xF6\xE8\xF8\xA4\x20
// 	// 2. \xA2\xA2\xE4\x20\x81\x20\xF6\xE8\xF8\xA4\x20		to
// 	// \x20\xa4\xf8\xe8\xf6\x20\x81\x20\xe4\xa2\xa2//if there is need

// 	fprintf(stdout, "==================================\n");
// 	// volatile unsigned long long cnt;
// 	// while (1) {
// 	//     fprintf(stdout, "On\n");
// 	//     cnt = 0xFFFFFFFULL;
// 	//     while (cnt--);

// 	//     fprintf(stdout, "Off\n");
// 	//     cnt = 0xFFFFFFFULL;
// 	//     while (cnt--);
// 	// }

// 	// fprintf(stdout, "====================000=====================\n");
// 	// fprintf(stdout, "character: %c, character value: %d\n", '\x00', '\x00');

// 	// fprintf(stdout, "====================001=====================\n");
// 	// char separatorCharacter = '|';
// 	// char string[] =
// 	// "4|0001;364;000000000001|0002;364;000000000002|0003;364;000000000003|0003;364;000000000004";
// 	// char *output[100] = {0};
// 	// int tokenCounts = string_splitStringByString(string, output, 100, "|");
// 	// // int tokenCounts =string_splitStringByStringNew(string,output, 100,
// 	// "|"); for (int i = 0; i < tokenCounts; i++)
// 	// {
// 	// 	fprintf(stdout, "output[%d]: %s\n", i, output[i]);
// 	// }

// 	// fprintf(stdout, "==================================\n");

// 	// fprintf(stdout, "==================================\n\n\n");
// 	// {
// 	// 	char *lastPositios = 0;
// 	// 	// char s[] = "     'hi;;;there;';how'are you'''";
// 	// 	//char *delim = "; '";
// 	// 	char string[] =
// 	// "4|0001;364;000000000001|0002;364;000000000002|0003;364;000000000003|0003;364;000000000004";
// 	// 	char *delim = "|";
// 	// 	char token[100];
// 	//
// 	// 	char *p = string_tokenize(token, string, delim);
// 	// 	int tokens=0;
// 	// 	while (p)
// 	// 	{
// 	// 		printf("%s\n", p);
// 	// 		p = string_tokenize(token, NULL, delim);
// 	// 		tokens++;
// 	// 	}
// 	// 	tokens;
// 	//
// 	// 	fprintf(stdout, "tokens: %s\n", tokens);
// 	// 	fprintf(stdout, "string: %s\n", string);
// 	// 	int i;
// 	// 	for ( i = 0; i < tokens; i++)
// 	// 	{
// 	// 		//fprintf(stdout, "token: %s", token[i]);
// 	// 	}
// 	//
// 	// }


// 	//  demo_swap();
// 	//   fprintf(stdout, "====================010=====================\n");
// 	//   fprintf(stdout, "====================011=====================\n");
// 	//   fprintf(stdout, "====================012=====================\n");
// 	//  demo_string_splitStringByString();
// 	//   fprintf(stdout, "====================013=====================\n");
// 	//   {
// 	//   	char amount[] = "9876543219876";
// 	//   	char* ptr;
// 	//   	unsigned long long ret;
// 	//   	//ret= strtoull(amount, &ptr, 10);
// 	//   	ret =
// 	//   string_convertStringAsDecimalBaseToUnsignedLongLong(amount);
// 	//   	printf("The number(unsigned long integer) is %llu\n", ret);
// 	//   	//printf("String part is |%s|", ptr);
// 	//   }
// 	//   fprintf(stdout, "====================014=====================\n");
// 	//  demo_bit_getValidBitNumberOfDataType();
// 	//   fprintf(stdout, "====================015=====================\n");
// 	//   fprintf(stdout, "====================016=====================\n");
// 	//   fprintf(stdout, "====================017=====================\n");
// 	//   fprintf(stdout, "====================018=====================\n");
// 	//   fprintf(stdout, "====================019=====================\n");
// 	//   fprintf(stdout, "====================020=====================\n");
// 	//   {
// 	//   	//string_splitStringByCharacterAndIndex(output, string, '|', 0);
// 	//   	//fprintf(stdout, "output: %s\n", output);
// 	//   	//string_splitStringByCharacterAndIndex(output, string, '|', 1);
// 	//   	//fprintf(stdout, "output: %s\n", output);
// 	//   	//string_splitStringByCharacterAndIndex(output, string, '|', 2);
// 	//   	//fprintf(stdout, "output: %s\n", output);
// 	//   	//string_splitStringByCharacterAndIndex(output, string, '|', 3);
// 	//   	//fprintf(stdout, "output: %s\n", output);
// 	//   	//string_splitStringByCharacterAndIndex(output, string, '|', 4);
// 	//   	//fprintf(stdout, "output: %s\n", output);
// 	//   	//string_splitStringByCharacterAndIndex(output, string, '|', 5);
// 	//   	//fprintf(stdout, "output: %s\n", output);
// 	//   	//string_splitStringByCharacterAndIndex(output, string, '|', 6);
// 	//   	//fprintf(stdout, "output: %s\n", output);
// 	//   	//fprintf(stdout, "string: %s\n", string);
// 	//   }

// 	// fprintf(stdout, "====================021=====================\n");
// 	// test_array_convertByteArrayToBitArrayAndViceVersa();
// 	// fprintf(stdout, "====================022=====================\n");
// 	// unsigned char recordData[] = {
// 	// 0x70, 0x79, 0x5F, 0x24, 0x03, 0x20, 0x12, 0x01, 0x5F, 0x25,
// 	// 0x03, 0x17, 0x12, 0x01, 0x5A, 0x08, 0x11, 0x03, 0x85, 0x50,
// 	// 0x00, 0x00, 0x00, 0x50, 0x5F, 0x34, 0x01, 0x00, 0x9F, 0x07,
// 	// 0x02, 0xFF, 0x00, 0x8E, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00,
// 	// 0x00, 0x00, 0x00, 0x02, 0x03, 0x9F, 0x0D, 0x05, 0xBC, 0x70,
// 	// 0x24, 0x98, 0x00, 0x9F, 0x0E, 0x05, 0x00, 0x00, 0x98, 0x00,
// 	// 0x00, 0x9F, 0x0F, 0x05, 0xBC, 0x70, 0x24, 0x88, 0x00, 0x5F,
// 	// 0x28, 0x02, 0x03, 0x64, 0x9F, 0x42, 0x02, 0x03, 0x64, 0x8C,
// 	// 0x1B, 0x9F, 0x02, 0x06, 0x9F, 0x03, 0x06, 0x9F, 0x1A, 0x02,
// 	// 0x95, 0x05, 0x5F, 0x2A, 0x02, 0x9A, 0x03, 0x9C, 0x01, 0x9F,
// 	// 0x37, 0x04, 0x9F, 0x35, 0x01, 0x9F, 0x34, 0x03, 0x8D, 0x09,
// 	// 0x91, 0x10, 0x8A, 0x02, 0x95, 0x05, 0x9F, 0x37, 0x04, 0x9F,
// 	// 0x4A, 0x01, 0x82 };
// 	// demo_unsignedCharArray_convertToString(recordData,
// 	// ARRAY_LENGTH(recordData)); fprintf(stdout,
// 	// "====================023=====================\n");
// 	// ();
// 	// fprintf(stdout, "====================024=====================\n");
// 	// demo_char_convertToString(65);
// 	// demo_unsignedChar_convertToString(65);
// 	// fprintf(stdout, "====================025=====================\n");
// 	// demo_short_convertToString(0x0557);
// 	// demo_unsignedShort_convertToString(0x0557);
// 	// fprintf(stdout, "====================026=====================\n");
// 	// demo_int_convertToString(0x12345678);
// 	// demo_unsignedInt_convertToString(0x12345678);
// 	// fprintf(stdout, "====================027=====================\n");
// 	// test_long_convertToString(0x12345678);
// 	// test_unsignedLong_convertToString(0x12345678);
// 	// fprintf(stdout, "====================028=====================\n");
// 	// test_longLong_convertToString(0x1234567812345678);
// 	// test_unsignedLongLong_convertToString(0x1234567812345678);
// 	// fprintf(stdout, "====================029=====================\n");
// 	// test_float_convertToString(256.986);
// 	// fprintf(stdout, "====================030=====================\n");
// 	// test_double_convertToString(256.986);
// 	// fprintf(stdout, "====================031=====================\n");
// 	// test_longDouble_convertToString(256.986);

// 	// fprintf(stdout, "====================033=====================\n");
// 	// demo_types();
// 	// fprintf(stdout, "====================034=====================\n");
// 	// test_unsignedChar_bitWise();
// 	// fprintf(stdout, "====================035=====================\n");
// 	// test_unsignedShort_bitWise();
// 	// fprintf(stdout, "====================036=====================\n");
// 	// test_unsignedInt_bitWise();
// 	// fprintf(stdout, "====================037=====================\n");
// 	// test_unsigedLong_bitWise();
// 	// fprintf(stdout, "====================038=====================\n");
// 	// test_array_findFirstIndexOfElement();
// 	// fprintf(stdout, "====================039=====================\n");
// 	// test_array_insertElementAtIndexOf();
// 	// fprintf(stdout, "====================040=====================\n");
// 	// test_charArray_deleteIndex();
// 	// fprintf(stdout, "====================041=====================\n");
// 	// test_array_sortByBubble();
// 	// fprintf(stdout, "====================042=====================\n");
// 	// test_array_getElementIndexBySearchBinary();
// 	// fprintf(stdout, "====================043=====================\n");
// 	// test_unsignedCharArray_writeUnsignedShortAtIndex();
// 	// fprintf(stdout, "====================044=====================\n");
// 	// test_unsignedCharArray_writeUnsignedIntAtIndex();
// 	// fprintf(stdout, "====================045=====================\n");
// 	// test_unsignedCharArray_writeUnsignedLongLongAtIndex();
// 	// fprintf(stdout, "====================046=====================\n");
// 	// test_getNumberOfDigitsOfValue();
// 	// fprintf(stdout, "====================047=====================\n");
// 	// test_tlv_unsignedCharArrayAsTlv_setTagLengthValue();
// 	// fprintf(stdout, "====================048=====================\n");
// 	// test_changeEndianness();
// 	// fprintf(stdout, "====================049=====================\n");
// 	// test_tlv_unsignedCharArrayAsTlv_parse();
// 	// fprintf(stdout, "====================050=====================\n");
// 	// test_tlv_findTlvOfTag();
// 	// fprintf(stdout, "====================051=====================\n");
// 	// test_unsignedCharArray_getUnsignedShortFromIndex();
// 	// fprintf(stdout, "====================052=====================\n");
// 	// test_unsignedCharArray_getUnsignedIntFromIndex();
// 	// fprintf(stdout, "====================053=====================\n");
// 	// test_unsignedCharArray_getUnsignedLongLongFromIndex();
// 	// fprintf(stdout, "====================054=====================\n");
// 	// test_unsignedCharArray_setUnsignedShortAtIndex();
// 	// fprintf(stdout, "====================055=====================\n");
// 	// test_unsignedCharArray_setUnsignedIntAtIndex();
// 	// fprintf(stdout, "====================056=====================\n");
// 	// test_unsignedCharArray_setUnsignedLongLongAtIndex();
// 	// fprintf(stdout, "====================057=====================\n");
// 	// test_unsignedCharArray_convertToUnsignedShortArray();
// 	// fprintf(stdout, "====================058=====================\n");
// 	// test_unsignedCharArray_convertToUnsignedIntArray();
// 	// fprintf(stdout, "====================059=====================\n");
// 	// test_unsignedCharArray_convertToUnsignedLongLongArray();
// 	// fprintf(stdout, "====================060=====================\n");
// 	// test_tlv_unsignedCharArrayAsTlv_getNextTlv();
// 	// fprintf(stdout, "====================061=====================\n");
// 	// test_tlv_unsignedCharArrayAsTlv_seekTagOnTlvWithoutChild();
// 	// fprintf(stdout, "====================062=====================\n");
// 	// test_tlv_unsignedCharArrayAsTlv_findTag();
// 	// fprintf(stdout, "====================063=====================\n");
// 	// test_tlv_findTag();
// 	// fprintf(stdout, "====================064=====================\n");
// 	// test_tlv_unsignedCharArrayAsTlv_getHexStringOfTag();
// 	// fprintf(stdout, "====================065=====================\n");
// 	// test_tlv_unsignedCharArrayAsTlv_findTagsList();
// 	// fprintf(stdout, "====================066=====================\n");
// 	// test_tlvArray_findElementByTagAndEquals();
// 	// fprintf(stdout, "====================067=====================\n");
// 	// test_tlv_parseUnsingedCharArrayAsTls();
// 	// fprintf(stdout, "====================068=====================\n");
// 	// test_type_convertToArray();
// 	// fprintf(stdout, "====================069=====================\n");
// 	// rgbColor_demo();
// 	// fprintf(stdout, "====================070=====================\n");
// 	// demo_int_generateRandomNumber();
// 	// fprintf(stdout, "====================071=====================\n");
// 	// demo_MACRO_OF_BIT_WISE();
// 	// fprintf(stdout, "====================072=====================\n");
// 	// demo_BitWiseFunctions();
// 	// fprintf(stdout, "====================073=====================\n");
// 	// fprintf(stdout, "====================074=====================\n");
// 	// fprintf(stdout, "====================075=====================\n");
// 	// fprintf(stdout, "====================076=====================\n");
// 	// fprintf(stdout, "====================077=====================\n");
// 	// fprintf(stdout, "====================078=====================\n");
// 	// fprintf(stdout, "====================079=====================\n");
// 	// fprintf(stdout, "====================080=====================\n");
// 	// fprintf(stdout, "====================081=====================\n");
// 	// fprintf(stdout, "====================082=====================\n");
// 	// fprintf(stdout, "====================083=====================\n");
// 	// fprintf(stdout, "====================084=====================\n");
// 	// fprintf(stdout, "====================085=====================\n");
// 	// fprintf(stdout, "====================086=====================\n");
// 	// fprintf(stdout, "====================087=====================\n");
// 	// fprintf(stdout, "====================088=====================\n");
// 	// fprintf(stdout, "====================089=====================\n");
// 	// fprintf(stdout, "====================090=====================\n");
// 	{
// 		// unsigned char inputArray1[] = {
// 		//     0x70, 0x43, 0x5F, 0x20, 0x1A, 0x56, 0x49, 0x53, 0x41, 0x20, 0x41, 0x43,
// 		//     0x51, 0x55, 0x49, 0x52, 0x45, 0x52, 0x20, 0x54, 0x45, 0x53, 0x54, 0x20,
// 		//     0x43, 0x41, 0x52, 0x44, 0x20, 0x32, 0x39, 0x57, 0x11, 0x47, 0x61, 0x73,
// 		//     0x90, 0x01, 0x01, 0x00, 0x10, 0xD1, 0x01, 0x22, 0x01, 0x11, 0x43, 0x87,
// 		//     0x80, 0x89, 0x9F, 0x1F, 0x10, 0x31, 0x31, 0x34, 0x33, 0x38, 0x30, 0x30,
// 		//     0x37, 0x38, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
// 		//     /*
// 		//     70 EMV Proprietary Template
// 		//             5F20 Cardholder Name
// 		//                     V I S A A C Q U I R E R T E S T C A R D 2 9
// 		//             57 Track 2 Equivalent Data
// 		//                     4761739001010010D10122011143878089
// 		//             9F1F Track 1 Discretionary Data
// 		//                     1 1 4 3 8 0 0 7 8 0 0 0 0 0 0 0
// 		//     */
// 		//     //==============================================================================================
// 		//     0x70, 0x79, 0x5F, 0x24, 0x03, 0x20, 0x12, 0x01, 0x5F, 0x25, 0x03, 0x17,
// 		//     0x12, 0x01, 0x5A, 0x08, 0x11, 0x03, 0x85, 0x50, 0x00, 0x00, 0x00, 0x50,
// 		//     0x5F, 0x34, 0x01, 0x00, 0x9F, 0x07, 0x02, 0xFF, 0x00, 0x8E, 0x0A, 0x00,
// 		//     0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x03, 0x9F, 0x0D, 0x05,
// 		//     0xBC, 0x70, 0x24, 0x98, 0x00, 0x9F, 0x0E, 0x05, 0x00, 0x00, 0x98, 0x00,
// 		//     0x00, 0x9F, 0x0F, 0x05, 0xBC, 0x70, 0x24, 0x88, 0x00, 0x5F, 0x28, 0x02,
// 		//     0x03, 0x64, 0x9F, 0x42, 0x02, 0x03, 0x64, 0x8C, 0x1B, 0x9F, 0x02, 0x06,
// 		//     0x9F, 0x03, 0x06, 0x9F, 0x1A, 0x02, 0x95, 0x05, 0x5F, 0x2A, 0x02, 0x9A,
// 		//     0x03, 0x9C, 0x01, 0x9F, 0x37, 0x04, 0x9F, 0x35, 0x01, 0x9F, 0x34, 0x03,
// 		//     0x8D, 0x09, 0x91, 0x10, 0x8A, 0x02, 0x95, 0x05, 0x9F, 0x37, 0x04, 0x9F,
// 		//     0x4A, 0x01, 0x82,
// 		//     /*
// 		//             70 EMV Proprietary Template
// 		//                     5F24 Application Expiration Date
// 		//                             201201
// 		//                     5F25 Application Effective Date
// 		//                             171201
// 		//                     5A Application Primary Account Number(PAN)
// 		//                             1103855000000050
// 		//                     5F34 Application Primary Account Number(PAN) Sequence
// 		//        Number 00 9F07 Application Usage Control FF00 8E Cardholder
// 		//        Verification Method(CVM) List 00000000000000000203 9F0D Issuer Action
// 		//        Code � Default BC70249800 9F0E Issuer Action Code � Denial 0000980000
// 		//                     9F0F Issuer Action Code � Online
// 		//                             BC70248800
// 		//                     5F28 Issuer Country Code
// 		//                             0364
// 		//                     9F42 Application Currency Code
// 		//                             0364
// 		//                     8C Card Risk Management Data Object List 1 (CDOL1)
// 		//                             9F02069F03069F1A0295055F2A029A039C019F37049F35019F3403
// 		//                     8D Card Risk Management Data Object List 2 (CDOL2)
// 		//                             91108A0295059F3704
// 		//                     9F4A Static Data Authentication Tag List
// 		//                             82
// 		//     */
// 		//     //==============================================================================================
// 		//     0x90, 0x00,
// 		//     /*
// 		//     90 Issuer Public Key Certificate
// 		//     */
// 		//     //==============================================================================================
// 		//     0x6F, 0x48, 0x84, 0x07, 0xD3, 0x64, 0x00, 0x00, 0x01, 0x00, 0x01, 0xA5,
// 		//     0x3D, 0x50, 0x05, 0x44, 0x61, 0x72, 0x69, 0x63, 0x87, 0x01, 0x01, 0x5F,
// 		//     0x2D, 0x02, 0x66, 0x61, 0x9F, 0x11, 0x01, 0x06, 0x9F, 0x12, 0x0B, 0x50,
// 		//     0x72, 0x65, 0x66, 0x65, 0x72, 0x20, 0x4E, 0x61, 0x6D, 0x65, 0x9F, 0x38,
// 		//     0x08, 0xC7, 0x05, 0x9F, 0x02, 0x06, 0x5F, 0x2A, 0x02, 0xBF, 0x0C, 0x0E,
// 		//     0x42, 0x03, 0x11, 0x22, 0x33, 0x9F, 0x0A, 0x01, 0x01, 0x9F, 0x4D, 0x02,
// 		//     0x0B, 0x0A,
// 		//     /*
// 		//     6F	48
// 		//                     84	07	D3640000010001
// 		//                     A5	3D
// 		//                                     50		05	4461726963
// 		//                                     87		01	01
// 		//                                     5F2D	02	6661
// 		//                                     9F11	01	06
// 		//                                     9F12	0B	507265666572204E616D65
// 		//                                     9F38	08	C7059F02065F2A02
// 		//                                     BF0C	0E
// 		//                                                             42
// 		//     03	112233 9F0A	01	01 9F4D	02	0B0A
// 		//     */
// 		//     //==============================================================================================
// 		//     0x84, 0x07, 0xD3, 0x64, 0x00, 0x00, 0x01, 0x00, 0x01,
// 		//     /*
// 		//     84	07	D3640000010001
// 		//     */
// 		//     //==============================================================================================
// 		// };

// 		// unsigned char pdol[] = { 0x9F, 0x33, 0x03, 0x5F, 0x2A, 0x02, 0x9F, 0x1A,
// 		// 0x02 };//0xCA, 0x88
// 		unsigned char pdol[] = { 0xC7, 0x05, 0x9F, 0x02, 0x06, 0x5F, 0x2A, 0x02, 0x9F, 0x1A, 0x02, 0x9F, 0x35, 0x01, 0x9C, 0x01 };
// 		/*
// 		 The PDOL(and any other data object list, DOL) contains the tag and
// 		 the length part of one or more such data objects. Similarly, the PDOL
// 		 related data contains the value parts of the DOs referenced in the PDOL.
// 		 Both, the tagand the length part can consist of one or more bytes.

// 		 For the tag part, the rules are about like this (for more
// 		 details see the above references): If the lower 5 bits of the first tag
// 		 byte are all ones(tag[0] & 0x1F == 0x1F), then the tag consists of at
// 		 least two bytes.

// 		 If the upper bit of the next tag byte is one(tag[i]
// 		 & 0x80 == 0x80), then the tag consists of one more byte. This is repeated
// 		 for each subsequent byte.

// 		 For the length part, the rules are about like this (for more
// 		 details see the above references): If the upper bit of the first length
// 		 byte is zero(length[0] & 0x80 == 0), then the remaining seven bits encode
// 		 the length value(length[0] & 0x7F).

// 		 If the upper bit of the first length byte is
// 		 one(length[0] & 0x80 == 0x80), then the remaining seven bits encode the
// 		 number of remaining bytes of the length part(length[0] & 0x07F). The
// 		 remaining bytes represent the length value as unsigned integer with MSB
// 		 first.
// 		 */
// 		// char hexString[50] = { 0 };
// 		// fprintf(stdout, "%d\n", tl_unsignedCharArrayAsTl_tag_getLength(pdol,
// 		// ARRAY_LENGTH(pdol))); unsignedLongLong_convertToHexString(hexString,
// 		// tl_unsignedCharArrayAsTl_tag_getValue(pdol, ARRAY_LENGTH(pdol)));
// 		// fprintf(stdout, "%s\n", hexString);
// 		/*
// 		 DF8101
// 		 DF8102
// 		 DF8104
// 		 DF8105
// 		 DF8106
// 		 DF8107
// 		 DF8108
// 		 DF8109
// 		 DF810A
// 		 DF810B
// 		 DF810C
// 		 DF810D
// 		 DF810E
// 		 DF810F
// 		 DF8110
// 		 DF8111
// 		 DF8112
// 		 DF8113
// 		 DF8114
// 		 DF8115
// 		 DF8116
// 		 DF8117
// 		 DF8118
// 		 DF8119
// 		 DF811A
// 		 DF811B
// 		 DF811C
// 		 DF811D
// 		 DF811E
// 		 DF811F
// 		 DF8120
// 		 DF8121
// 		 7F4E5F20
// 		 7F4E5F24
// 		 7F4E5F25
// 		 7F4E5F29
// 		 */
// 		unsigned char byteArray[] = { 0x5F, 0x0F, 0x81, 0x03, 0xAA, 0xBB, 0xCC,
// 		// 0x7F,0x9E,0x90,0x25,	0x01,		0x95,
// 		////----------------------------------------------------------------------------------------------------------------------------------------
// 		// 0xDF,0x81,0x21,			0x03,		0x01,0x02,0x03,
// 		////----------------------------------------------------------------------------------------------------------------------------------------
// 		// 0x5F,0x20,				0x1A,
// 		// 0x56,0x49,0x53,0x41,0x20,0x41,0x43,0x51,0x55,0x49,
// 		//									0x52,0x45,0x52,0x20,0x54,0x45,0x53,0x54,0x20,0x43,
// 		//									0x41,0x52,0x44,0x20,0x32,0x39,
// 		////----------------------------------------------------------------------------------------------------------------------------------------
// 		// 0x90,					0x01,		0x65,
// 		////----------------------------------------------------------------------------------------------------------------------------------------
// 		};

// 		// {
// 		// 	unsigned int valueOfTag = 0;
// 		// 	unsigned int lengthOfTag = 0;
// 		// 	unsigned int valueOfLength = 0;
// 		// 	unsigned int lengthOfLength = 0;
// 		// 	int offset = 0;
// 		// 	// fprintf(stdout,
// 		// "-----------------------------------------------------\n");
// 		// 	// offset = 0;
// 		// 	// ////unsignedCharArray_writeAsHexadecimal(stdout, byteArray + offset,
// 		// ARRAY_LENGTH(byteArray) - offset);
// 		// 	// if (tlv_getLengthOfTagFromUnsigndeCharArray(&lengthOfTag, byteArray +
// 		// offset, ARRAY_LENGTH(byteArray) - offset) == 0) {
// 		// 	//	fprintf(stdout, "lengthOfTag: %X\n", lengthOfTag);
// 		// 	//	if (tlv_getValueOfTagFromUnsigndeCharArray(&valueOfTag,
// 		// byteArray
// 		// + offset, ARRAY_LENGTH(byteArray) - offset) == 0) {
// 		// 	//		fprintf(stdout, "valueOfTag: %X\n", valueOfTag);
// 		// 	//	}
// 		// 	// }
// 		// 	// fprintf(stdout,
// 		// "-----------------------------------------------------\n");
// 		// 	// offset = 6;
// 		// 	// ////unsignedCharArray_writeAsHexadecimal(stdout, byteArray + offset,
// 		// ARRAY_LENGTH(byteArray) - offset);
// 		// 	// if (tlv_getLengthOfTagFromUnsigndeCharArray(&lengthOfTag, byteArray +
// 		// offset, ARRAY_LENGTH(byteArray) - offset) == 0) {
// 		// 	//	fprintf(stdout, "lengthOfTag: %X\n", lengthOfTag);
// 		// 	//	if (tlv_getValueOfTagFromUnsigndeCharArray(&valueOfTag,
// 		// byteArray
// 		// + offset, ARRAY_LENGTH(byteArray) - offset) == 0) {
// 		// 	//		fprintf(stdout, "valueOfTag: %X\n", valueOfTag);
// 		// 	//	}
// 		// 	// }
// 		// 	// fprintf(stdout,
// 		// "-----------------------------------------------------\n");
// 		// 	// offset = 13;
// 		// 	// ////unsignedCharArray_writeAsHexadecimal(stdout, byteArray + offset,
// 		// ARRAY_LENGTH(byteArray) - offset);
// 		// 	// if (tlv_getLengthOfTagFromUnsigndeCharArray(&lengthOfTag, byteArray +
// 		// offset, ARRAY_LENGTH(byteArray) - offset) == 0) {
// 		// 	//	fprintf(stdout, "lengthOfTag: %X\n", lengthOfTag);
// 		// 	//	if (tlv_getValueOfTagFromUnsigndeCharArray(&valueOfTag,
// 		// byteArray
// 		// + offset, ARRAY_LENGTH(byteArray) - offset) == 0) {
// 		// 	//		fprintf(stdout, "valueOfTag: %X\n", valueOfTag);
// 		// 	//	}
// 		// 	// }
// 		// 	// fprintf(stdout,
// 		// "-----------------------------------------------------\n");
// 		// 	// offset = 42;
// 		// 	// ////unsignedCharArray_writeAsHexadecimal(stdout, byteArray + offset,
// 		// ARRAY_LENGTH(byteArray) - offset);
// 		// 	// if (tlv_getLengthOfTagFromUnsigndeCharArray(&lengthOfTag, byteArray +
// 		// offset, ARRAY_LENGTH(byteArray) - offset) == 0) {
// 		// 	//	fprintf(stdout, "lengthOfTag: %X\n", lengthOfTag);
// 		// 	//	if (tlv_getValueOfTagFromUnsigndeCharArray(&valueOfTag,
// 		// byteArray
// 		// + offset, ARRAY_LENGTH(byteArray) - offset) == 0) {
// 		// 	//		fprintf(stdout, "valueOfTag: %X\n", valueOfTag);
// 		// 	//	}
// 		// 	// }
// 		// 	// fprintf(stdout,
// 		// "-----------------------------------------------------\n");
// 		// 	// offset = 2;
// 		// 	// ////unsignedCharArray_writeAsHexadecimal(stdout, byteArray + offset,
// 		// ARRAY_LENGTH(byteArray) - offset);
// 		// 	// if (tlv_getLengthOfLengthFromUnsigndeCharArray(&lengthOfLength,
// 		// byteArray + offset, ARRAY_LENGTH(byteArray) - offset) == 0) {
// 		// 	//	fprintf(stdout, "lengthOfLength: %X\n", lengthOfLength);
// 		// 	// }
// 		// 	// fprintf(stdout,
// 		// "-----------------------------------------------------\n");
// 		// 	// offset = 9;
// 		// 	// ////unsignedCharArray_writeAsHexadecimal(stdout, byteArray + offset,
// 		// ARRAY_LENGTH(byteArray) - offset);
// 		// 	// if (tlv_getLengthOfLengthFromUnsigndeCharArray(&lengthOfLength,
// 		// byteArray + offset, ARRAY_LENGTH(byteArray) - offset) == 0) {
// 		// 	//	fprintf(stdout, "lengthOfLength: %X\n", lengthOfLength);
// 		// 	// }
// 		// 	// fprintf(stdout,
// 		// "-----------------------------------------------------\n");
// 		// 	// offset = 15;
// 		// 	// ////unsignedCharArray_writeAsHexadecimal(stdout, byteArray + offset,
// 		// ARRAY_LENGTH(byteArray) - offset);
// 		// 	// if (tlv_getLengthOfLengthFromUnsigndeCharArray(&lengthOfLength,
// 		// byteArray + offset, ARRAY_LENGTH(byteArray) - offset) == 0) {
// 		// 	//	fprintf(stdout, "lengthOfLength: %X\n", lengthOfLength);
// 		// 	// }
// 		// 	// fprintf(stdout,
// 		// "-----------------------------------------------------\n");
// 		// 	// offset = 43;
// 		// 	// ////unsignedCharArray_writeAsHexadecimal(stdout, byteArray + offset,
// 		// ARRAY_LENGTH(byteArray) - offset);
// 		// 	// if (tlv_getLengthOfLengthFromUnsigndeCharArray(&lengthOfLength,
// 		// byteArray + offset, ARRAY_LENGTH(byteArray) - offset) == 0) {
// 		// 	//	fprintf(stdout, "lengthOfLength: %X\n", lengthOfLength);
// 		// 	// }

// 		// 	fprintf(stdout,
// 		// "-----------------------------------------------------\n"); 	offset =
// 		// 2; 	////unsignedCharArray_writeAsHexadecimal(stdout, byteArray + offset,
// 		// ARRAY_LENGTH(byteArray) - offset); 	if
// 		// (tlv_getLengthOfLengthFromUnsigndeCharArray(&lengthOfLength, byteArray +
// 		// offset, ARRAY_LENGTH(byteArray) - offset) == 0)
// 		// 	{
// 		// 		fprintf(stdout, "lengthOfLength: %X\n", lengthOfLength);
// 		// 	}
// 		// 	fprintf(stdout,
// 		// "-----------------------------------------------------\n");
// 		// }

// 		// fprintf(stdout, "====================091=====================\n");
// 		// //{
// 		// //	unsigned char value00[] = { 0x70,0x79,0x5F,0x24,0x03,0x20,0x12,
// 		// 0x01, 0x5F, 0x25, 0x03, 0x17, 0x12, 0x01 ,0x5A ,0x08, 0x11, 0x03 ,0x85
// 		// ,0x50 ,0x00 ,0x00 ,0x00 ,0x50 ,0x5F ,0x34 ,0x01, 0x00, 0x9F, 0x07 ,0x02
// 		// ,0xFF ,0x00, 0x8E ,0x0A,0x00, 0x00 ,0x00, 0x00, 0x00, 0x00 ,0x00 ,0x00
// 		// ,0x02, 0x03, 0x9F ,0x0D ,0x05, 0xBC, 0x70 ,0x24, 0x98 ,0x00 ,0x9F, 0x0E,
// 		// 0x05 ,0x00, 0x00, 0x98, 0x00 ,0x00, 0x9F ,0x0F ,0x05, 0xBC, 0x70 ,0x24,
// 		// 0x88, 0x00, 0x5F, 0x28 ,0x02, 0x03 ,0x64 ,0x9F, 0x42, 0x02, 0x03, 0x64,
// 		// 0x8C, 0x1B ,0x9F ,0x02 ,0x06 ,0x9F ,0x03, 0x06, 0x9F ,0x1A ,0x02 ,0x95
// 		// ,0x05 ,0x5F ,0x2A ,0x02 ,0x9A, 0x03, 0x9C, 0x01 ,0x9F ,0x37, 0x04, 0x9F,
// 		// 0x35, 0x01, 0x9F ,0x34 ,0x03, 0x8D, 0x09, 0x91 ,0x10 ,0x8A ,0x02, 0x95,
// 		// 0x05, 0x9F, 0x37, 0x04 ,0x9F ,0x4A ,0x01, 0x82, };
// 		// //	unsigned char value01[] = { 0x5F,0x24,0x03,0x20,0x12,0x01, };
// 		// //	unsigned char value02[] = { 0x5F,0x25,0x03,0x17,0x12,0x01, };
// 		// //	unsigned char value03[] = { 0x5A,0x08,0x11,0x03,0x85,0x50, 0x00,
// 		// 0x00, 0x00, 0x50, };
// 		// //	unsigned char value04[] = { 0x5F,0x34,0x01,0x00, };
// 		// //	unsigned char value05[] = { 0x9F,0x07,0x02,0xFF,0x00, };
// 		// //	unsigned char value06[] = { 0x8E,0x0A,0x00,0x00,0x00,0x00, 0x00,
// 		// 0x00, 0x00, 0x00, 0x02, 0x03, };
// 		// //	unsigned char value07[] = { 0x9F,0x0D,0x05,0xBC,0x70,0x24, 0x98,
// 		// 0x00,
// 		// };
// 		// //	unsigned char value08[] = { 0x9F,0x0E,0x05,0x00,0x00,0x98, 0x00,
// 		// 0x00,
// 		// };
// 		// //	unsigned char value09[] = { 0x9F,0x0F,0x05,0xBC,0x70,0x24, 0x88,
// 		// 0x00,
// 		// };
// 		// //	unsigned char value10[] = { 0x5F,0x28,0x02,0x03,0x64, };
// 		// //	unsigned char value11[] = { 0x9F,0x42,0x02,0x03,0x64, };
// 		// //	unsigned char value12[] = { 0x8C,0x1B,0x9F,0x02,0x06,0x9F, 0x03,
// 		// 0x06, 0x9F, 0x1A, 0x02, 0x95, 0x05, 0x5F, 0x2A, 0x02, 0x9A ,0x03 ,0x9C
// 		// ,0x01 ,0x9F, 0x37 ,0x04 ,0x9F, 0x35, 0x01, 0x9F ,0x34, 0x03, };
// 		// //	unsigned char value13[] = { 0x8D,0x09,0x91,0x10,0x8A,0x02, 0x95,
// 		// 0x05, 0x9F, 0x37, 0x04, };
// 		// //	unsigned char value14[] = { 0x9F,0x4A,0x01,0x82, };
// 		// //	Tlv tlvs = { 0 };
// 		// //	int numberOfChilds = 0;
// 		// //	{
// 		// //		unsigned short tag =
// 		// tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(value00);
// 		// //		unsigned char value[TLV_MAXIMUM_LENGTH_OF_VALUE] = { 0
// 		// };
// 		// //		unsigned short valueLength = 0;
// 		// //		tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(value,
// 		// &valueLength, value00);
// 		// //		tlv_setTlv(&tlvs, tag, value, valueLength);
// 		// //	}
// 		// //	{
// 		// //		unsigned short tag =
// 		// tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(value01);
// 		// //		unsigned char value[TLV_MAXIMUM_LENGTH_OF_VALUE] = { 0
// 		// };
// 		// //		unsigned short valueLength = 0;
// 		// //		tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(value,
// 		// &valueLength, value01);
// 		// //		tlv_child_setTlv(&tlvs, tag, value, valueLength);
// 		// //	}
// 		// //	{
// 		// //		unsigned short tag =
// 		// tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(value02);
// 		// //		unsigned char value[TLV_MAXIMUM_LENGTH_OF_VALUE] = { 0
// 		// };
// 		// //		unsigned short valueLength = 0;
// 		// //		tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(value,
// 		// &valueLength, value02);
// 		// //		tlv_child_setTlv(&tlvs, tag, value, valueLength);
// 		// //	}
// 		// //	{
// 		// //		unsigned short tag =
// 		// tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(value03);
// 		// //		unsigned char value[TLV_MAXIMUM_LENGTH_OF_VALUE] = { 0
// 		// };
// 		// //		unsigned short valueLength = 0;
// 		// //		tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(value,
// 		// &valueLength, value03);
// 		// //		tlv_child_setTlv(&tlvs, tag, value, valueLength);
// 		// //	}
// 		// //	{
// 		// //		unsigned short tag =
// 		// tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(value04);
// 		// //		unsigned char value[TLV_MAXIMUM_LENGTH_OF_VALUE] = { 0
// 		// };
// 		// //		unsigned short valueLength = 0;
// 		// //		tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(value,
// 		// &valueLength, value04);
// 		// //		tlv_child_setTlv(&tlvs, tag, value, valueLength);
// 		// //	}
// 		// //	{
// 		// //		unsigned short tag =
// 		// tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(value05);
// 		// //		unsigned char value[TLV_MAXIMUM_LENGTH_OF_VALUE] = { 0
// 		// };
// 		// //		unsigned short valueLength = 0;
// 		// //		tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(value,
// 		// &valueLength, value05);
// 		// //		tlv_child_setTlv(&tlvs, tag, value, valueLength);
// 		// //	}
// 		// //	{
// 		// //		unsigned short tag =
// 		// tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(value06);
// 		// //		unsigned char value[TLV_MAXIMUM_LENGTH_OF_VALUE] = { 0
// 		// };
// 		// //		unsigned short valueLength = 0;
// 		// //		tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(value,
// 		// &valueLength, value06);
// 		// //		tlv_child_setTlv(&tlvs, tag, value, valueLength);
// 		// //	}
// 		// //	{
// 		// //		unsigned short tag =
// 		// tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(value07);
// 		// //		unsigned char value[TLV_MAXIMUM_LENGTH_OF_VALUE] = { 0
// 		// };
// 		// //		unsigned short valueLength = 0;
// 		// //		tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(value,
// 		// &valueLength, value07);
// 		// //		tlv_child_setTlv(&tlvs, tag, value, valueLength);
// 		// //	}
// 		// //	{
// 		// //		unsigned short tag =
// 		// tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(value08);
// 		// //		unsigned char value[TLV_MAXIMUM_LENGTH_OF_VALUE] = { 0
// 		// };
// 		// //		unsigned short valueLength = 0;
// 		// //		tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(value,
// 		// &valueLength, value08);
// 		// //		tlv_child_setTlv(&tlvs, tag, value, valueLength);
// 		// //	}
// 		// //	{
// 		// //		unsigned short tag =
// 		// tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(value09);
// 		// //		unsigned char value[TLV_MAXIMUM_LENGTH_OF_VALUE] = { 0
// 		// };
// 		// //		unsigned short valueLength = 0;
// 		// //		tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(value,
// 		// &valueLength, value09);
// 		// //		tlv_child_setTlv(&tlvs, tag, value, valueLength);
// 		// //	}
// 		// //	{
// 		// //		unsigned short tag =
// 		// tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(value10);
// 		// //		unsigned char value[TLV_MAXIMUM_LENGTH_OF_VALUE] = { 0
// 		// };
// 		// //		unsigned short valueLength = 0;
// 		// //		tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(value,
// 		// &valueLength, value10);
// 		// //		tlv_child_setTlv(&tlvs, tag, value, valueLength);
// 		// //	}
// 		// //	{
// 		// //		unsigned short tag =
// 		// tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(value11);
// 		// //		unsigned char value[TLV_MAXIMUM_LENGTH_OF_VALUE] = { 0
// 		// };
// 		// //		unsigned short valueLength = 0;
// 		// //		tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(value,
// 		// &valueLength, value11);
// 		// //		tlv_child_setTlv(&tlvs, tag, value, valueLength);
// 		// //	}
// 		// //	{
// 		// //		unsigned short tag =
// 		// tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(value12);
// 		// //		unsigned char value[TLV_MAXIMUM_LENGTH_OF_VALUE] = { 0
// 		// };
// 		// //		unsigned short valueLength = 0;
// 		// //		tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(value,
// 		// &valueLength, value12);
// 		// //		tlv_child_setTlv(&tlvs, tag, value, valueLength);
// 		// //	}
// 		// //	{
// 		// //		unsigned short tag =
// 		// tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(value13);
// 		// //		unsigned char value[TLV_MAXIMUM_LENGTH_OF_VALUE] = { 0
// 		// };
// 		// //		unsigned short valueLength = 0;
// 		// //		tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(value,
// 		// &valueLength, value13);
// 		// //		tlv_child_setTlv(&tlvs, tag, value, valueLength);
// 		// //	}
// 		// //	{
// 		// //		unsigned short tag =
// 		// tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(value14);
// 		// //		unsigned char value[TLV_MAXIMUM_LENGTH_OF_VALUE] = { 0
// 		// };
// 		// //		unsigned short valueLength = 0;
// 		// //		tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(value,
// 		// &valueLength, value14);
// 		// //		tlv_child_setTlv(&tlvs, tag, value, valueLength);
// 		// //	}
// 		// //	tlv_writeAsHexaDecimal(stdout, &tlvs);
// 		// fprintf(stdout, "====================092=====================\n");
// 		// //	//	Tlv* pointerToTlv;
// 		// //	//	{
// 		// //	//		unsigned short tag =
// 		// tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(value00);
// 		// //	//		unsigned char value[TLV_MAXIMUM_LENGTH_OF_VALUE]
// 		// =
// 		// {
// 		// 0
// 		// };
// 		// //	//		unsigned short valueLength = 0;
// 		// //	//
// 		// tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(value, &valueLength,
// 		// value00);
// 		// //	//		pointerToTlv = tlv_createParrentTlv(tag, value,
// 		// valueLength);
// 		// //	//	}
// 		// //	//	{
// 		// //	//		unsigned short tag =
// 		// tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(value01);
// 		// //	//		unsigned char value[TLV_MAXIMUM_LENGTH_OF_VALUE]
// 		// =
// 		// {
// 		// 0
// 		// };
// 		// //	//		unsigned short valueLength = 0;
// 		// //	//
// 		// tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(value, &valueLength,
// 		// value01);
// 		// //	//		Tlv* childTlv;
// 		// //	//		childTlv = tlv_addChildTlv(pointerToTlv, tag,
// 		// value, valueLength);
// 		// //	//	}
// 		// //	//	{
// 		// //	//		unsigned short tag =
// 		// tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(value02);
// 		// //	//		unsigned char value[TLV_MAXIMUM_LENGTH_OF_VALUE]
// 		// =
// 		// {
// 		// 0
// 		// };
// 		// //	//		unsigned short valueLength = 0;
// 		// //	//
// 		// tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(value, &valueLength,
// 		// value02);
// 		// //	//		Tlv* childTlv;
// 		// //	//		childTlv = tlv_addChildTlv(pointerToTlv, tag,
// 		// value, valueLength);
// 		// //	//	}
// 		// //	//	{
// 		// //	//		unsigned short tag =
// 		// tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(value03);
// 		// //	//		unsigned char value[TLV_MAXIMUM_LENGTH_OF_VALUE]
// 		// =
// 		// {
// 		// 0
// 		// };
// 		// //	//		unsigned short valueLength = 0;
// 		// //	//
// 		// tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(value, &valueLength,
// 		// value03);
// 		// //	//		Tlv* childTlv;
// 		// //	//		childTlv = tlv_addChildTlv(pointerToTlv, tag,
// 		// value, valueLength);
// 		// //	//	}
// 		// //	//	{
// 		// //	//		unsigned short tag =
// 		// tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(value04);
// 		// //	//		unsigned char value[TLV_MAXIMUM_LENGTH_OF_VALUE]
// 		// =
// 		// {
// 		// 0
// 		// };
// 		// //	//		unsigned short valueLength = 0;
// 		// //	//
// 		// tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(value, &valueLength,
// 		// value04);
// 		// //	//		Tlv* childTlv;
// 		// //	//		childTlv = tlv_addChildTlv(pointerToTlv, tag,
// 		// value, valueLength);
// 		// //	//	}
// 		// //	//	{
// 		// //	//		unsigned short tag =
// 		// tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(value05);
// 		// //	//		unsigned char value[TLV_MAXIMUM_LENGTH_OF_VALUE]
// 		// =
// 		// {
// 		// 0
// 		// };
// 		// //	//		unsigned short valueLength = 0;
// 		// //	//
// 		// tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(value, &valueLength,
// 		// value05);
// 		// //	//		Tlv* childTlv;
// 		// //	//		childTlv = tlv_addChildTlv(pointerToTlv, tag,
// 		// value, valueLength);
// 		// //	//	}
// 		// //	//	{
// 		// //	//		unsigned short tag =
// 		// tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(value06);
// 		// //	//		unsigned char value[TLV_MAXIMUM_LENGTH_OF_VALUE]
// 		// =
// 		// {
// 		// 0
// 		// };
// 		// //	//		unsigned short valueLength = 0;
// 		// //	//
// 		// tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(value, &valueLength,
// 		// value06);
// 		// //	//		Tlv* childTlv;
// 		// //	//		childTlv = tlv_addChildTlv(pointerToTlv, tag,
// 		// value, valueLength);
// 		// //	//	}
// 		// //	//	{
// 		// //	//		unsigned short tag =
// 		// tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(value07);
// 		// //	//		unsigned char value[TLV_MAXIMUM_LENGTH_OF_VALUE]
// 		// =
// 		// {
// 		// 0
// 		// };
// 		// //	//		unsigned short valueLength = 0;
// 		// //	//
// 		// tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(value, &valueLength,
// 		// value07);
// 		// //	//		Tlv* childTlv;
// 		// //	//		childTlv = tlv_addChildTlv(pointerToTlv, tag,
// 		// value, valueLength);
// 		// //	//	}
// 		// //	//	{
// 		// //	//		unsigned short tag =
// 		// tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(value08);
// 		// //	//		unsigned char value[TLV_MAXIMUM_LENGTH_OF_VALUE]
// 		// =
// 		// {
// 		// 0
// 		// };
// 		// //	//		unsigned short valueLength = 0;
// 		// //	//
// 		// tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(value, &valueLength,
// 		// value08);
// 		// //	//		Tlv* childTlv;
// 		// //	//		childTlv = tlv_addChildTlv(pointerToTlv, tag,
// 		// value, valueLength);
// 		// //	//	}
// 		// //	//	{
// 		// //	//		unsigned short tag =
// 		// tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(value09);
// 		// //	//		unsigned char value[TLV_MAXIMUM_LENGTH_OF_VALUE]
// 		// =
// 		// {
// 		// 0
// 		// };
// 		// //	//		unsigned short valueLength = 0;
// 		// //	//
// 		// tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(value, &valueLength,
// 		// value09);
// 		// //	//		Tlv* childTlv;
// 		// //	//		childTlv = tlv_addChildTlv(pointerToTlv, tag,
// 		// value, valueLength);
// 		// //	//	}
// 		// //	//	{
// 		// //	//		unsigned short tag =
// 		// tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(value10);
// 		// //	//		unsigned char value[TLV_MAXIMUM_LENGTH_OF_VALUE]
// 		// =
// 		// {
// 		// 0
// 		// };
// 		// //	//		unsigned short valueLength = 0;
// 		// //	//
// 		// tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(value, &valueLength,
// 		// value10);
// 		// //	//		Tlv* childTlv;
// 		// //	//		childTlv = tlv_addChildTlv(pointerToTlv, tag,
// 		// value, valueLength);
// 		// //	//	}
// 		// //	//	{
// 		// //	//		unsigned short tag =
// 		// tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(value11);
// 		// //	//		unsigned char value[TLV_MAXIMUM_LENGTH_OF_VALUE]
// 		// =
// 		// {
// 		// 0
// 		// };
// 		// //	//		unsigned short valueLength = 0;
// 		// //	//
// 		// tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(value, &valueLength,
// 		// value11);
// 		// //	//		Tlv* childTlv;
// 		// //	//		childTlv = tlv_addChildTlv(pointerToTlv, tag,
// 		// value, valueLength);
// 		// //	//	}
// 		// //	//	{
// 		// //	//		unsigned short tag =
// 		// tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(value12);
// 		// //	//		unsigned char value[TLV_MAXIMUM_LENGTH_OF_VALUE]
// 		// =
// 		// {
// 		// 0
// 		// };
// 		// //	//		unsigned short valueLength = 0;
// 		// //	//
// 		// tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(value, &valueLength,
// 		// value12);
// 		// //	//		Tlv* childTlv;
// 		// //	//		childTlv = tlv_addChildTlv(pointerToTlv, tag,
// 		// value, valueLength);
// 		// //	//	}
// 		// //	//	{
// 		// //	//		unsigned short tag =
// 		// tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(value13);
// 		// //	//		unsigned char value[TLV_MAXIMUM_LENGTH_OF_VALUE]
// 		// =
// 		// {
// 		// 0
// 		// };
// 		// //	//		unsigned short valueLength = 0;
// 		// //	//
// 		// tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(value, &valueLength,
// 		// value13);
// 		// //	//		Tlv* childTlv;
// 		// //	//		childTlv = tlv_addChildTlv(pointerToTlv, tag,
// 		// value, valueLength);
// 		// //	//	}
// 		// //	//	{
// 		// //	//		unsigned short tag =
// 		// tlv_getValueOfTagFromThisUnsignedCharArrayAsTlv(value14);
// 		// //	//		unsigned char value[TLV_MAXIMUM_LENGTH_OF_VALUE]
// 		// =
// 		// {
// 		// 0
// 		// };
// 		// //	//		unsigned short valueLength = 0;
// 		// //	//
// 		// tlv_getValueOfValueFromThisUnsignedCharArrayAsTlv(value, &valueLength,
// 		// value14);
// 		// //	//		Tlv* childTlv;
// 		// //	//		childTlv = tlv_addChildTlv(pointerToTlv, tag,
// 		// value, valueLength);
// 		// //	//	}
// 		// //	//	tlv_writeAsHexaDecimal(stdout, pointerToTlv);
// 		// //}
// 		// fprintf(stdout, "====================093=====================\n");
// 		// //unsigned char output1[] = {
// 		// //	0x70, 0x43, 0x5F, 0x20, 0x1A, 0x56, 0x49, 0x53, 0x41, 0x20,
// 		// 0x41, 0x43, 0x51, 0x55, 0x49,
// 		// //	0x52, 0x45, 0x52, 0x20, 0x54, 0x45, 0x53, 0x54, 0x20, 0x43,
// 		// 0x41, 0x52, 0x44, 0x20, 0x32,
// 		// //	0x39, 0x57, 0x11, 0x47, 0x61, 0x73, 0x90, 0x01, 0x01, 0x00,
// 		// 0x10, 0xD1, 0x01, 0x22, 0x01,
// 		// //	0x11, 0x43, 0x87, 0x80, 0x89, 0x9F, 0x1F, 0x10, 0x31, 0x31,
// 		// 0x34, 0x33, 0x38, 0x30, 0x30,
// 		// //	0x37, 0x38, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30 };
// 		// //unsigned char output2[] = {
// 		// //	0x70, 0x79, 0x5F, 0x24, 0x03, 0x20, 0x12, 0x01, 0x5F, 0x25,
// 		// 0x03, 0x17, 0x12, 0x01, 0x5A,
// 		// //	0x08, 0x11, 0x03, 0x85, 0x50, 0x00, 0x00, 0x00, 0x50, 0x5F,
// 		// 0x34, 0x01, 0x00, 0x9F, 0x07,
// 		// //	0x02, 0xFF, 0x00, 0x8E, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00,
// 		// 0x00, 0x00, 0x00, 0x02, 0x03,
// 		// //	0x9F, 0x0D, 0x05, 0xBC, 0x70, 0x24, 0x98, 0x00, 0x9F, 0x0E,
// 		// 0x05, 0x00, 0x00, 0x98, 0x00,
// 		// //	0x00, 0x9F, 0x0F, 0x05, 0xBC, 0x70, 0x24, 0x88, 0x00, 0x5F,
// 		// 0x28, 0x02, 0x03, 0x64, 0x9F,
// 		// //	0x42, 0x02, 0x03, 0x64, 0x8C, 0x1B, 0x9F, 0x02, 0x06, 0x9F,
// 		// 0x03, 0x06, 0x9F, 0x1A, 0x02,
// 		// //	0x95, 0x05, 0x5F, 0x2A, 0x02, 0x9A, 0x03, 0x9C, 0x01, 0x9F,
// 		// 0x37, 0x04, 0x9F, 0x35, 0x01,
// 		// //	0x9F, 0x34, 0x03, 0x8D, 0x09, 0x91, 0x10, 0x8A, 0x02, 0x95,
// 		// 0x05, 0x9F, 0x37, 0x04, 0x9F,
// 		// //	0x4A, 0x01, 0x82, };
// 		// //unsigned char output3[] = { 0x90, 0x00 };
// 		// //unsigned char output4[] = {
// 		// //	0x6F, 0x48, 0x84, 0x07, 0xD3, 0x64, 0x00, 0x00, 0x01, 0x00,
// 		// 0x01, 0xA5, 0x3D, 0x50, 0x05,
// 		// //	0x44, 0x61, 0x72, 0x69, 0x63, 0x87, 0x01, 0x01, 0x5F, 0x2D,
// 		// 0x02, 0x66, 0x61, 0x9F, 0x11,
// 		// //	0x01, 0x06, 0x9F, 0x12, 0x0B, 0x50, 0x72, 0x65, 0x66, 0x65,
// 		// 0x72, 0x20, 0x4E, 0x61, 0x6D,
// 		// //	0x65, 0x9F, 0x38, 0x08, 0xC7, 0x05, 0x9F, 0x02, 0x06, 0x5F,
// 		// 0x2A, 0x02, 0xBF, 0x0C, 0x0E,
// 		// //	0x42, 0x03, 0x11, 0x22, 0x33, 0x9F, 0x0A, 0x01, 0x01, 0x9F,
// 		// 0x4D, 0x02, 0x0B, 0x0A, };
// 		// //unsigned char output5[] = { 0x84, 0x07, 0xD3, 0x64, 0x00, 0x00, 0x01,
// 		// 0x00, 0x01, };
// 		// //
// 		// //
// 		// //
// 		// //////unsignedCharArray_writeAsHexadecimal(stdout,output1,
// 		// ARRAY_LENGTH(output1));
// 		// //////unsignedCharArray_writeAsHexadecimal(stdout,output2,
// 		// ARRAY_LENGTH(output2));
// 		// //////unsignedCharArray_writeAsHexadecimal(stdout,output3,
// 		// ARRAY_LENGTH(output3));
// 		// //////unsignedCharArray_writeAsHexadecimal(stdout,output4,
// 		// ARRAY_LENGTH(output4));
// 		// //////unsignedCharArray_writeAsHexadecimal(stdout,output5,
// 		// ARRAY_LENGTH(output5)); fprintf(stdout,
// 		// "====================094=====================\n");
// 		// //{
// 		// //	Tlv outputTlv[100] = { 0 };
// 		// //	int outputTlvLength = 0;
// 		// //	tlv_parseUnsignedCharArrayAsTlv(outputTlv, &outputTlvLength,
// 		// inputArray, ARRAY_LENGTH(inputArray));
// 		// //	for (int i = 0; i < outputTlvLength; i++) 	{
// 		// //		tlv_writeAsHexaDecimal(stdout, outputTlv);
// 		// //
// 		// //	}
// 		// //}
// 		// fprintf(stdout, "====================095=====================\n");
// 	}

// 	// Stack *stack = stack_new(100);
// 	// stack_push(stack, 11);
// 	// printf("%d pushed to stack\n", 11);
// 	// stack_push(stack, 12);
// 	// printf("%d pushed to stack\n", 12);
// 	// stack_push(stack, 33);
// 	// printf("%d pushed to stack\n", 33);
// 	// printf("%d popped from stack\n", stack_pop(stack));
// 	// printf("%d popped from stack\n", stack_pop(stack));
// 	// printf("%d popped from stack\n", stack_pop(stack));

// 	// fprintf(stdout, "====================096=====================\n");
// 	// fprintf(stdout, "====================097=====================\n");
// 	// fprintf(stdout, "====================098=====================\n");
// 	// fprintf(stdout, "====================100=====================\n");
// 	// fprintf(stdout, "====================101=====================\n");
// 	// fprintf(stdout, "====================102=====================\n");
// 	// fprintf(stdout, "====================103=====================\n");
// 	// fprintf(stdout, "====================104=====================\n");
// 	// fprintf(stdout, "====================105=====================\n");
// 	// fprintf(stdout, "====================106=====================\n");
// 	// fprintf(stdout, "====================107=====================\n");
// 	// fprintf(stdout, "====================108=====================\n");
// 	// fprintf(stdout, "====================109=====================\n");


// 	//	//
// 	//	//{
// 	//	//
// 	//	//	int temporaryStringLength = string_length(string1) + 1;
// 	//	//	char* temporaryString = (char*)malloc(temporaryStringLength *
// 	// sizeof(char));
// 	//	//	memset(temporaryString, 0, temporaryStringLength);
// 	//	//	strcpy(temporaryString, string1);
// 	//	//	strcpy(string1, string2);
// 	//	//	strcpy(string2, temporaryString);
// 	//	//	free(temporaryString);
// 	//	//}
// 	//	//fprintf(stdout, "string1: %s\n", string1);
// 	//	//fprintf(stdout, "string2: %s\n", string2);
// 	//
// 	//
// 	//
// 	//	char field61[8] = { 0 };
// 	//	int field61Length = ARRAY_LENGTH(field61);
// 	//	charArray_writeAsHexadecimal(stdout, field61, field61Length);
// 	//
// 	//	//char output[512];
// 	//	//int outputLength = 0;
// 	//	//memcpy(output, "\x00\x00\x00\x00\x00\x00\x00\x00", outputLength =
// 	//(sizeof("\x00\x00\x00\x00\x00\x00\x00\x00") - 1));
// 	//	//charArray_writeAsHexadecimal(stdout, output, outputLength);
// 	//	//fprintf(stdout, "outputLength: %d\n", outputLength);
// 	//	//fprintf(stdout, "p: %d\n",
// 	// string_length("\x00\x00\x00\x00\x00\x00\x00\x00"));
// 	//
// 	//
// 	//	fprintf(stdout, "sizeof(): %d\n", (unsigned
// 	// int)sizeof("\x00\x01\x02\x03\x04\x05\x06\x07\x08\x09\x0A\x0B\x0C\x0D\x0E\x0F\x10\x11\x12\x13\x14\x15\x16\x17\x18\x19\x20\x21"));
// 	//	fprintf(stdout, "string1: %s\n",
// 	//"\x00\x01\x02\x03\x04\x05\x06\x07\x08\x09\x0A\x0B\x0C\x0D\x0E\x0F\x10\x11\x12\x13\x14\x15\x16\x17\x18\x19\x20\x21");
// 	//	fprintf(stdout, "string2: %s\n", "\x41\x42\x43\x44\x45\x46\x47\x48");
// 	//	fprintf(stdout, "string2: %s\n", "ABCDEFGH");
// 	//	fprintf(stdout, "string2: %s\n", "\NUL\SOH\STX\ETX\EOT\A\B\C\D");
// 	//
// 	//	fprintf(stdout, "string2: %s\n", "\A\B\C\D\E\F\G\H\I\J\K\L");
// 	///*
// 	//'\x00'  	NUL
// 	//'\x01'  	SOH
// 	//'\x02'  	STX
// 	//'\x03'  	ETX
// 	//'\x04'  	EOT
// 	//'\x05'  	ENQ
// 	//'\x06'  	ACK
// 	//'\x07'  	BEL
// 	//'\x08'  	BS
// 	//'\x09'  	HT
// 	//'\x0A'  	LF
// 	//'\x0B'  	VT
// 	//'\x0C'  	FF
// 	//'\x0D'  	CR
// 	//'\x0E'  	SO
// 	//'\x0F'  	SI
// 	//'\x10'  	DLE
// 	//'\x11'  	DC1
// 	//'\x12'  	DC2
// 	//'\x13'  	DC3
// 	//'\x14'  	DC4
// 	//'\x15'  	NAK
// 	//'\x16'  	SYN
// 	//'\x17'  	ETB
// 	//'\x18'  	CAN
// 	//'\x19'  	EM
// 	//'\x1A'  	SUB
// 	//'\x1B'  	ESC
// 	//'\x1C'  	FS
// 	//'\x1D'  	GS
// 	//'\x1E'  	RS
// 	//'\x1F'  	US
// 	//'\x20'  	space
// 	//'\x21'  	!
// 	//'\x22'  	"
// 	//'\x23'  	#
// 	//'\x24'  	$
// 	//'\x25'		%
// 	//'\x26'		&
// 	//'\x27'  	'
// 	//'\x28'  	(
// 	//'\x29'  	)
// 	//'\x2A'		*
// 	//'\x2B'		+
// 	//'\x2C'		,
// 	//'\x2D'		-
// 	//'\x2E'  	.
// 	//'\x2F'		/
// 	//'\x30'  	0
// 	//'\x31'  	1
// 	//'\x32'  	2
// 	//'\x33'  	3
// 	//'\x34'  	4
// 	//'\x35'  	5
// 	//'\x36'  	6
// 	//'\x37'  	7
// 	//'\x38'  	8
// 	//'\x39'  	9
// 	//'\x3A'  	:
// 	//'\x3B'		;
// 	//'\x3C'		<
// 	//'\x3D'		=
// 	//'\x3E'  	>
// 	//'\x3F'		?
// 	//'\x40'  	@
// 	//'\x41'  	A
// 	//'\x42'  	B
// 	//'\x43'  	C
// 	//'\x44'  	D
// 	//'\x45'  	E
// 	//'\x46'  	F
// 	//'\x47'  	G
// 	//'\x48'  	H
// 	//'\x49'  	I
// 	//'\x4A'  	J
// 	//'\x4B'  	K
// 	//'\x4C'  	L
// 	//'\x4D'  	M
// 	//'\x4E'  	N
// 	//'\x4F'  	O
// 	//'\x50'  	P
// 	//'\x51'  	Q
// 	//'\x52'  	R
// 	//'\x53'  	S
// 	//'\x54'  	T
// 	//'\x55'  	U
// 	//'\x56'  	V
// 	//'\x57'  	W
// 	//'\x58'  	X
// 	//'\x59'  	Y
// 	//'\x5A'  	Z
// 	//'\x5B'  	[
// 	//'\x5C'  	\
//     //'\x5D'  	]
// 	//'\x5E'		^
// 	//'\x5F'  	_
// 	//'\x60'  	`
// 	//'\x61'  	a
// 	//'\x62'  	b
// 	//'\x63'  	c
// 	//'\x64'  	d
// 	//'\x65'  	e
// 	//'\x66'  	f
// 	//'\x67'  	g
// 	//'\x68'  	h
// 	//'\x69'  	i
// 	//'\x6A'  	j
// 	//'\x6B'  	k
// 	//'\x6C'  	l
// 	//'\x6D'  	m
// 	//'\x6E'  	n
// 	//'\x6F'  	o
// 	//'\x70'  	p
// 	//'\x71'  	q
// 	//'\x72'  	r
// 	//'\x73'  	s
// 	//'\x74'  	t
// 	//'\x75'  	u
// 	//'\x76'  	v
// 	//'\x77'  	w
// 	//'\x78'  	x
// 	//'\x79'  	y
// 	//'\x7A'  	z
// 	//'\x7B'		{
// 	//'\x7C'		|
// 	//'\x7D'		}
// 	//'\x7E'  	~
// 	//'\x7F'  	DEL
// 	//
// 	//*/
// 	//
// 	//	//int userNumber = 0x99887766;
// 	//	//int_convertToCharArray(output, &outputLength, userNumber);
// 	//	//charArray_writeAsHexadecimal(stdout, output, outputLength);
// 	//
// 	//	fprintf(stdout, "national code result: %d\n",
// 	// string_isNationalCode("2020019507")); 	fprintf(stdout, "national code
// 	// result: %d\n", string_isNationalCode("2020019508"));
// 	//
// 	//	fprintf(stdout, "%ld\n", string_convertToLong("2147483646"));
// 	//	fprintf(stdout, "%ld\n", string_convertToLong("2147483647"));
// 	//	fprintf(stdout, "%ld\n", string_convertToLong("2147483648"));
// 	//	fprintf(stdout, "%ld\n", string_convertToLong("2147483649"));

// 	// long long number = 1234;
// 	// int index = 0;
// 	// char remain = 0;
// 	// char outputString[50] = {0};
// 	//
// 	// while (number != 0)
// 	// {
// 	// 	remain = number % 10;
// 	// 	*(outputString + index) = (char)(remain + '0');
// 	// 	number /= 10;
// 	// 	index++;
// 	// }
// 	// *(outputString + index) = '\0';
// 	// fprintf(stdout, "outputString: %s\n", outputString);

// 	// fprintf(stdout, "====================================\n\n\n\n");
// 	// fprintf(stdout, "Reversed number = %d", int_revereseDigits(987654));

// 	//
// 	// fprintf(stdout, "============================================\n");
// 	// fprintf(stdout, "============================================\n");

// 	//====================================================================================================================

// 	// unsigned long long v = 11111111;
// 	// unsigned char *unsignedCharArray;
// 	// int unsignedCharArrayLength = 0;
// 	// unsignedLongLong_convertToUnsignedCharArray(unsignedCharArray,
// 	// &unsignedCharArrayLength, v);
// 	// ////unsignedCharArray_writeAsHexadecimal(stdout, unsignedCharArray,
// 	// unsignedCharArrayLength);

// 	// // logf() for float values
// 	// printf("logf(%.2f) = %.2f\n", 5.6, log(5.6));

// 	// // logl() for long double values
// 	// printf("logl(%.2f) = %.2f\n", 5.3232, log(5.3232));

// 	//     // logl() for long double values
// 	// printf("logl(%d) = %.2f\n", 10, log(2.7));
// 	fprintf(stdout, "============================================\n");
// 	{
// 		typedef union {
// 			float value;
// 			uint8_t byte[sizeof(float)];
// 		} FloatByteParser;
// 		//------------------------------------------------
// 		// convert float to byte array
// 		float floatValue = 25.1F;
// 		fprintf(stdout, "floatValue: %f\n", floatValue);
// 		FloatByteParser floatByteParser1 = { .value = floatValue };
// 		for (int i = 0; i < sizeof(float); ++i) {
// 			fprintf(stdout, "byte[%d]: 0x%X\n", i, floatByteParser1.byte[i]);
// 		}
// 		//------------------------------------------------
// 		// convert byte array to float
// 		uint8_t byteArray[] = { 0xCD, 0xCC, 0xC8, 0x41 };
// 		//        byte[0]: 0xCD
// 		//        byte[1]: 0xCC
// 		//        byte[2]: 0xC8
// 		//        byte[3]: 0x41
// 		FloatByteParser floatByteParser2;
// 		for (int i = 0; i < (sizeof(byteArray) / sizeof(byteArray[0])); ++i) {
// 			floatByteParser2.byte[i] = byteArray[i];
// 		}
// 		fprintf(stdout, "floatByteParser2.value: %f\n", floatByteParser2.value);
// 	}

// //	fprintf(stdout, "============================================\n");
// 	// {
// 	//     char str[10 + 1];
// 	//     memset(str, 0, sizeof(str));
// 	//     fprintf(stdout, "enter a string: ");
// 	//     fscanf(stdin, "%[aeiou]", str);
// 	//     fprintf(stdout, "\n");
// 	//     fprintf(stdout, "str: %s\n", str);
// 	//     memset(str, 0, sizeof(str));
// 	//     fprintf(stdout, "enter a string: ");
// 	//     fscanf(stdin, "%[^aeiou]", str);
// 	//     fprintf(stdout, "\n");
// 	//     fprintf(stdout, "str: %s\n", str);

// 	// }
// //	fprintf(stdout, "============================================\n");
// 	{
// 		// int year;
// 		// int month;
// 		// int day;
// 		// fprintf(stdout, "Please enter the date as yyyy-mm-dd: \n");
// 		// fscanf(stdin, "%d%*c%d%*c%d", &year, &month, &day);
// 		// fprintf(stdout, "\n");
// 		// fprintf(stdout, "year: %d, month: %d, day: %d\n", year, month, day);
// 	}
// 	// fprintf(stdout, "============================================\n");
// 	// {
// 	//     uint8_t input = 0;
// 	//     uint8_t_setBitNumberTo1(&input, 0);
// 	//     fprintf(stdout, "input: %hhx\n", input);
// 	//     input = 0;
// 	//     uint8_t_setBitNumberTo1(&input, 7);
// 	//     fprintf(stdout, "input: %hhx\n", input);

// 	//     input = 0b11111111;
// 	//     uint8_t_setBitNumberTo0(&input, 0);
// 	//     fprintf(stdout, "input: %hhx\n", input);
// 	//     input = 0b11110111;
// 	//     uint8_t_setBitNumberTo0(&input, 2);
// 	//     fprintf(stdout, "input: %hhx\n", input);
// 	// }
// 	// fprintf(stdout, "============================================\n");
// 	// {
// 	//     typedef enum {
// 	//         WEEK_DAY_SATURDAY = 0x00000001,
// 	//         WEEK_DAY_SUNDAY = 0x00000002,
// 	//         WEEK_DAY_MONDAY = 0x00000004,
// 	//         WEEK_DAY_THUESDAY = 0x00000008,
// 	//         WEEK_DAY_WEDNEDDAY = 0x00000010,
// 	//         WEEK_DAY_THURSDAY = 0x00000020,
// 	//         WEEK_DAY_FRIDAY = 0x00000040,
// 	//     } WeekDay;
// 	//     WeekDay yourTurnDay = WEEK_DAY_MONDAY | WEEK_DAY_THURSDAY;
// 	//     if ((yourTurnDay & WEEK_DAY_MONDAY) ||
// 	//         (yourTurnDay & WEEK_DAY_THURSDAY)) {
// 	//         fprintf(stdout, "It is your turn\n");
// 	//     } else {
// 	//         fprintf(stdout, "It is not your turn\n");
// 	//     }
// 	// }
// 	// fprintf(stdout, "============================================\n");
// 	// {}
// 	// fprintf(stdout, "============================================\n");
// 	// {
// 	//     int inputArray[] = {2, 20, 5, 15, 0, 4, 9, 7};
// 	//     size_t inputArrayLength = ARRAY_LENGTH(inputArray);
// 	//     intArray_writeAsDecimal(stdout, inputArray, inputArrayLength);
// 	//     sort_bubbleByAscending(inputArray, inputArrayLength);
// 	//     intArray_writeAsDecimal(stdout, inputArray, inputArrayLength);
// 	//     sort_bubbleByDescending(inputArray, inputArrayLength);
// 	//     intArray_writeAsDecimal(stdout, inputArray, inputArrayLength);
// 	// }
// 	// fprintf(stdout, "============================================\n");
// 	// {
// 	//     int inputArray[] = {16, 20, 18, 19, 17};
// 	//     size_t inputArrayLength = ARRAY_LENGTH(inputArray);
// 	//     intArray_writeAsDecimal(stdout, inputArray, inputArrayLength);
// 	//     sort_selection(inputArray, inputArrayLength);
// 	//     intArray_writeAsDecimal(stdout, inputArray, inputArrayLength);
// 	// }
// 	// fprintf(stdout, "============================================\n");
// 	{
// 		// // merge sort
// 		// int inputArray1[] = {1, 4, 9, 16, 19};
// 		// size_t inputArray1Length = ARRAY_LENGTH(inputArray1);
// 		// int inputArray2[] = {3, 7, 8, 10, 18, 15};
// 		// size_t inputArray2Length = ARRAY_LENGTH(inputArray2);
// 		// int outputArrayMerged[50];
// 		// size_t outputArrayMergedLength;

// 		// sort_merge(outputArrayMerged, &outputArrayMergedLength, inputArray1,
// 		//            inputArray1Length, inputArray2, inputArray2Length);

// 		// fprintf(stdout, "inputArray1Length: %llu\n", inputArray1Length);
// 		// fprintf(stdout, "inputArray2Length: %llu\n", inputArray2Length);
// 		// fprintf(stdout, "inputArray1Length + inputArray2Length: %llu\n",
// 		//         inputArray1Length + inputArray2Length);
// 		// fprintf(stdout, "outputArrayMergedLength: %llu\n",
// 		//         outputArrayMergedLength);

// 		// intArray_writeAsDecimal(stdout, inputArray1, inputArray1Length);
// 		// intArray_writeAsDecimal(stdout, inputArray2, inputArray2Length);
// 		// intArray_writeAsDecimal(stdout, outputArrayMerged,
// 		//                         outputArrayMergedLength);
// 	}
// //	fprintf(stdout, "============================================\n");
// 	{
// 		// int inputArray[] = {2, 20, 5, 15, 0, 4, 9, 7};
// 		// int inputArrayLength = ARRAY_LENGTH(inputArray);
// 		// intArray_writeAsDecimal(stdout, inputArray, inputArrayLength);
// 		// sort_bubbleByAscending(inputArray, inputArrayLength);
// 		// intArray_writeAsDecimal(stdout, inputArray, inputArrayLength);
// 		// sort_bubbleByDescending(inputArray, inputArrayLength);
// 		// intArray_writeAsDecimal(stdout, inputArray, inputArrayLength);
// 	}
// //	fprintf(stdout, "============================================\n");
// 	// {
// 	//     int32_t thisArray[] = {2, 8, 95, 65, 45, 32, 25, 15};
// 	//     size_t thisArrayLength = ARRAY_LENGTH(thisArray);
// 	//     intArray_writeAsDecimal(stdout, thisArray, thisArrayLength);
// 	//     sort_insertion(thisArray, thisArrayLength);
// 	//     intArray_writeAsDecimal(stdout, thisArray, ARRAY_LENGTH(thisArray));
// 	// }
// //	fprintf(stdout, "============================================\n");
// 	{
// 		//    	unsigned short strTrimLeft(char* io_lpszText, unsigned char
// 		//    i_byChar)
// 		//    	{
// 		//    		signed short Index = 0, wLen;
// 		//
// 		//    		memset(g_szTempBuffer, 0, sizeof(g_szTempBuffer));
// 		//
// 		//    		wLen = strlen((char*) io_lpszText);
// 		//    		if (!wLen)
// 		//    			return 0;
// 		//
// 		//    		while (io_lpszText[Index] == i_byChar)
// 		//    		{
// 		//    			Index++;
// 		//    			if (Index > wLen)
// 		//    				return 0;
// 		//    		}
// 		//
// 		//    		if (Index == wLen)
// 		//    		{
// 		//    			io_lpszText[0] = NULL;
// 		//    			return Index;
// 		//    		}
// 		//
// 		//    		strcpy(g_szTempBuffer, io_lpszText + Index);
// 		//    		memset(io_lpszText, 0, wLen);
// 		//    		memcpy(io_lpszText, g_szTempBuffer, wLen - Index);
// 		//    		io_lpszText[wLen - Index] = 0;
// 		//
// 		//    		return Index;
// 		//    	}
// 		//
// 		//    	void strTrimRight(char* io_lpszText, unsigned char i_byChar)
// 		//    	{
// 		//    		signed short Index = 0, wLen;
// 		//
// 		//    		memset(g_szTempBuffer, 0, sizeof(g_szTempBuffer));
// 		//
// 		//    		wLen = strlen((char*) io_lpszText);
// 		//    		if (!wLen)
// 		//    			return;
// 		//
// 		//    		Index = wLen - 1;
// 		//    		while (io_lpszText[Index] == i_byChar)
// 		//    		{
// 		//    			Index--;
// 		//    			if (Index <= 0)
// 		//    				return;
// 		//    		}
// 		//
// 		//    		Index++;
// 		//    		strncpy(g_szTempBuffer, io_lpszText, Index);
// 		//    		g_szTempBuffer[Index] = 0;
// 		//    		memset(io_lpszText, 0, wLen);
// 		//    		strcpy(io_lpszText, g_szTempBuffer);
// 		//    	}
// 		//
// 		//    	void strTrimSpace(char* io_lpszText)
// 		//    	{
// 		//    		strTrimLeft(io_lpszText, ' ');
// 		//    		strTrimRight(io_lpszText, ' ');
// 		//    	}
// 	}
// //	fprintf(stdout, "============================================\n");
// 	{
// 		//    	char*advertisement1 = "\x81\x20\x96\x91\xE7\xFE\xF3\x93\x97";
// 		//    	char*advertisement2 = "\x82\x20\x96\x91\xE7\xFE\xF3\x93\x97";
// 		//    	char*advertisement3 = "\x83\x20\x96\x91\xE7\xFE\xF3\x93\x97";
// 		//    	char*advertisement4 = "\x84\x20\x96\x91\xE7\xFE\xF3\x93\x97";
// 		//    	char*advertisement5 = "\x80\x80\x80\x82";
// 		//    	fprintf(stdout, "%hhd\n",
// 		//    encoding_isIranSystem((int8_t*)advertisement1)); 	fprintf(stdout,
// 		//    "%hhd\n", encoding_isIranSystem((int8_t*)advertisement2));
// 		//    	fprintf(stdout, "%hhd\n",
// 		//    encoding_isIranSystem((int8_t*)advertisement3)); 	fprintf(stdout,
// 		//    "%hhd\n", encoding_isIranSystem((int8_t*)advertisement4));
// 		//    	fprintf(stdout, "%hhd\n",
// 		//    encoding_isIranSystem((int8_t*)advertisement5));
// 	}
// //	fprintf(stdout, "============================================\n");
// 	// {
// 	//     time_t now = time_epoc(NULL);
// 	//     Time time = *time_epocToTime(&now);
// 	//     // Format time, "ddd yyyy-mm-dd hh:mm:ss zzz"
// 	//     char string[80];
// 	//     strftime(string, sizeof(string), "%a %Y-%m-%d %H:%M:%S %Z", &time);
// 	//     fprintf(stdout, "%s\n", string);
// 	//     strftime(string, sizeof(string), "%A %Y-%m-%d %H:%M:%S %Z", &time);
// 	//     fprintf(stdout, "%s\n", string);
// 	//     strftime(string, sizeof(string), "%A %Y-%m-%d %H:%M:%S %Z", &time);
// 	//     fprintf(stdout, "%s\n", string);
// 	//     strftime(string, ARRAY_LENGTH(string), "Now it's %I:%M%p.", &time);
// 	//     fprintf(stdout, "%s\n", string);

// 	//     char timeFormattedString[80];
// 	//     strcpy(timeFormattedString, "%A");
// 	//     fprintf(stdout, "timeFormattedString: %s\n", timeFormattedString);

// 	//     strftime(string, ARRAY_LENGTH(string), timeFormattedString, &time);
// 	//     fprintf(stdout, "%s\n", string);
// 	// }
// //	fprintf(stdout, "============================================\n");
// 	// {
// 	//     // search item in byte array using memchr
// 	//     uint8_t byteArray[] = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
// 	//                            0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};
// 	//     size_t byteArrayLength = ARRAY_LENGTH(byteArray);

// 	//     fprintf(stdout, "byteArrayLength: %llu\n", byteArrayLength);

// 	//     uint8_t* output = memchr(byteArray, 0x33, byteArrayLength);

// 	//     size_t outputLength = 0;
// 	//     size_t difference =
// 	//         (((size_t)(output - byteArray)) / (sizeof(byteArray[0])));
// 	//     fprintf(stdout, "output: %p\n", output);
// 	//     fprintf(stdout, "byteArray: %p\n", byteArray);
// 	//     fprintf(stdout, "output - byteArray: %llu\n", output - byteArray);
// 	//     fprintf(stdout, "(size_t)output - (size_t)byteArray: %llu\n",
// 	//             (size_t)output - (size_t)byteArray);
// 	//     fprintf(stdout, "((output - byteArray) / sizeof(byteArray[0])): %llu\n",
// 	//             ((output - byteArray) / sizeof(byteArray[0])));
// 	//     outputLength = byteArrayLength - difference;
// 	//     fprintf(stdout, "outputLength: %llu\n", outputLength);

// 	//     size_t i = 0;
// 	//     for (i = 0; i < outputLength; ++i) {
// 	//         fprintf(stdout, "output[%llu]: %x\n", i, *(output + i));
// 	//     }
// 	// }
// //	fprintf(stdout, "============================================\n");
// 	// { linkedListDemo(); }
// //	fprintf(stdout, "============================================\n");
// 	// {
// 	//     char p[29 + 1];
// 	//     memset(p, 0, sizeof(p));
// 	//     memset(p, ' ', sizeof(p) - 1);
// 	//     char o[29 + 1] = {0};
// 	//     bin2hex(o, p, strlen(p));
// 	//     fprintf(stdout, "o: %s\n", o);
// 	// }
// 	//fprintf(stdout, "============================================\n");
// 	{
// 		//     regex_t regex;
// 		// int return_value;
// 		// char *pattern = "^[a-zA-Z]+[0-9]*$"; // Regex pattern to match
// 		// strings starting with alphabets followed by optional numbers. char
// 		// *test_string = "SampleString123";

// 		// // Compile the regular expression
// 		// return_value = regcomp(&regex, pattern, REG_EXTENDED);

// 		// if (return_value) {
// 		//     printf("Could not compile regex\n");
// 		//     exit(1);
// 		// }

// 		// // Execute regular expression
// 		// return_value = regexec(&regex, test_string, 0, NULL, 0);

// 		// if (!return_value) {
// 		//     printf("Pattern found.\n");
// 		// }
// 		// else if (return_value == REG_NOMATCH) {
// 		//     printf("Pattern not found.\n");
// 		// }
// 		// else {
// 		//     char error_message[100];
// 		//     regerror(return_value, &regex, error_message,
// 		//     sizeof(error_message)); printf("Regex match failed: %s\n",
// 		//     error_message);
// 		// }

// 		// // Free memory allocated to the pattern buffer by regcomp()
// 		// regfree(&regex);
// 	}

// 	fprintf(stdout, "============================================\n");
// 	DateTime d1;
// 	dateTime_dateTime(&d1, 2022, 02, 02, 02, 02, 02, 02);
// 	DateTime d2 = { 0 };
// 	dateTime_copy(&d2, &d1);
// 	uint8_t p[100 + 1] = { 0 };
// 	dateTime_toString(&d2, p, ARRAY_LENGTH(p));
// 	fprintf(stdout, "p: %s\n", p);
// 	fprintf(stdout, "============================================\n");
// 	{
// #define __generic__ void*
// #define generic_castToGenericPointer(generic, specialTypePointer) \
//     __generic__ generic = specialTypePointer;
// #define generic_castToSpecialPointer(generic, type) (type*)generic;

// #define generic_castToSpecialContent(generic, type) *((type*)generic);

// 		uint8_t byteValue1 = 56;
// 		// genericType = &byteValue1;
// 		generic_castToGenericPointer(genericType, &byteValue1);
// 		// uint8_t byteValue2 = *((uint8_t*)genericType);
// 		uint8_t byteValue2 = *generic_castToSpecialPointer(genericType, uint8_t)
// 		;
// 		fprintf(stdout, "byteValue1: %hhd\n", byteValue1);
// 		fprintf(stdout, "byteValue2: %hhd\n", byteValue2);

// 		typedef struct {
// 			void *generic;
// 			int64_t genericSize;
// 		} Object;
// #define OBJECT_Convert_objct_to_Generic(objectPointer, objectSize) \
//     (Object){.generic = objectPointer, .genericSize = objectSize};

// 		typedef struct {
// 			uint8_t name[10 + 1];
// 			int age;
// 		} Student;
// 		Student s1 = { .name = "Javad", .age = 35 };
// 		fprintf(stdout, "name: %s, age: %d\n", s1.name, s1.age);
// 		Object gt = OBJECT_Convert_objct_to_Generic(&s1, sizeof(s1))
// 		;

// 		// 50
// 	}

// 	fprintf(stdout, "============================================\n");


// 	// {
// 	//     uint8_t byteArrayFromSwitch[] = {
// 	//         0x35, 0x30, 0x32, 0x45, 0x46, 0x46, 0x39, 0x30, 0x46, 0x33, 0x45,
// 	//         0x45, 0x39, 0x37, 0x41, 0x34, 0x46, 0x38, 0x46, 0x37, 0x46, 0x45,
// 	//         0x45, 0x44, 0x46, 0x46, 0x45, 0x45, 0x39, 0x31, 0x41, 0x34, 0x39,
// 	//         0x36, 0x46, 0x46, 0x41, 0x32, 0x46, 0x35, 0x39, 0x31, 0x46, 0x38,
// 	//         0x46, 0x37, 0x41, 0x32, 0x46, 0x46, 0x36, 0x35, 0x31, 0x37, 0x65,
// 	//         0x6C, 0x65, 0x63, 0x74, 0x6F, 0x72, 0x6F, 0x6E, 0x69, 0x6B, 0x6B,
// 	//         0x61, 0x72, 0x74, 0x64, 0x61, 0x6D, 0x61, 0x76, 0x61, 0x6E, 0x64,
// 	//         0x35, 0x39, 0x30, 0x43, 0x30, 0x32, 0x31, 0x2D, 0x36, 0x36, 0x37,
// 	//         0x33, 0x37, 0x30, 0x30, 0x30, 0x36, 0x30, 0x30, 0x41, 0x31, 0x31,
// 	//         0x33, 0x33, 0x37, 0x36, 0x37, 0x34, 0x31, 0x36, 0x36, 0x32, 0x33,
// 	//         0x38, 0x46, 0x46, 0x41, 0x41, 0x41, 0x34, 0x45, 0x45, 0x39, 0x36,
// 	//         0x46, 0x46, 0x39, 0x30, 0x46, 0x33, 0x45, 0x45, 0x39, 0x37, 0x41,
// 	//         0x34, 0x46, 0x38, 0x46, 0x37, 0x46, 0x45, 0x45, 0x44, 0x46, 0x46,
// 	//         0x45, 0x45, 0x39, 0x31, 0x41, 0x34, 0x39, 0x36, 0x46, 0x46, 0x41,
// 	//         0x32, 0x46, 0x35, 0x39, 0x31, 0x46, 0x38, 0x46, 0x37, 0x41, 0x32,
// 	//         0x46, 0x46, 0x36, 0x36, 0x30, 0x41, 0x45, 0x43, 0x44, 0x20, 0x50,
// 	//         0x53, 0x50, 0x20, 0x43, 0x6F, 0x36, 0x31, 0x30, 0x38, 0x30, 0x32,
// 	//         0x31, 0x36, 0x34, 0x30, 0x31, 0x32, 0x35, 0x35, 0x30, 0x45, 0x31,
// 	//         0x35, 0x31, 0x2E, 0x32, 0x34, 0x30, 0x2E, 0x31, 0x36, 0x38, 0x2E,
// 	//         0x31, 0x39, 0x35, 0x36, 0x30, 0x35, 0x36, 0x30, 0x33, 0x33, 0x35,
// 	//         0x35, 0x37, 0x30, 0x31, 0x31, 0x36, 0x63, 0x30, 0x33, 0x30, 0x2E,
// 	//         0x30, 0x36, 0x64, 0x30, 0x33, 0x30, 0x2E, 0x30, 0x31, 0x38, 0x30,
// 	//         0x38, 0x32, 0x30, 0x32, 0x33, 0x31, 0x32, 0x32, 0x34, 0x31, 0x35,
// 	//         0x30, 0x32, 0x36, 0x30, 0x31, 0x36, 0x30, 0x39, 0x35, 0x38, 0x31,
// 	//         0x36, 0x37, 0x32, 0x30, 0x32, 0x32, 0x37, 0x37, 0x30, 0x31, 0x30,
// 	//         0x37, 0x39, 0x30, 0x39, 0x32, 0x36, 0x31, 0x31, 0x35, 0x30, 0x31,
// 	//         0x30, 0x31, 0x37, 0x35, 0x30, 0x36, 0x54, 0x65, 0x68, 0x72, 0x61,
// 	//         0x6E, 0x37, 0x36, 0x30, 0x45, 0x46, 0x46, 0x39, 0x37, 0x46, 0x41,
// 	//         0x41, 0x34, 0x39, 0x31, 0x46, 0x36, 0x46, 0x46, 0x30, 0x32, 0x30,
// 	//         0x34, 0x36, 0x30, 0x31, 0x30, 0x35, 0x31, 0x30, 0x33, 0x33, 0x36,
// 	//         0x34, 0x35, 0x32, 0x30, 0x31, 0x30, 0x35, 0x33, 0x30, 0x43, 0x46,
// 	//         0x46, 0x41, 0x34, 0x46, 0x45, 0x39, 0x31, 0x46, 0x31, 0x46, 0x46,
// 	//         0x35, 0x34, 0x30, 0x35, 0x52, 0x69, 0x61, 0x6C, 0x73, 0x37, 0x34,
// 	//         0x30, 0x32, 0x49, 0x52, 0x37, 0x38, 0x34, 0x35, 0x41, 0x30, 0x30,
// 	//         0x30, 0x30, 0x30, 0x30, 0x38, 0x30, 0x33, 0x30, 0x30, 0x30, 0x31,
// 	//         0x7C, 0x32, 0x30, 0x30, 0x30, 0x30, 0x30, 0x31, 0x23, 0x41, 0x30,
// 	//         0x30, 0x30, 0x30, 0x30, 0x30, 0x38, 0x30, 0x33, 0x30, 0x30, 0x30,
// 	//         0x32, 0x7C, 0x32, 0x30, 0x30, 0x30, 0x30, 0x30, 0x31, 0x23, 0x41,
// 	//         0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x38, 0x30, 0x33, 0x30, 0x30,
// 	//         0x30, 0x34, 0x7C, 0x32, 0x30, 0x30, 0x30, 0x30, 0x30, 0x31, 0x23,
// 	//         0x37, 0x32, 0x35, 0x30, 0x33, 0x31, 0x31, 0x30, 0x38, 0x39, 0x39,
// 	//         0x39, 0x37, 0x32, 0x30, 0x30, 0x32, 0x30, 0x30, 0x37, 0x31, 0x31,
// 	//         0x38, 0x30, 0x30, 0x30, 0x32, 0x37, 0x30, 0x30, 0x30, 0x32, 0x37,
// 	//         0x31, 0x33, 0x30, 0x31, 0x30, 0x38, 0x32, 0x39, 0x39, 0x38, 0x30,
// 	//         0x32, 0x39, 0x39, 0x38, 0x31, 0x35, 0x30, 0x32, 0x38, 0x30, 0x35,
// 	//         0x30, 0x32, 0x38, 0x31, 0x35, 0x30, 0x32, 0x38, 0x32, 0x35, 0x30,
// 	//         0x32, 0x38, 0x33, 0x35, 0x30, 0x32, 0x38, 0x34, 0x33, 0x30, 0x32,
// 	//         0x30, 0x30, 0x33, 0x34, 0x31, 0x30, 0x38, 0x00, 0x17,
// 	//     };
// 	//     fprintf(stdout, "%llu\n",ARRAY_LENGTH(byteArrayFromSwitch));
// 	//     Tlv outputTlv[100] = { 0 };
// 	//     int32_t outputTlvLength = 0;
// 	//     int32_t tlvs = tlv_parseUnsingedCharArrayAsTlvs(outputTlv,
// 	//     &outputTlvLength, byteArrayFromSwitch,
// 	//     ARRAY_LENGTH(byteArrayFromSwitch)); for (int32_t i = 0; i < tlvs;
// 	//     i++) {
// 	//         fprintf(stdout, "====================================i:
// 	//         %d===========================================\n",i);
// 	//         //tlv_writeAsHexaDecimal2(stdout, &outputTlv[i]);
// 	//         int8_t hexString[1024+1]={0};
// 	//         tlv_convertToHexString(&outputTlv[i],hexString);
// 	//         fprintf(stdout, "tlvString[%d]: %s\n",i,hexString);
// 	//         fprintf(stdout, "====================================i:
// 	//         %d===========================================\n",i);
// 	//     }

// 	// }
// 	{
// 		uint8_t byte6 = 0b00010011;
// 		fprintf(stdout, "%02X\n", byte6);  // 1101
// 		unsignedChar_setBitValueTo0(&byte6, 4);
// 		fprintf(stdout, "%02X\n", byte6);  // 0011
// 	}

// 	fprintf(stdout, "============================================\n");
// 	{
// 		// test for emv
// 		uint8_t _TVR[5] = { 0 };
// 		////unsignedCharArray_writeAsHexadecimal(stdout, _TVR, ARRAY_LENGTH(_TVR));
// 		bitwise_uint8Array_setBit(_TVR, ARRAY_LENGTH(_TVR), 7, true);
// 		////unsignedCharArray_writeAsHexadecimal(stdout, _TVR, ARRAY_LENGTH(_TVR));
// 	}
// 	// A0			83			09 C0 00 10100000
// 	// 10000011	00001001	11000000	00000000

// 	// read https://manderc.com/concepts/endianness/index_eng.php
// 	// from two paragraph before title "Conversion between Little and Big"
// 	fprintf(stdout, "============================================\n");

// 	fprintf(stdout, "=====================================================\n");

// 	fprintf(stdout, "============================================\n");

// 	//     fprintf(stdout, "============================================\n");
// 	//     // {
// 	//     //     char out1[50] = {0};
// 	//     //     char out2[50] = {0};
// 	//     //     iSplitStr("Hello I am Javad", strlen("Hello I am "), out1, out2);
// 	//     //     fprintf(stdout, "out1: %s\n", out1);
// 	//     //     fprintf(stdout, "out2: %s\n", out2);
// 	//     //
// 	//     //     char inputStr[] = "Hello, World!";
// 	//     //     char str1[50], str2[50];
// 	//     //
// 	//     //     // Split the input string into two parts
// 	//     //     if (iSplitStr(inputStr, 5, str1, str2) == 0) {
// 	//     //         printf("inputStr: %s\n", inputStr);
// 	//     //         printf("First part: %s\n", str1);
// 	//     //         printf("Second part: %s\n", str2);
// 	//     //     } else {
// 	//     //         printf("Error occurred while splitting the string.\n");
// 	//     //     }
// 	//     // }
// 	//     fprintf(stdout, "============================================\n");
// 	//     // {
// 	//     //     /*
// 	//     //     When you set the first bit of a byte, it usually refers to setting
// 	//     //     the Most Significant Bit (MSB) to 1. In the context of a byte, which
// 	//     //     consists of 8 bits numbered from 0 to 7 (from right to left), the
// 	//     //     first bit is the MSB at position 7. Setting this bit to 1 would mean
// 	//     //     changing the leftmost bit in the byte.
// 	//     //     */
// 	//     //     unsigned char byte = 0b00000000;  // Initializing a byte with all
// 	//     //     bits set to 0 unsigned char mask = 0b10000000;  // Creating a mask
// 	//     //     with the first bit set to 1 (MSB)
// 	//     //
// 	//     //     byte = byte | mask;  // Using bitwise OR to set the first bit to 1
// 	//     //
// 	//     //     printf("The byte after setting the first bit to 1: %d", byte);
// 	//     //     printf("The byte after setting the first bit to 1: %02X", byte);
// 	//     // }
// 	//     fprintf(stdout, "============================================\n");
// 	//     {
// 	//         iso8583Message_packTransactionToUint8Array_test();
// 	//         iso8583Message_unpackUint8ArrayToTransaction_test();
// 	//         iso8583Message_packTransactionToUint8Array_and_unpackUint8ArrayToTransaction_test();
// 	//     }
// 	//     fprintf(stdout, "============================================\n");
// 	//     {
// 	//         CommandApdu commandApdu;
// 	//         uint8_t data[] = {
// 	//             0x00,
// 	//             0x01,
// 	//             0x02,
// 	//             0x03,
// 	//             0x04,
// 	//             0x05,
// 	//             0x06,
// 	//             0x07,
// 	//             0x08,
// 	//             0x09,
// 	//             0x0A,
// 	//             0x0B,
// 	//             0x0C,
// 	//             0x0D,
// 	//             0x0E,
// 	//             0x0F,
// 	//             0x00,
// 	//             0x01,
// 	//             0x02,
// 	//             0x03,
// 	//             0x04,
// 	//             0x05,
// 	//             0x06,
// 	//             0x07,
// 	//             0x08,
// 	//             0x09,
// 	//             0x0A,
// 	//             0x0B,
// 	//             0x0C,
// 	//             0x0D,
// 	//             0x0E,
// 	//             0x0F,
// 	//             0x00,
// 	//             0x01,
// 	//             0x02,
// 	//             0x03,
// 	//             0x04,
// 	//             0x05,
// 	//             0x06,
// 	//             0x07,
// 	//             0x08,
// 	//             0x09,
// 	//             0x0A,
// 	//             0x0B,
// 	//             0x0C,
// 	//             0x0D,
// 	//             0x0E,
// 	//             0x0F,
// 	//             0x00,
// 	//             0x01,
// 	//             0x02,
// 	//             0x03,
// 	//             0x04,
// 	//             0x05,
// 	//             0x06,
// 	//             0x07,
// 	//             0x08,
// 	//             0x09,
// 	//             0x0A,
// 	//             0x0B,
// 	//             0x0C,
// 	//             0x0D,
// 	//             0x0E,
// 	//             0x0F,
// 	//             0x00,
// 	//             0x01,
// 	//             0x02,
// 	//             0x03,
// 	//             0x04,
// 	//             0x05,
// 	//             0x06,
// 	//             0x07,
// 	//             0x08,
// 	//             0x09,
// 	//             0x0A,
// 	//             0x0B,
// 	//             0x0C,
// 	//             0x0D,
// 	//             0x0E,
// 	//             0x0F,
// 	//             0x00,
// 	//             0x01,
// 	//             0x02,
// 	//             0x03,
// 	//             0x04,
// 	//             0x05,
// 	//             0x06,
// 	//             0x07,
// 	//             0x08,
// 	//             0x09,
// 	//             0x0A,
// 	//             0x0B,
// 	//             0x0C,
// 	//             0x0D,
// 	//             0x0E,
// 	//             0x0F,
// 	//             0x00,
// 	//             0x01,
// 	//             0x02,
// 	//             0x03,
// 	//             0x04,
// 	//             0x05,
// 	//             0x06,
// 	//             0x07,
// 	//             0x08,
// 	//             0x09,
// 	//             0x0A,
// 	//             0x0B,
// 	//             0x0C,
// 	//             0x0D,
// 	//             0x0E,
// 	//             0x0F,
// 	//             0x00,
// 	//             0x01,
// 	//             0x02,
// 	//             0x03,
// 	//             0x04,
// 	//             0x05,
// 	//             0x06,
// 	//             0x07,
// 	//             0x08,
// 	//             0x09,
// 	//             0x0A,
// 	//             0x0B,
// 	//             0x0C,
// 	//             0x0D,
// 	//             0x0E,
// 	//             0x0F,
// 	//             0x00,
// 	//             0x01,
// 	//             0x02,
// 	//             0x03,
// 	//             0x04,
// 	//             0x05,
// 	//             0x06,
// 	//             0x07,
// 	//             0x08,
// 	//             0x09,
// 	//             0x0A,
// 	//             0x0B,
// 	//             0x0C,
// 	//             0x0D,
// 	//             0x0E,
// 	//             0x0F,
// 	//             0x00,
// 	//             0x01,
// 	//             0x02,
// 	//             0x03,
// 	//             0x04,
// 	//             0x05,
// 	//             0x06,
// 	//             0x07,
// 	//             0x08,
// 	//             0x09,
// 	//             0x0A,
// 	//             0x0B,
// 	//             0x0C,
// 	//             0x0D,
// 	//             0x0E,
// 	//             0x0F,
// 	//             0x00,
// 	//             0x01,
// 	//             0x02,
// 	//             0x03,
// 	//             0x04,
// 	//             0x05,
// 	//             0x06,
// 	//             0x07,
// 	//             0x08,
// 	//             0x09,
// 	//             0x0A,
// 	//             0x0B,
// 	//             0x0C,
// 	//             0x0D,
// 	//             0x0E,
// 	//             0x0F,
// 	//             0x00,
// 	//             0x01,
// 	//             0x02,
// 	//             0x03,
// 	//             0x04,
// 	//             0x05,
// 	//             0x06,
// 	//             0x07,
// 	//             0x08,
// 	//             0x09,
// 	//             0x0A,
// 	//             0x0B,
// 	//             0x0C,
// 	//             0x0D,
// 	//             0x0E,
// 	//             0x0F,
// 	//             0x00,
// 	//             0x01,
// 	//             0x02,
// 	//             0x03,
// 	//             0x04,
// 	//             0x05,
// 	//             0x06,
// 	//             0x07,
// 	//             0x08,
// 	//             0x09,
// 	//             0x0A,
// 	//             0x0B,
// 	//             0x0C,
// 	//             0x0D,
// 	//             0x0E,
// 	//             0x0F,
// 	//             0x00,
// 	//             0x01,
// 	//             0x02,
// 	//             0x03,
// 	//             0x04,
// 	//             0x05,
// 	//             0x06,
// 	//             0x07,
// 	//             0x08,
// 	//             0x09,
// 	//             0x0A,
// 	//             0x0B,
// 	//             0x0C,
// 	//             0x0D,
// 	//             0x0E,
// 	//             0x0F,
// 	//             0x00,
// 	//             0x01,
// 	//             0x02,
// 	//             0x03,
// 	//             0x04,
// 	//             0x05,
// 	//             0x06,
// 	//             0x07,
// 	//             0x08,
// 	//             0x09,
// 	//             0x0A,
// 	//             0x0B,
// 	//             0x0C,
// 	//             0x0D,
// 	//             0x0E,
// 	//             0x0F,
// 	//             0x00,
// 	//             0x01,
// 	//             0x02,
// 	//             0x03,
// 	//             0x04,
// 	//             0x05,
// 	//             0x06,
// 	//             0x07,
// 	//             0x08,
// 	//             0x09,
// 	//             0x0A,
// 	//             0x0B,
// 	//             0x0C,
// 	//             0x0D,
// 	//             0x0E,
// 	//             0x0F,
// 	//             0x00,
// 	//             0x01,
// 	//             0x02,
// 	//             0x03,
// 	//             0x04,
// 	//             0x05,
// 	//             0x06,
// 	//             0x07,
// 	//             0x08,
// 	//             0x09,
// 	//             0x0A,
// 	//             0x0B,
// 	//             0x0C,
// 	//             0x0D,
// 	//             0x0E,
// 	//             0x0F,
// 	//             0x00,
// 	//             0x01,
// 	//             0x02,
// 	//             0x03,
// 	//             0x04,
// 	//             0x05,
// 	//             0x06,
// 	//             0x07,
// 	//             0x08,
// 	//             0x09,
// 	//             0x0A,
// 	//             0x0B,
// 	//             0x0C,
// 	//             0x0D,
// 	//             0x0E,
// 	//             0x0F,
// 	//             0x00,
// 	//             0x01,
// 	//             0x02,
// 	//             0x03,
// 	//             0x04,
// 	//             0x05,
// 	//             0x06,
// 	//             0x07,
// 	//             0x08,
// 	//             0x09,
// 	//             0x0A,
// 	//             0x0B,
// 	//             0x0C,
// 	//             0x0D,
// 	//             0x0E,
// 	//             0x0F,
// 	//             0x00,
// 	//             0x01,
// 	//             0x02,
// 	//             0x03,
// 	//             0x04,
// 	//             0x05,
// 	//             0x06,
// 	//             0x07,
// 	//             0x08,
// 	//             0x09,
// 	//             0x0A,
// 	//             0x0B,
// 	//             0x0C,
// 	//             0x0D,
// 	//             0x0E,
// 	//             0x0F,
// 	//         };
// 	//         commandApdu_createCase4(&commandApdu, 0xAA, 0xBB, 0xC, 0xDD,
// 	//                                 (uint16_t)ARRAY_LENGTH(data), data, 0xFFEE);
// 	//         commandApdu_debug(DEBUG_LEVEL_ON_COMMAND_APDU_VALUE, __FILE__,
// 	//                           __FUNCTION__, __LINE__, NULL, &commandApdu);
// 	//     }
// 	//     fprintf(stdout, "============================================\n");
// 	//     {
// 	//         uint8_t responseApduByteArray[] = {
// 	//             0x40, 0x01,  // length
// 	//             // start of data
// 	//             0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A,
// 	//             0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05,
// 	//             0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x00,
// 	//             0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B,
// 	//             0x0C, 0x0D, 0x0E, 0x0F, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06,
// 	//             0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x00, 0x01,
// 	//             0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C,
// 	//             0x0D, 0x0E, 0x0F, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
// 	//             0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x00, 0x01, 0x02,
// 	//             0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D,
// 	//             0x0E, 0x0F, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
// 	//             0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x00, 0x01, 0x02, 0x03,
// 	//             0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E,
// 	//             0x0F, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09,
// 	//             0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x00, 0x01, 0x02, 0x03, 0x04,
// 	//             0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
// 	//             0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A,
// 	//             0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05,
// 	//             0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x00,
// 	//             0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B,
// 	//             0x0C, 0x0D, 0x0E, 0x0F, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06,
// 	//             0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x00, 0x01,
// 	//             0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C,
// 	//             0x0D, 0x0E, 0x0F, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
// 	//             0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x00, 0x01, 0x02,
// 	//             0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D,
// 	//             0x0E, 0x0F, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
// 	//             0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x00, 0x01, 0x02, 0x03,
// 	//             0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
// 	//             // end of data
// 	//             0x90, 0x00};
// 	//
// 	//         // ((uint8_t*)&thisIso8583Message->__byte__array__length__)[1] = inputRecievingBuffer[0];
// 	//         // ((uint8_t*)&thisIso8583Message->__byte__array__length__)[0] = inputRecievingBuffer[1];
// 	//         uint8_t b[] = {0x00, 0x90};
// 	//         uint16_t v = (b[1] << 8) | b[0];
// 	//         fprintf(stdout, " v: %04hx\n", v);
// 	//
// 	//         if (responseApduByteArray[0] >> 7) {
// 	//             uint8_t lengthBytes = responseApduByteArray[0] & 0x7F;
// 	//             // The response data length is encoded in subsequent 'lengthBytes' bytes
// 	//             // You'll need to parse these bytes to determine the actual response data length
// 	//             fprintf(stdout, "more than one byte\n");
// 	//         } else {
// 	//             // The response data length is indicated by the value of the first byte
// 	//             uint8_t length = responseApduByteArray[0];
// 	//             fprintf(stdout, "one byte\n");
// 	//         }
// 	//
// 	//         // Example response APDU
// 	//         uint8_t responseApdu[5] = {0x81, 0x0A, 0x11, 0x22, 0x33};  // Two-byte length, response data length is 10
// 	//
// 	//         if (responseApdu[0] >> 7) {
// 	//             // The most significant bit is set, indicating two-byte length
// 	//             uint8_t lengthBytes = responseApdu[0] & 0x7F;
// 	//             uint16_t length = 0;
// 	//             for (int i = 0; i < lengthBytes; i++) {
// 	//                 length = (length << 8) | responseApdu[i + 1];
// 	//             }
// 	//         } else {
// 	//             // The most significant bit is not set, indicating one-byte length
// 	//             //
// 	//             // The response data length is indicated by the value of the first byte
// 	//             uint8_t length = responseApdu[0];
// 	//         }
// 	//     }
// 	//
// 	//     fprintf(stdout, "============================================\n");
// 	//     {
// 	//         // Example response APDU with two-byte length
// 	//         uint8_t responseApdu1[6] = {0x82, 0x02, 0x01, 0x02, 0x03, 0x04};  // Response data length is 258
// 	//         uint16_t length;
// 	//         if (responseApdu1[0] >> 7) {
// 	//             // The most significant bit is set, indicating two-byte length
// 	//             uint8_t numberOfBytesForCalculatingLength = responseApdu1[0] & 0x7F;
// 	//             length = 0;
// 	//             for (int i = 0; i < numberOfBytesForCalculatingLength; i++) {
// 	//                 length = (length << 8) | responseApdu1[i + 1];
// 	//             }
// 	//             printf("1. Response data length for responseApdu2: %d, numberOfBytesForCalculatingLength: %d\n", length, numberOfBytesForCalculatingLength);
// 	//         } else {
// 	//             // The most significant bit is not set, indicating one-byte length
// 	//             length = responseApdu1[0];
// 	//             printf("2. Response data length for responseApdu1: %d\n", length);
// 	//         }
// 	//     }
// 	//     // {
// 	//     //     // Example response APDU with three-byte length
// 	//     //     uint8_t inputResponseApduByteArray[7] = {0x83, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06};  // Response data length is 66052
// 	//     //     size_t inputResponseApduByteArrayLength = ARRAY_LENGTH(inputResponseApduByteArray);
// 	//     //
// 	//     //     //============================================================================================
// 	//     //
// 	//     //     ResponseApdu* thisResponseApdu;
// 	//     //     size_t remainOfInputResponseApduByteArrayLength = inputResponseApduByteArrayLength;
// 	//     //     size_t positionOfStartOfData = 0;
// 	//     //     uint16_t length = 0;
// 	//     //     if (inputResponseApduByteArray[0] >> 7) {
// 	//     //         // The most significant bit is set, indicating two-byte length
// 	//     //         uint8_t numberOfBytesForCalculatingLength = inputResponseApduByteArray[0] & 0x7F;
// 	//     //         // The response data length is encoded in subsequent 'lengthBytes' bytes
// 	//     //         // You'll need to parse these bytes to determine the actual response data length
// 	//     //         size_t i;
// 	//
// 	//     //         for (i = 0; i < numberOfBytesForCalculatingLength; i++) {
// 	//     //             length = (length << 8) | inputResponseApduByteArray[i + 1];
// 	//     //         }
// 	//     //         //=============================================
// 	//     //         //=============================================
// 	//     //         positionOfStartOfData = (1 + numberOfBytesForCalculatingLength);
// 	//     //         //=============================================
// 	//     //         remainOfInputResponseApduByteArrayLength -= (1 + numberOfBytesForCalculatingLength);
// 	//     //         //=============================================
// 	//     //     } else {
// 	//     //         // The most significant bit is not set, indicating one-byte length
// 	//     //         //
// 	//     //         // The response data length is indicated by the value of the first byte
// 	//     //         length = inputResponseApduByteArray[0];
// 	//     //         //=============================================
// 	//     //
// 	//     //         //=============================================
// 	//     //         positionOfStartOfData = 1;
// 	//     //         //=============================================
// 	//     //         remainOfInputResponseApduByteArrayLength -= 1;
// 	//     //         //=============================================
// 	//     //     }
// 	//     //     if ((length > 0) && (inputResponseApduByteArray - remainOfInputResponseApduByteArrayLength - 2 > 0)) {
// 	//     //         memset(thisResponseApdu->DataOut, 0, sizeof(thisResponseApdu->DataOut));
// 	//     //         memmove(thisResponseApdu->DataOut, inputResponseApduByteArray + positionOfStartOfData, inputResponseApduByteArrayLength - remainOfInputResponseApduByteArrayLength - 2 /*2 for sw1 and sw2*/);
// 	//     //     } else {
// 	//     //         thisResponseApdu->LenOut = 0;
// 	//     //     }
// 	//     //     thisResponseApdu->LenOut = length;
// 	//     //     thisResponseApdu->SWA = inputResponseApduByteArray[inputResponseApduByteArrayLength - 2];
// 	//     //     thisResponseApdu->SWA = inputResponseApduByteArray[inputResponseApduByteArrayLength - 1];
// 	//     //
// 	//     //     // ResponseApdu r;
// 	//     //     // responseApdu_convertUint8ArrayToReponseApdu(&r, responseApdu2, 7);
// 	//     //     // responseApdu_debug(true, __FILE__, __FUNCTION__, __LINE__, NULL, &r);
// 	//     //}
// 	//     fprintf(stdout, "============================================\n");
// 	//     {
// 	//         /*
// 	//         wrrite purchase and balance and bill and charge
// 	//
// 	//         userInterface_doTransaction
// 	//
// 	//     ID_MENU_BALANCE,
// 	//     ID_MENU_BILL,
// 	//     ID_MENU_CHARGE_PIN,
// 	//     ID_MENU_CHARGE_TOPUP,
// 	//
// 	//
// 	//         write aommand apdu and response apdu
// 	//
// 	//
// 	// 013760012901290810203805800AC1000499000000000318463712240021012929343032
// 	// 3037383333313931363030323230393834313732333030313630313130303030303502223
// 	// 435343644394638304433443235424638463037463243433046373532454339333743412
// 	// C4B43563A203146433145393935304534323931433638464434433731313338423132313
// 	// 0383436343637393436373037334130413038314442383138433031314342304238393545
// 	// 332C4B43563A204139393646393239463145333332393034314245453535463231373532
// 	// 3331303437343630453435454132373130394546353742324533423045394633334130453
// 	// 834442C4B43563A203030344445353033463535443144313834373531423232453631303
// 	// 83332334500173134393936304E35303030374135323731
// 	//
// 	//
// 	// 0137
// 	// 6001290129
// 	// 0810
// 	// 203805800AC10004
// 	// 990000
// 	// 000003
// 	// 184637
// 	// 1224
// 	// 0021
// 	// 0129
// 	// 29
// 	// 343032303738333331393136
// 	// 30303232303938343137323330303136303131303030303035
// 	// 0222
// 	// 3435343644394638304433443235424638463037463243433046373532454339333743412C4B43563A2031464331453939353045343239314336384644344337313133384231323130383436343637393436373037334130413038314442383138433031314342304238393545332C4B43563A2041393936463932394631453333323930343142454535354632313735323331303437343630453435454132373130394546353742324533423045394633334130453834442C4B43563A203030344445353033463535443144313834373531423232453631303833323345
// 	// 00173134393936304E35303030374135323731
// 	//
// 	// MTI	: 0810
// 	// Field 3	: 990000
// 	// Field 11	: 3
// 	// Field 12	: 184637
// 	// Field 13	: 1224
// 	// Field 22	: 021
// 	// Field 24	: 129
// 	// Field 25	: 29
// 	// Field 37	: 402078331916
// 	// Field 39	: 00
// 	// Field 41	: 22098417
// 	// Field 42	: 230016011000005
// 	// Field 48	: 4546D9F80D3D25BF8F07F2CC0F752EC937CA,KCV:
// 	// 1FC1E9950E4291C68FD4C71138B12108464679467073A0A081DB818C011CB0B895E3,KCV:
// 	// A996F929F1E3329041BEE55F2175231047460E45EA27109EF57B2E3B0E9F33A0E84D,KCV:
// 	// 004DE503F55D1D184751B22E6108323E Field 62	: 149960N50007A5271
// 	//
// 	//
// 	// terminal mac key
// 	// terminal pin key
// 	// terminal data key
// 	//
// 	// 45
// 	// 46
// 	// D9F80D3D25BF8F07F2CC0F752EC937CA,KCV: 1FC1E9950E4291C68FD4C71138B12108
// 	// 46
// 	// 46
// 	// 79467073A0A081DB818C011CB0B895E3,KCV: A996F929F1E3329041BEE55F21752310
// 	// 47
// 	// 46
// 	// 0E45EA27109EF57B2E3B0E9F33A0E84D,KCV: 004DE503F55D1D184751B22E6108323E
// 	//
// 	//
// 	// <tag id='45' value='D9F80D3D25BF8F07F2CC0F752EC937CA,KCV:
// 	// 1FC1E9950E4291C68FD4C71138B12108' /> <tag id='46'
// 	// value='79467073A0A081DB818C011CB0B895E3,KCV: A996F929F1E3329041BEE55F21752310'
// 	// /> <tag id='47' value='0E45EA27109EF57B2E3B0E9F33A0E84D,KCV:
// 	// 004DE503F55D1D184751B22E6108323E ' />
// 	//
// 	//
// 	//
// 	//
// 	//
// 	// 4546D9F80D3D25BF8F07F2CC0F752EC937CA,KCV:
// 	// 1FC1E9950E4291C68FD4C71138B12108464679467073A0A081DB818C011CB0B895E3,KCV:
// 	// A996F929F1E3329041BEE55F2175231047460E45EA27109EF57B2E3B0E9F33A0E84D,KCV:
// 	// 004DE503F55D1D184751B22E6108323E 4546D9F80D3D25BF8F07F2CC0F752EC937CA,KCV:
// 	// 1FC1E9950E4291C68FD4C71138B12108464679467073A0A081DB818C011CB0B895E3,KCV:
// 	// A996F929F1E3329041BEE55F2175231047460E45EA27109EF57B2E3B0E9F33A0E84D,KCV:
// 	// 004DE503F55D1D184751B22E6108323E
// 	//
// 	//
// 	//         */
// 	//     }
// 	//     fprintf(stdout, "============================================\n");
// 	//     fprintf(stdout, "============================================\n");
// 	//     // {
// 	//     //     uint8_t* inputHexStringTag[] = {"45", "46", "47"};
// 	//     //     uint8_t* hexString = "3435343644394638304433443235424638463037463243433046373532454339333743412C4B43563A2031464331453939353045343239314336384644344337313133384231323130383436343637393436373037334130413038314442383138433031314342304238393545332C4B43563A2041393936463932394631453333323930343142454535354632313735323331303437343630453435454132373130394546353742324533423045394633334130453834442C4B43563A20303034444535303346353544314431383437353142323245363130383332334500173134393936304E35303030374135323731";
// 	//     //     EcdTlv thisEcdTlvArray[3] = {0};
// 	//     //     size_t thisEcdTlvArrayTotalCapacity = ARRAY_LENGTH(thisEcdTlvArray);
// 	//     //     //================================================================================================================================
// 	//     //     size_t thisEcdTlvArrayLength = simpleTlvArray_parseHexStringOfSimpleTlvByTagHexStringArray(thisEcdTlvArray, ARRAY_LENGTH(thisEcdTlvArray), hexString, inputHexStringTag, ARRAY_LENGTH(inputHexStringTag));
// 	//     //     //================================================================================================================================
// 	//     //     uint8_t terminalMacKey[32 + 1] = {0};
// 	//     //     //================================================================================================================================
// 	//     //     uint8_t terminalPinKey[32 + 1] = {0};
// 	//     //     //================================================================================================================================
// 	//     //     uint8_t terminalDataKey[32 + 1] = {0};
// 	//     //     //================================================================================================================================
// 	//     //     int64_t foundIndex;
// 	//     //     for (size_t i = 0; i < thisEcdTlvArrayLength; i++) {
// 	//     //         if ((foundIndex = simpleTlvArray_findEcdTlvByTagHexString(thisEcdTlvArray, thisEcdTlvArrayLength, inputHexStringTag[i])) >= 0) {
// 	//     //             uint8_t value[SIMPLE_TLV_MAXIMUM_LENGTH_OF_VALUE + 1];
// 	//     //             simpleTlv_getValue(&thisEcdTlvArray[foundIndex], value, ARRAY_LENGTH(value));
// 	//     //             // debug_sendToFileStream(true, __FILE__, __FUNCTION__, __LINE__, NULL, "value: %s\n", value);
// 	//     //             if (strcmp(inputHexStringTag[i], "45") == 0) {
// 	//     //                 strncpy(terminalMacKey, value, sizeof(terminalMacKey) - 1);
// 	//     //                 debug_sendToFileStream(true, __FILE__, __FUNCTION__, __LINE__, NULL, "terminalMacKey: %s\n", terminalMacKey);
// 	//     //             }
// 	//     //             if (strcmp(inputHexStringTag[i], "46") == 0) {
// 	//     //                 strncpy(terminalPinKey, value, sizeof(terminalPinKey) - 1);
// 	//     //                 debug_sendToFileStream(true, __FILE__, __FUNCTION__, __LINE__, NULL, "terminalPinKey: %s\n", terminalPinKey);
// 	//     //             }
// 	//     //             if (strcmp(inputHexStringTag[i], "47") == 0) {
// 	//     //                 strncpy(terminalDataKey, value, sizeof(terminalDataKey) - 1);
// 	//     //                 debug_sendToFileStream(true, __FILE__, __FUNCTION__, __LINE__, NULL, "terminalDataKey: %s\n", terminalDataKey);
// 	//     //             }
// 	//     //         }
// 	//     //     }
// 	//     // }
// 	//     fprintf(stdout, "============================================\n");
// 	//
// 	//     // length: 61
// 	//     // data: 6F39840E325041592E5359532E4444463031A527BF0C2461224F07A0000008030001500544656269748701019F2A048A0682619F0A0503640201019000
// 	//     // for TP50
// 	//     {
// 	//         uint8_t responseApduByteArray[] = {
// 	//             0x6F, 0x39, 0x84, 0x0E, 0x32, 0x50, 0x41, 0x59, 0x2E, 0x53,
// 	//             0x59, 0x53, 0x2E, 0x44, 0x44, 0x46, 0x30, 0x31, 0xA5, 0x27,
// 	//             0xBF, 0x0C, 0x24, 0x61, 0x22, 0x4F, 0x07, 0xA0, 0x00, 0x00,
// 	//             0x08, 0x03, 0x00, 0x01, 0x50, 0x05, 0x44, 0x65, 0x62, 0x69,
// 	//             0x74, 0x87, 0x01, 0x01, 0x9F, 0x2A, 0x04, 0x8A, 0x06, 0x82,
// 	//             0x61, 0x9F, 0x0A, 0x05, 0x03, 0x64, 0x02, 0x01, 0x01, 0x90,
// 	//             0x00};
// 	//         uint16_t responseApduByteArrayLength = ARRAY_LENGTH(responseApduByteArray);
// 	//         ResponseApdu responseApdu;
// 	//         {
// 	//             responseApdu.LenOut = responseApduByteArrayLength - sizeof(responseApdu.SWA) - sizeof(responseApdu.SWB);
// 	//             memmove(&responseApdu.DataOut, responseApduByteArray, responseApdu.LenOut);
// 	//             responseApdu.SWA = responseApduByteArray[(responseApduByteArrayLength - 1) - sizeof(responseApdu.SWA)];
// 	//             responseApdu.SWB = responseApduByteArray[(responseApduByteArrayLength - 1)];
// 	//             debug_uint8Array_sendToFileStream(true, __FILE__, __FUNCTION__, __LINE__, "responseApdu.DataOut: ", responseApdu.DataOut, responseApdu.LenOut, NULL);
// 	//             debug_sendToFileStream(true, __FILE__, __FUNCTION__, __LINE__, NULL, "responseApdu.SWA: %02hhX, responseApdu.SWB: %02hhX", responseApdu.SWA, responseApdu.SWB);
// 	//         }
// 	//     }
// 	//
// 	//     //             responseApdu->LenOut = responseApduByteArrayLength - sizeof(responseApdu->SWA) - sizeof(responseApdu->SWB);
// 	//     //             memmove(&responseApdu->DataOut, responseApduByteArray, responseApdu->LenOut);
// 	//     //             responseApdu->SWA = responseApduByteArray[(responseApduByteArrayLength - 1) - sizeof(responseApdu->SWA)];
// 	//     //             responseApdu->SWB = responseApduByteArray[(responseApduByteArrayLength - 1)];
// 	//     //             debug_uint8Array_sendToCoolWatcher(DEBUG_LEVEL_ON_PICC_READER_VALUE, "responseApdu->DataOut: ", responseApdu->DataOut, responseApdu->LenOut);
// 	//     //             debug_sendToCoolWatcher(DEBUG_LEVEL_ON_PICC_READER_VALUE,"responseApdu->SWA: %02hhX, responseApdu->SWB: %02hhX", responseApdu->SWA, responseApdu->SWB);
// 	//     // //===================================================================================================================================
// 	//     // #define commandApdu_debug(booleanValue, titleString, thisCommandApdu)                                                               \
// // //     {                                                                                                                               \
// // //         if (booleanValue) {                                                                                                         \
// // //             debug_sendToCoolWatcher(booleanValue, "%s %s", titleString, "host------------------->Smart Card");                      \
// // //             uint8_t byteArray[2 * COMMAND_APDU_MAXIMUM_LENGTH_OF_DATA] = {0};                                                       \
// // //             size_t byteArrayLength = commandApdu_toUint8Array((CommandApdu*)thisCommandApdu, byteArray, ARRAY_LENGTH(byteArray));   \
// // //             debug_sendToCoolWatcher(booleanValue, "%s byteArrayLength: %u", titleString, byteArrayLength );                       \
// // //             debug_uint8Array_sendToCoolWatcher(booleanValue, titleString, byteArray, byteArrayLength);                              \
// // //             debug_sendToCoolWatcher(booleanValue, "%s %s", titleString, "host------------------->Smart Card");                      \
// // //         }                                                                                                                           \
// // //     }
// 	//     // //====================================================================================================================================
// 	//     fprintf(stdout, "============================================\n");
// 	//     {
// 	//         uint8_t encryptedPin[32+1]={0};
// 	//         des_Encrypte(encryptedPin,"1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C");
// 	//         debug_sendToFileStream(true, __FILE__,__FUNCTION__, __LINE__, NULL, "encryptedPin: %s",encryptedPin);
// 	//     }
// 	fprintf(stdout, "============================================\n");
// 	// {
// 	//     uint8_t track2[40] = {0};
// 	//     strcpy(track2, "5859831180581323=04125010000073210");
// 	//     uint8_t encryptedPin1[16 + 1] = {0};
// 	//     strcpy(encryptedPin1, "3424");
// 	//     uint8_t* keyHexString = "02107A04C8468083";  //"0123456789ABCDEFFEDCBA9876543210";  //"02107A04C846808302107A04C8468083";//"02107A04C8468083";  //"1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c";  //"02107A04C8468083";
// 	//     debug_sendToFileStream(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __FUNCTION__, __LINE__, NULL, "encryptedPin1: %s\n", encryptedPin1);
// 	//     security_getPinBlock(encryptedPin1, sizeof(encryptedPin1), track2, sizeof(track2), '=', keyHexString);
// 	//     debug_sendToFileStream(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __FUNCTION__, __LINE__, NULL, "encryptedPin1: %s\n", encryptedPin1);
// 	//     fprintf(stdout, "============================================\n");

// 	//     // uint8_t pin[4 + 1] = {0};
// 	//     // strcpy(pin, "0256");
// 	//     // uint8_t pinBlock[8] = {0};
// 	//     // debug_sendToFileStream(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __FUNCTION__, __LINE__, NULL, "pin: %s\n", pin);
// 	//     // bool r = security_pinBlock_calculate(pinBlock, ARRAY_LENGTH(pinBlock), pin, track2, ARRAY_LENGTH(track2), 'F', '=', keyHexString);
// 	//     // debug_sendToFileStream(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __FUNCTION__, __LINE__, NULL, "r: %s\n", string_boolalpha(r));
// 	//     // debug_sendToFileStream(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __FUNCTION__, __LINE__, NULL, "pinBlock: %s\n", pinBlock);

// 	//     // http://tripledes.online-domain-tools.com/

// 	//     // 10dd47f0bae2507c198fc67984100137
// 	//     // uint8_t key[(2 * 16) + 1] = {0};
// 	//     // strcpy(key, "1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c");
// 	//     // uint8_t encryptedMac[(2 * 16) + 1] = {0};
// 	//     // strcpy(encryptedMac, "362735a862ed54450a9cbf0effc2961d");
// 	//     // debug_sendToFileStream(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __FUNCTION__, __LINE__, NULL, "encryptedMac: %s\n", encryptedMac);
// 	//     // des_Decrypte(encryptedMac, key);
// 	//     // debug_sendToFileStream(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __FUNCTION__, __LINE__, NULL, "encryptedMac: %s\n", encryptedMac);
// 	//     // des_Encrypte(encryptedMac, key);
// 	//     // debug_sendToFileStream(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __FUNCTION__, __LINE__, NULL, "encryptedMac: %s\n", encryptedMac);
// 	//     // // des_Decrypte(encryptedMac, key2);
// 	//     // // debug_sendToFileStream(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __FUNCTION__, __LINE__, NULL, "encryptedMac: %s\n", encryptedMac);
// 	// }
// 	// fprintf(stdout, "============================================\n");
// 	// {
// 	// }
// 	// fprintf(stdout, "============================================\n");
// 	// {
// 	// }
// 	// fprintf(stdout, "============================================\n");
// 	// {
// 	//     // tripleDes_decrypteByteArray_test();
// 	// }
// 	// fprintf(stdout, "============================================\n");
// 	// {
// 	//     uint8_t* keyHexString = "1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C";
// 	//     uint8_t keyByteArray[16] = {0};
// 	//     size_t keyByteArrayLength = string_convert_hexstring_to_uint8array(keyByteArray, ARRAY_LENGTH(keyByteArray), keyHexString);

// 	//     uint8_t* macKeyCipherTextHexString = "E15773031E283BC46BF3E9DB8D705E83";
// 	//     uint8_t macKeyCipherTextByteArray[16] = {0};
// 	//     size_t macKeyCipherTextByteArrayLength = string_convertHexStringToUint8Array(macKeyCipherTextByteArray, ARRAY_LENGTH(macKeyCipherTextByteArray), macKeyCipherTextHexString);
// 	//     debug_uint8Array_sendToFileStream(true, __FILE__, __FUNCTION__, __LINE__, "macKeyCipherTextByteArray: ", macKeyCipherTextByteArray, macKeyCipherTextByteArrayLength, NULL);
// 	//     uint8_t macKeyPlainTextByteArray[16] = {0};
// 	//     size_t macKeyPlainTextByteArrayLength = 0;

// 	//     if (tripleDes_decrypteByteArray(macKeyPlainTextByteArray, ARRAY_LENGTH(macKeyPlainTextByteArray), macKeyCipherTextByteArray, macKeyCipherTextByteArrayLength, keyByteArray, keyByteArrayLength) == true) {
// 	//         debug_uint8Array_sendToFileStream(true, __FILE__, __FUNCTION__, __LINE__, "macKeyPlainTextByteArray: ", macKeyPlainTextByteArray, ARRAY_LENGTH(macKeyPlainTextByteArray), NULL);
// 	//         uint8_t mac[8] = {0};
// 	//         // security_getMac(mac, ARRAY_LENGTH(mac),)
// 	//     }

// 	//     // uint8_t* pinKeyHexString = "F41FF7AFC24F7741E9D0D36A36FA3C97";
// 	//     //  uint8_t* dataKeyHexString = "D286CCE7C8D13188C080427508D5A491";
// 	//     // uint8_t pinKeyByteArray[16] = {0};
// 	//     // size_t pinKeyByteArrayLength = string_convertHexStringToUint8Array(pinKeyByteArray, ARRAY_LENGTH(pinKeyByteArray), pinKeyHexString);
// 	//     // debug_uint8Array_sendToFileStream(true, __FILE__, __FUNCTION__, __LINE__, "mackKeyByteArray: ", pinKeyByteArray, pinKeyByteArrayLength, NULL);
// 	// }


// 	// // fprintf(stdout, "============================================\n");
// 	// // {
// 	// //     BankIdentificationNumbers bankIdentificationNumbers[] = {
// 	// //         {"Parsian", {"622106", "639194", "627884", NULL}},
// 	// //         {"Pasargad", {"639347", "502229", NULL}},
// 	// //     };
// 	// //     size_t bankIdentificationNumbersLength = ARRAY_LENGTH(bankIdentificationNumbers);
// 	// //     debug_sendToFileStream(true, __FILE__, __func__, __LINE__, NULL, "bankIdentificationNumbersLength: %d", bankIdentificationNumbersLength);
// 	// // }
// 	// fprintf(stdout, "============================================\n");
// 	// {
// 	//     // 8f	b0	45	4f	95	ae	18	83	ec	3a	db	3b	b0	4e	76	b0
// 	//     uint8_t* keyHexString = "1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C";
// 	//     uint8_t pinKeyCipherText[32 + 1] = "48E777C78CE0F2CD1FD4E0D30908CE36";
// 	//     uint8_t pinKeyPlainText[32 + 1] = {0};
// 	//     tripleDes_decrypteHexString(pinKeyPlainText, ARRAY_LENGTH(pinKeyPlainText), pinKeyCipherText, keyHexString);
// 	//     debug_sendToFileStream(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __FUNCTION__, __LINE__, NULL, "pinKeyPlainText: %s", pinKeyPlainText);
// 	//     uint8_t track2[40] = {0};
// 	//     strcpy(track2, "6037697511214006=07071014185000000001");
// 	//     uint8_t encryptedPin1[16 + 1] = {0};
// 	//     strcpy(encryptedPin1, "3424");
// 	//     security_getPinBlock(encryptedPin1, sizeof(encryptedPin1), track2, sizeof(track2), '=', pinKeyPlainText);
// 	//     debug_sendToFileStream(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __FUNCTION__, __LINE__, NULL, "encryptedPin1: %s\n", encryptedPin1);
// 	// }
// 	// fprintf(stdout, "============================================\n");
// 	// {  // reference mac: 3877C72BC96BEBA8
// 	//     // 0778FA1B89A9C0A08814BBF238C17E91
// 	//     // 0778fa1b89a9c0a08814bbf238c17e91
// 	//     uint8_t* keyHexString = "1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C";
// 	//     uint8_t macKeyCipherText[32 + 1] = "E15773031E283BC46BF3E9DB8D705E83";
// 	//     uint8_t macKeyPlainText[32 + 1] = {0};
// 	//     tripleDes_decrypteHexString(macKeyPlainText, ARRAY_LENGTH(macKeyPlainText), macKeyCipherText, keyHexString);
// 	//     debug_sendToFileStream(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __FUNCTION__, __LINE__, NULL, "macKeyPlainText: %s", macKeyPlainText);
// 	//     uint8_t macKeyPlainTextByteArray[16] = {0};
// 	//     size_t macKeyPlainTextByteArrayLength = string_convert_hexstring_to_uint8array(macKeyPlainTextByteArray, ARRAY_LENGTH(macKeyPlainTextByteArray), /*macKeyPlainText*/ "0778fa1b89a9c0a08814bbf238c17e91");
// 	//     uint8_t* data = "0100603805802081900516603769751121400631000000000416122204020021012910376037697511214006D0707101418500000000103232313031323235006634303032303230313032303034333037425053332E31383644303130333530443139322E3136382E302E31393034343043303032314E6578676F204E353643303130333634886AAD63E2B7A19A00173134313038304E35303057343030393239";
// 	//     // uint8_t*data = "0100603805802081900516603769751121400631000000000416122204020021012910376037697511214006D0707101418500000000103232313031323235006634303032303230313032303034333037425053332E31383644303130333530443139322E3136382E302E31393034343043303032314E6578676F204E353643303130333634886AAD63E2B7A19A00173134313038304E353030573430303932393877C72BC96BEBA8";
// 	//     // uint8_t* data = "60012901290100603805802081900516603769751121400631000000000416122204020021012910376037697511214006D0707101418500000000103232313031323235006634303032303230313032303034333037425053332E31383644303130333530443139322E3136382E302E31393034343043303032314E6578676F204E353643303130333634886AAD63E2B7A19A00173134313038304E353030573430303932393877C72BC96BEBA8";
// 	//     uint8_t dataByteArray[500] = {0};
// 	//     size_t dataByteArrayLength = string_convert_hexstring_to_uint8array(dataByteArray, ARRAY_LENGTH(dataByteArray), data);
// 	//     debug_sendToFileStream(DEBUG_LEVEL_ON_TRANSACTION_VALUE, __FILE__, __FUNCTION__, __LINE__, NULL, "dataByteArrayLength: %llu", dataByteArrayLength);
// 	//     uint8_t mac[8] = {0};
// 	//     size_t macLength = security_getMac(mac, ARRAY_LENGTH(mac), dataByteArray, dataByteArrayLength, macKeyPlainTextByteArray, macKeyPlainTextByteArrayLength);
// 	//     ////unsignedCharArray_writeAsHexadecimal(stdout, mac, macLength);
// 	//     // 0xE3 0xA2 0x5F 0x08 0xBA 0x03 0x61 0x82
// 	// }
// 	// fprintf(stdout, "============================================\n");

// 	// fprintf(stdout, "============================================\n");
// 	// {
// 	//     StringResoure stringResoures[] = {
// 	//         STRING_RESOURCE_INIT(STRING_ID_HELLO, "سلام", "Hello", "Olá"),
// 	//         //{.stringId = STRING_ID_HELLO, .stringContent = {"سلام", "Hello", "Olá"}},
// 	//         STRING_RESOURCE_INIT(STRING_ID_BYE, "خداحافظ", "Bye", "Tchau"),
// 	//         //{.stringId = STRING_ID_BYE, .stringContent = {"خداحافظ", "Bye", "Tchau"}},
// 	//     };

// 	//     size_t stringResouresLength = ARRAY_LENGTH(stringResoures);
// 	//     for (size_t i = 0; i < stringResouresLength; i++) {
// 	//         fprintf(stdout, "%d, {%s, %s, %s}\n",
// 	//                 stringResoures[i].stringId,
// 	//                 stringResoures[i].stringContent.persianString,
// 	//                 stringResoures[i].stringContent.englishString,
// 	//                 stringResoures[i].stringContent.portugueseString);
// 	//     }
// 	//     fprintf(stdout, "\n\n\n");
// 	//     StringContent sc = stringResoure_getStringContenByStringId(stringResoures, stringResouresLength, STRING_ID_BEGIN);
// 	//     fprintf(stdout, "{%s, %s, %s}\n",
// 	//             sc.persianString,
// 	//             sc.englishString,
// 	//             sc.portugueseString);
// 	// }
// 	fprintf(stdout, "============================================\n");



// 	fprintf(stdout, "============================================\n");
// 	// {
// 	//     debug_sendToFileStream(true, __FILE__, __func__, __LINE__, NULL, "%s", string_boolalpha(OPERATOR_EQUALITY_2_ARGUMENTS(2, 2)));
// 	//     debug_sendToFileStream(true, __FILE__, __func__, __LINE__, NULL, "%s", string_boolalpha(OPERATOR_EQUALITY_2_ARGUMENTS(2, 3)));
// 	//     debug_sendToFileStream(true, __FILE__, __func__, __LINE__, NULL, "%s", string_boolalpha(OPERATOR_EQUALITY_4_ARGUMENTS(2, 2, 2, 2)));

// 	//     debug_sendToFileStream(true, __FILE__, __func__, __LINE__, NULL, "%d", OPERATOR_MINIMUM_OF_2_ARGUMENTS(2, 3));
// 	//     debug_sendToFileStream(true, __FILE__, __func__, __LINE__, NULL, "%d", OPERATOR_MINIMUM_OF_3_ARGUMENTS(20, 30, 40));
// 	//     debug_sendToFileStream(true, __FILE__, __func__, __LINE__, NULL, "%d", OPERATOR_MINIMUM_OF_4_ARGUMENTS(200, 300, 400, 500));

// 	//     debug_sendToFileStream(true, __FILE__, __func__, __LINE__, NULL, "%d", sizeof((uint8_t[]){0x60, 0x01, 0x29, 0x01, 0x29}) / sizeof(uint8_t));
// 	//     debug_sendToFileStream(true, __FILE__, __func__, __LINE__, NULL, "%d", sizeof((uint16_t[]){0x60, 0x01, 0x29, 0x01, 0x29}) / sizeof(uint16_t));
// 	//     debug_sendToFileStream(true, __FILE__, __func__, __LINE__, NULL, "%d", sizeof((uint32_t[]){0x60, 0x01, 0x29, 0x01, 0x29}) / sizeof(uint32_t));
// 	//     debug_sendToFileStream(true, __FILE__, __func__, __LINE__, NULL, "%d", sizeof((uint64_t[]){0x60, 0x01, 0x29, 0x01, 0x29}) / sizeof(uint64_t));
// 	// }
// 	fprintf(stdout, "============================================\n");
// 	// {
// 	//     uint8_t* hexString = "48656c6c6f";
// 	//     debug_sendToFileStream(true, __FILE__, __func__, __LINE__, NULL, "hexString: %s", hexString);
// 	//
// 	//     uint8_t binary[5 + 1] = {0};
// 	//     common_HexStringToBinary(hexString, binary, strlen(hexString));
// 	//     debug_sendToFileStream(true, __FILE__, __func__, __LINE__, NULL, "binary: %s", binary);
// 	//
// 	//     uint8_t uint8Array[5 + 1] = {0};
// 	//     string_convert_hexstring_to_uint8array(uint8Array, ARRAY_LENGTH(uint8Array), hexString);
// 	//     debug_sendToFileStream(true, __FILE__, __func__, __LINE__, NULL, "uint8Array: %s", uint8Array);
// 	//
// 	//     uint8_t asciiString[5 + 1] = {0};
// 	//     string_convert_hexstring_to_asciistring(asciiString, ARRAY_LENGTH(asciiString), hexString);
// 	//     debug_sendToFileStream(true, __FILE__, __func__, __LINE__, NULL, "asciiString: %s", asciiString);
// 	//
// 	// }
// 	fprintf(stdout, "============================================\n");
// 	// {
// 	//     //======================================
// 	//     TheLastTransaction outputTheLastTransactionArray[10] = {0};
// 	//     size_t outputTheLastTransactionArrayTotalCapacity = ARRAY_LENGTH(outputTheLastTransactionArray);
// 	//     uint8_t* inputHexString = "31343033303230343138303333383234A1A4FEA2FFEE91A496A1F890F6FF95A4A290A196FFEC93AD443030303030303031303030304330303030303737393238393730303030303731343033303230343138323430343234A1A4FEA2FFEE91A496A1F890F6FF95A4A290A196FFEC93AD443030303030303031303030304330303030303737383238393730303030303831343033303230343139303933333234A1A4FEA2FFEE91A496A1F890F6FF95A4A290A196FFEC93AD443030303030303031303030304330303030303737373238393730303030303931343033303230353231323734323234A1A4FEA2FFEE91A496A1F890F6FF95A4A290A196FFEC93AD443030303030333937353030304330303030303337393738393739373035363931343033303230383038323534343234A1A4FEA2FFEE91A496A1F890F6FF95A4A290A196FFEC93AD443030303030313230303030304330303030303235393738393738313633313831343033303230383039343334333136EE91A4F5A5A2FF9791FEFEA2FFA4F5A5443030303030303030313434304330303030303235393634353730303030303431343033303230383039343534313135EE91A4F5A5A2FFACF8A4979FA89192443030303030303030313830304330303030303235393436353730303030303531343033303230383039343730363135EE91A4F5A5A2FFACF8A4979FA89192443030303030303030313830304330303030303235393238353730303030303631343033303230383039353132383136EE91A4F5A5A2FF9791FEFEA2FFA4F5A5443030303030303030313434304330303030303235393134313730303030303431343033303230383039353134323135EE91A4F5A5A2FFACF8A4979FA891924430303030303030303138303043303030303032353839363137303030303035";
// 	//     //======================================
// 	//     size_t outputTheLastTransactionArrayRealLength = theLastTransaction_parseHexString(outputTheLastTransactionArray, outputTheLastTransactionArrayTotalCapacity, inputHexString);
// 	//     for (size_t i = 0; i < outputTheLastTransactionArrayRealLength; i++) {
// 	//         uint8_t outputString[1024 + 1] = {0};
// 	//         theLastTransaction_toString(outputTheLastTransactionArray + i, outputString, ARRAY_LENGTH(outputString), true);
// 	//         fprintf(stdout, "index %d, %s\n", i, outputString);
// 	//     }
// 	// }
// 	fprintf(stdout, "============================================\n");
// 	// {
// 	//     uint8_t* startString = "hello";
// 	//     uint8_t* middleString = "Ali1234";
// 	//     uint8_t* endString = "Bye";
// 	//     uint8_t outputstring[20 + 1] = {0};
// 	//     string_formatStringForTitleValue(outputstring, ARRAY_LENGTH(outputstring), startString, middleString, endString);
// 	//     fprintf(stdout, "outputstring: %s\n", outputstring);
// 	// }

// 	fprintf(stdout, "============================================\n");
// 	// {
// 	//     uint32_t map[] = {
// 	//         [20] = 0};
// 	//     for (size_t i = 0; i < ARRAY_LENGTH(map); i++) {
// 	//         fprintf(stdout, "%d equals to %d\n", i, map[i]);
// 	//     }
// 	// }
// 	fprintf(stdout, "============================================\n");

// 	fprintf(stdout, "============================================\n");

// 	fprintf(stdout, "============================================\n");
// 	// {
// 	//     bool r = true;
// 	//     uint8_t* menuTitles[8] = {NULL};
// 	//     uint8_t totalLines = 0;

// 	//     if (r) {
// 	//         uint8_t* titles[] = {"C#", "EF core 8", "Asp .net"};
// 	//         totalLines = sizeof(titles) / sizeof(titles[0]);
// 	//         memcpy(menuTitles, titles, sizeof(titles));
// 	//         fprintf(stdout, "totalLines: %d\n", totalLines);
// 	//         fprintf(stdout, "sizeof(titles): %d\n", sizeof(titles));
// 	//     } else {
// 	//         uint8_t* titles[] = {"D", "E", "F", "G"};
// 	//         memcpy(menuTitles, titles, sizeof(titles));
// 	//         totalLines = sizeof(titles) / sizeof(titles[0]);
// 	//     }

// 	//     // Print the menuTitles to verify
// 	//     for (uint8_t i = 0; i < totalLines; i++) {
// 	//         printf("%s\n", menuTitles[i]);
// 	//     }
// 	// }
// 	fprintf(stdout, "================================================\n");



// 	// string_convertHexStringToUint8Array_demo() ;
// 	// string_convertAsciiStringToUint8Array_demo() ;
// 	// string_convertHexStringToAsciiString_demo();
// 	// string_convertAsciiStringToHexString_demo();
// 	fprintf(stdout, "================================================\n");

// 	fprintf(stdout, "================================================\n");

// 	fprintf(stdout, "================================================\n");

// 	fprintf(stdout, "================================================\n");

// 	// {
// 	//     ISO8583Message msg;
// 	//     char buffer[500];
// 	//     int packed_length;
// 	//
// 	//     init_iso8583(&msg);
// 	//
// 	//     set_field(&msg, 3, "111200");
// 	//     set_field(&msg, 4, "000000010000");
// 	//     set_field(&msg, 7, "0804123456");
// 	//
// 	//     packed_length = pack_iso8583(&msg, buffer, sizeof(buffer));
// 	//
// 	//     if (packed_length > 0) {
// 	//         printf("Packed ISO8583 Message (length: %d):\n", packed_length);
// 	//         for (int i = 0; i < packed_length; i++) {
// 	//             printf("%02X ", (unsigned char)buffer[i]);
// 	//         }
// 	//         printf("\n");
// 	//     } else {
// 	//         printf("Failed to pack the ISO8583 message.\n");
// 	//     }
// 	//
// 	//     free_iso8583(&msg);
// 	// }
// 	fprintf(stdout, "================================================\n");
// 	// {
// 	//     Iso8583 iso8583 = {0};
// 	//     uint8_set_left_nibble_byte(&iso8583.mti[0], '0');
// 	//     uint8_set_right_nibble_byte(&iso8583.mti[0], '1');
// 	//     uint8_set_left_nibble_byte(&iso8583.mti[1], '0');
// 	//     uint8_set_right_nibble_byte(&iso8583.mti[1], '0');
// 	// }








// 	// -----------------------------------------------------------------------
// 	// uint8Array_compareFromIndexToLength
// 	// uint8Array_compareFromIndexToIndex
// 	// uint8Array_compareFromIndex
// 	// uint8Array_compare
// 	// -----------------------------------------------------------------------
// 	// uint8Array_removeFromIndexToLength
// 	// uint8Array_removeFromIndexToIndex
// 	// uint8Array_removeFromIndex
// 	// uint8Array_remove??????
// 	// -----------------------------------------------------------------------
// 	// uint8Array_append
// 	// uint8Array_deleteFromIndexToLength
// 	// uint8Array_deleteFromIndexToIndex
// 	// uint8Array_deleteFromIndex
// 	// uint8Array_delete??????


// 	fprintf(stdout, "================================================\n");





// 	/*
// 	 iso8583_packData(Iso8583* __this__)
// 	 implement vector in C
// 	 */

// 	//
// 	// pthread_t thread1;
// 	// pthread_create(&thread1, NULL, &routine, NULL);
// 	// pthread_join(thread1, NULL);
// 	fprintf(stdout, "================================================\n");
// 	fprintf(stdout, "================================================\n");
// 	// fprintf(stdout, "================================================\n");
// 	// fprintf(stdout, "================================================\n");
// 	// fprintf(stdout, "================================================\n");
// 	// fprintf(stdout, "================================================\n");
// 	// fprintf(stdout, "================================================\n");
// 	// Iso8583Field field41 = ISO8583_FIELD(41, ISO8583_FIELD_EXISTANCE_MANDATORY, ISO8583_FIELD_EXISTANCE_MANDATORY, ISO8583_PACKING_TYPE_BINARY, ISO8583_PACKING_TYPE_ASCII, "a", ISO8583_LENGTH_TYPE_FIXED, "8", "a", ISO8583_LENGTH_TYPE_FIXED, "8");
// 	// fprintf(stdout, "field41.fieldNumber: %d\n", field41.fieldNumber);
// 	//
// 	// fprintf(stdout, "field41.iso8583FieldType.iso8583PackingFieldExistance: %d\n", field41.iso8583FieldType.iso8583PackingFieldExistance);
// 	// fprintf(stdout, "field41.iso8583FieldType.iso8583UnpackingFieldExistance: %d\n", field41.iso8583FieldType.iso8583UnpackingFieldExistance);
// 	//
// 	// fprintf(stdout, "field41.iso8583FieldType.iso8583PackingType: %d\n", field41.iso8583FieldType.iso8583PackingType);
// 	// fprintf(stdout, "field41.iso8583FieldType.iso8583UnpackingType: %d\n", field41.iso8583FieldType.iso8583UnpackingType);
// 	//
// 	// fprintf(stdout, "field41.iso8583FieldType.iso8583DataType.contentTypeOfPacking: %s\n", field41.iso8583FieldType.iso8583DataType.contentTypeOfPacking);
// 	// fprintf(stdout, "field41.iso8583FieldType.iso8583DataType.lengthTypeOfPacking: %s\n", field41.iso8583FieldType.iso8583DataType.lengthTypeOfPacking);
// 	// fprintf(stdout, "field41.iso8583FieldType.iso8583DataType.maximumLengthOfPacking: %s\n", field41.iso8583FieldType.iso8583DataType.maximumLengthOfPacking);
// 	//
// 	// fprintf(stdout, "field41.iso8583FieldType.iso8583DataType.contentTypeOfUnpacking: %s\n", field41.iso8583FieldType.iso8583DataType.contentTypeOfUnpacking);
// 	// fprintf(stdout, "field41.iso8583FieldType.iso8583DataType.lengthTypeOfUnpacking: %s\n", field41.iso8583FieldType.iso8583DataType.lengthTypeOfUnpacking);
// 	// fprintf(stdout, "field41.iso8583FieldType.iso8583DataType.maximumLengthOfUnpacking: %s\n", field41.iso8583FieldType.iso8583DataType.maximumLengthOfUnpacking);
// 	//
// 	// fprintf(stdout, "================================================\n");
// 	// {
// 	//     fprintf(stdout, "%s\n", STRINGIZER(56));
// 	//     fprintf(stdout, "%s\n", STRINGIZER(value + 10 + 15));
// 	//     fprintf(stdout, "%s\n", STRINGIZER(value + 10 + 15));
// 	//     fprintf(stdout, "%s\n", STRINGIZER(value + 10 + 15));
// 	//     fprintf(stdout, "%s\n", STRINGIZER(value + 10 + 15));
// 	//     fprintf(stdout, "%s\n", STRINGIZER(Hello world));
// 	//     fprintf(stdout, "%s\n", STRINGIZER(Hello world));
// 	//     fprintf(stdout, "%s\n", STRINGIZER(Hello world));
// 	// }
// 	// fprintf(stdout, "================================================\n");
// 	// {
// 	//     uint8_t desKeyHexString[] = "1234567890123456";
// 	//     uint8_t plainDataHexString[] = "0000000000000000";
// 	//     uint8_t encryptedDataHexString[] = "259712AC8C41A539";
// 	//
// 	//     uint8_t myEncryptedDataHexString[16 + 1] = {0};
// 	//
// 	//     des_encrypteHexString(myEncryptedDataHexString, ARRAY_LENGTH(myEncryptedDataHexString), plainDataHexString, desKeyHexString);
// 	//     fprintf(stdout, "myEncryptedDataHexString: %s\n", myEncryptedDataHexString);
// 	// }


// 	fprintf(stdout, "================================================\n");

// 	{




// 	}
// 	fprintf(stdout, "================================================\n");


// 	fprintf(stdout, "================================================\n");
// 	{
// 		// Bank khavaremiyane = {.name = "khavare miyane", .bins = {"603778", "126054"}};
// 		// fprintf(stdout, "%s\n", khavaremiyane.name);
// 		// for (size_t i = 0; i < ARRAY_LENGTH(khavaremiyane.bins); i++)        {
// 		//     fprintf(stdout,"%d: %s\n",i, khavaremiyane.bins[i]);
// 		// }
// 		Bank khavaremiyane = { .name = "khavare miyane", .bins = (uint8_t*[] ) { "603778", "126054" } };

// 		fprintf(stdout, "%s\n", khavaremiyane.name);
// 		for (size_t i = 0; i < ARRAY_LENGTH(khavaremiyane.bins); i++) {
// 			fprintf(stdout, "%d: %s\n", i, khavaremiyane.bins[i]);
// 		}

// 		// if (strcmp(sixFirstDigit, "16606") == 0 || strcmp(sixFirstDigit, "636795") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_MARKAZI;
// 		// } else if (strcmp(sixFirstDigit, "502806") == 0 || strcmp(sixFirstDigit, "504706") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_SHAR;
// 		// } else if (strcmp(sixFirstDigit, "502908") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_TOSEE_TAVON;
// 		// } else if (strcmp(sixFirstDigit, "502938") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_DEY;
// 		// } else if (strcmp(sixFirstDigit, "589210") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_SEPAH;
// 		// } else if (strcmp(sixFirstDigit, "589463") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_REFAH;
// 		// } else if (strcmp(sixFirstDigit, "603769") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_SADERAT;
// 		// } else if (strcmp(sixFirstDigit, "603770") == 0 || strcmp(sixFirstDigit, "639217") == 0 || strcmp(sixFirstDigit, "505809") == 0 || strcmp(sixFirstDigit, "585947") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_KESHAVARZI;
// 		// } else if (strcmp(sixFirstDigit, "603799") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_MELLI;
// 		// } else if (strcmp(sixFirstDigit, "610433") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_MELLAT;
// 		// } else if (strcmp(sixFirstDigit, "621986") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_SAMAN;
// 		// } else if (strcmp(sixFirstDigit, "636214") == 0 || strcmp(sixFirstDigit, "186214") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_AYANDEH;
// 		// } else if (strcmp(sixFirstDigit, "622106") == 0 || strcmp(sixFirstDigit, "627884") == 0 || strcmp(sixFirstDigit, "639194") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_PARSIAN;
// 		// } else if (strcmp(sixFirstDigit, "627353") == 0 || strcmp(sixFirstDigit, "585983") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_TEJARAT;
// 		// } else if (strcmp(sixFirstDigit, "627381") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_SEPAH_ANSAR_E_SABEGH;
// 		// } else if (strcmp(sixFirstDigit, "627412") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_EGHTESADE_NOVIN;
// 		// } else if (strcmp(sixFirstDigit, "627488") == 0 || strcmp(sixFirstDigit, "502910") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_KAR_AFARIN;
// 		// } else if (strcmp(sixFirstDigit, "627648") == 0 || strcmp(sixFirstDigit, "207177") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_TOSEE_SADERAT;
// 		// } else if (strcmp(sixFirstDigit, "627760") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_POST_BANK;
// 		// } else if (strcmp(sixFirstDigit, "627961") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_SANAT_VA_MADAN;
// 		// } else if (strcmp(sixFirstDigit, "628023") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_MASKAN;
// 		// } else if (strcmp(sixFirstDigit, "639346") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_SINA;
// 		// } else if (strcmp(sixFirstDigit, "639347") == 0 || strcmp(sixFirstDigit, "502229") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_PASARGAD;
// 		// } else if (strcmp(sixFirstDigit, "639607") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_SARMAYEH;
// 		// } else if (strcmp(sixFirstDigit, "628157") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_ETEBARIYE_TOSEE;
// 		// } else if (strcmp(sixFirstDigit, "606373") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_MEHR_IRAN;
// 		// } else if (strcmp(sixFirstDigit, "505416") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_GARDESHGARI;
// 		// } else if (strcmp(sixFirstDigit, "505785") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_IRAN_ZAMIN;
// 		// } else if (strcmp(sixFirstDigit, "639599") == 0 || strcmp(sixFirstDigit, "639591") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_GHAVAMIN;
// 		// } else if (strcmp(sixFirstDigit, "639370") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_SEPAH_MEHR_E_SABEGH;
// 		// } else if (strcmp(sixFirstDigit, "505801") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_ETEBARIYE_KOSAR;
// 		// } else if (strcmp(sixFirstDigit, "606256") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_ETEBARIYE_MELLAL;
// 		// } else if (strcmp(sixFirstDigit, "636949") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_SEPAH_HEKMAT_E_SABEGH;
// 		// } else if (strcmp(sixFirstDigit, "504172") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_RESALAT;
// 		// } else if (strcmp(sixFirstDigit, "507677") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_ETEBARIYE_NOOR;
// 		// } else if (strcmp(sixFirstDigit, "300033") == 0) {
// 		//     // output = STRING_RESOURCE_BANKE_ISACO;
// 		// }
// 	}
// 	fprintf(stdout, "================================================\n");
// 	{

// 	}
// 	fprintf(stdout, "================================================\n");
// 	{
// #define FILE_MANAGEMENT_FILE_NAME_MAXIMUM_LENGTH 500
// #define FILE_MANAGEMENT_FILE_MODE_MAXIMUM_LENGTH 10
// 		typedef struct {
// 			FILE *fileHandle;
// 			// int64_t fileHandle;
// 			uint8_t fileName[FILE_MANAGEMENT_FILE_NAME_MAXIMUM_LENGTH + 1];
// 			uint8_t fileMode[FILE_MANAGEMENT_FILE_MODE_MAXIMUM_LENGTH + 1]
// 		} FileManagement;

// 		uint8_t *fileName = "D:\\test1.txt";
// 		uint8_t *fileMode = "a";
// 		FILE *fileHandle = NULL;
// 		{
// 			//========================================================
// 			fileHandle = NULL;

// 			if (fileHandle = fopen(fileName, fileMode)) {
// 				fclose(fileHandle);
// 			}
// 			//========================================================

// 			uint8_t *writingMessage = "Hello I am C/C++ 11, 14 and 17 developer.\n";
// 			fileHandle = NULL;
// 			if (fileHandle = fopen(fileName, fileMode)) {
// 				void *objectArray = writingMessage;
// 				size_t objectSize = strlen(writingMessage);
// 				size_t objectArrayLength = sizeof writingMessage / sizeof objectSize;
// 				fwrite(objectArray, objectSize, objectArrayLength, fileHandle);
// 				fclose(fileHandle);
// 			}
// 			//========================================================

// 			//========================================================
// 			{
// 				uint8_t readingMessage[500] = { 0 };
// 				size_t readingMessageLength = 0;
// 				fileHandle = NULL;
// 				if (fileHandle = fopen(fileName, fileMode)) {
// 					// Find the size of the file
// 					fseek(fileHandle, 0, SEEK_END); // Move to the end of the file
// 					int32_t fileSize = ftell(fileHandle); // Get the current file pointer (size of the file)
// 					// rewind(fileHandle);                    // Move the file pointer back to the beginning of the file
// 					fseek(fileHandle, 0, SEEK_SET); // Move the file pointer back to the beginning of the file
// 					readingMessageLength = fread(readingMessage, 500, 1, fileHandle);
// 					readingMessage[readingMessageLength] = '\0';
// 					fclose(fileHandle);
// 				}
// 				fprintf(stdout, "readingMessage: %s\n", readingMessage);
// 			}
// 		}
// 	}
// 	fprintf(stdout, "================================================\n");

// 	{
// 		uint8_t a[6] = { [2] = 6, [4] = 8 };
// 		//uint8Array_writeAsDecimal(stdout, "a", a, 6);
// 		uint8_t b[100] = { [0] = 10, [5] 20, [10] = 30, [99] 40 };
// 		//uint8Array_writeAsDecimal(stdout, "b", b, 100);
// 		uint8_t c[] = { [0 ... 9] = 12, [10 ... 99] = 50, [100 ... 999] = 85 }; // Sets elements 0 to 9 to the value 12;
// 		//uint8Array_writeAsDecimal(stdout, "c", c, ARRAY_LENGTH(c));
// 		uint8_t d[50] = { [0 ... 49] 12 };
// 		//uint8Array_writeAsDecimal(stdout, "d", d, ARRAY_LENGTH(d));
// 		uint8_t e[] = { [0 ... 9] 12, [10 ... 19] 6, [20 ... 999] 89 };
// 		//uint8Array_writeAsDecimal(stdout, "e", e, ARRAY_LENGTH(e));

// 		struct {
// 			uint64_t x;
// 			uint64_t y;
// 		} points[5] = { [4].y = 17, [2].x = 6, [4].x = 16, [1].y = 7, };

// 		for (size_t i = 0; i < ARRAY_LENGTH(points); i++) {
// 			fprintf(stdout, "points[%d].x: %d, points[%d].y: %d\n", i, points[i].x, i, points[i].y);
// 		}
// 	}
// 	fprintf(stdout, "================================================\n");
// 	{
// //		typedef struct {
// //			size_t size;
// //			uint8_t data[];
// //		} Uint8Array__NEWFORTEST;
// //		//---------------------------------
// //		fprintf(stdout, "Enter the size of the FLexible Array: ");
// //		size_t size = 50;
// //		// fscanf(stdin, "%d", &size);
// //		// fprintf(stdout, "size: %d\n", size);
// //
// //		//---------------------------------
// //		Uint8Array__NEWFORTEST *uint8Array__NEWFORTEST;
// //		uint8Array__NEWFORTEST = (Uint8Array__NEWFORTEST*) malloc(sizeof(Uint8Array__NEWFORTEST) + (sizeof(size_t) * size));
// //		if (uint8Array__NEWFORTEST) {
// //			fprintf(stdout, "Allocated memory\n");
// //			uint8Array__NEWFORTEST->size = size;
// //			memset(uint8Array__NEWFORTEST->data, 0, uint8Array__NEWFORTEST->size);
// //			for (size_t i = 0; i < uint8Array__NEWFORTEST->size; i++) {
// //				fprintf(stdout, "uint8Array__NEWFORTEST->data[%d]: %d\n", i, uint8Array__NEWFORTEST->data[i]);
// //			}
// //		} else {
// //			fprintf(stdout, "Not allocated memory\n");
// //		}
// 	}
// 	fprintf(stdout, "================================================\n");
// 	{
// 		/*
// 		 double complex z1 = I * I;
// 		 fprintf(stdout, "I * I: %.lf%+.lfi\n", creal(z1), cimag(z1));
// 		 double complex z2 = pow(I, 2);
// 		 fprintf(stdout, "pow(I, 2): %.lf%+.lfi\n", creal(z2), cimag(z2));
// 		 double PI = acos(-1);
// 		 double complex z3 = exp(I * PI);
// 		 fprintf(stdout, "exp(I * PI): %.lf%+.lfi\n", creal(z3), cimag(z3));
// 		 */
// 	}
// 	fprintf(stdout, "================================================\n");
// 	{
// 		const const int i = 5;
// 		typedef const int zip;
// 		const zip o = 56;

// 		const float *pf;         // pf points to a constant float value
// 		float *const pt;         // pt is a constant pointer
// 		const float *const ptr; // ptr must always point to the same location and the value stored at the location must also not changed

// 		float const *pfc;  // same as const float *pfc;

// 		// placing the constant after the type name and before the star means the pointer can not be used to changed the pointer to value,
// 		// a constant anywhere to the left of the star makes the data constant. so a constant to the right of star makes the pointer itself constant.
// 	}
// 	fprintf(stdout, "================================================\n");
// 	{
// 		int32_t t = 138;
// 		fprintf(stdout, "t: %d\n", t); // 0000 0000 0000 0000 0000 0000 1000 1010
// 		uint64_t t2 = t << 2;
// 		fprintf(stdout, "t2: %d\n", t2); // 0000 0000 0000 0000 0000 0010 0010 1000

// 		t2 = (((uint64_t) 0xff) << 0);
// 		fprintf(stdout, "t2: %llX\n", t2);
// 		t2 = (((uint64_t) 0xff) << 1);
// 		fprintf(stdout, "t2: %llX\n", t2);
// 		t2 = (((uint64_t) 0xff) << 2);
// 		fprintf(stdout, "t2: %llX\n", t2);
// 		t2 = (((uint64_t) 0xff) << 3);
// 		fprintf(stdout, "t2: %llX\n", t2);
// 		t2 = (((uint64_t) 0xff) << 4);
// 		fprintf(stdout, "t2: %llX\n", t2);
// 		t2 = (((uint64_t) 0xff) << 5);
// 		fprintf(stdout, "t2: %llX\n", t2);
// 		t2 = (((uint64_t) 0xff) << 6);
// 		fprintf(stdout, "t2: %llX\n", t2);
// 		t2 = (((uint64_t) 0xff) << 63);
// 		fprintf(stdout, "t2: %llX\n", t2);
// 		fprintf(stdout, "sizeof(uint8_t): %d\n", sizeof(uint8_t));
// 		fprintf(stdout, "sizeof(uint16_t): %d\n", sizeof(uint16_t));
// 		fprintf(stdout, "sizeof(uint32_t): %d\n", sizeof(uint32_t));
// 		fprintf(stdout, "sizeof(uint64_t): %d\n", sizeof(uint64_t));
// 	}
// //	fprintf(stdout, "================================================\n");
// //	{
// //		uint8_t input1[] = { 9, 8, 7, 6, 5, 4, 3, 2, 1, 0 };
// //		fprintf(stdout, "index: %ld\n", algorithm_linearSearch_findIndexUint8(input1, ARRAY_LENGTH(input1), 6));
// //		uint16_t input2[] = { 9, 8, 7, 6, 5, 4, 3, 2, 1, 0 };
// //		fprintf(stdout, "index: %ld\n", algorithm_linearSearch_findIndexUint16(input2, ARRAY_LENGTH(input2), 6));
// //		uint32_t input3[] = { 9, 8, 7, 6, 5, 4, 3, 2, 1, 0 };
// //		fprintf(stdout, "index: %ld\n", algorithm_linearSearch_findIndexUint32(input3, ARRAY_LENGTH(input3), 6));
// //		uint64_t input4[] = { 9, 8, 7, 6, 5, 4, 3, 2, 1, 0 };
// //		fprintf(stdout, "index: %ld\n", algorithm_linearSearch_findIndexUint64(input4, ARRAY_LENGTH(input4), 6));
// //	}
// //	fprintf(stdout, "================================================\n");
// //	{
// //		int32_t input[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
// //		fprintf(stdout, "index: %ld\n", algorithm_binarySearch_iterative_findIndexInt32(input, ARRAY_LENGTH(input), 6));
// //	}
// //	fprintf(stdout, "================================================\n");
// //	{
// //		int32_t input[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
// //		fprintf(stdout, "index: %ld\n", algorithm_binarySearch_recursive_findIndexInt32(input, ARRAY_LENGTH(input), 6));
// //	}
// //	fprintf(stdout, "================================================\n");
// //	{
// //		uint8_t input[] = { 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0 };
// //		size_t inputLength = ARRAY_LENGTH(input);
// //		//uint8Array_writeAsDecimal(stdout, "input", input, inputLength);
// //		inputLength = algorithm_unsortedArray_deleteIndexUint8(input, ARRAY_LENGTH(input), 4);
// //		//uint8Array_writeAsDecimal(stdout, "input", input, inputLength);
// //	}
// //	fprintf(stdout, "================================================\n");
// //	{
// //		uint8_t input[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
// //		size_t inputLength = ARRAY_LENGTH(input);
// //		//uint8Array_writeAsDecimal(stdout, "input", input, inputLength);
// //		inputLength = algorithm_sortedArray_deleteIndexUint8(input, ARRAY_LENGTH(input), 4);
// //		//uint8Array_writeAsDecimal(stdout, "input", input, inputLength);
// //	}
// 	fprintf(stdout, "================================================\n");
// 	{
// 		typedef void (* (*ArrayOfUnspecifiedSizeOfPointersToFunctionsThatReturnsPointerToFunctionsThatReturnVoid[])())();
// 	}
// //	fprintf(stdout, "================================================\n");
// //	{
// //		uint8_t a[4] = { 9, 8 };
// //		size_t aTotalCapacity = ARRAY_LENGTH(a);
// //		size_t aLength = 2;
// //		//uint8Array_writeAsDecimal(stdout, "a", a, aLength);
// //		uint8_t g = 7;
// //		aLength = algorithm_unsortedArray_insertIndex(a, aTotalCapacity, aLength, &g, sizeof g);
// //		//uint8Array_writeAsDecimal(stdout, "a", a, aLength);
// //		uint8_t p = 4;
// //		aLength = algorithm_unsortedArray_insertIndex(a, aTotalCapacity, aLength, &p, sizeof p);
// //		//uint8Array_writeAsDecimal(stdout, "a", a, aLength);
// //		uint8_t c = 5;
// //		aLength = algorithm_unsortedArray_insertIndex(a, aTotalCapacity, aLength, &c, sizeof c);
// //		//uint8Array_writeAsDecimal(stdout, "a", a, aLength);
// //	}
// //	fprintf(stdout, "================================================\n");
// //	{
// //		uint8_t input[11] = { 1, 2, 3, 4, 5, 6, 8, 9, 10, 11 };
// //		size_t inputTotalCapacity = ARRAY_LENGTH(input);
// //		size_t inputLength = 10;
// //		//uint8Array_writeAsDecimal(stdout, "input", input, inputLength);
// //		uint8_t element = 7;
// //		inputLength = algorithm_sortedArray_insertIndexForUint8(input, inputTotalCapacity, inputLength, element);
// //		//uint8Array_writeAsDecimal(stdout, "input", input, inputLength);
// //	}
// 	fprintf(stdout, "================================================\n");
// //	{
// //		uint8_t input[5 + 2] = { 1, 2, 3, 4, 5 };
// //		size_t inputLength = ARRAY_LENGTH(input);
// //		//uint8Array_writeAsDecimal(stdout, "input", input, inputLength);
// //		// memmove(input + 2, input, inputLength);
// //		memory_copy(input + ARRAY_LENGTH(input) - 1, ARRAY_LENGTH(input), input, ARRAY_LENGTH(input), inputLength);
// //		//uint8Array_writeAsDecimal(stdout, "input", input, inputLength);
// //	}
// 	fprintf(stdout, "================================================\n");
// //	{)AndDateTime(
// //		// fixed it for uint16, uint32, uint64 and other types
// //		int32_t input[] = { 1, 2, 3, 4, 5 };
// //		size_t srcCapacity = sizeof(input);
// //		size_t bytesToCopy = sizeof(input);
// //		int output[5] = { 0 };
// //		size_t destCapacity = sizeof(output);
// //		uint32Array_writeAsDecimal(stdout, "input", input, ARRAY_LENGTH(input));
// //		// memmove(output, input, sizeof(input));
// //		memory_copy(output, ARRAY_LENGTH(output) * sizeof(int32_t), input, ARRAY_LENGTH(input) * sizeof(int32_t), ARRAY_LENGTH(input) * sizeof(int32_t));
// //		uint32Array_writeAsDecimal(stdout, "input", input, ARRAY_LENGTH(input));
// //		uint32Array_writeAsDecimal(stdout, "output", output, ARRAY_LENGTH(output));
// //	}


// 	{
// 		Function f = f1("Javad");
// 		f("javad");
// 	}
// 	fprintf(stdout, "================================================\n");
// 	{

// 	}
// 	fprintf(stdout, "================================================\n");
// 	{
// 		int32_t t = atoi("-10");
// 		fprintf(stdout, "%d\n", t);
// 	}
// 	fprintf(stdout, "================================================\n");
// 	{
// 		// jsonAdvanced_pack_demo1();
// 		//   jsonAdvanced_parse_demo1();

// 		// fprintf(stdout, "%s\n",bool_toString(string_isSpace("     ")));
// 		// fprintf(stdout, "%s\n",bool_toString(string_isSpace("   \t\n\v\f\r  ")));
// 		//fprintf(stdout, "%s\n",bool_toString(string_isSpace("   \t\n\v\f\r  j")));


// 		//uint8Array_isConsistOf_demo();




// 	}
// 	fprintf(stdout, "================================================\n");
// 	// fprintf(stdout, "================================================\n");







// 	fprintf(stdout, "================================================\n");
// 	{
// 		typedef enum {
// 			LENGTH_START_SENTIAL = -1,
// 			LENGTH_MINIMUM = 50,
// 			LENGTH_END_SENTIAL = 50
// 		} Length;
// 		{
// 			uint8_t type[LENGTH_MINIMUM + 1] = { 0 };
// 			fprintf(stdout, "%s\n", system_compiler_getName(type, ARRAY_LENGTH(type)));
// 		}
// 		{
// 			uint8_t version[LENGTH_MINIMUM + 1] = { 0 };
// 			fprintf(stdout, "%s\n", system_compiler_getVersion(version, ARRAY_LENGTH(version)));
// 		}
// 		{
// 			uint8_t platform[LENGTH_MINIMUM + 1] = { 0 };
// 			fprintf(stdout, "%s\n", system_os_getName(platform, ARRAY_LENGTH(platform)));
// 		}
// 		{
// 			uint8_t architecture[LENGTH_MINIMUM + 1] = { 0 };
// 			fprintf(stdout, "%s\n", system_os_getArchitecture(architecture, ARRAY_LENGTH(architecture)));
// 		}
// 		{
// 			uint8_t osVersion[LENGTH_MINIMUM + 1] = { 0 };
// 			fprintf(stdout, "%s\n", system_os_getVersion(osVersion, ARRAY_LENGTH(osVersion)));
// 		}
// 		fprintf(stdout, "standard compiler status: %s\n", bool_to_string(system_compiler_isStandard()));
// 		//fprintf(stdout, "standard compiler status: %s\n", bool_toString(system_compiler_getStandardOfC()));

// 		//fprintf(stdout, "variable length array supported status: %s\n", bool_to_string(compiler_isSupportedVariableLengthArray()));
// 		//fprintf(stdout, "complex number supported status: %s\n", bool_to_string(compiler_isSupportedComplexNumber()));
// 	}






//	{
//		uint8_t str[50] = {0};
//		strcpy(str + strlen(str), "");
//		fprintf(stdout, "str: %s\n", str);
//		strcpy(str + strlen(str), "1");
//		fprintf(stdout, "str: %s\n", str);
//		sprintf(str + strlen(str), "%s%d%s", "{", 56, "}");
//		fprintf(stdout, "str: %s\n", str);
//	}



//	if (userInput) {
//#define _____DDDD_____
//	} else {
//#undef _____DDDD_____
//	}
//
//#ifdef _____DDDD_____
//
//#else
//
//#endif





//	fprintf(stdout, "================================================\n");
//	{
//		//===================================================================
//		uint8_t string[10000 + 1] = "123";
//		fprintf(stdout, "string: %s\n", string);
//		fprintf(stdout, "lengthOfBuffer(string): %zd\n", lengthOfBuffer(string));
//		//===================================================================
//		fffff(string);
//		fprintf(stdout, "string: %s\n", string);
//	}
//
//	fprintf(stdout, "================================================\n");




	// {
	// 	fprintf(stdout, "---------------------------------------------------------------------------\n");
	// 	uint8_t*path = (uint8_t*)"D:\\GitRepository\\monitor\\SmartPos-Monitor-Pilot-10.46\\src\\Main.c";
	// 	uint8_t fileName[1024+1] = {0};
	// 	//string_extractFileNameWithoutExtension(fileName, ARRAY_LENGTH(fileName), path);
	// 	fprintf(stdout, "path: %s, fileName: %s\n", path, fileName);
	// 	uint8_t files[] = "PosAgentMainMenu";
	// 	//fprintf(stdout, "%s\n", bool_to_string(debug_fileIsOn(files, fileName)));
	// 	fprintf(stdout, "---------------------------------------------------------------------------\n");
	// 	fprintf(stdout, "%s\n", bool_to_string(debug_canBeDebugTheFile(files, __FILE__)));
	// 	fprintf(stdout, "---------------------------------------------------------------------------\n");





	// 	Debug123 debug = DEBUG_INITIALIZE_123(filesss, NULL, true, true, true, true, true, NULL, 0);

	// 	fprintf(stdout, "%s\n", debug.files);

	// 	fprintf(stdout, "%zd\n", string_length(NULL));
	// 	fprintf(stdout, "%zd\n", string_length(""));
	// 	fprintf(stdout, "%zd\n", string_length("ascdf"));

	// }
	// {
	// 	fprintf(stdout,"hello\n");
	// 	uint8_t *p = ("987654321987654321", "9876");
	// 	fprintf(stdout, "p : %s", p);
	// }

	// {
	//     const char* a = "987654321987654321";
	//     const char* b = "58746";
	//     char* remainder;
	//     char* quotient = string_divide_strings(a, b, &remainder);
	//     printf("%s / %s = %s, remainder = %s\n", a, b, quotient, remainder);
	//     free(quotient);
	//     free(remainder);
	// }


	// {

	// int g = lambda(int, (int a, int b), {return a + b;})(5,6);
	// fprintf(stdout, "g: %d\n", g);
	// }
	// {
	// 	int g = lambda(int, (int x), {
	// 	    switch (x) {
	// 	        case 1: return 1200;
	// 	        case 2: return 1500;
	// 	        case 3: return 1800;
	// 	        case 10: return 2400;
	// 	        default: return x;
	// 	    }
	// 	}
	// 	)(1);
	// 	fprintf(stdout, "g: %d\n", g);
	// }
	// {
	// 	char op = '*';
	// 	int a = 6;
	// 	int b = 7;
	// 	op_t fn = get_operation(op);
	// 	if(fn == NULL) {
	// 		  printf("Invalid operation!\n");
	// 	} else {
	// 	    int result = fn(a, b);
	// 	    printf("Operation %c: %d\n", op, result);
	// 	}
	// 	//==============OR==============OR==============OR==============OR

	// 	//==============OR==============OR==============OR==============OR
	// }

	//	fprintf(stdout, "============================================\n");

//
////	{
////		bigint_test();
////	}
//
//	{
//
//		 {
//		     char inputStringAmount1[] = "999999999999";
//		     char inputStringAmount2[] = "999999999999";
//		     char outputString[13 + 1] = {0};
//		     char* const result =
//		         string_addDecimalNumericStrings(NULL, ARRAY_LENGTH(outputString),
//		                                         inputStringAmount1, inputStringAmount2);
//		     assert(result == NULL);
//		     fprintf(stdout, "outputString: %s\n", outputString);
//		     fprintf(stdout, "outputString length: %llu\n",
//		             string_length(outputString));
//		 }
//
//
//	    {
//	    	char inputStringAmount1[] = "999999999999";
//	    	char inputStringAmount2[] = "999999999999";
//	    	char outputString[13 + 1] = { 0 };
//	    	string_addDecimalNumericStrings(outputString, ARRAY_LENGTH(outputString),
//	    inputStringAmount1, inputStringAmount2);
//	    	fprintf(stdout,   "outputString: %s\n", outputString);
//	    fprintf(stdout, "outputString   length: %llu\n", string_length(outputString));
//	    }
//
//
//		 {
//		     uint8_t* amount1 = "987999999";
//		     uint8_t* amount2 = "15478963";
//		     uint8_t resultAmount[50 + 1] = {0};
//		     string_addDecimalNumericStrings(resultAmount, ARRAY_LENGTH(resultAmount), amount1, amount2);
//		     fprintf(stdout, "%s + %s: %s\n", amount1, amount2, resultAmount);
//
//		     uint8_t totalAmount[50 + 1] = {0};
//		     strcpy(totalAmount, resultAmount);
//		     uint8_t* amount3 = "987654789456987456";
//		     string_addDecimalNumericStrings(resultAmount, ARRAY_LENGTH(resultAmount), totalAmount, amount3);
//		     fprintf(stdout, "%s + %s: %s\n", totalAmount, amount3, resultAmount);
//		 }
//		 {
//		     uint8_t* amount1 = "012345678901234567890123456789";
//		     uint8_t* amount2 = "98765432109876543210";
//
//		     uint8_t resultAmount[100 + 1] = {0};
//		     string_addDecimalNumericStrings(resultAmount, ARRAY_LENGTH(resultAmount), amount1, amount2);
//		     fprintf(stdout, "%s + %s: %s\n", amount1, amount2, resultAmount);
//		 }
//
//	}
//		fprintf(stdout, "============================================\n");
//
//		fprintf(stdout, "============================================\n");


//	fprintf(stdout, "============================================\n");
//	{
//		cjosn_test();
//	}






//	fprintf(stdout, "================================================\n");


	//     uint8_t reversedAsciiByteArray[50] = {0};
	//     size_t reversedAsciiByteArrayLength = uint8array_reverse(reversedAsciiByteArray, ARRAY_LENGTH(reversedAsciiByteArray), asciiByteArray, asciiByteArrayLength);
	//     // for (uint8_t i = 1; i <= (reversedAsciiByteArrayLength * 8); i++) {
	//     //     int64_t bitValue = bitwise_uint8Array_getBit(reversedAsciiByteArray, reversedAsciiByteArrayLength, BIT_WISE_BIT_NUMBER(i));
	//     //     if (bitValue < 0) {
	//     //         debug_sendToFileStream(true, __FILE__, __func__, __LINE__, NULL, "error in bit number %d", i);
	//     //         break;
	//     //     } else if (bitValue == true) {
	//     //         fprintf(stdout, "bitNumber %d: %s\n", i, bool_toString(bitValue));
	//     //     } else {
	//     //         // nothing
	//     //     }
	//     // }
	//     uint8_t hexArray[100] = {0};
	//     string_convert_asciistring_to_uint8array(hexArray, ARRAY_LENGTH(hexArray), hexByteArray);
	//     fprintf(stdout, "hexArray: %s\n", hexArray);
	// }

//	fprintf(stdout, "================================================\n");
//		 {
//		     uint8_t* stringOfBitmap = "C4800000180000000000100000000001";
//		     uint8_t bitMapArray[20] = {0};
//		     size_t bitMapArrayLength = string_convert_hexstring_to_uint8array(bitMapArray, ARRAY_LENGTH(bitMapArray), stringOfBitmap);
//		     ////unsignedCharArray_writeAsHexadecimal(stdout, bitMapArray, bitMapArrayLength);
//		     // for (size_t i = 0; i < (8); i++) {
//		     //     int64_t bitValue = bitwise_uint8Array_getBit(&bitMapArray[0], 1, i);
//		     //     if (bitValue < 0) {
//		     //         fprintf(stdout, "Error\n");
//		     //     } else {
//		     //         fprintf(stdout, "bit number %d: %s\n", i, string_boolalpha(bitValue));
//		     //     }
//		     // }
//		     for (size_t i = 1; i <= (bitMapArrayLength * 8); i++) {
//		         int64_t bitValue = bitwise_uint8Array_getBit(bitMapArray, bitMapArrayLength, i - 1);
//		         if (bitValue < 0) {
//		             fprintf(stdout, "Error\n");
//		         } else {
//		             fprintf(stdout, "bit number %d: %s\n", i, string_boolalpha(bitValue));
//		         }
//		     }
//		 }






//	fprintf(stdout, "============================================\n");
//	{
//
//
//
//
//
////		iso8583_t i = {0};
////
////		encodingtype_t enc = ENCODING_TYPE_BCD;
////		i.mti_digits[0] = (enc == ENCODINGTYPE_ASCII) ? byte_nibble_to_hex_char(ISO8583_MTI_VERSION_0_1987,true) : ISO8583_MTI_VERSION_0_1987;
////		i.mti_digits[1] = (enc == ENCODINGTYPE_ASCII) ? byte_nibble_to_hex_char(ISO8583_MTI_CLASS_FEE_COLLOCTION,true) : ISO8583_MTI_CLASS_FEE_COLLOCTION;
////		i.mti_digits[1] = (enc == ENCODINGTYPE_ASCII) ? byte_nibble_to_hex_char(ISO8583_MTI_FUNCTION_REQUEST,true) : ISO8583_MTI_FUNCTION_REQUEST;
////		i.mti_digits[3] = (enc == ENCODINGTYPE_ASCII) ? byte_nibble_to_hex_char(ISO8583_MTI_ORIGIN_ACQUIRER,true) : ISO8583_MTI_ORIGIN_ACQUIRER;
////
////		PRINT_HEX("here mti", i.mti_digits);
////		fprintf(stdout, "%X  %c\n", ISO8583_MTI_VERSION_0_1987, byte_nibble_to_hex_char(ISO8583_MTI_VERSION_0_1987,true));
////		fprintf(stdout, "%X  %c\n", ISO8583_MTI_CLASS_FEE_COLLOCTION, byte_nibble_to_hex_char(ISO8583_MTI_CLASS_FEE_COLLOCTION,true));
////		fprintf(stdout, "%X  %c\n", ISO8583_MTI_FUNCTION_REQUEST, byte_nibble_to_hex_char(ISO8583_MTI_FUNCTION_REQUEST,true));
////		fprintf(stdout, "%X  %c\n", ISO8583_MTI_ORIGIN_ACQUIRER, byte_nibble_to_hex_char(ISO8583_MTI_ORIGIN_ACQUIRER,true));
//
//
//		{
//			bytearray_t* j = bytearray_new_with_capacity(1000);
//			pack_sep_0700(j);
//		    bytearray_debug(j);
//			bytearray_delete(j);
//		}
//		fprintf(stdout, "----------------------------------\n");
//
//		{
//			bytearray_t* j = bytearray_new_with_capacity(1000);
//			unpack_sep_0710(j);
//		    bytearray_debug(j);
//			bytearray_delete(j);
//		}
//
//
//		{
//			uint8_t a[]= {0, 1, 2, 3, 4};
//			arrayview_t(uint8_t, a, ARRAY_LENGTH(a), av_a);
//			ARRAYVIEW_PRINT_HEX("a", "uint8_t", av_a);
//			ARRAYVIEW_PRINT_DEC("a", "uint8_t", av_a);
//
//
//			uint16_t b[]= {0, 1, 2, 3, 4 , 5 , 6};
//			arrayview_t(uint16_t, b, ARRAY_LENGTH(b), av_b);
//			ARRAYVIEW_PRINT_HEX("b", "uint16_t", av_b);
//			ARRAYVIEW_PRINT_DEC("b", "uint16_t", av_b);
//
//
//			uint32_t c[]= {0, 1, 2, 3, 4 , 5 , 6, 7, 8, 9};
//			arrayview_t(uint32_t, c, ARRAY_LENGTH(c), av_c);
//			ARRAYVIEW_PRINT_HEX("c", "uint32_t", av_c);
//			ARRAYVIEW_PRINT_DEC("c", "uint32_t", av_c);
//
//			uint64_t d[]= {0, 1, 2, 3, 4 , 5 , 6, 7, 8, 9, 10, 11, 12};
//			arrayview_t(uint64_t, d, ARRAY_LENGTH(d), av_d);
//			ARRAYVIEW_PRINT_HEX("d", "uint64_t", av_d);
//			ARRAYVIEW_PRINT_DEC("d", "uint64_t", av_d);
//
//			float_t e[] = {0.0, 1.0, 2.0, 3.0, 4.0};
//			arrayview_t(float_t, e, ARRAY_LENGTH(e), av_e);
//			ARRAYVIEW_PRINT_HEX("d", "float_t", av_e);
//			ARRAYVIEW_PRINT_DEC("d", "float_t", av_e);
//
//			double_t f[] = {0.0, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
//			arrayview_t(double_t, f, ARRAY_LENGTH(f), av_f);
//			ARRAYVIEW_PRINT_HEX("f", "double_t", av_f);
//			ARRAYVIEW_PRINT_DEC("f", "double_t", av_f);
//		}
//
//		callback_t g;
//		callback_set(&g, p1);
//		callback_get(&g)("hello");
//		callback_set(&g, p2);
//
//		callback_get(&g)("hello");
//
//	}



//	test_run_all(NULL);


//	cstrview_sample();
//	cstrfixed_sample();


	return 0;
}
