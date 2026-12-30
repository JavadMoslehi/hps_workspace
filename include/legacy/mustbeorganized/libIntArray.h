/*
 * libIntArray.h
 *
 *  Created on: ۲ اکتبر ۲۰۲۳
 *      Author: J.Moslehi
 */

#ifndef INCLUDE_LIBARRAY_H_
#define INCLUDE_LIBARRAY_H_

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>


uint64_t int8Array_copyFromIndexToIndex(int8_t outputSubArray[], uint64_t outputSubArrayLength, int8_t inputArray[], uint64_t inputArrayLength, uint64_t startIndex, uint64_t endIndex);
uint64_t int8Array_copyFromIndexToLength(int8_t outputSubArray[], uint64_t outputSubArrayLength, int8_t inputArray[], uint64_t inputArrayLength, uint64_t startIndex, uint64_t length);

long long charArray_findFirstIndexOfElement(char inputArray[], long long inputArrayLength, char element);
long long charArray_findLastIndexOfElement(char inputArray[], long long inputArrayLength, char element);
long long charArray_findFirstIndexOfElement(char inputArray[], long long inputArrayLength, char element);
long long charArray_findLastIndexOfElement(char inputArray[], long long inputArrayLength, char element);
long long unsignedCharArray_findFirstIndexOfElement(unsigned char inputArray[], long long inputArrayLength, unsigned char element);
long long unsignedCharArray_findLastIndexOfElement(unsigned char inputArray[], long long inputArrayLength, unsigned char element);
long long shortArray_findFirstIndexOfElement(short inputArray[], long long inputArrayLength, short element);
long long shortArray_findLastIndexOfElement(short inputArray[], long long inputArrayLength, short element);
long long unsignedShortArray_findFirstIndexOfElement(unsigned short inputArray[], long long inputArrayLength, unsigned short element);
long long unsignedShortArray_findLastIndexOfElement(unsigned short inputArray[], long long inputArrayLength, unsigned short element);
long long intArray_findFirstIndexOfElement(int inputArray[], long long inputArrayLength, int element);
long long intArray_findLastIndexOfElement(int inputArray[], long long inputArrayLength, int element);
long long unsignedIntArray_findFirstIndexOfElement(unsigned int inputArray[], long long inputArrayLength, unsigned int element);
long long unsignedIntArray_findLastIndexOfElement(unsigned int inputArray[], long long inputArrayLength, unsigned int element);
long long longLongArray_findFirstIndexOfElement(long long inputArray[], long long inputArrayLength, long long element);
long long longLongArray_findLastIndexOfElement(long long inputArray[], long long inputArrayLength, long long element);
long long unsignedLongLongArray_findFirstIndexOfElement(unsigned long long inputArray[], long long inputArrayLength, unsigned long long element);
long long unsignedLongLongArray_findLastIndexOfElement(unsigned long long inputArray[], long long inputArrayLength, unsigned long long element);
long long floatArray_findFirstIndexOfElement(float inputArray[], long long inputArrayLength, float element);
long long floatArray_findLastIndexOfElement(float inputArray[], long long inputArrayLength, float element);
long long doubleArray_findFirstIndexOfElement(double inputArray[], long long inputArrayLength, double element);
long long doubleArray_findLastIndexOfElement(double inputArray[], long long inputArrayLength, double element);
long long longDoubleArray_findFirstIndexOfElement(long double inputArray[], long long inputArrayLength, long double element);
long long longDoubleArray_findLastIndexOfElement(long double inputArray[], long long inputArrayLength, long double element);




//====================================================================================================================
int unsignedCharArray_convertByteArrayToBitArray(unsigned char outputBitArray[], int outputBitArrayLength, unsigned char inputByteArray[], int inputByteArrayLength);
int unsignedCharArray_convertBitArrayToByteArray(unsigned char outputByteArray[], int outputByteArrayLength, unsigned char inputBitArray[], int inputBitArrayLength);
void demo_array_convertByteArrayToBitArrayAndViceVersa();
//====================================================================================================================
void unsignedCharArray_convertToUnsignedShortArray(unsigned char thisArray[], int thisArrayLength, unsigned short outputArray[], int outputArrayLength);
void unsignedCharArray_convertToUnsignedIntArray(unsigned char thisArray[], int thisArrayLength, unsigned int outputArray[], int outputArrayLength);
void unsignedCharArray_convertToUnsignedLongLongArray(unsigned char thisArray[], int thisArrayLength, unsigned long long outputArray[], int outputArrayLength);
void test_unsignedCharArray_convertToUnsignedShortArray();
void test_unsignedCharArray_convertToUnsignedIntArray();
void test_unsignedCharArray_convertToUnsignedLongLongArray();
//====================================================================================================================
int unsignedCharArray_getUnsignedCharFromIndex(unsigned char *output, unsigned char inputArray[], int inputArrayLength, int inputIndex);
int unsignedCharArray_getUnsignedShortFromIndex(unsigned short *output, unsigned char inputArray[], int inputArrayLength, int inputIndex);
int unsignedCharArray_getUnsignedIntFromIndex(unsigned int *output, unsigned char inputArray[], int inputArrayLength, int inputIndex);
int unsignedCharArray_getUnsignedLongFromIndex(unsigned long *output, unsigned char inputArray[], int inputArrayLength, int inputIndex);
int unsignedCharArray_getUnsignedLongLongFromIndex(unsigned long long *output, unsigned char inputArray[], int inputArrayLength, int inputIndex);

