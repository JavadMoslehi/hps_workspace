#include <mustbeorganized/libBitwise.h>

//==========================================================================================================================================
// Read this link: https://stackoverflow.com/questions/47981/how-to-set-clear-and-toggle-a-single-bit
//
// Setting a bit
// Use the bitwise OR operator (|) to set nth bit of number to 1.
//
// Can be whatever unsigned integer type you want, but
// it's important to use the same type everywhere to avoid
// performance issues caused by mixing integer types.
typedef unsigned long Uint;
//
// In C++, this can be template.
// In C11, you can make it generic with _Generic, or with macros prior to C11.
inline Uint bit_set(Uint number, Uint n) {
    return number | ((Uint)1 << n);
}
// Note that it's undefined behavior to shift by more than the width of a Uint. The same applies to all remaining examples.
// Clearing a bit
// Use the bitwise AND operator (&) to set the nth bit of number to 0.
inline Uint bit_clear(Uint number, Uint n) {
    return number & ~((Uint)1 << n);
}
// Toggling a bit
// Use the bitwise XOR operator (^) to toggle the nth bit of number.
inline Uint bit_toggle(Uint number, Uint n) {
    return number ^ ((Uint)1 << n);
}
// Checking a bit
// You didn't ask for this, but I might as well add it.
//
// To check a bit, shift number n to the right, then bitwise AND it:
//
// bool requires #include <stdbool.h> prior to C23
inline bool bit_check(Uint number, Uint n) {
    return (number >> n) & (Uint)1;
}
// Changing the nth bit to x
// There are alternatives with worse codegen, but the best way is to clear the bit like in bit_clear, then set the bit to value, similar to bit_set.
inline Uint bit_set_to(Uint number, Uint n, bool x) {
    return (number & ~((Uint)1 << n)) | ((Uint)x << n);
}
//==========================================================================================================================================
int64_t bitwise_uint8Array_findBitPositionInWhichIndexOfArray(uint8_t thisArray[], int64_t thisArrayLength, int64_t bitNumber) {
    for (size_t i = 0; i < thisArrayLength; i++) {
        if (*(thisArray + i) & (1 << bitNumber)) {
            return i;  // Return the index if the bit is found
        }
    }
    return -1;  // Return -1 if the bit is not found in the array
}
void setBit(uint8_t array[], int position) {
    int index = position / 8;    // Calculate the index of the byte containing the bit
    int bit = position % 8;      // Calculate the position of the bit within the byte
    array[index] |= (1 << bit);  // Set the bit at the specified position
}
void clearBit(uint8_t* array, int position) {
    int index = position / 8;     // Calculate the index of the byte containing the bit
    int bit = position % 8;       // Calculate the position of the bit within the byte
    array[index] &= ~(1 << bit);  // Clear the bit at the specified position
}

void bitOn_new(uint8_t* buf, uint8_t idx) {
    debug_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("idx: %hhu"), idx);
    idx--;
    while (idx >= 8) {
        buf++;
        idx -= 8;
    }
    debug_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("idx: %hhu"), idx);
    *buf |= (0x01 << (7 - idx));
}
void bitOff_new(uint8_t* buf, uint8_t idx) {
    idx--;
    while (idx >= 8) {
        buf++;
        idx -= 8;
    }
    *buf &= ~(1 << idx);  // Clear the bit at the specified idx
}
//=======================================================================================================================================================================================================================
//=======================================================================================================================================================================================================================
//=======================================================================================================================================================================================================================
//=======================================================================================================================================================================================================================
//=======================================================================================================================================================================================================================
//=======================================================================================================================================================================================================================
//=======================================================================================================================================================================================================================
//=======================================================================================================================================================================================================================
//=======================================================================================================================================================================================================================
//=======================================================================================================================================================================================================================
int64_t bitwise_uint8Array_setBit(uint8_t __thisArray__[], size_t __thisArrayLength__, int64_t bitNumber, bool bitValue) {
    // if (ARRAY_IS_NOT_VALID(__thisArray__, __thisArrayLength__) || ARRAY_BIT_NUMBER_IS_NOT_VALID(__thisArray__, __thisArrayLength__, bitNumber)) {
    //     return -1;
    // }

	//        if (ARRAY_IS_NOT_VALID(__thisArray__, __thisArrayLength__) ) {
//            fprintf(stdout, "%ld, outputArray is not valid\n",__LINE__);
//        return -1;
//    }

	//    if (ARRAY_BIT_NUMBER_IS_NOT_VALID(__thisArray__, __thisArrayLength__, bitNumber)) {
//        fprintf(stdout, "%ld, bitNumber is not valid\n",__LINE__);
//        return -2;
//    }
    size_t __thisArrayIndex__ = bitNumber / 8;             // Calculate the index of the byte containing the bit
    size_t bitNumberAt__thisArrayIndex__ = bitNumber % 8;  // Calculate the position of the bit within the byte

    // this is false, I know, but if you want to bitmap in iso8583, you should use (7 - bitNumberAt__thisArrayIndex__) instead of (bitNumberAt__thisArrayIndex__)
    (bitValue == true)
        ? (*(__thisArray__ + __thisArrayIndex__) |= (((uint8_t)1) << (7 - bitNumberAt__thisArrayIndex__)))   // Set the bit at the specified position
        : (*(__thisArray__ + __thisArrayIndex__) &= (~(((uint8_t)1) << (7 - bitNumberAt__thisArrayIndex__))));  // Clear the bit at the specified position
    return bitNumber;
}

