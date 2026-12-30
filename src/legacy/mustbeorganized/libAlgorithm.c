#include <mustbeorganized/libAlgorithm.h>
#include "uint8array.h"
//===================================================================================================================================================================================
static bool uint8_t_isEqual(const void* const a, const void* const b) {
    return (*(uint8_t*)a == *(uint8_t*)b) ? true : false;
}
static bool int8_t_isEqual(const void* const a, const void* const b) {
    return (*(int8_t*)a == *(int8_t*)b) ? true : false;
}
static bool uint16_t_isEqual(const void* const a, const void* const b) {
    return (*(uint16_t*)a == *(uint16_t*)b) ? true : false;
}
static bool int16_t_isEqual(const void* const a, const void* const b) {
    return (*(int16_t*)a == *(int16_t*)b) ? true : false;
}
static bool uint32_t_isEqual(const void* const a, const void* const b) {
    return (*(uint32_t*)a == *(uint32_t*)b) ? true : false;
}
static bool int32_t_isEqual(const void* const a, const void* const b) {
    return (*(int32_t*)a == *(int32_t*)b) ? true : false;
}
static bool uint64_t_isEqual(const void* const a, const void* const b) {
    return (*(uint64_t*)a == *(uint64_t*)b) ? true : false;
}
static bool int64_t_isEqual(const void* const a, const void* const b) {
    return (*(int64_t*)a == *(int64_t*)b) ? true : false;
}
int64_t algorithm_linearSearch_findIndex(void* inputArray, size_t inputArrayLength, void* element, size_t elementSize, equals_t isEqual) {
    int64_t index = -1;
//    if (ARRAY_IS_NOT_VALID(inputArray, inputArrayLength) || !element || !isEqual) {
//        return index;
//    }
    for (size_t i = 0; i < inputArrayLength; i++) {
        if (isEqual((uint8_t*)(inputArray + (i * elementSize)), element) == true) {
            index = i;
            break;
        }
    }
    return index;
}
int64_t algorithm_linearSearch_findIndexUint8(uint8_t inputArray[], size_t inputArrayLength, uint8_t element) {
    return algorithm_linearSearch_findIndex(inputArray, inputArrayLength, &element, sizeof(uint8_t), uint8_t_isEqual);
}
int64_t algorithm_linearSearch_findIndexInt8(int8_t inputArray[], size_t inputArrayLength, int8_t element) {
    return algorithm_linearSearch_findIndex(inputArray, inputArrayLength, &element, sizeof(int8_t), int8_t_isEqual);
}
int64_t algorithm_linearSearch_findIndexUint16(uint16_t inputArray[], size_t inputArrayLength, uint16_t element) {
    return algorithm_linearSearch_findIndex(inputArray, inputArrayLength, &element, sizeof(uint16_t), uint16_t_isEqual);
}
int64_t algorithm_linearSearch_findIndexInt16(int16_t inputArray[], size_t inputArrayLength, int16_t element) {
    return algorithm_linearSearch_findIndex(inputArray, inputArrayLength, &element, sizeof(int16_t), int16_t_isEqual);
}
int64_t algorithm_linearSearch_findIndexUint32(uint32_t inputArray[], size_t inputArrayLength, uint32_t element) {
    return algorithm_linearSearch_findIndex(inputArray, inputArrayLength, &element, sizeof(uint32_t), uint32_t_isEqual);
}
int64_t algorithm_linearSearch_findIndexInt32(int32_t inputArray[], size_t inputArrayLength, int32_t element) {
    return algorithm_linearSearch_findIndex(inputArray, inputArrayLength, &element, sizeof(int32_t), int32_t_isEqual);
}
int64_t algorithm_linearSearch_findIndexUint64(uint64_t inputArray[], size_t inputArrayLength, uint64_t element) {
    return algorithm_linearSearch_findIndex(inputArray, inputArrayLength, &element, sizeof(uint64_t), uint64_t_isEqual);
}
int64_t algorithm_linearSearch_findIndexInt64(int64_t inputArray[], size_t inputArrayLength, int64_t element) {
    return algorithm_linearSearch_findIndex(inputArray, inputArrayLength, &element, sizeof(int64_t), int64_t_isEqual);
}
//===================================================================================================================================================================================
static int32_t int8_t_compare(const void* const thisObject, const void* const inputObject) {
    int8_t a = *(const int8_t*)thisObject;
    int8_t b = *(const int8_t*)inputObject;
    return ((a > b) - (a < b));  // Returns 1 if a > b, -1 if a < b, 0 if equal
}
static int32_t uint8_t_compare(const void* const thisObject, const void* const inputObject) {
    uint8_t a = *(const uint8_t*)thisObject;
    uint8_t b = *(const uint8_t*)inputObject;
    return ((a > b) - (a < b));  // Returns 1 if a > b, -1 if a < b, 0 if equal
}
static int32_t int16_t_compare(const void* const thisObject, const void* const inputObject) {
    int16_t a = *(const int16_t*)thisObject;
    int16_t b = *(const int16_t*)inputObject;
    return ((a > b) - (a < b));  // Returns 1 if a > b, -1 if a < b, 0 if equal
}
static int32_t uint16_t_compare(const void* const thisObject, const void* const inputObject) {
    uint16_t a = *(const uint16_t*)thisObject;
    uint16_t b = *(const uint16_t*)inputObject;
    return ((a > b) - (a < b));  // Returns 1 if a > b, -1 if a < b, 0 if equal
}
static int32_t int32_t_compare(const void* const thisObject, const void* const inputObject) {
    int32_t a = *(const int32_t*)thisObject;
    int32_t b = *(const int32_t*)inputObject;
    return ((a > b) - (a < b));  // Returns 1 if a > b, -1 if a < b, 0 if equal
}
static int32_t uint32_t_compare(const void* const thisObject, const void* const inputObject) {
    uint32_t a = *(const uint32_t*)thisObject;
    uint32_t b = *(const uint32_t*)inputObject;
    return ((a > b) - (a < b));  // Returns 1 if a > b, -1 if a < b, 0 if equal
}
static int32_t int64_t_compare(const void* const thisObject, const void* const inputObject) {
    int64_t a = *(const int64_t*)thisObject;
    int64_t b = *(const int64_t*)inputObject;
    return ((a > b) - (a < b));  // Returns 1 if a > b, -1 if a < b, 0 if equal
}
static int32_t uint64_t_compare(const void* const thisObject, const void* const inputObject) {
    uint64_t a = *(const uint64_t*)thisObject;
    uint64_t b = *(const uint64_t*)inputObject;
    return ((a > b) - (a < b));  // Returns 1 if a > b, -1 if a < b, 0 if equal
}
int64_t algorithm_binarySearch_iterative_findIndex(void* inputArray, size_t inputArrayLength, void* element, size_t elementSize, compare_t compare) {
    int64_t index = -1;
//    if (ARRAY_IS_NOT_VALID(inputArray, inputArrayLength) || !element || !compare) {
//        return index;
//    }
    size_t leftBound = 0;
    size_t rightBound = inputArrayLength - 1;
    // size_t totalComparisons = 0;
    while (leftBound <= rightBound) {
        // totalComparisons++;
        int64_t middleIndex = leftBound + ((rightBound - leftBound) / 2);
        int32_t comparisonResult = compare((uint8_t*)(inputArray + (middleIndex * elementSize)), element);
        if (comparisonResult == 0) {  // Check if element is at the middleIndex
            index = middleIndex;
            break;
        } else if (comparisonResult < 0) {  // If element is greater, ignore the leftBound half
            leftBound = middleIndex + 1;
        } else {  // If element is smaller, ignore the rightBound half
            rightBound = middleIndex - 1;
        }
    }
    return index;
}
int64_t algorithm_binarySearch_iterative_findIndexUint8(uint8_t inputArray[], size_t inputArrayLength, uint8_t element) {
    return algorithm_binarySearch_iterative_findIndex(inputArray, inputArrayLength, &element, sizeof(uint8_t), uint8_t_compare);
}
int64_t algorithm_binarySearch_iterative_findIndexInt8(int8_t inputArray[], size_t inputArrayLength, int8_t element) {
    return algorithm_binarySearch_iterative_findIndex(inputArray, inputArrayLength, &element, sizeof(int8_t), int8_t_compare);
}
int64_t algorithm_binarySearch_iterative_findIndexUint16(uint16_t inputArray[], size_t inputArrayLength, uint16_t element) {
    return algorithm_binarySearch_iterative_findIndex(inputArray, inputArrayLength, &element, sizeof(uint16_t), uint16_t_compare);
}
int64_t algorithm_binarySearch_iterative_findIndexInt16(int16_t inputArray[], size_t inputArrayLength, int16_t element) {
    return algorithm_binarySearch_iterative_findIndex(inputArray, inputArrayLength, &element, sizeof(int16_t), int16_t_compare);
}
int64_t algorithm_binarySearch_iterative_findIndexUint32(uint32_t inputArray[], size_t inputArrayLength, uint32_t element) {
    return algorithm_binarySearch_iterative_findIndex(inputArray, inputArrayLength, &element, sizeof(uint32_t), uint32_t_compare);
}
int64_t algorithm_binarySearch_iterative_findIndexInt32(int32_t inputArray[], size_t inputArrayLength, int32_t element) {
    return algorithm_binarySearch_iterative_findIndex(inputArray, inputArrayLength, &element, sizeof(int32_t), int32_t_compare);
}
int64_t algorithm_binarySearch_iterative_findIndexUint64(uint64_t inputArray[], size_t inputArrayLength, uint64_t element) {
    return algorithm_binarySearch_iterative_findIndex(inputArray, inputArrayLength, &element, sizeof(uint64_t), uint64_t_compare);
}
int64_t algorithm_binarySearch_iterative_findIndexInt64(int64_t inputArray[], size_t inputArrayLength, int64_t element) {
    return algorithm_binarySearch_iterative_findIndex(inputArray, inputArrayLength, &element, sizeof(int64_t), int64_t_compare);
}
//===================================================================================================================================================================================
// this function consume log n memory rather than algorithm_binarySearch_iterative_findIndex, becuase this algorithm has log n
int64_t algorithm_binarySearch_recursive_findIndex(void* inputArray, size_t inputArrayLength, size_t lowBound, size_t highBound, void* element, size_t elementSize, compare_t compare) {
//    if (ARRAY_IS_NOT_VALID(inputArray, inputArrayLength) || !element || !compare) {
//        return -1;
//    }
    int64_t middleIndex;
    if (lowBound <= highBound) {
        middleIndex = lowBound + ((highBound - lowBound) / 2);
        int64_t comparisonResult = compare((uint8_t*)(inputArray + (middleIndex * elementSize)), element);
        if (comparisonResult == 0) {  // Check if element is at the middleIndex
            return middleIndex;
        } else if (comparisonResult > 0) {  // If element is smaller, ignore the rightBound half
            return algorithm_binarySearch_recursive_findIndex(inputArray, inputArrayLength, lowBound, middleIndex - 1, element, elementSize, compare);
        } else if (comparisonResult < 0) {  // If element is greater, ignore the leftBound half
            return algorithm_binarySearch_recursive_findIndex(inputArray, inputArrayLength, middleIndex + 1, highBound, element, elementSize, compare);
        }
    }
    return -1;
}
int64_t algorithm_binarySearch_recursive_findIndexUint8(uint8_t inputArray[], size_t inputArrayLength, uint8_t element) {
    return algorithm_binarySearch_recursive_findIndex(inputArray, inputArrayLength, 0, inputArrayLength - 1, &element, sizeof(uint8_t), uint8_t_compare);
}
int64_t algorithm_binarySearch_recursive_findIndexInt8(int8_t inputArray[], size_t inputArrayLength, int8_t element) {
    return algorithm_binarySearch_recursive_findIndex(inputArray, inputArrayLength, 0, inputArrayLength - 1, &element, sizeof(int8_t), int8_t_compare);
}
int64_t algorithm_binarySearch_recursive_findIndexUint16(uint16_t inputArray[], size_t inputArrayLength, uint16_t element) {
    return algorithm_binarySearch_recursive_findIndex(inputArray, inputArrayLength, 0, inputArrayLength - 1, &element, sizeof(uint16_t), uint16_t_compare);
}
int64_t algorithm_binarySearch_recursive_findIndexInt16(int16_t inputArray[], size_t inputArrayLength, int16_t element) {
    return algorithm_binarySearch_recursive_findIndex(inputArray, inputArrayLength, 0, inputArrayLength - 1, &element, sizeof(int16_t), int16_t_compare);
}
int64_t algorithm_binarySearch_recursive_findIndexUint32(uint32_t inputArray[], size_t inputArrayLength, uint32_t element) {
    return algorithm_binarySearch_recursive_findIndex(inputArray, inputArrayLength, 0, inputArrayLength - 1, &element, sizeof(uint32_t), uint32_t_compare);
}
int64_t algorithm_binarySearch_recursive_findIndexInt32(int32_t inputArray[], size_t inputArrayLength, int32_t element) {
    return algorithm_binarySearch_recursive_findIndex(inputArray, inputArrayLength, 0, inputArrayLength - 1, &element, sizeof(int32_t), int32_t_compare);
}
int64_t algorithm_binarySearch_recursive_findIndexUint64(uint64_t inputArray[], size_t inputArrayLength, uint64_t element) {
    return algorithm_binarySearch_recursive_findIndex(inputArray, inputArrayLength, 0, inputArrayLength - 1, &element, sizeof(uint64_t), uint64_t_compare);
}
int64_t algorithm_binarySearch_recursive_findIndexInt64(int64_t inputArray[], size_t inputArrayLength, int64_t element) {
    return algorithm_binarySearch_recursive_findIndex(inputArray, inputArrayLength, 0, inputArrayLength - 1, &element, sizeof(int64_t), int64_t_compare);
}
//===================================================================================================================================================================================
size_t algorithm_unsortedArray_deleteIndex(void* inputArray, size_t inputArrayLength, void* element, size_t elementSize, equals_t isEqual) {
    int64_t position = -1;
    if ((position = algorithm_linearSearch_findIndex(inputArray, inputArrayLength, element, elementSize, isEqual)) == -1) {
        return inputArrayLength;
    }
    for (size_t i = position; i < (inputArrayLength - 1); i++) {
        *((uint8_t*)(inputArray + (i * elementSize))) = *((uint8_t*)(inputArray + ((i + 1) * elementSize)));
    }
    return inputArrayLength - 1;
}
size_t algorithm_unsortedArray_deleteIndexUint8(uint8_t inputArray[], size_t inputArrayLength, uint8_t element) {
    return algorithm_unsortedArray_deleteIndex(inputArray, inputArrayLength, &element, sizeof(uint8_t), uint8_t_isEqual);
}
size_t algorithm_unsortedArray_deleteIndexInt8(int8_t inputArray[], size_t inputArrayLength, int8_t element) {
    return algorithm_unsortedArray_deleteIndex(inputArray, inputArrayLength, &element, sizeof(int8_t), int8_t_isEqual);
}
size_t algorithm_unsortedArray_deleteIndexUint16(uint16_t inputArray[], size_t inputArrayLength, uint16_t element) {
    return algorithm_unsortedArray_deleteIndex(inputArray, inputArrayLength, &element, sizeof(uint16_t), uint16_t_isEqual);
}
size_t algorithm_unsortedArray_deleteIndexInt16(int16_t inputArray[], size_t inputArrayLength, int16_t element) {
    return algorithm_unsortedArray_deleteIndex(inputArray, inputArrayLength, &element, sizeof(int16_t), int16_t_isEqual);
}
size_t algorithm_unsortedArray_deleteIndexUint32(uint32_t inputArray[], size_t inputArrayLength, uint32_t element) {
    return algorithm_unsortedArray_deleteIndex(inputArray, inputArrayLength, &element, sizeof(uint32_t), uint32_t_isEqual);
}
size_t algorithm_unsortedArray_deleteIndexInt32(int32_t inputArray[], size_t inputArrayLength, int32_t element) {
    return algorithm_unsortedArray_deleteIndex(inputArray, inputArrayLength, &element, sizeof(int32_t), int32_t_isEqual);
}
size_t algorithm_unsortedArray_deleteIndexUint64(uint64_t inputArray[], size_t inputArrayLength, uint64_t element) {
    return algorithm_unsortedArray_deleteIndex(inputArray, inputArrayLength, &element, sizeof(uint64_t), uint64_t_isEqual);
}
size_t algorithm_unsortedArray_deleteIndexInt64(int64_t inputArray[], size_t inputArrayLength, int64_t element) {
    return algorithm_unsortedArray_deleteIndex(inputArray, inputArrayLength, &element, sizeof(int64_t), int64_t_isEqual);
}
//========================================================================================================================================================================
size_t algorithm_sortedArray_deleteIndex(void* inputArray, size_t inputArrayLength, void* element, size_t elementSize, compare_t compare) {
    int64_t position = -1;
    if ((position = algorithm_binarySearch_recursive_findIndex(inputArray, inputArrayLength, 0, inputArrayLength - 1, element, elementSize, compare)) == -1) {
        return inputArrayLength;
    }
    for (size_t i = position; i < (inputArrayLength - 1); i++) {
        *((uint8_t*)(inputArray + (i * elementSize))) = *((uint8_t*)(inputArray + ((i + 1) * elementSize)));
    }
    return inputArrayLength - 1;
}
size_t algorithm_sortedArray_deleteIndexUint8(uint8_t inputArray[], size_t inputArrayLength, uint8_t element) {
    return algorithm_sortedArray_deleteIndex(inputArray, inputArrayLength, &element, sizeof(uint8_t), uint8_t_compare);
}
size_t algorithm_sortedArray_deleteIndexInt8(int8_t inputArray[], size_t inputArrayLength, int8_t element) {
    return algorithm_sortedArray_deleteIndex(inputArray, inputArrayLength, &element, sizeof(int8_t), int8_t_compare);
}
size_t algorithm_sortedArray_deleteIndexUint16(uint16_t inputArray[], size_t inputArrayLength, uint16_t element) {
    return algorithm_sortedArray_deleteIndex(inputArray, inputArrayLength, &element, sizeof(uint16_t), uint16_t_compare);
}
size_t algorithm_sortedArray_deleteIndexInt16(int16_t inputArray[], size_t inputArrayLength, int16_t element) {
    return algorithm_sortedArray_deleteIndex(inputArray, inputArrayLength, &element, sizeof(int16_t), int16_t_compare);
}
size_t algorithm_sortedArray_deleteIndexUint32(uint32_t inputArray[], size_t inputArrayLength, uint32_t element) {
    return algorithm_sortedArray_deleteIndex(inputArray, inputArrayLength, &element, sizeof(uint32_t), uint32_t_compare);
}
size_t algorithm_sortedArray_deleteIndexInt32(int32_t inputArray[], size_t inputArrayLength, int32_t element) {
    return algorithm_sortedArray_deleteIndex(inputArray, inputArrayLength, &element, sizeof(int32_t), int32_t_compare);
}
size_t algorithm_sortedArray_deleteIndexUint64(uint64_t inputArray[], size_t inputArrayLength, uint64_t element) {
    return algorithm_sortedArray_deleteIndex(inputArray, inputArrayLength, &element, sizeof(uint64_t), uint64_t_compare);
}
size_t algorithm_sortedArray_deleteIndexInt64(int64_t inputArray[], size_t inputArrayLength, int64_t element) {
    return algorithm_sortedArray_deleteIndex(inputArray, inputArrayLength, &element, sizeof(int64_t), int64_t_compare);
}
//===================================================================================================================================================================================
size_t algorithm_unsortedArray_insertIndex(void* inputArray, size_t inputArrayTotalCapacity, size_t inputArrayLength, void* element, size_t elementSize) {
//    if (ARRAY_IS_NOT_VALID(inputArray, inputArrayLength) || !element || ARRAY_HAS_NOT_CAPACITY_FOR_ELEMENTS(inputArray, inputArrayTotalCapacity, inputArrayLength, 1)) {
//        return (inputArray != NULL) ? inputArrayLength : 0;
//    }

	////Insert the new element
    // memcpy(pointerToArray + (insertIndex * elementSize), element, elementSize);
    {
        // it means inputArray[inputLength] = element;
        uint8_t* pointerToArray = (uint8_t*)inputArray;
        for (size_t i = 0; i < elementSize; i++) {
            pointerToArray[inputArrayLength * elementSize + i] = ((uint8_t*)element)[i];
        }
    }
    return (inputArrayLength + 1);
}
//===================================================================================================================================================================================
size_t algorithm_sortedArray_insertIndex(void* inputArray, size_t inputArrayTotalCapacity, size_t inputArrayLength, void* element, size_t elementSize, compare_t compare) {
//    if (ARRAY_IS_NOT_VALID(inputArray, inputArrayLength) || !element || ARRAY_HAS_NOT_CAPACITY_FOR_ELEMENTS(inputArray, inputArrayTotalCapacity, inputArrayLength, 1) || !compare) {
//        return (inputArray != NULL) ? inputArrayLength : 0;
//    }

    //-------------------------------------------------------------------------------------------------------
    uint8_t* pointerToArray = (uint8_t*)inputArray;
    size_t insertIndex = inputArrayLength;

    // Find the correct index to insert
    for (size_t i = 0; i < inputArrayLength; i++) {
        if (compare(pointerToArray + (i * elementSize), element) > 0) {
            insertIndex = i;
            break;
        }
    }
    //-------------------------------------------------------------------------------------------------------
    // Shift elements to make space for the new element
    memmove(pointerToArray + ((insertIndex + 1) * elementSize), pointerToArray + (insertIndex * elementSize), (inputArrayLength - insertIndex) * elementSize);
    
    //-------------------------------------------------------------------------------------------------------
    ////Insert the new element
    // memcpy(pointerToArray + (insertIndex * elementSize), element, elementSize);
    {
        // it means inputArray[inputLength] = element;
        uint8_t* pointerToArray = (uint8_t*)inputArray;
        for (size_t i = 0; i < elementSize; i++) {
            // pointerToArray[inputArrayLength * elementSize + i + 1] = ((uint8_t*)element)[i];
            *(pointerToArray + (insertIndex * elementSize)) = ((uint8_t*)element)[i];
        }
    }
    //-------------------------------------------------------------------------------------------------------
    return inputArrayLength + 1;  // Return new length
}
size_t algorithm_sortedArray_insertIndexForUint8(uint8_t inputArray[], size_t inputArrayTotalCapacity, size_t inputArrayLength, uint8_t element) {
    return algorithm_sortedArray_insertIndex(inputArray, inputArrayTotalCapacity, inputArrayLength, &element, sizeof(uint8_t), uint8_t_compare);
}
size_t algorithm_sortedArray_insertIndexForInt8(int8_t inputArray[], size_t inputArrayTotalCapacity, size_t inputArrayLength, int8_t element) {
    return algorithm_sortedArray_insertIndex(inputArray, inputArrayTotalCapacity, inputArrayLength, &element, sizeof(int8_t), int8_t_compare);
}