void unsignedCharArray_setUnsignedShortAtIndex(unsigned char thisArray[], int thisArrayLength, int index, unsigned short input);
void unsignedCharArray_setUnsignedIntAtIndex(unsigned char thisArray[], int thisArrayLength, int index, unsigned int input);
void unsignedCharArray_setUnsignedLongLongAtIndex(unsigned char thisArray[], int thisArrayLength, int index, unsigned long long input);
short charArray_getShortFromIndex(char thisArray[], int thisArrayLength, int index);
int charArray_getIntFromIndex(char thisArray[], int thisArrayLength, int index);
long long charArray_getLongLongFromIndex(char thisArray[], int thisArrayLength, int index);
void charArray_setShortAtIndex(char thisArray[], int thisArrayLength, int index, short input);
void charArray_setIntAtIndex(char thisArray[], int thisArrayLength, int index, int input);
void charArray_setLongLongAtIndex(char thisArray[], int thisArrayLength, int index, long long input);

void test_unsignedCharArray_getUnsignedCharFromIndex();
void test_unsignedCharArray_getUnsignedShortFromIndex();
void test_unsignedCharArray_getUnsignedIntFromIndex();
void test_unsignedCharArray_getUnsignedLongLongFromIndex();
void test_unsignedCharArray_setUnsignedShortAtIndex();
void test_unsignedCharArray_setUnsignedIntAtIndex();
void test_unsignedCharArray_setUnsignedLongLongAtIndex();
//====================================================================================================================
long long charArray_getElementIndexBySearchBinary(char inputSortedArray[], long long inputSortedArrayLength, char element);
long long unsignedCharArray_getElementIndexBySearchBinary(unsigned char inputSortedArray[], long long inputSortedArrayLength, unsigned char element);
long long shortArray_getElementIndexBySearchBinary(short inputSortedArray[], long long inputSortedArrayLength, short element);
long long unsignedShortArray_getElementIndexBySearchBinary(unsigned short inputSortedArray[], long long inputSortedArrayLength, unsigned short element);
long long intArray_getElementIndexBySearchBinary(int inputSortedArray[], long long inputSortedArrayLength, int element);
long long unsignedIntArray_getElementIndexBySearchBinary(unsigned int inputSortedArray[], long long inputSortedArrayLength, unsigned int element);
long long longLongArray_getElementIndexBySearchBinary(long long inputSortedArray[], long long inputSortedArrayLength, long long element);
long long unsignedLongLongArray_getElementIndexBySearchBinary(unsigned long long inputSortedArray[], long long inputSortedArrayLength, unsigned long long element);
long long floatArray_getElementIndexBySearchBinary(float inputSortedArray[], long long inputSortedArrayLength, float element);
long long doubleArray_getElementIndexBySearchBinary(double inputSortedArray[], long long inputSortedArrayLength, double element);
long long longDoubleArray_getElementIndexBySearchBinary(long double inputSortedArray[], long long inputSortedArrayLength, long double element);
void test_array_getElementIndexBySearchBinary();
//========================================================================================
void charArray_sortByBubble(char inputArray[], long long inputArrayLength);
void unsignedCharArray_sortByBubble(unsigned char inputArray[], long long inputArrayLength);
void shortArray_sortByBubble(short inputArray[], long long inputArrayLength);
void unsignedShortArray_sortByBubble(unsigned short inputArray[], long long inputArrayLength);
void intArray_sortByBubble(int inputArray[], long long inputArrayLength);
void unsignedIntArray_sortByBubble(unsigned int inputArray[], long long inputArrayLength);
void longLongArray_sortByBubble(long long inputArray[], long long inputArrayLength);
void unsignedLongLongArray_sortByBubble(unsigned long long inputArray[], long long inputArrayLength);
void floatArray_sortByBubble(float inputArray[], long long inputArrayLength);
void doubleArray_sortByBubble(double inputArray[], long long inputArrayLength);
void longDoubleArray_sortByBubble(long double inputArray[], long long inputArrayLength);
void test_array_sortByBubble();
//========================================================================================
int unsignedCharArray_writeUnsignedShortValueAtIndex(unsigned char thisArray[], int thisArrayLength, unsigned short inputValue, int index);
int unsignedCharArray_writeUnsignedIntValueAtIndex(unsigned char thisArray[], int thisArrayLength, unsigned int inputValue, int index);
int unsignedCharArray_writeUnsignedLongLongValueAtIndex(unsigned char thisArray[], int thisArrayLength, unsigned long long inputValue, int index);
void test_unsignedCharArray_writeUnsignedShortAtIndex();
void test_unsignedCharArray_writeUnsignedIntAtIndex();
void test_unsignedCharArray_writeUnsignedLongLongAtIndex();
//=================================================================================================================================
//=================================================================================================================================

#endif /* INCLUDE_LIBINTARRAY_H_ */