int64_t bitwise_uint8Array_getBit(const uint8_t __thisArray__[], size_t __thisArrayLength__, int64_t bitNumber) {
//    if (!array_is_valid(__thisArray__, __thisArrayLength__) || !ARRAY_BIT_NUMBER_IS_VALID(__thisArray__, __thisArrayLength__, bitNumber)) {
//        return -1;
//    }

    // while (bitNumber >= 7) {
    //     thisArray++;
    //     bitNumber -= 7;
    // }
    // return (((*(thisArray)) >> (7 - bitNumber)) & 0x01);
    size_t __thisArrayIndex__ = bitNumber / 8;             // Calculate the index of the byte containing the bit
    size_t bitNumberAt__thisArrayIndex__ = bitNumber % 8;  // Calculate the position of the bit within the byte
    // this is false, I know, but if you want to bitmap in iso8583, you should use (7 - bitNumberAt__thisArrayIndex__) instead of (bitNumberAt__thisArrayIndex__)
    return (((*(__thisArray__ + __thisArrayIndex__)) >> (7 - bitNumberAt__thisArrayIndex__)) & 1);
}
//=======================================================================================================================================================================================================================
//=======================================================================================================================================================================================================================
//=======================================================================================================================================================================================================================
//=======================================================================================================================================================================================================================
//=======================================================================================================================================================================================================================
//=======================================================================================================================================================================================================================
//=======================================================================================================================================================================================================================
//=======================================================================================================================================================================================================================
//=======================================================================================================================================================================================================================
//=======================================================================================================================================================================================================================
// // Function to set the kth bit of n
// int setBit(int n, int k)
// {
//     return (n | (1 << (k - 1)));
// }

// // Function to clear the kth bit of n
// int clearBit(int n, int k)
// {
//     return (n & (~(1 << (k - 1))));
// }

// // Function to toggle the kth bit of n
// int toggleBit(int n, int k)
// {
//     return (n ^ (1 << (k - 1)));
// }

// // Driver code
// int main()
// {
//     int n = 5, k = 1;
//
//     printf("%d with %d-th bit Set: %d\n",
//            n, k, setBit(n, k));
//     printf("%d with %d-th bit Cleared: %d\n",
//            n, k, clearBit(n, k));
//     printf("%d with %d-th bit Toggled: %d\n",
//            n, k, toggleBit(n, k));
//     return 0;
// }



// //get number of digits in the numeric value based on base
// uint8_t getNumLen(uint64_t number, uint64_t base) {
// 	uint8_t ret;
//
// 	ret = 0;
// 	while (number) {
// 		ret++;
// 		number /= base;
// 	}
// 	return ret;
// }

// unsigned char num2dec(char* decimal, long number, unsigned char len) {
// 	unsigned char ret;                   //to be returned: number of characters processed
// 	unsigned char idx;                   //current index
//
// 										 //normally len is the length of the acceptor
// 										 //if len is large, destination is zero padded from left
// 	if (!len) {                  //calculate len to be equal to the number of decimal digits in num
// 		len = getNumLen(number, 10);
// 		if (!len)
// 			len = 1;            //zero should be converted to "0"
// 	}
//
// 	ret = len;                  //number of bytes processed is returned
// 	idx = len;
// 	decimal[idx] = 0;
// 	while (idx--) {              //fill dec from right to left
// 		decimal[idx] = (char)((number % 10) + '0');
// 		number /= 10;
// 	}
//
// 	return ret;
// }
// int32_t setBit(unsigned char* inputBitMask, unsigned char parameterNumber, unsigned char minimumParameterNumber, unsigned char maximumParameterNumber) {
// 	unsigned char temporary;
// 	if ((parameterNumber < minimumParameterNumber) || (parameterNumber > maximumParameterNumber)) {
// 		return -1;
// 	}
// 	temporary = (1 << ((8 - (parameterNumber % 8)) % 8));
// 	inputBitMask[(parameterNumber - 1) / 8] |= temporary;
// 	return 0;
// }
