#include <mustbeorganized/libBitwiseTest.h>
#include "uint8array.h"
void bitwise_uint8Array_setBit_demo1() {
    int64_t result = -1;
    uint8_t bitMap[8] = {0};
    // 0011000000100000000001011000000000100000110000000001001100001110
    ////unsignedCharArray_writeAsHexadecimal(stdout, bitMap, ARRAY_LENGTH(bitMap));

    bool value = true;
    result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(3), value);
    result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(4), value);
    result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(11), value);
    result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(22), value);
    result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(24), value);
    result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(25), value);
    result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(35), value);
    result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(41), value);
    result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(42), value);
    result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(52), value);
    result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(55), value);
    result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(56), value);
    result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(61), value);
    result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(62), value);
    result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(63), value);

    //unsignedCharArray_writeAsHexadecimal(stdout, bitMap, ARRAY_LENGTH(bitMap));
    // 3020058020C0130E
    value = false;

    result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(3), value);
    result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(4), value);
    result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(11), value);
    result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(22), value);
    result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(24), value);
    result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(25), value);
    result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(35), value);
    result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(41), value);
    result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(42), value);
    result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(52), value);
    result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(55), value);
    result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(56), value);
    result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(61), value);
    result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(62), value);
    result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(63), value);

    //unsignedCharArray_writeAsHexadecimal(stdout, bitMap, ARRAY_LENGTH(bitMap));
}

void bitwise_uint8Array_setBit_demo2() {
    int32_t result = -4;
    uint8_t bitMap[8 * 2] = {0};
    bool value = false;
    int64_t bitNumber = 0;
    //unsignedCharArray_writeAsHexadecimal(stdout, bitMap, ARRAY_LENGTH(bitMap));

    value = true;
    int64_t count = 128;
    for (size_t i = BIT_WISE_BIT_NUMBER(1); i <= BIT_WISE_BIT_NUMBER(count); i++) {
        result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), i, value);
        //unsignedCharArray_writeAsHexadecimal(stdout, bitMap, ARRAY_LENGTH(bitMap));
    }
}
void bitwise_uint8Array_setBit_demo3() {
    int32_t result = -4;
    uint8_t bitMap[8 * 2] = {0};
    bool value = false;
    int64_t bitNumber = 0;
    //unsignedCharArray_writeAsHexadecimal(stdout, bitMap, ARRAY_LENGTH(bitMap));

    memset(bitMap, 0, sizeof(bitMap));
    value = true;
    uint8_t bitFields[] = {1, 2, 6, 7, 9, 24, 65, 124, 125, 128};
    for (size_t i = 0; i <= ARRAY_LENGTH(bitFields) - 1; i++) {
        // fprintf(stdout, "i: %d, bitFields[i]: %d\n", i, bitFields[i]);
        result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(bitFields[i]), value);
        // //unsignedCharArray_writeAsHexadecimal(stdout, bitMap, ARRAY_LENGTH(bitMap));
    }
    // result must be C6800100000000008000000000000019
    //unsignedCharArray_writeAsHexadecimal(stdout, bitMap, ARRAY_LENGTH(bitMap));
}
void bitwise_uint8Array_setBit_demo4() {
        int64_t result = -4;
        uint8_t bitMap[8 * 2] = {0};
        bool value = false;
        int64_t bitNumber = 0;
        //unsignedCharArray_writeAsHexadecimal(stdout, bitMap, ARRAY_LENGTH(bitMap));

        value = true;
        uint8_t bitFields[] = {1, 2, 6, 7, 9, 24, 65, 124, 125, 128};
        for (size_t i = 0; i <= ARRAY_LENGTH(bitFields) - 1; i++) {
            // fprintf(stdout, "i: %d, bitFields[i]: %d\n", i, bitFields[i]);
            result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(bitFields[i]), value);
            // //unsignedCharArray_writeAsHexadecimal(stdout, bitMap, ARRAY_LENGTH(bitMap));
        }
        // result must be C6800100000000008000000000000019
        //unsignedCharArray_writeAsHexadecimal(stdout, bitMap, ARRAY_LENGTH(bitMap));
        fprintf(stdout, "--------------------------------------------\n");

        for (size_t i = 0; i <= ARRAY_LENGTH(bitFields) - 1; i++) {
            // fprintf(stdout, "i: %d, bitFields[i]: %d\n", i, bitFields[i]);
            result = bitwise_uint8Array_getBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(bitFields[i]));
            if (result < 0) {
                fprintf(stdout, "Error\n");
            } else {
                fprintf(stdout, "%lld, %s\n", (long long)(result), string_boolalpha((bool)result));
            }
        }
        fprintf(stdout, "--------------------------------------------\n");
        // for (size_t i = 0; i <= ARRAY_LENGTH(bitFields) - 1; i++) {
        for (size_t i = 1; i <= 128; i++) {
            fprintf(stdout, "bit number: %zu, ", i);
            // fprintf(stdout, "i: %d, bitFields[i]: %d\n", i, bitFields[i]);
            // result = bitwise_uint8Array_getBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(bitFields[i]));
            result = bitwise_uint8Array_getBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(i));
            if (result < 0) {
                fprintf(stdout, "Error\n");
            } else {
                fprintf(stdout, "%lld, %s\n", (long long)(result), string_boolalpha((bool)result));
            }
        }
        fprintf(stdout, "--------------------------------------------\n");
        //unsignedCharArray_writeAsHexadecimal(stdout, bitMap, ARRAY_LENGTH(bitMap));
        result = bitwise_uint8Array_setBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(bitFields[0]), false);
        fprintf(stdout, "result: %lld\n");
        //unsignedCharArray_writeAsHexadecimal(stdout, bitMap, ARRAY_LENGTH(bitMap));
        fprintf(stdout, "--------------------------------------------\n");
        for (size_t i = 1; i <= 128; i++) {
            fprintf(stdout, "bit number: %zu, ", i);
            // fprintf(stdout, "i: %d, bitFields[i]: %d\n", i, bitFields[i]);
            // result = bitwise_uint8Array_getBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(bitFields[i]));
            result = bitwise_uint8Array_getBit(bitMap, ARRAY_LENGTH(bitMap), BIT_WISE_BIT_NUMBER(i));
            if (result < 0) {
                fprintf(stdout, "Error\n");
            } else {
                fprintf(stdout, "%lld, %s\n", (long long)(result), string_boolalpha((bool)result));
            }
        }
}
