#ifndef _LIBALGORITHM_H
#define _LIBALGORITHM_H

#include "comparator.h"


int64_t algorithm_linearSearch_findIndex(void* inputArray, size_t inputArrayLength, void* element, size_t elementSize, equals_t isEqual);
int64_t algorithm_linearSearch_findIndexUint8(uint8_t inputArray[], size_t inputArrayLength, uint8_t element);
int64_t algorithm_linearSearch_findIndexInt8(int8_t inputArray[], size_t inputArrayLength, int8_t element);
int64_t algorithm_linearSearch_findIndexUint16(uint16_t inputArray[], size_t inputArrayLength, uint16_t element);
int64_t algorithm_linearSearch_findIndexInt16(int16_t inputArray[], size_t inputArrayLength, int16_t element);
int64_t algorithm_linearSearch_findIndexUint32(uint32_t inputArray[], size_t inputArrayLength, uint32_t element);
int64_t algorithm_linearSearch_findIndexInt32(int32_t inputArray[], size_t inputArrayLength, int32_t element);
int64_t algorithm_linearSearch_findIndexUint64(uint64_t inputArray[], size_t inputArrayLength, uint64_t element);
int64_t algorithm_linearSearch_findIndexInt64(int64_t inputArray[], size_t inputArrayLength, int64_t element);
//================================================================================================
int64_t algorithm_binarySearch_iterative_findIndex(void* inputArray, size_t inputArrayLength, void* element, size_t elementSize, compare_t compare);
int64_t algorithm_binarySearch_iterative_findIndexUint8(uint8_t inputArray[], size_t inputArrayLength, uint8_t element);
int64_t algorithm_binarySearch_iterative_findIndexInt8(int8_t inputArray[], size_t inputArrayLength, int8_t element);
int64_t algorithm_binarySearch_iterative_findIndexUint16(uint16_t inputArray[], size_t inputArrayLength, uint16_t element);
int64_t algorithm_binarySearch_iterative_findIndexInt16(int16_t inputArray[], size_t inputArrayLength, int16_t element);
int64_t algorithm_binarySearch_iterative_findIndexUint32(uint32_t inputArray[], size_t inputArrayLength, uint32_t element);
int64_t algorithm_binarySearch_iterative_findIndexInt32(int32_t inputArray[], size_t inputArrayLength, int32_t element);
int64_t algorithm_binarySearch_iterative_findIndexUint64(uint64_t inputArray[], size_t inputArrayLength, uint64_t element);
int64_t algorithm_binarySearch_iterative_findIndexInt64(int64_t inputArray[], size_t inputArrayLength, int64_t element);
//================================================================================================
int64_t algorithm_binarySearch_recursive_findIndex(void* inputArray, size_t inputArrayLength, size_t lowBound, size_t highBound, void* element, size_t elementSize, compare_t compare) ;
int64_t algorithm_binarySearch_recursive_findIndexUint8(uint8_t inputArray[], size_t inputArrayLength, uint8_t element) ;
int64_t algorithm_binarySearch_recursive_findIndexInt8(int8_t inputArray[], size_t inputArrayLength, int8_t element) ;
int64_t algorithm_binarySearch_recursive_findIndexUint16(uint16_t inputArray[], size_t inputArrayLength, uint16_t element) ;
int64_t algorithm_binarySearch_recursive_findIndexInt16(int16_t inputArray[], size_t inputArrayLength, int16_t element) ;
int64_t algorithm_binarySearch_recursive_findIndexUint32(uint32_t inputArray[], size_t inputArrayLength, uint32_t element) ;
int64_t algorithm_binarySearch_recursive_findIndexInt32(int32_t inputArray[], size_t inputArrayLength, int32_t element) ;
int64_t algorithm_binarySearch_recursive_findIndexUint64(uint64_t inputArray[], size_t inputArrayLength, uint64_t element) ;
int64_t algorithm_binarySearch_recursive_findIndexInt64(int64_t inputArray[], size_t inputArrayLength, int64_t element) ;
//===================================================================================================================================================================================
size_t algorithm_unsortedArray_deleteIndex(void* inputArray, size_t inputArrayLength, void* element, size_t elementSize, equals_t isEqual);
size_t algorithm_unsortedArray_deleteIndexUint8(uint8_t inputArray[], size_t inputArrayLength, uint8_t element) ;
size_t algorithm_unsortedArray_deleteIndexInt8(int8_t inputArray[], size_t inputArrayLength, int8_t element) ;
size_t algorithm_unsortedArray_deleteIndexUint16(uint16_t inputArray[], size_t inputArrayLength, uint16_t element) ;
size_t algorithm_unsortedArray_deleteIndexInt16(int16_t inputArray[], size_t inputArrayLength, int16_t element) ;
size_t algorithm_unsortedArray_deleteIndexUint32(uint32_t inputArray[], size_t inputArrayLength, uint32_t element) ;
size_t algorithm_unsortedArray_deleteIndexInt32(int32_t inputArray[], size_t inputArrayLength, int32_t element) ;
size_t algorithm_unsortedArray_deleteIndexUint64(uint64_t inputArray[], size_t inputArrayLength, uint64_t element) ;
size_t algorithm_unsortedArray_deleteIndexInt64(int64_t inputArray[], size_t inputArrayLength, int64_t element) ;
//===================================================================================================================================================================================
size_t algorithm_sortedArray_deleteIndex(void* inputArray, size_t inputArrayLength, void* element, size_t elementSize, compare_t compare) ;
size_t algorithm_sortedArray_deleteIndexUint8(uint8_t inputArray[], size_t inputArrayLength, uint8_t element) ;
size_t algorithm_sortedArray_deleteIndexInt8(int8_t inputArray[], size_t inputArrayLength, int8_t element) ;
size_t algorithm_sortedArray_deleteIndexUint16(uint16_t inputArray[], size_t inputArrayLength, uint16_t element) ;
size_t algorithm_sortedArray_deleteIndexInt16(int16_t inputArray[], size_t inputArrayLength, int16_t element) ;
size_t algorithm_sortedArray_deleteIndexUint32(uint32_t inputArray[], size_t inputArrayLength, uint32_t element) ;
size_t algorithm_sortedArray_deleteIndexInt32(int32_t inputArray[], size_t inputArrayLength, int32_t element) ;
size_t algorithm_sortedArray_deleteIndexUint64(uint64_t inputArray[], size_t inputArrayLength, uint64_t element) ;
size_t algorithm_sortedArray_deleteIndexInt64(int64_t inputArray[], size_t inputArrayLength, int64_t element) ;
//===================================================================================================================================================================================
size_t algorithm_unsortedArray_insertIndex(void* inputArray,  size_t inputArrayTotalCapacity,size_t inputArrayLength, void* element, size_t elementSize) ;
//===================================================================================================================================================================================
size_t algorithm_sortedArray_insertIndex(void* inputArray, size_t inputArrayTotalCapacity, size_t inputArrayLength, void* element, size_t elementSize, compare_t compare) ;
size_t algorithm_sortedArray_insertIndexForUint8(uint8_t inputArray[], size_t inputArrayTotalCapacity, size_t inputArrayLength, uint8_t element) ;
//===================================================================================================================================================================================
#endif
