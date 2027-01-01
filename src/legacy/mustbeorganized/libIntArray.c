/*
 * libIntArray.c
 *
 *  Created on: ۲ اکتبر ۲۰۲۳
 *      Author: J.Moslehi
 */
#include <mustbeorganized/DataType.h>
#include <mustbeorganized/libIntArray.h>
#include "uint8array.h"
uint64_t int8Array_copyFromIndexToIndex(int8_t outputSubArray[], uint64_t outputSubArrayLength, int8_t inputArray[], uint64_t inputArrayLength, uint64_t startIndex, uint64_t endIndex) {
    if (!outputSubArray || outputSubArrayLength <= 0 || !inputArray || inputArrayLength <= 0) {
        return 0;
    }
    if ((0 <= startIndex && startIndex <= inputArrayLength) &&
        (0 <= endIndex && endIndex <= inputArrayLength) &&
        (startIndex <= endIndex) &&
        (endIndex - startIndex + 1 <= outputSubArrayLength)) {
        uint64_t length = endIndex - startIndex;
        uint64_t i;
        for (i = 0; i < length; i++) {
            if (outputSubArrayLength) {
                *(outputSubArray + i) = *(inputArray + startIndex + i);
                outputSubArrayLength--;
            } else {
                break;
            }
        }
        return i;
    }
    return 0;
}
uint64_t int8Array_copyFromIndexToLength(int8_t outputSubArray[], uint64_t outputSubArrayLength, int8_t inputArray[], uint64_t inputArrayLength, uint64_t startIndex, uint64_t length) {
    if (!outputSubArray || outputSubArrayLength <= 0 || !inputArray || inputArrayLength <= 0) {
        return 0;
    }
    if ((0 <= startIndex && startIndex <= inputArrayLength) &&    (0 <= length && length <= inputArrayLength) &&        (length <= outputSubArrayLength)) {
        // uint64_t length = endIndex - startIndex ;
        uint64_t i;
        for (i = 0; i < length; i++) {
            if (outputSubArrayLength) {
                *(outputSubArray + i) = *(inputArray + startIndex + i);
                outputSubArrayLength--;
            } else {
                break;
            }
        }
        return i;
    }
    return 0;
}

long long charArray_findFirstIndexOfElement(char inputArray[], long long inputArrayLength, char element) {
    long long indexOfElement = 0;
    while (indexOfElement < inputArrayLength) {
        if (element == *(inputArray + indexOfElement)) {
            return indexOfElement;
        }
        indexOfElement++;
    }
    return -1;
}
long long charArray_findLastIndexOfElement(char inputArray[], long long inputArrayLength, char element) {
    long long indexOfElement = inputArrayLength - 1;
    while (indexOfElement > 0) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;
        }
        indexOfElement--;
    }
    return -1;
}
//must be deleted
long long unsignedCharArray_findFirstIndexOfElement(unsigned char inputArray[], long long inputArrayLength, unsigned char element) {
    long long indexOfElement = 0;
    while (indexOfElement < inputArrayLength) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;
        }
        indexOfElement++;
    }
    return -1;
}
//must be deleted
long long unsignedCharArray_findLastIndexOfElement(unsigned char inputArray[], long long inputArrayLength, unsigned char element) {
    long long indexOfElement = inputArrayLength - 1;
    while (indexOfElement > 0) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;
        }
        indexOfElement--;
    }
    return -1;
}

long long shortArray_findFirstIndexOfElement(short inputArray[], long long inputArrayLength, short element) {
    long long indexOfElement = 0;
    while (indexOfElement < inputArrayLength) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;
        }
        indexOfElement++;
    }
    return -1;
}
long long shortArray_findLastIndexOfElement(short inputArray[], long long inputArrayLength, short element) {
    long long indexOfElement = inputArrayLength - 1;
    while (indexOfElement > 0) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;
        }
        indexOfElement--;
    }
    return -1;
}
long long unsignedShortArray_findFirstIndexOfElement(unsigned short inputArray[], long long inputArrayLength, unsigned short element) {
    long long indexOfElement = 0;
    while (indexOfElement < inputArrayLength) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;
        }
        indexOfElement++;
    }
    return -1;
}
long long unsignedShortArray_findLastIndexOfElement(unsigned short inputArray[], long long inputArrayLength, unsigned short element) {
    long long indexOfElement = inputArrayLength - 1;
    while (indexOfElement > 0) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;
        }
        indexOfElement--;
    }
    return -1;
}
long long intArray_findFirstIndexOfElement(int inputArray[], long long inputArrayLength, int element) {
    long long indexOfElement = 0;
    while (indexOfElement < inputArrayLength) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;
        }
        indexOfElement++;
    }
    return -1;
}
long long intArray_findLastIndexOfElement(int inputArray[], long long inputArrayLength, int element) {
    long long indexOfElement = inputArrayLength - 1;
    while (indexOfElement > 0) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;
        }
        indexOfElement--;
    }
    return -1;
}
long long unsignedIntArray_findFirstIndexOfElement(unsigned int inputArray[], long long inputArrayLength, unsigned int element) {
    long long indexOfElement = 0;
    while (indexOfElement < inputArrayLength) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;
        }
        indexOfElement++;
    }
    return -1;
}
long long unsignedIntArray_findLastIndexOfElement(unsigned int inputArray[], long long inputArrayLength, unsigned int element) {
    long long indexOfElement = inputArrayLength - 1;
    while (indexOfElement > 0) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;
        }
        indexOfElement--;
    }
    return -1;
}
long long longLongArray_findFirstIndexOfElement(long long inputArray[], long long inputArrayLength, long long element) {
    long long indexOfElement = 0;
    while (indexOfElement < inputArrayLength) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;
        }
        indexOfElement++;
    }
    return -1;
}
long long longLongArray_findLastIndexOfElement(long long inputArray[], long long inputArrayLength, long long element) {
    long long indexOfElement = inputArrayLength - 1;
    while (indexOfElement > 0) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;
        }
        indexOfElement--;
    }
    return -1;
}
long long unsignedLongLongArray_findFirstIndexOfElement(unsigned long long inputArray[], long long inputArrayLength, unsigned long long element) {
    long long indexOfElement = 0;
    while (indexOfElement < inputArrayLength) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;
        }
        indexOfElement++;
    }
    return -1;
}
long long unsignedLongLongArray_findLastIndexOfElement(unsigned long long inputArray[], long long inputArrayLength, unsigned long long element) {
    long long indexOfElement = inputArrayLength - 1;
    while (indexOfElement > 0) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;
        }
        indexOfElement--;
    }
    return -1;
}
long long floatArray_findFirstIndexOfElement(float inputArray[], long long inputArrayLength, float element) {
    long long indexOfElement = 0;
    while (indexOfElement < inputArrayLength) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;
        }
        indexOfElement++;
    }
    return -1;
}
long long floatArray_findLastIndexOfElement(float inputArray[], long long inputArrayLength, float element) {
    long long indexOfElement = inputArrayLength - 1;
    while (indexOfElement > 0) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;
        }
        indexOfElement--;
    }
    return -1;
}
long long doubleArray_findFirstIndexOfElement(double inputArray[], long long inputArrayLength, double element) {
    long long indexOfElement = 0;
    while (indexOfElement < inputArrayLength) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;
        }
        indexOfElement++;
    }
    return -1;
}
long long doubleArray_findLastIndexOfElement(double inputArray[], long long inputArrayLength, double element) {
    long long indexOfElement = inputArrayLength - 1;
    while (indexOfElement > 0) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;
        }
        indexOfElement--;
    }
    return -1;
}
long long longDoubleArray_findFirstIndexOfElement(long double inputArray[], long long inputArrayLength, long double element) {
    long long indexOfElement = 0;
    while (indexOfElement < inputArrayLength) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;
        }
        indexOfElement++;
    }
    return -1;
}
long long longDoubleArray_findLastIndexOfElement(long double inputArray[], long long inputArrayLength, long double element) {
    long long indexOfElement = inputArrayLength - 1;
    while (indexOfElement > 0) {
        if (element == inputArray[indexOfElement]) {
            return indexOfElement;
        }
        indexOfElement--;
    }
    return -1;
}































