size_t algorithm_sortedArray_insertIndexForUint16(uint16_t inputArray[], size_t inputArrayTotalCapacity, size_t inputArrayLength, uint16_t element) {
    return algorithm_sortedArray_insertIndex(inputArray, inputArrayTotalCapacity, inputArrayLength, &element, sizeof(uint16_t), uint16_t_compare);
}
size_t algorithm_sortedArray_insertIndexForInt16(int16_t inputArray[], size_t inputArrayTotalCapacity, size_t inputArrayLength, int16_t element) {
    return algorithm_sortedArray_insertIndex(inputArray, inputArrayTotalCapacity, inputArrayLength, &element, sizeof(int16_t), int16_t_compare);
}
size_t algorithm_sortedArray_insertIndexForUint32(uint32_t inputArray[], size_t inputArrayTotalCapacity, size_t inputArrayLength, uint32_t element) {
    return algorithm_sortedArray_insertIndex(inputArray, inputArrayTotalCapacity, inputArrayLength, &element, sizeof(uint32_t), uint32_t_compare);
}
size_t algorithm_sortedArray_insertIndexForInt32(int32_t inputArray[], size_t inputArrayTotalCapacity, size_t inputArrayLength, int32_t element) {
    return algorithm_sortedArray_insertIndex(inputArray, inputArrayTotalCapacity, inputArrayLength, &element, sizeof(int32_t), int32_t_compare);
}
size_t algorithm_sortedArray_insertIndexForUint64(uint64_t inputArray[], size_t inputArrayTotalCapacity, size_t inputArrayLength, uint64_t element) {
    return algorithm_sortedArray_insertIndex(inputArray, inputArrayTotalCapacity, inputArrayLength, &element, sizeof(uint64_t), uint64_t_compare);
}
size_t algorithm_sortedArray_insertIndexForInt64(int64_t inputArray[], size_t inputArrayTotalCapacity, size_t inputArrayLength, int64_t element) {
    return algorithm_sortedArray_insertIndex(inputArray, inputArrayTotalCapacity, inputArrayLength, &element, sizeof(int64_t), int64_t_compare);
}

//===================================================================================================================================================================================