//===================================================================================================================================
int unsignedCharArray_convertBitArrayToByteArray(unsigned char outputByteArray[], int outputByteArrayLength, unsigned char inputBitArray[], int inputBitArrayLength) {
    if (outputByteArray == NULL) {
        return -1;
    }
    if (outputByteArrayLength == 0) {
        return -2;
    }
    if (inputBitArray == NULL) {
        return -3;
    }
    if (inputBitArrayLength == 0) {
        return -4;
    }
    if (outputByteArrayLength < inputBitArrayLength / 8) {
        return -5;
    }
    int inputBitArrayIndex = 0;
    int outputByteArrayIndex = 0;
    for (inputBitArrayIndex = 0; inputBitArrayIndex < inputBitArrayLength; inputBitArrayIndex++) {
        outputByteArrayIndex = inputBitArrayIndex / 8;
        ////fprintf(stdout, "inputBitArrayIndex: %d, outputByteArrayIndex: %d\n", inputBitArrayIndex, outputByteArrayIndex);
        // fprintf(stdout, "inputBitArray[%3d]: %d\n", inputBitArrayIndex, inputBitArray[inputBitArrayIndex]);
        if (inputBitArray[inputBitArrayIndex] == 1) {
            // outputByteArray[outputByteArrayIndex] |= (1ULL <<  (7 - (inputBitArrayIndex % 8)));
            unsignedChar_setBitValueTo1(&outputByteArray[outputByteArrayIndex], 7 - (inputBitArrayIndex % 8));
        } else {
            // outputByteArray[outputByteArrayIndex] &= ~(1ULL << (7 - (inputBitArrayIndex % 8)));
            unsignedChar_setBitValueTo0(&outputByteArray[outputByteArrayIndex], 7 - (inputBitArrayIndex % 8));
        }
    }
    return 0;
}
int unsignedCharArray_convertByteArrayToBitArray(unsigned char outputBitArray[], int outputBitArrayLength, unsigned char inputByteArray[], int inputByteArrayLength) {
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
    for (inputByteArrayIndex = 0; inputByteArrayIndex < inputByteArrayLength; inputByteArrayIndex++) {
        // fprintf(stdout, "inputByteArrayIndex: %d\n", inputByteArrayIndex);
        for (bitNumber = 0; bitNumber < 8; bitNumber++) {
            outputBitArray[outputBitArrayIndex] = unsignedChar_getBitValue(&inputByteArray[inputByteArrayIndex], 7 - bitNumber);
            outputBitArrayIndex++;
        }
    }
    return 0;
}
void demo_array_convertByteArrayToBitArrayAndViceVersa() {
    int result;
    char byteArray[] = {
        0x00,
        0x11,
        0x22,
        0x33,
        0x44,
        0x55,
        0x66,
        0x77,
        0x88,
        0x99,
        0xAA,
        0xBB,
        0xCC,
        0xDD,
        0xEE,
        0xFF,
    };
    int byteArrayLength = ARRAY_LENGTH(byteArray);
    char bitArray[16 * 8] = {0};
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
//====================================================================================================================
void unsignedCharArray_convertToUnsignedShortArray(unsigned char thisArray[], int thisArrayLength, unsigned short outputArray[], int outputArrayLength) {
    for (int i = 0; i < outputArrayLength; i++) {
        if (unsignedCharArray_getUnsignedShortFromIndex(outputArray + i, thisArray, thisArrayLength, i * sizeof(outputArray[0])) != 0)
            break;
    }
}
void unsignedCharArray_convertToUnsignedIntArray(unsigned char thisArray[], int thisArrayLength, unsigned int outputArray[], int outputArrayLength) {
    for (int i = 0; i < outputArrayLength; i++) {
        if (unsignedCharArray_getUnsignedIntFromIndex(outputArray + i, thisArray, thisArrayLength, i * sizeof(outputArray[0])) != 0)
            break;
    }
}
void unsignedCharArray_convertToUnsignedLongLongArray(unsigned char thisArray[], int thisArrayLength, unsigned long long outputArray[], int outputArrayLength) {
    for (int i = 0; i < outputArrayLength; i++) {
        if (unsignedCharArray_getUnsignedLongLongFromIndex(outputArray + i, thisArray, thisArrayLength, i * sizeof(outputArray[0])) != 0)
            break;
    }
}
void test_unsignedCharArray_convertToUnsignedShortArray() {
    unsigned char arraySample[16] = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};
    unsigned short outputArray[8] = {0};
    unsignedCharArray_convertToUnsignedShortArray(arraySample, ARRAY_LENGTH(arraySample), outputArray, ARRAY_LENGTH(outputArray));
//    unsignedShortArray_writeAsHexadecimal(stdout, outputArray, ARRAY_LENGTH(outputArray));
}
void test_unsignedCharArray_convertToUnsignedIntArray() {
    unsigned char arraySample[16] = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};
    unsigned int outputArray[4] = {0};
    unsignedCharArray_convertToUnsignedIntArray(arraySample, ARRAY_LENGTH(arraySample), outputArray, ARRAY_LENGTH(outputArray));
    //unsignedintArray_writeAsHexadecimal(stdout, outputArray, ARRAY_LENGTH(outputArray));
}
void test_unsignedCharArray_convertToUnsignedLongLongArray() {
    unsigned char arraySample[16] = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};
    unsigned long long outputArray[2] = {0};
    unsignedCharArray_convertToUnsignedLongLongArray(arraySample, ARRAY_LENGTH(arraySample), outputArray, ARRAY_LENGTH(outputArray));
    //unsignedlonglongArray_writeAsHexadecimal(stdout, outputArray, ARRAY_LENGTH(outputArray));
}
//====================================================================================================================
int unsignedCharArray_getUnsignedCharFromIndex(unsigned char *output, unsigned char inputArray[], int inputArrayLength, int inputIndex) {
    if (inputArray == NULL) {
        return -1;
    }
    if (inputArrayLength == 0) {
        return -2;
    }
    if ((0 <= inputIndex) && (inputIndex <= inputArrayLength - sizeof(unsigned char))) {
        *output = (unsigned char)(*(inputArray + inputIndex));
        return 0;
    } else {
        return -3;
    }
}
int unsignedCharArray_getUnsignedShortFromIndex(unsigned short *output, unsigned char inputArray[], int inputArrayLength, int inputIndex) {
    if (inputArray == NULL) {
        return -1;
    }
    if (inputArrayLength == 0) {
        return -2;
    }
    if ((0 <= inputIndex) && (inputIndex <= inputArrayLength - sizeof(unsigned short))) {
        *output = (unsigned short)((((unsigned short)(*(inputArray + inputIndex + 1))) << 0) +
                                   (((unsigned short)(*(inputArray + inputIndex + 0))) << 8));
        return 0;
    } else {
        return -3;
    }
}
int unsignedCharArray_getUnsignedIntFromIndex(unsigned int *output, unsigned char inputArray[], int inputArrayLength, int inputIndex) {
    if (inputArray == NULL) {
        return -1;
    }
    if (inputArrayLength == 0) {
        return -2;
    }
    if ((0 <= inputIndex) && (inputIndex <= inputArrayLength - sizeof(unsigned int))) {
        *output = (unsigned int)((((unsigned int)(*(inputArray + inputIndex + 3))) << 0) +
                                 (((unsigned int)(*(inputArray + inputIndex + 2))) << 8) +
                                 (((unsigned int)(*(inputArray + inputIndex + 1))) << 16) +
                                 (((unsigned int)(*(inputArray + inputIndex + 0))) << 24));
        return 0;
    } else {
        return -3;
    }
}
int unsignedCharArray_getUnsignedLongFromIndex(unsigned long *output, unsigned char inputArray[], int inputArrayLength, int inputIndex) {
    if (inputArray == NULL) {
        return -1;
    }
    if (inputArrayLength == 0) {
        return -2;
    }
    if ((0 <= inputIndex) && (inputIndex <= inputArrayLength - sizeof(unsigned long))) {
        *output = (unsigned int)((((unsigned int)(*(inputArray + inputIndex + 3))) << 0) +
                                 (((unsigned int)(*(inputArray + inputIndex + 2))) << 8) +
                                 (((unsigned int)(*(inputArray + inputIndex + 1))) << 16) +
                                 (((unsigned int)(*(inputArray + inputIndex + 0))) << 24));
        return 0;
    } else {
        return -3;
    }
}
int unsignedCharArray_getUnsignedLongLongFromIndex(unsigned long long *output, unsigned char inputArray[], int inputArrayLength, int inputIndex) {
    if (inputArray == NULL) {
        return -1;
    }
    if (inputArrayLength == 0) {
        return -2;
    }
    if ((0 <= inputIndex) && (inputIndex <= inputArrayLength - sizeof(unsigned long long))) {
        *output =
            (unsigned long long)((((unsigned long long)(*(inputArray + inputIndex + 7))) << 0) +
                                 (((unsigned long long)(*(inputArray + inputIndex + 6))) << 8) +
                                 (((unsigned long long)(*(inputArray + inputIndex + 5))) << 16) +
                                 (((unsigned long long)(*(inputArray + inputIndex + 4))) << 24) +
                                 (((unsigned long long)(*(inputArray + inputIndex + 3))) << 32) +
                                 (((unsigned long long)(*(inputArray + inputIndex + 2))) << 40) +
                                 (((unsigned long long)(*(inputArray + inputIndex + 1))) << 48) +
                                 (((unsigned long long)(*(inputArray + inputIndex + 0))) << 56));
        return 0;
    } else {
        return -3;
    }
}
void unsignedCharArray_setUnsignedShortAtIndex(unsigned char thisArray[], int thisArrayLength, int index, unsigned short input) {
    if (thisArray == NULL) {
        return;
    }
    if (thisArrayLength == 0) {
        return;
    }
    if (0 <= index && index <= thisArrayLength - sizeof(input)) {
        (*(thisArray + index + 0)) = input >> 8;
        (*(thisArray + index + 1)) = input >> 0;
    }
    return;
}
void unsignedCharArray_setUnsignedIntAtIndex(unsigned char thisArray[], int thisArrayLength, int index, unsigned int input) {
    if (thisArray == NULL) {
        return;
    }
    if (thisArrayLength == 0) {
        return;
    }
    if (0 <= index && index <= thisArrayLength - sizeof(input)) {
        (*(thisArray + index + 0)) = input >> 24;
        (*(thisArray + index + 1)) = input >> 16;
        (*(thisArray + index + 2)) = input >> 8;
        (*(thisArray + index + 3)) = input >> 0;
    }
    return;
}
void unsignedCharArray_setUnsignedLongLongAtIndex(unsigned char thisArray[], int thisArrayLength, int index, unsigned long long input) {
    if (thisArray == NULL) {
        return;
    }
    if (thisArrayLength == 0) {
        return;
    }
    if (0 <= index && index <= thisArrayLength - sizeof(input)) {
        (*(thisArray + index + 0)) = input >> 56;
        (*(thisArray + index + 1)) = input >> 48;
        (*(thisArray + index + 2)) = input >> 40;
        (*(thisArray + index + 3)) = input >> 32;
        (*(thisArray + index + 4)) = input >> 24;
        (*(thisArray + index + 5)) = input >> 16;
        (*(thisArray + index + 6)) = input >> 8;
        (*(thisArray + index + 7)) = input >> 0;
    }
    return;
}
short charArray_getShortFromIndex(char thisArray[], int thisArrayLength, int index) {
    if (thisArray == NULL) {
        return 0;
    }
    if (thisArrayLength == 0) {
        return 0;
    }
    if (0 <= index && index <= thisArrayLength - sizeof(short)) {
        return (short)((((short)(*(thisArray + index + 1))) << 0) +
                       (((short)(*(thisArray + index + 0))) << 8));
    }
    return 0;
}
int charArray_getIntFromIndex(char thisArray[], int thisArrayLength, int index) {
    if (thisArray == NULL) {
        return 0;
    }
    if (thisArrayLength == 0) {
        return 0;
    }
    if (0 <= index && index <= thisArrayLength - sizeof(int)) {
        return (int)((((int)(*(thisArray + index + 3))) << 0) +
                     (((int)(*(thisArray + index + 2))) << 8) +
                     (((int)(*(thisArray + index + 1))) << 16) +
                     (((int)(*(thisArray + index + 0))) << 24));
    }
    return 0;
}
long long charArray_getLongLongFromIndex(char thisArray[], int thisArrayLength, int index) {
    if (thisArray == NULL) {
        return 0;
    }
    if (thisArrayLength == 0) {
        return 0;
    }
    if (0 <= index && index <= thisArrayLength - sizeof(long long)) {
        return (long long)((((long long)(*(thisArray + index + 7))) << 0) +
                           (((long long)(*(thisArray + index + 6))) << 8) +
                           (((long long)(*(thisArray + index + 5))) << 16) +
                           (((long long)(*(thisArray + index + 4))) << 24) +
                           (((long long)(*(thisArray + index + 3))) << 32) +
                           (((long long)(*(thisArray + index + 2))) << 40) +
                           (((long long)(*(thisArray + index + 1))) << 48) +
                           (((long long)(*(thisArray + index + 0))) << 56));
    }
    return 0;
}
void charArray_setShortAtIndex(char thisArray[], int thisArrayLength, int index, short input) {
    if (thisArray == NULL) {
        return;
    }
    if (thisArrayLength == 0) {
        return;
    }
    if (0 <= index && index <= thisArrayLength - sizeof(input)) {
        (*(thisArray + index + 0)) = input >> 8;
        (*(thisArray + index + 1)) = input >> 0;
    }
    return;
}
void charArray_setIntAtIndex(char thisArray[], int thisArrayLength, int index, int input) {
    if (thisArray == NULL) {
        return;
    }
    if (thisArrayLength == 0) {
        return;
    }
    if (0 <= index && index <= thisArrayLength - sizeof(input)) {
        (*(thisArray + index + 0)) = input >> 24;
        (*(thisArray + index + 1)) = input >> 16;
        (*(thisArray + index + 2)) = input >> 8;
        (*(thisArray + index + 3)) = input >> 0;
    }
    return;
}
void charArray_setLongLongAtIndex(char thisArray[], int thisArrayLength, int index, long long input) {
    if (thisArray == NULL) {
        return;
    }
    if (thisArrayLength == 0) {
        return;
    }
    if (0 <= index && index <= thisArrayLength - sizeof(input)) {
        (*(thisArray + index + 0)) = input >> 56;
        (*(thisArray + index + 1)) = input >> 48;
        (*(thisArray + index + 2)) = input >> 40;
        (*(thisArray + index + 3)) = input >> 32;
        (*(thisArray + index + 4)) = input >> 24;
        (*(thisArray + index + 5)) = input >> 16;
        (*(thisArray + index + 6)) = input >> 8;
        (*(thisArray + index + 7)) = input >> 0;
    }
    return;
}
void test_unsignedCharArray_getUnsignedCharFromIndex() {
    unsigned char arraySample[16] = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};

    unsigned char outputValue = 0;
    unsignedCharArray_getUnsignedCharFromIndex(&outputValue, arraySample, ARRAY_LENGTH(arraySample), -1);
    fprintf(stdout, "%X\n", outputValue);
    unsignedCharArray_getUnsignedCharFromIndex(&outputValue, arraySample, ARRAY_LENGTH(arraySample), 29);
    fprintf(stdout, "%X\n", outputValue);
    unsignedCharArray_getUnsignedCharFromIndex(&outputValue, arraySample, ARRAY_LENGTH(arraySample), 0);
    fprintf(stdout, "%X\n", outputValue);
    unsignedCharArray_getUnsignedCharFromIndex(&outputValue, arraySample, ARRAY_LENGTH(arraySample), 28);
    fprintf(stdout, "%X\n", outputValue);
    unsignedCharArray_getUnsignedCharFromIndex(&outputValue, arraySample, ARRAY_LENGTH(arraySample), 27);
    fprintf(stdout, "%X\n", outputValue);
}
void test_unsignedCharArray_getUnsignedShortFromIndex() {
    unsigned char arraySample[16] = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};
    ////unsignedCharArray_writeAsHexadecimal(stdout, arraySample, ARRAY_LENGTH(arraySample));
    for (int i = 0; i < ARRAY_LENGTH(arraySample); i++) {
        fprintf(stdout, "index: %d\t\t", i);
        unsigned short shortVariable = 0;
        unsignedCharArray_getUnsignedShortFromIndex(&shortVariable, arraySample, ARRAY_LENGTH(arraySample), i);
        fprintf(stdout, "%04hX\n", shortVariable);
    }
}
void test_unsignedCharArray_getUnsignedIntFromIndex() {
    unsigned char arraySample[16] = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};
    ////unsignedCharArray_writeAsHexadecimal(stdout, arraySample, ARRAY_LENGTH(arraySample));
    for (int i = 0; i < ARRAY_LENGTH(arraySample); i++) {
        fprintf(stdout, "index: %d\t\t", i);
        unsigned int intVariable = 0;
        unsignedCharArray_getUnsignedIntFromIndex(&intVariable, arraySample, ARRAY_LENGTH(arraySample), i);
        fprintf(stdout, "%08X\n", intVariable);
    }
}
void test_unsignedCharArray_getUnsignedLongLongFromIndex() {
    unsigned char arraySample[16] = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE, 0xFF};
    ////unsignedCharArray_writeAsHexadecimal(stdout, arraySample, ARRAY_LENGTH(arraySample));
    for (int i = 0; i < ARRAY_LENGTH(arraySample); i++) {
        fprintf(stdout, "index: %d\t\t", i);
        unsigned long long longLongVariable = 0;
        unsignedCharArray_getUnsignedLongLongFromIndex(&longLongVariable, arraySample, ARRAY_LENGTH(arraySample), i);
        fprintf(stdout, "%016llX\n", longLongVariable);
    }
}
void test_unsignedCharArray_setUnsignedShortAtIndex() {
    unsigned char arraySample[16] = {0};
    ////unsignedCharArray_writeAsHexadecimal(stdout, arraySample, ARRAY_LENGTH(arraySample));

    int index;
    unsigned short input = 0x0000;

    index = 0;
    input = 0x0011;
    unsignedCharArray_setUnsignedShortAtIndex(arraySample, ARRAY_LENGTH(arraySample), index, input);

    index += sizeof(input);
    input = 0x2233;
    unsignedCharArray_setUnsignedShortAtIndex(arraySample, ARRAY_LENGTH(arraySample), index, input);

    index += sizeof(input);
    input = 0x4455;
    unsignedCharArray_setUnsignedShortAtIndex(arraySample, ARRAY_LENGTH(arraySample), index, input);

    index += sizeof(input);
    input = 0x6677;
    unsignedCharArray_setUnsignedShortAtIndex(arraySample, ARRAY_LENGTH(arraySample), index, input);

    index += sizeof(input);
    input = 0x8899;
    unsignedCharArray_setUnsignedShortAtIndex(arraySample, ARRAY_LENGTH(arraySample), index, input);

    index += sizeof(input);
    input = 0xAABB;
    unsignedCharArray_setUnsignedShortAtIndex(arraySample, ARRAY_LENGTH(arraySample), index, input);

    index += sizeof(input);
    input = 0xCCDD;
    unsignedCharArray_setUnsignedShortAtIndex(arraySample, ARRAY_LENGTH(arraySample), index, input);

    index += sizeof(input);
    input = 0xEEFF;
    unsignedCharArray_setUnsignedShortAtIndex(arraySample, ARRAY_LENGTH(arraySample), index, input);

    ////unsignedCharArray_writeAsHexadecimal(stdout, arraySample, ARRAY_LENGTH(arraySample));
}
void test_unsignedCharArray_setUnsignedIntAtIndex() {
    unsigned char arraySample[16] = {0};
    ////unsignedCharArray_writeAsHexadecimal(stdout, arraySample, ARRAY_LENGTH(arraySample));

    int index;
    unsigned int input = 0x00000000;

    index = 0;
    input = 0x00112233;
    unsignedCharArray_setUnsignedIntAtIndex(arraySample, ARRAY_LENGTH(arraySample), index, input);

    index += sizeof(input);
    input = 0x44556677;
    unsignedCharArray_setUnsignedIntAtIndex(arraySample, ARRAY_LENGTH(arraySample), index, input);

    index += sizeof(input);
    input = 0x8899AABB;
    unsignedCharArray_setUnsignedIntAtIndex(arraySample, ARRAY_LENGTH(arraySample), index, input);

    index += sizeof(input);
    input = 0xCCDDEEFF;
    unsignedCharArray_setUnsignedIntAtIndex(arraySample, ARRAY_LENGTH(arraySample), index, input);

    ////unsignedCharArray_writeAsHexadecimal(stdout, arraySample, ARRAY_LENGTH(arraySample));
}
void test_unsignedCharArray_setUnsignedLongLongAtIndex() {
    unsigned char arraySample[16] = {0};
    ////unsignedCharArray_writeAsHexadecimal(stdout, arraySample, ARRAY_LENGTH(arraySample));

    int index;
    unsigned long long input = 0x0000000000000000;

    index = 0;
    input = 0x0011223344556677;
    unsignedCharArray_setUnsignedLongLongAtIndex(arraySample, ARRAY_LENGTH(arraySample), index, input);

    index += sizeof(input);
    input = 0x8899AABBCCDDEEFF;
    unsignedCharArray_setUnsignedLongLongAtIndex(arraySample, ARRAY_LENGTH(arraySample), index, input);

    ////unsignedCharArray_writeAsHexadecimal(stdout, arraySample, ARRAY_LENGTH(arraySample));
}
//====================================================================================================================
long long charArray_getElementIndexBySearchBinary(char inputSortedArray[], long long inputSortedArrayLength, char element) {
    long long lowerBound = 0;
    long long upperBound = inputSortedArrayLength - 1;
    long long midPoint = -1;
    long long comparisons = 0;
    long long index = -1;
    while (lowerBound <= upperBound) {
        // printf("Comparison %d\n" , (comparisons +1) );
        // printf("lowerBound : %d, inputSortedArray[%d] = %d\n",lowerBound,lowerBound, inputSortedArray[lowerBound]);
        // printf("upperBound : %d, inputSortedArray[%d] = %d\n",upperBound,upperBound, inputSortedArray[upperBound]);
        comparisons++;

        // compute the mid point
        // midPoint = (lowerBound + upperBound) / 2;
        midPoint = lowerBound + (upperBound - lowerBound) / 2;

        // element found
        if (inputSortedArray[midPoint] == element) {
            index = midPoint;
            break;
        } else {
            // if element is larger
            if (inputSortedArray[midPoint] < element) {
                // element is in upper half
                lowerBound = midPoint + 1;
            } else {  // element is smaller
                // element is in lower half
                upperBound = midPoint - 1;
            }
        }
    }
    // printf("Total comparisons made: %d\n" , comparisons);
    return index;
}
long long unsignedCharArray_getElementIndexBySearchBinary(unsigned char inputSortedArray[], long long inputSortedArrayLength, unsigned char element) {
    long long lowerBound = 0;
    long long upperBound = inputSortedArrayLength - 1;
    long long midPoint = -1;
    long long comparisons = 0;
    long long index = -1;
    while (lowerBound <= upperBound) {
        // printf("Comparison %d\n" , (comparisons +1) );
        // printf("lowerBound : %d, inputSortedArray[%d] = %d\n",lowerBound,lowerBound, inputSortedArray[lowerBound]);
        // printf("upperBound : %d, inputSortedArray[%d] = %d\n",upperBound,upperBound, inputSortedArray[upperBound]);
        comparisons++;

        // compute the mid point
        // midPoint = (lowerBound + upperBound) / 2;
        midPoint = lowerBound + (upperBound - lowerBound) / 2;

        // element found
        if (inputSortedArray[midPoint] == element) {
            index = midPoint;
            break;
        } else {
            // if element is larger
            if (inputSortedArray[midPoint] < element) {
                // element is in upper half
                lowerBound = midPoint + 1;
            } else {  // element is smaller
                // element is in lower half
                upperBound = midPoint - 1;
            }
        }
    }
    // printf("Total comparisons made: %d\n" , comparisons);
    return index;
}
long long shortArray_getElementIndexBySearchBinary(short inputSortedArray[], long long inputSortedArrayLength, short element) {
    long long lowerBound = 0;
    long long upperBound = inputSortedArrayLength - 1;
    long long midPoint = -1;
    long long comparisons = 0;
    long long index = -1;
    while (lowerBound <= upperBound) {
        // printf("Comparison %d\n" , (comparisons +1) );
        // printf("lowerBound : %d, inputSortedArray[%d] = %d\n",lowerBound,lowerBound, inputSortedArray[lowerBound]);
        // printf("upperBound : %d, inputSortedArray[%d] = %d\n",upperBound,upperBound, inputSortedArray[upperBound]);
        comparisons++;

        // compute the mid point
        // midPoint = (lowerBound + upperBound) / 2;
        midPoint = lowerBound + (upperBound - lowerBound) / 2;

        // element found
        if (inputSortedArray[midPoint] == element) {
            index = midPoint;
            break;
        } else {
            // if element is larger
            if (inputSortedArray[midPoint] < element) {
                // element is in upper half
                lowerBound = midPoint + 1;
            } else {  // element is smaller
                // element is in lower half
                upperBound = midPoint - 1;
            }
        }
    }
    // printf("Total comparisons made: %d\n" , comparisons);
    return index;
}
long long unsignedShortArray_getElementIndexBySearchBinary(unsigned short inputSortedArray[], long long inputSortedArrayLength, unsigned short element) {
    long long lowerBound = 0;
    long long upperBound = inputSortedArrayLength - 1;
    long long midPoint = -1;
    long long comparisons = 0;
    long long index = -1;
    while (lowerBound <= upperBound) {
        // printf("Comparison %d\n" , (comparisons +1) );
        // printf("lowerBound : %d, inputSortedArray[%d] = %d\n",lowerBound,lowerBound, inputSortedArray[lowerBound]);
        // printf("upperBound : %d, inputSortedArray[%d] = %d\n",upperBound,upperBound, inputSortedArray[upperBound]);
        comparisons++;

        // compute the mid point
        // midPoint = (lowerBound + upperBound) / 2;
        midPoint = lowerBound + (upperBound - lowerBound) / 2;

        // element found
        if (inputSortedArray[midPoint] == element) {
            index = midPoint;
            break;
        } else {
            // if element is larger
            if (inputSortedArray[midPoint] < element) {
                // element is in upper half
                lowerBound = midPoint + 1;
            } else {  // element is smaller
                // element is in lower half
                upperBound = midPoint - 1;
            }
        }
    }
    // printf("Total comparisons made: %d\n" , comparisons);
    return index;
}
long long intArray_getElementIndexBySearchBinary(int inputSortedArray[], long long inputSortedArrayLength, int element) {
    long long lowerBound = 0;
    long long upperBound = inputSortedArrayLength - 1;
    long long midPoint = -1;
    long long comparisons = 0;
    long long index = -1;
    while (lowerBound <= upperBound) {
        // printf("Comparison %d\n" , (comparisons +1) );
        // printf("lowerBound : %d, inputSortedArray[%d] = %d\n",lowerBound,lowerBound, inputSortedArray[lowerBound]);
        // printf("upperBound : %d, inputSortedArray[%d] = %d\n",upperBound,upperBound, inputSortedArray[upperBound]);
        comparisons++;

        // compute the mid point
        // midPoint = (lowerBound + upperBound) / 2;
        midPoint = lowerBound + (upperBound - lowerBound) / 2;

        // element found
        if (inputSortedArray[midPoint] == element) {
            index = midPoint;
            break;
        } else {
            // if element is larger
            if (inputSortedArray[midPoint] < element) {
                // element is in upper half
                lowerBound = midPoint + 1;
            } else {  // element is smaller
                // element is in lower half
                upperBound = midPoint - 1;
            }
        }
    }
    // printf("Total comparisons made: %d\n" , comparisons);
    return index;
}
long long unsignedIntArray_getElementIndexBySearchBinary(unsigned int inputSortedArray[], long long inputSortedArrayLength, unsigned int element) {
    long long lowerBound = 0;
    long long upperBound = inputSortedArrayLength - 1;
    long long midPoint = -1;
    long long comparisons = 0;
    long long index = -1;
    while (lowerBound <= upperBound) {
        // printf("Comparison %d\n" , (comparisons +1) );
        // printf("lowerBound : %d, inputSortedArray[%d] = %d\n",lowerBound,lowerBound, inputSortedArray[lowerBound]);
        // printf("upperBound : %d, inputSortedArray[%d] = %d\n",upperBound,upperBound, inputSortedArray[upperBound]);
        comparisons++;

        // compute the mid point
        // midPoint = (lowerBound + upperBound) / 2;
        midPoint = lowerBound + (upperBound - lowerBound) / 2;

        // element found
        if (inputSortedArray[midPoint] == element) {
            index = midPoint;
            break;
        } else {
            // if element is larger
            if (inputSortedArray[midPoint] < element) {
                // element is in upper half
                lowerBound = midPoint + 1;
            } else {  // element is smaller
                // element is in lower half
                upperBound = midPoint - 1;
            }
        }
    }
    // printf("Total comparisons made: %d\n" , comparisons);
    return index;
}
long long longLongArray_getElementIndexBySearchBinary(long long inputSortedArray[], long long inputSortedArrayLength, long long element) {
    long long lowerBound = 0;
    long long upperBound = inputSortedArrayLength - 1;
    long long midPoint = -1;
    long long comparisons = 0;
    long long index = -1;
    while (lowerBound <= upperBound) {
        // printf("Comparison %d\n" , (comparisons +1) );
        // printf("lowerBound : %d, inputSortedArray[%d] = %d\n",lowerBound,lowerBound, inputSortedArray[lowerBound]);
        // printf("upperBound : %d, inputSortedArray[%d] = %d\n",upperBound,upperBound, inputSortedArray[upperBound]);
        comparisons++;

        // compute the mid point
        // midPoint = (lowerBound + upperBound) / 2;
        midPoint = lowerBound + (upperBound - lowerBound) / 2;

        // element found
        if (inputSortedArray[midPoint] == element) {
            index = midPoint;
            break;
        } else {
            // if element is larger
            if (inputSortedArray[midPoint] < element) {
                // element is in upper half
                lowerBound = midPoint + 1;
            } else {  // element is smaller
                // element is in lower half
                upperBound = midPoint - 1;
            }
        }
    }
    // printf("Total comparisons made: %d\n" , comparisons);
    return index;
}
long long unsignedLongLongArray_getElementIndexBySearchBinary(unsigned long long inputSortedArray[], long long inputSortedArrayLength, unsigned long long element) {
    long long lowerBound = 0;
    long long upperBound = inputSortedArrayLength - 1;
    long long midPoint = -1;
    long long comparisons = 0;
    long long index = -1;
    while (lowerBound <= upperBound) {
        // printf("Comparison %d\n" , (comparisons +1) );
        // printf("lowerBound : %d, inputSortedArray[%d] = %d\n",lowerBound,lowerBound, inputSortedArray[lowerBound]);
        // printf("upperBound : %d, inputSortedArray[%d] = %d\n",upperBound,upperBound, inputSortedArray[upperBound]);
        comparisons++;

        // compute the mid point
        // midPoint = (lowerBound + upperBound) / 2;
        midPoint = lowerBound + (upperBound - lowerBound) / 2;

        // element found
        if (inputSortedArray[midPoint] == element) {
            index = midPoint;
            break;
        } else {
            // if element is larger
            if (inputSortedArray[midPoint] < element) {
                // element is in upper half
                lowerBound = midPoint + 1;
            } else {  // element is smaller
                // element is in lower half
                upperBound = midPoint - 1;
            }
        }
    }
    // printf("Total comparisons made: %d\n" , comparisons);
    return index;
}
long long floatArray_getElementIndexBySearchBinary(float inputSortedArray[], long long inputSortedArrayLength, float element) {
    long long lowerBound = 0;
    long long upperBound = inputSortedArrayLength - 1;
    long long midPoint = -1;
    long long comparisons = 0;
    long long index = -1;
    while (lowerBound <= upperBound) {
        // printf("Comparison %d\n" , (comparisons +1) );
        // printf("lowerBound : %d, inputSortedArray[%d] = %d\n",lowerBound,lowerBound, inputSortedArray[lowerBound]);
        // printf("upperBound : %d, inputSortedArray[%d] = %d\n",upperBound,upperBound, inputSortedArray[upperBound]);
        comparisons++;

        // compute the mid point
        // midPoint = (lowerBound + upperBound) / 2;
        midPoint = lowerBound + (upperBound - lowerBound) / 2;

        // element found
        if (inputSortedArray[midPoint] == element) {
            index = midPoint;
            break;
        } else {
            // if element is larger
            if (inputSortedArray[midPoint] < element) {
                // element is in upper half
                lowerBound = midPoint + 1;
            } else {  // element is smaller
                // element is in lower half
                upperBound = midPoint - 1;
            }
        }
    }
    // printf("Total comparisons made: %d\n" , comparisons);
    return index;
}
long long doubleArray_getElementIndexBySearchBinary(double inputSortedArray[], long long inputSortedArrayLength, double element) {
    long long lowerBound = 0;
    long long upperBound = inputSortedArrayLength - 1;
    long long midPoint = -1;
    long long comparisons = 0;
    long long index = -1;
    while (lowerBound <= upperBound) {
        // printf("Comparison %d\n" , (comparisons +1) );
        // printf("lowerBound : %d, inputSortedArray[%d] = %d\n",lowerBound,lowerBound, inputSortedArray[lowerBound]);
        // printf("upperBound : %d, inputSortedArray[%d] = %d\n",upperBound,upperBound, inputSortedArray[upperBound]);
        comparisons++;

        // compute the mid point
        // midPoint = (lowerBound + upperBound) / 2;
        midPoint = lowerBound + (upperBound - lowerBound) / 2;

        // element found
        if (inputSortedArray[midPoint] == element) {
            index = midPoint;
            break;
        } else {
            // if element is larger
            if (inputSortedArray[midPoint] < element) {
                // element is in upper half
                lowerBound = midPoint + 1;
            } else {  // element is smaller
                // element is in lower half
                upperBound = midPoint - 1;
            }
        }
    }
    // printf("Total comparisons made: %d\n" , comparisons);
    return index;
}
long long longDoubleArray_getElementIndexBySearchBinary(long double inputSortedArray[], long long inputSortedArrayLength, long double element) {
    long long lowerBound = 0;
    long long upperBound = inputSortedArrayLength - 1;
    long long midPoint = -1;
    long long comparisons = 0;
    long long index = -1;
    while (lowerBound <= upperBound) {
        // printf("Comparison %d\n" , (comparisons +1) );
        // printf("lowerBound : %d, inputSortedArray[%d] = %d\n",lowerBound,lowerBound, inputSortedArray[lowerBound]);
        // printf("upperBound : %d, inputSortedArray[%d] = %d\n",upperBound,upperBound, inputSortedArray[upperBound]);
        comparisons++;

        // compute the mid point
        // midPoint = (lowerBound + upperBound) / 2;
        midPoint = lowerBound + (upperBound - lowerBound) / 2;

        // element found
        if (inputSortedArray[midPoint] == element) {
            index = midPoint;
            break;
        } else {
            // if element is larger
            if (inputSortedArray[midPoint] < element) {
                // element is in upper half
                lowerBound = midPoint + 1;
            } else {  // element is smaller
                // element is in lower half
                upperBound = midPoint - 1;
            }
        }
    }
    // printf("Total comparisons made: %d\n" , comparisons);
    return index;
}
void test_array_getElementIndexBySearchBinary() {
    long long index = -1;
    {
        char sortedArray[20] = {1, 2, 3, 4, 6, 7, 9, 11, 12, 14, 15, 16, 17, 19, 33, 34, 43, 45, 55, 66};
        char element = 55;
        index = charArray_getElementIndexBySearchBinary(sortedArray, ARRAY_LENGTH(sortedArray), element);
        if (index != -1) {
            fprintf(stdout, "element found in: %lld\n", index);
        } else {
            fprintf(stdout, "element not found\n");
        }
    }

    {
        short sortedArray[20] = {1, 2, 3, 4, 6, 7, 9, 11, 12, 14, 15, 16, 17, 19, 33, 34, 43, 45, 55, 66};
        short element = 55;
        index = shortArray_getElementIndexBySearchBinary(sortedArray, ARRAY_LENGTH(sortedArray), element);
        if (index != -1) {
            fprintf(stdout, "element found in: %lld\n", index);
        } else {
            fprintf(stdout, "element not found\n");
        }
    }

    {
        int sortedArray[20] = {1, 2, 3, 4, 6, 7, 9, 11, 12, 14, 15, 16, 17, 19, 33, 34, 43, 45, 55, 66};
        int element = 55;
        index = intArray_getElementIndexBySearchBinary(sortedArray, ARRAY_LENGTH(sortedArray), element);
        if (index != -1) {
            fprintf(stdout, "element found in: %lld\n", index);
        } else {
            fprintf(stdout, "element not found\n");
        }
    }

    {
        long long sortedArray[20] = {1, 2, 3, 4, 6, 7, 9, 11, 12, 14, 15, 16, 17, 19, 33, 34, 43, 45, 55, 66};
        long long element = 55;
        index = longLongArray_getElementIndexBySearchBinary(sortedArray, ARRAY_LENGTH(sortedArray), element);
        if (index != -1) {
            fprintf(stdout, "element found in: %lld\n", index);
        } else {
            fprintf(stdout, "element not found\n");
        }
    }

    {
        float sortedArray[20] = {1, 2, 3, 4, 6, 7, 9, 11, 12, 14, 15, 16, 17, 19, 33, 34, 43, 45, 55, 66};
        float element = 55;
        index = floatArray_getElementIndexBySearchBinary(sortedArray, ARRAY_LENGTH(sortedArray), element);
        if (index != -1) {
            fprintf(stdout, "element found in: %lld\n", index);
        } else {
            fprintf(stdout, "element not found\n");
        }
    }

    {
        double sortedArray[20] = {1, 2, 3, 4, 6, 7, 9, 11, 12, 14, 15, 16, 17, 19, 33, 34, 43, 45, 55, 66};
        double element = 55;
        index = doubleArray_getElementIndexBySearchBinary(sortedArray, ARRAY_LENGTH(sortedArray), element);
        if (index != -1) {
            fprintf(stdout, "element found in: %lld\n", index);
        } else {
            fprintf(stdout, "element not found\n");
        }
    }

    {
        long double sortedArray[20] = {1, 2, 3, 4, 6, 7, 9, 11, 12, 14, 15, 16, 17, 19, 33, 34, 43, 45, 55, 66};
        double element = 55;
        index = longDoubleArray_getElementIndexBySearchBinary(sortedArray, ARRAY_LENGTH(sortedArray), element);
        if (index != -1) {
            fprintf(stdout, "element found in: %lld\n", index);
        } else {
            fprintf(stdout, "element not found\n");
        }
    }
}
//========================================================================================
void charArray_sortByBubble(char inputArray[], long long inputArrayLength) {
    char temp;

    long long i;
    long long j;
    unsigned char swapped = 0;
    // loop through all elements
    for (i = 0; i < inputArrayLength - 1; i++) {
        swapped = 0;

        // loop through elements falling ahead
        for (j = 0; j < inputArrayLength - 1 - i; j++) {
            // printf("     Items compared: [ %d, %d ] ", inputArray[j],inputArray[j+1]);

            // check if next number is lesser than current no
            //   swap the elements.
            //  (Bubble up the highest number)

            if (inputArray[j] > inputArray[j + 1]) {
                temp = inputArray[j];
                inputArray[j] = inputArray[j + 1];
                inputArray[j + 1] = temp;

                swapped = 1;
                // printf(" => swapped [%d, %d]\n",inputArray[j],inputArray[j+1]);
            } else {
                // printf(" => not swapped\n");
            }
        }

        // if no number was swapped that means
        //   array is sorted now, break the loop.
        if (!swapped) {
            break;
        }
        // printf("Iteration %d#: ",(i+1));
    }
}
void unsignedCharArray_sortByBubble(unsigned char inputArray[], long long inputArrayLength) {
    unsigned char temp;

    long long i;
    long long j;
    unsigned char swapped = 0;
    // loop through all elements
    for (i = 0; i < inputArrayLength - 1; i++) {
        swapped = 0;

        // loop through elements falling ahead
        for (j = 0; j < inputArrayLength - 1 - i; j++) {
            // printf("     Items compared: [ %d, %d ] ", inputArray[j],inputArray[j+1]);

            // check if next number is lesser than current no
            //   swap the elements.
            //  (Bubble up the highest number)

            if (inputArray[j] > inputArray[j + 1]) {
                temp = inputArray[j];
                inputArray[j] = inputArray[j + 1];
                inputArray[j + 1] = temp;

                swapped = 1;
                // printf(" => swapped [%d, %d]\n",inputArray[j],inputArray[j+1]);
            } else {
                // printf(" => not swapped\n");
            }
        }

        // if no number was swapped that means
        //   array is sorted now, break the loop.
        if (!swapped) {
            break;
        }
        // printf("Iteration %d#: ",(i+1));
    }
}
void shortArray_sortByBubble(short inputArray[], long long inputArrayLength) {
    short temp;

    long long i;
    long long j;
    unsigned char swapped = 0;
    // loop through all elements
    for (i = 0; i < inputArrayLength - 1; i++) {
        swapped = 0;

        // loop through elements falling ahead
        for (j = 0; j < inputArrayLength - 1 - i; j++) {
            // printf("     Items compared: [ %d, %d ] ", inputArray[j],inputArray[j+1]);

            // check if next number is lesser than current no
            //   swap the elements.
            //  (Bubble up the highest number)

            if (inputArray[j] > inputArray[j + 1]) {
                temp = inputArray[j];
                inputArray[j] = inputArray[j + 1];
                inputArray[j + 1] = temp;

                swapped = 1;
                // printf(" => swapped [%d, %d]\n",inputArray[j],inputArray[j+1]);
            } else {
                // printf(" => not swapped\n");
            }
        }

        // if no number was swapped that means
        //   array is sorted now, break the loop.
        if (!swapped) {
            break;
        }
        // printf("Iteration %d#: ",(i+1));
    }
}
void unsignedShortArray_sortByBubble(unsigned short inputArray[], long long inputArrayLength) {
    unsigned short temp;

    long long i;
    long long j;
    unsigned char swapped = 0;
    // loop through all elements
    for (i = 0; i < inputArrayLength - 1; i++) {
        swapped = 0;

        // loop through elements falling ahead
        for (j = 0; j < inputArrayLength - 1 - i; j++) {
            // printf("     Items compared: [ %d, %d ] ", inputArray[j],inputArray[j+1]);

            // check if next number is lesser than current no
            //   swap the elements.
            //  (Bubble up the highest number)

            if (inputArray[j] > inputArray[j + 1]) {
                temp = inputArray[j];
                inputArray[j] = inputArray[j + 1];
                inputArray[j + 1] = temp;

                swapped = 1;
                // printf(" => swapped [%d, %d]\n",inputArray[j],inputArray[j+1]);
            } else {
                // printf(" => not swapped\n");
            }
        }

        // if no number was swapped that means
        //   array is sorted now, break the loop.
        if (!swapped) {
            break;
        }
        // printf("Iteration %d#: ",(i+1));
    }
}
void intArray_sortByBubble(int inputArray[], long long inputArrayLength) {
    int temp;

    long long i;
    long long j;
    unsigned char swapped = 0;
    // loop through all elements
    for (i = 0; i < inputArrayLength - 1; i++) {
        swapped = 0;

        // loop through elements falling ahead
        for (j = 0; j < inputArrayLength - 1 - i; j++) {
            // printf("     Items compared: [ %d, %d ] ", inputArray[j],inputArray[j+1]);

            // check if next number is lesser than current no
            //   swap the elements.
            //  (Bubble up the highest number)

            if (inputArray[j] > inputArray[j + 1]) {
                temp = inputArray[j];
                inputArray[j] = inputArray[j + 1];
                inputArray[j + 1] = temp;

                swapped = 1;
                // printf(" => swapped [%d, %d]\n",inputArray[j],inputArray[j+1]);
            } else {
                // printf(" => not swapped\n");
            }
        }

        // if no number was swapped that means
        //   array is sorted now, break the loop.
        if (!swapped) {
            break;
        }
        // printf("Iteration %d#: ",(i+1));
    }
}
void unsignedIntArray_sortByBubble(unsigned int inputArray[], long long inputArrayLength) {
    unsigned int temp;

    long long i;
    long long j;
    unsigned char swapped = 0;
    // loop through all elements
    for (i = 0; i < inputArrayLength - 1; i++) {
        swapped = 0;

        // loop through elements falling ahead
        for (j = 0; j < inputArrayLength - 1 - i; j++) {
            // printf("     Items compared: [ %d, %d ] ", inputArray[j],inputArray[j+1]);

            // check if next number is lesser than current no
            //   swap the elements.
            //  (Bubble up the highest number)

            if (inputArray[j] > inputArray[j + 1]) {
                temp = inputArray[j];
                inputArray[j] = inputArray[j + 1];
                inputArray[j + 1] = temp;

                swapped = 1;
                // printf(" => swapped [%d, %d]\n",inputArray[j],inputArray[j+1]);
            } else {
                // printf(" => not swapped\n");
            }
        }

        // if no number was swapped that means
        //   array is sorted now, break the loop.
        if (!swapped) {
            break;
        }
        // printf("Iteration %d#: ",(i+1));
    }
}
void longLongArray_sortByBubble(long long inputArray[], long long inputArrayLength) {
    long long temp;

    long long i;
    long long j;
    unsigned char swapped = 0;
    // loop through all elements
    for (i = 0; i < inputArrayLength - 1; i++) {
        swapped = 0;

        // loop through elements falling ahead
        for (j = 0; j < inputArrayLength - 1 - i; j++) {
            // printf("     Items compared: [ %d, %d ] ", inputArray[j],inputArray[j+1]);

            // check if next number is lesser than current no
            //   swap the elements.
            //  (Bubble up the highest number)

            if (inputArray[j] > inputArray[j + 1]) {
                temp = inputArray[j];
                inputArray[j] = inputArray[j + 1];
                inputArray[j + 1] = temp;

                swapped = 1;
                // printf(" => swapped [%d, %d]\n",inputArray[j],inputArray[j+1]);
            } else {
                // printf(" => not swapped\n");
            }
        }

        // if no number was swapped that means
        //   array is sorted now, break the loop.
        if (!swapped) {
            break;
        }
        // printf("Iteration %d#: ",(i+1));
    }
}
void unsignedLongLongArray_sortByBubble(unsigned long long inputArray[], long long inputArrayLength) {
    unsigned long long temp;

    long long i;
    long long j;
    unsigned char swapped = 0;
    // loop through all elements
    for (i = 0; i < inputArrayLength - 1; i++) {
        swapped = 0;

        // loop through elements falling ahead
        for (j = 0; j < inputArrayLength - 1 - i; j++) {
            // printf("     Items compared: [ %d, %d ] ", inputArray[j],inputArray[j+1]);

            // check if next number is lesser than current no
            //   swap the elements.
            //  (Bubble up the highest number)

            if (inputArray[j] > inputArray[j + 1]) {
                temp = inputArray[j];
                inputArray[j] = inputArray[j + 1];
                inputArray[j + 1] = temp;

                swapped = 1;
                // printf(" => swapped [%d, %d]\n",inputArray[j],inputArray[j+1]);
            } else {
                // printf(" => not swapped\n");
            }
        }

        // if no number was swapped that means
        //   array is sorted now, break the loop.
        if (!swapped) {
            break;
        }
        // printf("Iteration %d#: ",(i+1));
    }
}
void floatArray_sortByBubble(float inputArray[], long long inputArrayLength) {
    float temp;

    long long i;
    long long j;
    unsigned char swapped = 0;
    // loop through all elements
    for (i = 0; i < inputArrayLength - 1; i++) {
        swapped = 0;

        // loop through elements falling ahead
        for (j = 0; j < inputArrayLength - 1 - i; j++) {
            // printf("     Items compared: [ %d, %d ] ", inputArray[j],inputArray[j+1]);

            // check if next number is lesser than current no
            //   swap the elements.
            //  (Bubble up the highest number)

            if (inputArray[j] > inputArray[j + 1]) {
                temp = inputArray[j];
                inputArray[j] = inputArray[j + 1];
                inputArray[j + 1] = temp;

                swapped = 1;
                // printf(" => swapped [%d, %d]\n",inputArray[j],inputArray[j+1]);
            } else {
                // printf(" => not swapped\n");
            }
        }

        // if no number was swapped that means
        //   array is sorted now, break the loop.
        if (!swapped) {
            break;
        }
        // printf("Iteration %d#: ",(i+1));
    }
}
void doubleArray_sortByBubble(double inputArray[], long long inputArrayLength) {
    double temp;

    long long i;
    long long j;
    unsigned char swapped = 0;
    // loop through all elements
    for (i = 0; i < inputArrayLength - 1; i++) {
        swapped = 0;

        // loop through elements falling ahead
        for (j = 0; j < inputArrayLength - 1 - i; j++) {
            // printf("     Items compared: [ %d, %d ] ", inputArray[j],inputArray[j+1]);

            // check if next number is lesser than current no
            //   swap the elements.
            //  (Bubble up the highest number)

            if (inputArray[j] > inputArray[j + 1]) {
                temp = inputArray[j];
                inputArray[j] = inputArray[j + 1];
                inputArray[j + 1] = temp;

                swapped = 1;
                // printf(" => swapped [%d, %d]\n",inputArray[j],inputArray[j+1]);
            } else {
                // printf(" => not swapped\n");
            }
        }

        // if no number was swapped that means
        //   array is sorted now, break the loop.
        if (!swapped) {
            break;
        }
        // printf("Iteration %d#: ",(i+1));
    }
}
void longDoubleArray_sortByBubble(long double inputArray[], long long inputArrayLength) {
    long double temp;

    long long i;
    long long j;
    unsigned char swapped = 0;
    // loop through all elements
    for (i = 0; i < inputArrayLength - 1; i++) {
        swapped = 0;

        // loop through elements falling ahead
        for (j = 0; j < inputArrayLength - 1 - i; j++) {
            // printf("     Items compared: [ %d, %d ] ", inputArray[j],inputArray[j+1]);

            // check if next number is lesser than current no
            //   swap the elements.
            //  (Bubble up the highest number)

            if (inputArray[j] > inputArray[j + 1]) {
                temp = inputArray[j];
                inputArray[j] = inputArray[j + 1];
                inputArray[j + 1] = temp;

                swapped = 1;
                // printf(" => swapped [%d, %d]\n",inputArray[j],inputArray[j+1]);
            } else {
                // printf(" => not swapped\n");
            }
        }

        // if no number was swapped that means
        //   array is sorted now, break the loop.
        if (!swapped) {
            break;
        }
        // printf("Iteration %d#: ",(i+1));
    }
}
void test_array_sortByBubble() {
    {
        char inputArray[10] = {0x99, 0x88, 0x77, 0x66, 0x55, 0x44, 0x33, 0x22, 0x11, 0x00};
//        charArray_writeAsHexadecimal(stdout, inputArray, ARRAY_LENGTH(inputArray));
        unsignedCharArray_sortByBubble((unsigned char *)(inputArray), ARRAY_LENGTH(inputArray));
//        charArray_writeAsHexadecimal(stdout, inputArray, ARRAY_LENGTH(inputArray));
    }
    {
        short inputArray[10] = {0x9999, 0x8888, 0x7777, 0x6666, 0x5555,
                                0x4444, 0x3333, 0x2222, 0x1111, 0x0000};
//        shortArray_writeAsHexadecimal(stdout, inputArray, ARRAY_LENGTH(inputArray));
        unsignedShortArray_sortByBubble((unsigned short *)(inputArray), ARRAY_LENGTH(inputArray));
//        shortArray_writeAsHexadecimal(stdout, inputArray, ARRAY_LENGTH(inputArray));
    }
    {
        int inputArray[10] = {0x99999999, 0x88888888, 0x77777777, 0x66666666, 0x55555555,
                              0x44444444, 0x33333333, 0x22222222, 0x11111111, 0x00000000};
        //intArray_writeAsHexadecimal(stdout, inputArray, ARRAY_LENGTH(inputArray));
        unsignedIntArray_sortByBubble((unsigned int *)(inputArray), ARRAY_LENGTH(inputArray));
        //intArray_writeAsHexadecimal(stdout, inputArray, ARRAY_LENGTH(inputArray));
    }
    {
        long long inputArray[10] = {0x9999999999999999, 0x8888888888888888,
                                    0x7777777777777777, 0x6666666666666666, 0x5555555555555555, 0x4444444444444444,
                                    0x3333333333333333, 0x2222222222222222, 0x1111111111111111, 0x0000000000000000};
        //long//longArray_writeAsHexadecimal(stdout, inputArray, ARRAY_LENGTH(inputArray));
        unsignedLongLongArray_sortByBubble((unsigned long long *)(inputArray), ARRAY_LENGTH(inputArray));
        //long//longArray_writeAsHexadecimal(stdout, inputArray, ARRAY_LENGTH(inputArray));
    }
    {
        float inputArray[10] = {1.987654, 1.987653, 1.987652, 1.987651,
                                1.987650, 1.987649, 1.987648, 1.987647, 1.987646, 1.987645};
        //floatArray_writeAsHexadecimal(stdout, inputArray, ARRAY_LENGTH(inputArray));
        floatArray_sortByBubble(inputArray, ARRAY_LENGTH(inputArray));
        //floatArray_writeAsHexadecimal(stdout, inputArray, ARRAY_LENGTH(inputArray));
    }
    {
        double inputArray[10] = {1.987654, 1.987653, 1.987652, 1.987651,
                                 1.987650, 1.987649, 1.987648, 1.987647, 1.987646, 1.987645};
        //doubleArray_writeAsHexadecimal(stdout, inputArray, ARRAY_LENGTH(inputArray));
        doubleArray_sortByBubble(inputArray, ARRAY_LENGTH(inputArray));
        //doubleArray_writeAsHexadecimal(stdout, inputArray, ARRAY_LENGTH(inputArray));
    }
    {
        long double inputArray[10] = {1.987654, 1.987653, 1.987652, 1.987651,
                                      1.987650, 1.987649, 1.987648, 1.987647, 1.987646, 1.987645};
        //longdoubleArray_writeAsHexadecimal(stdout, inputArray, ARRAY_LENGTH(inputArray));
        longDoubleArray_sortByBubble(inputArray, ARRAY_LENGTH(inputArray));
        //longdoubleArray_writeAsHexadecimal(stdout, inputArray, ARRAY_LENGTH(inputArray));
    }
}
//========================================================================================
int unsignedCharArray_writeUnsignedShortValueAtIndex(unsigned char thisArray[], int thisArrayLength, unsigned short inputValue, int index) {
    if (index < 0 || index > (thisArrayLength) - sizeof(inputValue)) {
        return -1;
    }
    if (thisArray == NULL) {
        return -1;
    }
    *(thisArray + index + 0) = (unsigned char)(inputValue >> 8);
    *(thisArray + index + 1) = (unsigned char)(inputValue & 0x00ff);
    return 0;
}
int unsignedCharArray_writeUnsignedIntValueAtIndex(unsigned char thisArray[], int thisArrayLength, unsigned int inputValue, int index) {
    if (index < 0 || index > thisArrayLength - sizeof(inputValue)) {
        return -1;
    }
    if (thisArray == NULL) {
        return -1;
    }
    *(thisArray + index + 0) = (unsigned char)(inputValue >> 24);
    *(thisArray + index + 1) = (unsigned char)(inputValue >> 16);
    *(thisArray + index + 2) = (unsigned char)(inputValue >> 8);
    *(thisArray + index + 3) = (unsigned char)(inputValue & 0x000000ff);
    return 0;
}
int unsignedCharArray_writeUnsignedLongLongValueAtIndex(unsigned char thisArray[], int thisArrayLength, unsigned long long inputValue, int index) {
    if (index < 0 || index > thisArrayLength - sizeof(inputValue)) {
        return -1;
    }
    if (thisArray == NULL) {
        return -1;
    }
    *(thisArray + index + 0) = (unsigned char)(inputValue >> 56);
    *(thisArray + index + 1) = (unsigned char)(inputValue >> 48);
    *(thisArray + index + 2) = (unsigned char)(inputValue >> 40);
    *(thisArray + index + 3) = (unsigned char)(inputValue >> 32);
    *(thisArray + index + 4) = (unsigned char)(inputValue >> 24);
    *(thisArray + index + 5) = (unsigned char)(inputValue >> 16);
    *(thisArray + index + 6) = (unsigned char)(inputValue >> 8);
    *(thisArray + index + 7) = (unsigned char)(inputValue & 0x00000000000000ff);
    return 0;
}
void test_unsignedCharArray_writeUnsignedShortAtIndex() {
    int result;
    unsigned char array1[12] = {0};
    {
        unsigned short inputUnsignedShort = 0x1122;
        for (int i = 0; i < ARRAY_LENGTH(array1) - sizeof(inputUnsignedShort) + 1; i++) {
            fprintf(stdout, "writting 0x%04X at %d\n", inputUnsignedShort, i);
            memset(array1, 0xFF, sizeof(array1));
            result = unsignedCharArray_writeUnsignedShortValueAtIndex(array1, ARRAY_LENGTH(array1), inputUnsignedShort, i);
            if (result == 0) {
                ////unsignedCharArray_writeAsHexadecimal(stdout, array1, ARRAY_LENGTH(array1));
            } else {
                fprintf(stdout, "Oops\n");
            }
        }
    }
}
void test_unsignedCharArray_writeUnsignedIntAtIndex() {
    int result;
    unsigned char array1[12] = {0};
    {
        unsigned int inputUnsignedIntValue = 0x11223344;
        for (int i = 0; i < ARRAY_LENGTH(array1) - sizeof(inputUnsignedIntValue) + 1; i++) {
            fprintf(stdout, "writting 0x%08X at %d\n", inputUnsignedIntValue, i);
            memset(array1, 0xFF, ARRAY_LENGTH(array1));
            result = unsignedCharArray_writeUnsignedIntValueAtIndex(array1, ARRAY_LENGTH(array1), inputUnsignedIntValue, i);
            if (result == 0) {
                ////unsignedCharArray_writeAsHexadecimal(stdout, array1, ARRAY_LENGTH(array1));
            } else {
                fprintf(stdout, "Oops\n");
            }
        }
    }
}
void test_unsignedCharArray_writeUnsignedLongLongAtIndex() {
    int result;
    unsigned char array1[12] = {0};
    {
        unsigned long long inputUnsignedLongLongValue = 0x1122334455667788;
        for (int i = 0; i < ARRAY_LENGTH(array1) - sizeof(inputUnsignedLongLongValue) + 1; i++) {
            fprintf(stdout, "writting 0x%016llX at %d\n", inputUnsignedLongLongValue, i);
            memset(array1, 0xFF, ARRAY_LENGTH(array1));
            result = unsignedCharArray_writeUnsignedLongLongValueAtIndex(array1, ARRAY_LENGTH(array1), inputUnsignedLongLongValue, i);
            if (result == 0) {
                ////unsignedCharArray_writeAsHexadecimal(stdout, array1, ARRAY_LENGTH(array1));
            } else {
                fprintf(stdout, "Oops\n");
            }
        }
    }
}


//===================================================================================================================================================
