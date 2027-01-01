#include <float.h>
#include <limits.h>
#include <mustbeorganized/DataType.h>
#include <mustbeorganized/libIntArray.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


/*
An integer literal can be a decimal, octal, or hexadecimal constant.
A prefix specifies the base or radix:
        0x or 0X for hexadecimal,
        0 for octal
        and nothing for decimal.

An integer literal can also have a suffix that is a combination of U and L,
for unsigned and long, respectively. The suffix can be uppercase or lowercase and can be in any order.

85         //decimal
0213       //octal
0x4b       //hexadecimal
30         //int
30u        //unsigned int
30l        //long
30ul       //unsigned long

Examples for Defining Integer Constants:
Decimal Representation	Octal Representation		Hexadecimal Representation		Description
2016U					03740u					0x7E0u						Unsigned integer
2147483697l				02000000061l				0x80000031l					Long Integer
2147483697ul				020000000061ul			0x80000031ul					Unsigned Long Integer
*/

//================================================================================================================================================
void demo_macro_DATA_TYPE_GET_BIT_VALUE() {
    int i = 0;
    {
        unsigned char unsignedChar = 0x01;
        for (i = 0; i < sizeof(unsignedChar) * 8; i++) {
            fprintf(stdout, "%dth: %d\n", DATA_TYPE_GET_VALID_BIT_NUMBER(unsignedChar, i), DATA_TYPE_GET_BIT_VALUE(unsignedChar, i));
        }
    }
    fprintf(stdout, "-----------------------------\n");
    {
        unsigned short unsignedShort = 0x0123;
        for (i = 0; i < sizeof(unsignedShort) * 8; i++) {
            fprintf(stdout, "%dth: %d\n", DATA_TYPE_GET_VALID_BIT_NUMBER(unsignedShort, i), DATA_TYPE_GET_BIT_VALUE(unsignedShort, i));
        }
    }
    fprintf(stdout, "-----------------------------\n");
    {
        unsigned int unsignedInt = 0x01234567;
        for (i = 0; i < sizeof(unsignedInt) * 8; i++) {
            fprintf(stdout, "%dth: %d\n", DATA_TYPE_GET_VALID_BIT_NUMBER(unsignedInt, i), DATA_TYPE_GET_BIT_VALUE(unsignedInt, i));
        }
    }
    fprintf(stdout, "-----------------------------\n");
    {
        unsigned long unsignedLong = 0x01234567;
        for (i = 0; i < sizeof(unsignedLong) * 8; i++) {
            fprintf(stdout, "%dth: %d\n", DATA_TYPE_GET_VALID_BIT_NUMBER(unsignedLong, i), DATA_TYPE_GET_BIT_VALUE(unsignedLong, i));
        }
    }
    fprintf(stdout, "-----------------------------\n");
    {
        unsigned long long unsignedLongLong = 0x0123456789ABCDEF;
        for (i = 0; i < sizeof(unsignedLongLong) * 8; i++) {
            fprintf(stdout, "%dth: %d\n", DATA_TYPE_GET_VALID_BIT_NUMBER(unsignedLongLong, i), DATA_TYPE_GET_BIT_VALUE(unsignedLongLong, i));
        }
    }
    fprintf(stdout, "-----------------------------\n");
}
void demo_DATA_TYPE_SET_BIT_VALUE_TO_0() {
    int i = 0;
    {
        unsigned char input = 0x01;
        fprintf(stdout, "Before input: %hhX\n", input);
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            DATA_TYPE_SET_BIT_VALUE_TO_0(input, i);
        }
        fprintf(stdout, "After input: %hhX\n", input);
    }
    fprintf(stdout, "-----------------------------\n");
    {
        unsigned short input = 0x0123;
        fprintf(stdout, "Before input: %hX\n", input);
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            DATA_TYPE_SET_BIT_VALUE_TO_0(input, i);
        }
        fprintf(stdout, "After input: %hX\n", input);
    }
    fprintf(stdout, "-----------------------------\n");
    {
        unsigned int input = 0x01234567;
        fprintf(stdout, "Before input: %X\n", input);
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            DATA_TYPE_SET_BIT_VALUE_TO_0(input, i);
        }
        fprintf(stdout, "After input: %X\n", input);
    }
    fprintf(stdout, "-----------------------------\n");
    {
        unsigned long input = 0x01234567;
        fprintf(stdout, "Before input: %lX\n", input);
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            DATA_TYPE_SET_BIT_VALUE_TO_0(input, i);
        }
        fprintf(stdout, "After input: %lX\n", input);
    }
    fprintf(stdout, "-----------------------------\n");
    {
        unsigned long long input = 0x0123456789ABCDEF;
        fprintf(stdout, "Before input: %llX\n", input);
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            DATA_TYPE_SET_BIT_VALUE_TO_0(input, i);
        }
        fprintf(stdout, "After input: %llX\n", input);
    }
    fprintf(stdout, "-----------------------------\n");
}
void demo_DATA_TYPE_SET_BIT_VALUE_TO_1() {
    int i = 0;
    {
        unsigned char input = 0x01;
        fprintf(stdout, "Before input: %hhX\n", input);
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            DATA_TYPE_SET_BIT_VALUE_TO_1(input, i);
        }
        fprintf(stdout, "After input: %hhX\n", input);
    }
    fprintf(stdout, "-----------------------------\n");
    {
        unsigned short input = 0x0123;
        fprintf(stdout, "Before input: %hX\n", input);
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            DATA_TYPE_SET_BIT_VALUE_TO_1(input, i);
        }
        fprintf(stdout, "After input: %hX\n", input);
    }
    fprintf(stdout, "-----------------------------\n");
    {
        unsigned int input = 0x01234567;
        fprintf(stdout, "Before input: %X\n", input);
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            DATA_TYPE_SET_BIT_VALUE_TO_1(input, i);
        }
        fprintf(stdout, "After input: %X\n", input);
    }
    fprintf(stdout, "-----------------------------\n");
    {
        unsigned long input = 0x01234567;
        fprintf(stdout, "Before input: %lX\n", input);
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            DATA_TYPE_SET_BIT_VALUE_TO_1(input, i);
        }
        fprintf(stdout, "After input: %lX\n", input);
    }
    fprintf(stdout, "-----------------------------\n");
    {
        unsigned long long input = 0x0123456789ABCDEF;
        fprintf(stdout, "Before input: %llX\n", input);
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            DATA_TYPE_SET_BIT_VALUE_TO_1(input, i);
        }
        fprintf(stdout, "After input: %llX\n", input);
    }
    fprintf(stdout, "-----------------------------\n");
}
void demo_DATA_TYPE_REVERSE_BIT_VALUE() {
    int i = 0;
    {
        unsigned char input = 0x01;
        fprintf(stdout, "Before input: %hhX\n", input);
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            DATA_TYPE_REVERSE_BIT_VALUE(input, i);
        }
        fprintf(stdout, "After input: %hhX\n", input);
    }
    fprintf(stdout, "-----------------------------\n");
    {
        unsigned short input = 0x0123;
        fprintf(stdout, "Before input: %hX\n", input);
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            DATA_TYPE_REVERSE_BIT_VALUE(input, i);
        }
        fprintf(stdout, "After input: %hX\n", input);
    }
    fprintf(stdout, "-----------------------------\n");
    {
        unsigned int input = 0x01234567;
        fprintf(stdout, "Before input: %X\n", input);
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            DATA_TYPE_REVERSE_BIT_VALUE(input, i);
        }
        fprintf(stdout, "After input: %X\n", input);
    }
    fprintf(stdout, "-----------------------------\n");
    {
        unsigned long input = 0x01234567;
        fprintf(stdout, "Before input: %lX\n", input);
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            DATA_TYPE_REVERSE_BIT_VALUE(input, i);
        }
        fprintf(stdout, "After input: %lX\n", input);
    }
    fprintf(stdout, "-----------------------------\n");
    {
        unsigned long long input = 0x0123456789ABCDEF;
        fprintf(stdout, "Before input: %llX\n", input);
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            DATA_TYPE_REVERSE_BIT_VALUE(input, i);
        }
        fprintf(stdout, "After input: %llX\n", input);
    }
    fprintf(stdout, "-----------------------------\n");
}
void demo_MACRO_OF_BIT_WISE() {
    demo_macro_DATA_TYPE_GET_BIT_VALUE();
    demo_DATA_TYPE_SET_BIT_VALUE_TO_0();
    demo_DATA_TYPE_SET_BIT_VALUE_TO_1();
    demo_DATA_TYPE_REVERSE_BIT_VALUE();
}
//================================================================================================================================================
int charArray_convertToHexString(char *outputHexString, char inputArray[], int inputArrayLength) {
    int i;
    for (i = 0; i < inputArrayLength; i++) {
        sprintf(outputHexString + (i * 2), "%02hhX", inputArray[i]);
    }
    outputHexString[i * 2] = '\0';
    return i * 2;
}
int unsignedCharArray_convertToHexString(unsigned char *outputHexString, unsigned char inputArray[], int inputArrayLength) {
    int i;
    for (i = 0; i < inputArrayLength; i++) {
        sprintf((char *)(outputHexString + (i * 2)), "%02hhX", inputArray[i]);
    }
    outputHexString[i * 2] = '\0';
    return (i * 2);
}
int unsignedCharArray_convertToCharacterString(unsigned char *outputCharString, unsigned char inputArray[], int inputArrayLength) {
    int i;
    for (i = 0; i < inputArrayLength; i++) {
        if (inputArray[i] == 0) {
            sprintf((char *)(outputCharString + (i)), "%c", '0');
        } else {
            sprintf((char *)(outputCharString + (i)), "%c", (unsigned char)inputArray[i]);
        }
    }
    outputCharString[i] = '\0';
    return i;
}
int charArray_convertToCharacterString(char *outputCharString, char inputArray[], int inputArrayLength) {
    int i;
    for (i = 0; i < inputArrayLength; i++) {
        if (inputArray[i] == 0) {
            sprintf(outputCharString + (i), "%c", '0');
        } else {
            sprintf(outputCharString + (i), "%c", (char)inputArray[i]);
        }
    }
    outputCharString[i] = '\0';
    return i;
}
void demo_unsignedCharArray_convertToString(unsigned char inputArray[], int inputArrayLength) {
    ////unsignedCharArray_writeAsHexadecimal(stdout, inputArray, inputArrayLength);
    unsigned char *string;
    string = (unsigned char *)((char *)malloc((sizeof(unsigned char) * inputArrayLength * 2) + 1));

    if (string == NULL) {
        return;
    }
    {
        memset(string, 0, ((sizeof(unsigned char) * inputArrayLength * 2) + 1));
        unsignedCharArray_convertToHexString(string, inputArray, inputArrayLength);
        fprintf(stdout, "HexString array: %s\n", string);

        memset(string, 0, ((sizeof(unsigned char) * inputArrayLength * 2) + 1));
        unsignedCharArray_convertToCharacterString(string, inputArray, inputArrayLength);
        fprintf(stdout, "Unsigned char string: %s\n", string);

        memset(string, 0, ((sizeof(unsigned char) * inputArrayLength * 2) + 1));
        charArray_convertToCharacterString((char *)(string), (char *)(inputArray), inputArrayLength);
        fprintf(stdout, "Char string: %s\n", string);
    }
    free(string);
}


//=================================================================================================================================
char char_convertToHexString(char *outputHexString, char inputCharacter) {
    // SCHAR_MIN = 0x80 or -128
    // SCHAR_MAX = 0x7F or +127
    if (SCHAR_MIN > inputCharacter || inputCharacter > SCHAR_MAX) {
        return -1;
    }
    sprintf(outputHexString, "%02hhX", inputCharacter);
    outputHexString[1 * 2] = '\0';
    return 0;
}
char unsignedChar_convertToHexString(unsigned char *outputHexString, unsigned char inputCharacter) {
    // UCHAR_MAX = 0xFF or 255
    if (0 > inputCharacter || inputCharacter > UCHAR_MAX) {
        return -1;
    }
    sprintf((char *)(outputHexString), "%02hhX", inputCharacter);
    outputHexString[1 * 2] = '\0';
    return 0;
}
char char_convertToDecimalString(char *outputDecimalString, char inputCharacter) {
    // SCHAR_MIN = 0x80 or -128
    // SCHAR_MAX = 0x7F or +127

    //%hhi and %hhd are equals
    if (SCHAR_MIN > inputCharacter || inputCharacter > SCHAR_MAX) {
        return -1;
    }
    sprintf(outputDecimalString, "%hhu", inputCharacter);  // sprintf(outputDecimalString, "%03hhi", inputCharacter);
    return 0;
}
char unsignedChar_convertToDecimalString(unsigned char *outputDecimalString, unsigned char inputCharacter) {
    // UCHAR_MAX = 0xFF or 255
    if (0 > inputCharacter || inputCharacter > UCHAR_MAX) {
        return -1;
    }
    sprintf((char *)(outputDecimalString), "%hhu", inputCharacter);  // sprintf(outputDecimalString, "%03hhu", inputCharacter);
    return 0;
}
char char_convertToOctalString(char *outputOctalString, char inputCharacter) {
    // SCHAR_MIN = 0x80 or -128
    // SCHAR_MAX = 0x7F or +127

    //%hhi and %hhd are equals
    if (SCHAR_MIN > inputCharacter || inputCharacter > SCHAR_MAX) {
        return -1;
    }
    sprintf(outputOctalString, "%hho", inputCharacter);  // sprintf(outputOctalString, "%03hho", inputCharacter);
    return 0;
}
char unsignedChar_convertToOctalString(unsigned char *outputOctalString, unsigned char inputCharacter) {
    // UCHAR_MAX = 0xFF or 255
    if (0 > inputCharacter || inputCharacter > UCHAR_MAX) {
        return -1;
    }
    sprintf((char *)(outputOctalString), "%hho", inputCharacter);  // sprintf(outputOctalString, "%03hho", inputCharacter);
    return 0;
}
char char_convertToCharacterString(char *outputCharacterString, char inputCharacter) {
    // SCHAR_MIN = 0x80 or -128
    // SCHAR_MAX = 0x7F or +127
    if (SCHAR_MIN > inputCharacter || inputCharacter > SCHAR_MAX) {
        return -1;
    }
    sprintf(outputCharacterString, "%C", inputCharacter);
    outputCharacterString[1] = '\0';
    return 0;
}
char unsignedChar_convertToCharacterString(unsigned char *outputCharacterString, unsigned char inputCharacter) {
    // UCHAR_MAX = 0xFF or 255
    if (0 > inputCharacter || inputCharacter > UCHAR_MAX) {
        return -1;
    }
    sprintf((char *)(outputCharacterString), "%C", inputCharacter);
    outputCharacterString[1] = '\0';
    return 0;
}
void demo_char_convertToString(char input) {
    char stringOfCharacterVariable[100 + 1];
    {
        memset(stringOfCharacterVariable, 0, sizeof(stringOfCharacterVariable));
        char_convertToHexString(stringOfCharacterVariable, input);
        fprintf(stdout, "Hex string of %d: %s\n", input, stringOfCharacterVariable);

        memset(stringOfCharacterVariable, 0, sizeof(stringOfCharacterVariable));
        char_convertToDecimalString(stringOfCharacterVariable, input);
        fprintf(stdout, "Decimal string of %d: %s\n", input, stringOfCharacterVariable);

        memset(stringOfCharacterVariable, 0, sizeof(stringOfCharacterVariable));
        char_convertToCharacterString(stringOfCharacterVariable, input);
        fprintf(stdout, "Char string of %c: %s\n", input, stringOfCharacterVariable);

        memset(stringOfCharacterVariable, 0, sizeof(stringOfCharacterVariable));
        char_convertToOctalString(stringOfCharacterVariable, input);
        fprintf(stdout, "Octal string of %d: %s\n", input, stringOfCharacterVariable);
    }
}
void demo_unsignedChar_convertToString(unsigned char input) {
    char stringOfCharacterVariable[100 + 1];
    {
        memset(stringOfCharacterVariable, 0, sizeof(stringOfCharacterVariable));
        unsignedChar_convertToHexString((unsigned char *)(stringOfCharacterVariable), input);
        fprintf(stdout, "Hex string of %d: %s\n", input, stringOfCharacterVariable);

        memset(stringOfCharacterVariable, 0, sizeof(stringOfCharacterVariable));
        unsignedChar_convertToDecimalString((unsigned char *)(stringOfCharacterVariable), input);
        fprintf(stdout, "Decimal string of %d: %s\n", input, stringOfCharacterVariable);

        memset(stringOfCharacterVariable, 0, sizeof(stringOfCharacterVariable));
        unsignedChar_convertToCharacterString((unsigned char *)(stringOfCharacterVariable), input);
        fprintf(stdout, "Char string of %c: %s\n", input, stringOfCharacterVariable);

        memset(stringOfCharacterVariable, 0, sizeof(stringOfCharacterVariable));
        unsignedChar_convertToOctalString((unsigned char *)(stringOfCharacterVariable), input);
        fprintf(stdout, "Octal string of %d: %s\n", input, stringOfCharacterVariable);
    }
}
//====================================================================================================================
char short_convertToHexString(char *outputHexString, short inputShort) {
    // SHRT_MIN = 0x8000 or -32768
    // SHRT_MAX = 0x7FFF or +32767
    if (SHRT_MIN > inputShort || inputShort > SHRT_MAX) {
        return -1;
    }
    switch (sizeof(inputShort)) {
        case 2:
            sprintf(outputHexString, "%04hX", inputShort);
            break;
        case 4:
            sprintf(outputHexString, "%08hX", inputShort);
            break;
    }
    return 0;
}
char unsignedShort_convertToHexString(unsigned char *outputHexString, unsigned short inputShort) {
    // SHRT_MAX = 0xFFFF or 65535
    if (0 > inputShort || inputShort > USHRT_MAX) {
        return -1;
    }
    switch (sizeof(inputShort)) {
        case 2:
            sprintf((char *)(outputHexString), "%04hX", inputShort);
            break;
        case 4:
            sprintf((char *)(outputHexString), "%08hX", inputShort);
            break;
    }
    return 0;
}
char short_convertToDecimalString(char *outputDecimalString, short inputShort) {
    // SHRT_MIN = 0x8000 or -32768
    // SHRT_MAX = 0x7FFF or +32767
    if (SHRT_MIN > inputShort || inputShort > SHRT_MAX) {
        return -1;
    }
    //%hi or %hd are equals
    switch (sizeof(inputShort)) {
        case 2:
            sprintf(outputDecimalString, "%hi", inputShort);  // sprintf(outputDecimalString, "%05hi", inputShort);
            break;

        case 4:
            sprintf(outputDecimalString, "%hi", inputShort);  // sprintf(outputDecimalString, "%010hi", inputShort);
            break;
    }
    return 0;
}
char unsignedShort_convertToDecimalString(unsigned char *outputDecimalString, unsigned short inputShort) {
    // SHRT_MAX = 0xFFFF or 65535
    if (0 > inputShort || inputShort > USHRT_MAX) {
        return -1;
    }
    switch (sizeof(inputShort)) {
        case 2:
            sprintf((char *)(outputDecimalString), "%hu", inputShort);  // sprintf(outputDecimalString, "%05hu", inputShort);
            break;

        case 4:
            sprintf((char *)(outputDecimalString), "%hu", inputShort);  // sprintf(outputDecimalString, "%010hu", inputShort);
            break;
    }
    return 0;
}
char short_convertToOctalString(char *outputOctalString, short inputShort) {
    // SHRT_MIN = 0x8000 or -32768
    // SHRT_MAX = 0x7FFF or +32767
    if (SHRT_MIN > inputShort || inputShort > SHRT_MAX) {
        return -1;
    }
    //%hi or %hd are equals
    switch (sizeof(inputShort)) {
        case 2:
            sprintf(outputOctalString, "%ho", inputShort);  // sprintf(outputOctalString, "%06ho", inputShort);
            break;

        case 4:
            sprintf(outputOctalString, "%ho", inputShort);  // sprintf(outputOctalString, "%012ho", inputShort);
            break;
    }
    return 0;
}
void demo_short_convertToString(short input) {
    char stringOfShortVariable[100 + 1] = {0};
    {
        memset(stringOfShortVariable, 0, sizeof(stringOfShortVariable));
        short_convertToHexString(stringOfShortVariable, input);
        fprintf(stdout, "Hex string of %hhd: %s\n", input, stringOfShortVariable);

        memset(stringOfShortVariable, 0, sizeof(stringOfShortVariable));
        short_convertToDecimalString(stringOfShortVariable, input);
        fprintf(stdout, "Decimal string of %hhd: %s\n", input, stringOfShortVariable);

        memset(stringOfShortVariable, 0, sizeof(stringOfShortVariable));
        short_convertToOctalString(stringOfShortVariable, input);
        fprintf(stdout, "Octal string of %hho: %s\n", input, stringOfShortVariable);
    }
}
char unsignedShort_convertToOctalString(unsigned char *outputOctalString, unsigned short inputShort) {
    // SHRT_MAX = 0xFFFF or 65535
    if (0 > inputShort || inputShort > USHRT_MAX) {
        return -1;
    }
    switch (sizeof(inputShort)) {
        case 2:
            sprintf((char *)(outputOctalString), "%ho", inputShort);  // sprintf(outputOctalString, "%06ho", inputShort);
            break;

        case 4:
            sprintf((char *)(outputOctalString), "%ho", inputShort);  // sprintf(outputOctalString, "%012ho", inputShort);
            break;
    }
    return 0;
}
void demo_unsignedShort_convertToString(unsigned short input) {
    char stringOfShortVariable[100 + 1] = {0};
    {
        memset(stringOfShortVariable, 0, sizeof(stringOfShortVariable));
        unsignedShort_convertToHexString((unsigned char *)(stringOfShortVariable), input);
        fprintf(stdout, "Hex string of %hhi: %s\n", input, stringOfShortVariable);

        memset(stringOfShortVariable, 0, sizeof(stringOfShortVariable));
        unsignedShort_convertToDecimalString((unsigned char *)(stringOfShortVariable), input);
        fprintf(stdout, "Decimal string of %hhi: %s\n", input, stringOfShortVariable);

        memset(stringOfShortVariable, 0, sizeof(stringOfShortVariable));
        unsignedShort_convertToOctalString((unsigned char *)(stringOfShortVariable), input);
        fprintf(stdout, "Octal string of %hhi: %s\n", input, stringOfShortVariable);
    }
}
//============================================================================================
char int_convertToHexString(char *outputHexString, int inputInteger) {
    // INT_MIN = 0x80000000 or -2147483648
    // INT_MAX = 0x7FFFFFFF or +2147483647
    if (INT_MIN > inputInteger || inputInteger > INT_MAX) {
        return -1;
    }
    switch (sizeof(inputInteger)) {
        case 2:
            sprintf(outputHexString, "%04X", inputInteger);
            break;
        case 4:
            sprintf(outputHexString, "%08X", inputInteger);
            break;
    }
    return 0;
}
char unsignedInt_convertToHexString(unsigned char *outputHexString, unsigned int inputInteger) {
    // UINT_MAX = 0xFFFFFFFF or 4294967295
    if (0 > inputInteger || inputInteger > UINT_MAX) {
        return -1;
    }
    switch (sizeof(inputInteger)) {
        case 2:
            sprintf((char *)(outputHexString), "%04X", inputInteger);
            break;
        case 4:
            sprintf((char *)(outputHexString), "%08X", inputInteger);
            break;
    }
    return 0;
}
char int_convertToDecimalString(char *outputDecimalString, int inputInteger) {
    // INT_MIN = 0x80000000 or -2147483648
    // INT_MAX = 0x7FFFFFFF or +2147483647
    if (INT_MIN > inputInteger || inputInteger > INT_MAX) {
        return -1;
    }
    //%i or %d are equals
    switch (sizeof(inputInteger)) {
        case 2:
            sprintf(outputDecimalString, "%d", inputInteger);  // sprintf(outputDecimalString, "%05d", inputInteger);
            break;

        case 4:
            sprintf(outputDecimalString, "%d", inputInteger);  // sprintf(outputDecimalString, "%010d", inputInteger);
            break;
    }
    return 0;
}
char unsignedInt_convertToDecimalString(unsigned char *outputDecimalString, unsigned int inputInteger) {
    // UINT_MAX = 0xFFFFFFFF or 4294967295
    if (0 > inputInteger || inputInteger > UINT_MAX) {
        return -1;
    }
    switch (sizeof(inputInteger)) {
        case 2:
            sprintf((char *)(outputDecimalString), "%u", inputInteger);  // sprintf(outputDecimalString, "%05u", inputInteger);
            break;

        case 4:
            sprintf((char *)(outputDecimalString), "%u", inputInteger);  // sprintf(outputDecimalString, "%010u", inputInteger);
            break;
    }
    return 0;
}
char int_convertToOctalString(char *outputOctalString, int inputInteger) {
    // INT_MIN = 0x80000000 or -2147483648
    // INT_MAX = 0x7FFFFFFF or +2147483647
    if (INT_MIN > inputInteger || inputInteger > INT_MAX) {
        return -1;
    }
    //%i or %d are equals
    switch (sizeof(inputInteger)) {
        case 2:
            sprintf(outputOctalString, "%o", inputInteger);  // sprintf(outputOctalString, "%05o", inputInteger);
            break;

        case 4:
            sprintf(outputOctalString, "%o", inputInteger);  // sprintf(outputOctalString, "%010o", inputInteger);
            break;
    }
    return 0;
}
void demo_int_convertToString(int inputVariable) {
    char stringOfIntVariable[100 + 1] = {0};
    {
        memset(stringOfIntVariable, 0, sizeof(stringOfIntVariable));
        int_convertToHexString(stringOfIntVariable, inputVariable);
        fprintf(stdout, "Hex String of 0x%X: %s\n", inputVariable, stringOfIntVariable);

        memset(stringOfIntVariable, 0, sizeof(stringOfIntVariable));
        int_convertToDecimalString(stringOfIntVariable, inputVariable);
        fprintf(stdout, "String of 0x%X: %s\n", inputVariable, stringOfIntVariable);

        memset(stringOfIntVariable, 0, sizeof(stringOfIntVariable));
        int_convertToOctalString(stringOfIntVariable, inputVariable);
        fprintf(stdout, "Octal string of 0x%X: %s\n", inputVariable, stringOfIntVariable);
    }
}
char unsignedInt_convertToOctalString(unsigned char *outputOctalString, unsigned int inputInteger) {
    // UINT_MAX = 0xFFFFFFFF or 4294967295
    if (0 > inputInteger || inputInteger > UINT_MAX) {
        return -1;
    }
    switch (sizeof(inputInteger)) {
        case 2:
            sprintf((char *)(outputOctalString), "%o", inputInteger);  // sprintf(outputOctalString, "%05o", inputInteger);
            break;

        case 4:
            sprintf((char *)(outputOctalString), "%o", inputInteger);  // sprintf(outputOctalString, "%010o", inputInteger);
            break;
    }
    return 0;
}
void demo_unsignedInt_convertToString(unsigned int inputVariable) {
    char stringOfIntVariable[100 + 1] = {0};
    {
        memset(stringOfIntVariable, 0, sizeof(stringOfIntVariable));
        unsignedInt_convertToHexString((unsigned char *)(stringOfIntVariable), inputVariable);
        fprintf(stdout, "Hex string of 0x%X: %s\n", inputVariable, stringOfIntVariable);

        memset(stringOfIntVariable, 0, sizeof(stringOfIntVariable));
        unsignedInt_convertToDecimalString((unsigned char *)(stringOfIntVariable), inputVariable);
        fprintf(stdout, "Decimal string of %d: %s\n", inputVariable, stringOfIntVariable);

        memset(stringOfIntVariable, 0, sizeof(stringOfIntVariable));
        unsignedInt_convertToOctalString((unsigned char *)(stringOfIntVariable), inputVariable);
        fprintf(stdout, "Octal string of %d: %s\n", inputVariable, stringOfIntVariable);
    }
}
//=====================================================================================================
char long_convertToHexString(char *outputHexString, long inputLong) {
    // LONG_MIN = 0x80000000 or -2147483648
    // LONG_MAX = 0x7FFFFFFF or +2147483647
    if (LONG_MIN > inputLong || inputLong > LONG_MAX) {
        return -1;
    }
    switch (sizeof(inputLong)) {
        case 4:
            sprintf(outputHexString, "%08llX", (unsigned long long)(inputLong));
            break;
        case 8:
            sprintf(outputHexString, "%016llX", (unsigned long long)(inputLong));
            break;
    }
    return 0;
}
char unsignedLong_convertToHexString(unsigned char *outputHexString, unsigned long inputLong) {
    // ULONG_MAX = 4294967295
    if (0 > inputLong || inputLong > ULONG_MAX) {
        return -1;
    }
    switch (sizeof(inputLong)) {
        case 4:
            sprintf((char *)(outputHexString), "%08llX", (unsigned long long)(inputLong));
            break;
        case 8:
            sprintf((char *)(outputHexString), "%016llX", (unsigned long long)(inputLong));
            break;
    }
    return 0;
}
char long_convertToDecimalString(char *outputDecimalString, long inputLong) {
    // LONG_MIN = 0x80000000 or -2147483648
    // LONG_MAX = 0x7FFFFFFF or +2147483647
    if (LONG_MIN > inputLong || inputLong > LONG_MAX) {
        return -1;
    }
    //%li or %ld are equals
    switch (sizeof(inputLong)) {
        case 4:
            sprintf(outputDecimalString, "%ld", inputLong);  // sprintf(outputDecimalString, "%10ld", inputLong);
            break;

        case 8:
            sprintf(outputDecimalString, "%ld", inputLong);  // sprintf(outputDecimalString, "%20ld", inputLong);
            break;
    }
    return 0;
}
char unsignedLong_convertToDecimalString(unsigned char *outputDecimalString, unsigned long inputLong) {
    // ULONG_MAX = 4294967295
    if (0 > inputLong || inputLong > ULONG_MAX) {
        return -1;
    }
    switch (sizeof(inputLong)) {
        case 4:
            sprintf((char *)(outputDecimalString), "%lu", inputLong);  // sprintf(outputDecimalString, "%10lu", inputLong);
            break;

        case 8:
            sprintf((char *)(outputDecimalString), "%lu", inputLong);  // sprintf(outputDecimalString, "%20lu", inputLong);
            break;
    }
    return 0;
}
char long_convertToOctalString(char *outputOctalString, int inputLong) {
    // INT_MIN = 0x80000000 or -2147483648
    // INT_MAX = 0x7FFFFFFF or +2147483647
    if (LONG_MIN > inputLong || inputLong > LONG_MAX) {
        return -1;
    }
    //%i or %d are equals
    switch (sizeof(inputLong)) {
        case 4:
            sprintf(outputOctalString, "%lo", inputLong);  // sprintf(outputOctalString, "%011o", inputLong);
            break;

        case 8:
            sprintf(outputOctalString, "%lo", inputLong);  // sprintf(outputOctalString, "%022o", inputLong);
            break;
    }
    return 0;
}
char unsignedLong_convertToOctalString(unsigned char *outputOctalString, unsigned int inputUnsignedLong) {
    // UINT_MAX = 0xFFFFFFFF or 4294967295
    if (0 > inputUnsignedLong || inputUnsignedLong > ULONG_MAX) {
        return -1;
    }
    switch (sizeof(inputUnsignedLong)) {
        case 4:
            sprintf((char *)(outputOctalString), "%lo", inputUnsignedLong);  // sprintf(outputOctalString, "%011o", inputUnsignedLong);
            break;

        case 8:
            sprintf((char *)(outputOctalString), "%lo", inputUnsignedLong);  // sprintf(outputOctalString, "%022o", inputUnsignedLong);
            break;
    }
    return 0;
}
void test_long_convertToString(long input) {
    char stringOfLongVariable[100 + 1] = {0};
    {
        memset(stringOfLongVariable, 0, sizeof(stringOfLongVariable));
        long_convertToHexString(stringOfLongVariable, input);
        fprintf(stdout, "Hex string of 0x%llX: %s\n", (unsigned long long)(input), stringOfLongVariable);

        memset(stringOfLongVariable, 0, sizeof(stringOfLongVariable));
        long_convertToDecimalString(stringOfLongVariable, input);
        fprintf(stdout, "Decimal string of %lld: %s\n", (long long)(input), stringOfLongVariable);

        memset(stringOfLongVariable, 0, sizeof(stringOfLongVariable));
        long_convertToOctalString(stringOfLongVariable, input);
        fprintf(stdout, "Octal string of %lld: %s\n", (long long)(input), stringOfLongVariable);
    }
}
void test_unsignedLong_convertToString(long input) {
    char stringOfLongVariable[100 + 1] = {0};
    {
        memset(stringOfLongVariable, 0, sizeof(stringOfLongVariable));
        unsignedLong_convertToHexString((unsigned char *)(stringOfLongVariable), input);
        fprintf(stdout, "Hex string of 0x%llX: %s\n", (unsigned long long)(input), stringOfLongVariable);

        memset(stringOfLongVariable, 0, sizeof(stringOfLongVariable));
        unsignedLong_convertToDecimalString((unsigned char *)(stringOfLongVariable), input);
        fprintf(stdout, "Decimal string of %lld: %s\n", (long long)(input), stringOfLongVariable);

        memset(stringOfLongVariable, 0, sizeof(stringOfLongVariable));
        unsignedLong_convertToOctalString((unsigned char *)(stringOfLongVariable), input);
        fprintf(stdout, "Octal string of %lld: %s\n", (long long)(input), stringOfLongVariable);
    }
}
//=====================================================================================================
char longLong_convertToHexString(char *outputHexString, long long inputLongLong) {
    // LLONG_MIN = 0x8000000000000000 or -9223372036854775808
    // LLONG_MIN = 0x7FFFFFFFFFFFFFFF or +9223372036854775807
    if (LLONG_MIN > inputLongLong || inputLongLong > LLONG_MAX) {
        return -1;
    }
    switch (sizeof(inputLongLong)) {
        case 8:
            sprintf(outputHexString, "%016llX", inputLongLong);
            break;
        case 10:
            sprintf(outputHexString, "%020llX", inputLongLong);
            break;
    }
    return 0;
}
char unsignedLongLong_convertToHexString(unsigned char *outputHexString, unsigned long long inputLongLong) {
    // ULLONG_MAX = 0xFFFFFFFFFFFFFFFF
    if (0 > inputLongLong || inputLongLong > ULLONG_MAX) {
        return -1;
    }

    switch (sizeof(inputLongLong)) {
        case 8:
            sprintf((char *)(outputHexString), "%016llX", inputLongLong);
            break;
        case 10:
            sprintf((char *)(outputHexString), "%020llX", inputLongLong);
            break;
    }
    return 0;
}
char longLong_convertToDecimalString(char *outputDecimalString, long long inputLongLong) {
    // LLONG_MIN = 0x8000000000000000 or -9223372036854775808
    // LLONG_MIN = 0x7FFFFFFFFFFFFFFF or +9223372036854775807
    if (LLONG_MIN > inputLongLong || inputLongLong > LLONG_MAX) {
        return -1;
    }
    //%lli or %lld are equals
    switch (sizeof(inputLongLong)) {
        case 8:
            sprintf(outputDecimalString, "%lld", inputLongLong);  // sprintf(outputDecimalString, "%20lld", inputLongLong);
            break;

        case 10:
            sprintf(outputDecimalString, "%lld", inputLongLong);  // sprintf(outputDecimalString, "%24lld", inputLongLong);
            break;
    }
    return 0;
}
char unsignedLongLong_convertToDecimalString(unsigned char *outputDecimalString, unsigned long long inputLongLong) {
    // ULLONG_MAX = 0xFFFFFFFFFFFFFFFF
    if (0 > inputLongLong || inputLongLong > ULLONG_MAX) {
        return -1;
    }
    switch (sizeof(inputLongLong)) {
        case 8:
            sprintf((char *)(outputDecimalString), "%llu", inputLongLong);  // sprintf(outputDecimalString, "%20llu", inputLongLong);
            break;

        case 10:
            sprintf((char *)(outputDecimalString), "%llu", inputLongLong);  // sprintf(outputDecimalString, "%24llu", inputLongLong);
            break;
    }
    return 0;
}
char longLong_convertToOctalString(char *outputOctalString, long long inputLongLong) {
    // INT_MIN = 0x80000000 or -2147483648
    // INT_MAX = 0x7FFFFFFF or +2147483647
    if (LLONG_MIN > inputLongLong || inputLongLong > LLONG_MAX) {
        return -1;
    }
    //%i or %d are equals
    switch (sizeof(inputLongLong)) {
        case 8:
            sprintf(outputOctalString, "%llo", inputLongLong);  // sprintf(outputOctalString, "%022llo", inputLongLong);
            break;

        case 10:
            sprintf(outputOctalString, "%llo", inputLongLong);  // sprintf(outputOctalString, "%026llo", inputLongLong);
            break;
    }
    return 0;
}
char unsignedLongLong_convertToOctalString(unsigned char *outputOctalString, unsigned long long inputUnsignedLongLong) {
    // UINT_MAX = 0xFFFFFFFF or 4294967295
    if (0 > inputUnsignedLongLong || inputUnsignedLongLong > ULLONG_MAX) {
        return -1;
    }
    switch (sizeof(inputUnsignedLongLong)) {
        case 8:
            sprintf((char *)(outputOctalString), "%llo", inputUnsignedLongLong);  // sprintf(outputOctalString, "%022llo", inputUnsignedLongLong);
            break;

        case 10:
            sprintf((char *)(outputOctalString), "%llo", inputUnsignedLongLong);  // sprintf(outputOctalString, "%026llo", inputUnsignedLongLong);
            break;
    }
    return 0;
}
void test_longLong_convertToString(long long input) {
    char stringOfLongLongVariable[100 + 1] = {0};
    {
        memset(stringOfLongLongVariable, 0, sizeof(stringOfLongLongVariable));
        longLong_convertToHexString(stringOfLongLongVariable, input);
        fprintf(stdout, "Hex string of %lld: %s\n", input, stringOfLongLongVariable);

        memset(stringOfLongLongVariable, 0, sizeof(stringOfLongLongVariable));
        longLong_convertToDecimalString(stringOfLongLongVariable, input);
        fprintf(stdout, "Decimal string of %lld: %s\n", input, stringOfLongLongVariable);

        memset(stringOfLongLongVariable, 0, sizeof(stringOfLongLongVariable));
        longLong_convertToOctalString(stringOfLongLongVariable, input);
        fprintf(stdout, "Octal string of %lld: %s\n", input, stringOfLongLongVariable);
    }
}
void test_unsignedLongLong_convertToString(long long input) {
    char stringOfLongLongVariable[100 + 1] = {0};

    {
        // 110642547402215053170
        // unsigned long long longLongVariable2 = 0x1234567812345678;

        memset(stringOfLongLongVariable, 0, sizeof(stringOfLongLongVariable));
        unsignedLongLong_convertToHexString((unsigned char *)(stringOfLongLongVariable), input);
        fprintf(stdout, "Hex string of %llu: %s\n", input, stringOfLongLongVariable);

        memset(stringOfLongLongVariable, 0, sizeof(stringOfLongLongVariable));
        unsignedLongLong_convertToDecimalString((unsigned char *)(stringOfLongLongVariable), input);
        fprintf(stdout, "Decimal string of %llu: %s\n", input, stringOfLongLongVariable);

        memset(stringOfLongLongVariable, 0, sizeof(stringOfLongLongVariable));
        unsignedLongLong_convertToOctalString((unsigned char *)(stringOfLongLongVariable), input);
        fprintf(stdout, "Octal string of %llu: %s\n", input, stringOfLongLongVariable);
    }
}
//=====================================================================================================
char float_convertToScientificString(char *outputHexString, float inputFloat) {
    if (FLT_MIN > inputFloat || inputFloat > FLT_MAX) {
        return -1;
    }
    switch (sizeof(inputFloat)) {
        case 4:
            // sprintf(outputHexString, "%14.7e", inputFloat);
            sprintf(outputHexString, "%e", inputFloat);
            break;
    }
    return 0;
}
char float_convertToDecimalString(char *outputDecimalString, float inputFloat) {
    if (FLT_MIN > inputFloat || inputFloat > FLT_MAX) {
        return -1;
    }
    switch (sizeof(inputFloat)) {
        case 4:
            // sprintf(outputDecimalString, "%14.7f", inputFloat);
            sprintf(outputDecimalString, "%f", inputFloat);
            break;
    }
    return 0;
}
char float_convertToHexString(char *outputDecimalString, float inputFloat) {
    if (FLT_MIN > inputFloat || inputFloat > FLT_MAX) {
        return -1;
    }
    switch (sizeof(inputFloat)) {
        case 4:
            // sprintf(outputDecimalString, "%14.7A", inputFloat);
            sprintf(outputDecimalString, "%A", inputFloat);  //"%a" is lowwer case
            break;
    }
    return 0;
}
void test_float_convertToString(float input) {
    char stringOfFloatVariable[100 + 1] = {0};

    memset(stringOfFloatVariable, 0, sizeof(stringOfFloatVariable));
    float_convertToHexString(stringOfFloatVariable, input);
    fprintf(stdout, "Hex string of float: %s\n", stringOfFloatVariable);

    memset(stringOfFloatVariable, 0, sizeof(stringOfFloatVariable));
    float_convertToDecimalString(stringOfFloatVariable, input);
    fprintf(stdout, "Decimal string of float: %s\n", stringOfFloatVariable);

    memset(stringOfFloatVariable, 0, sizeof(stringOfFloatVariable));
    float_convertToScientificString(stringOfFloatVariable, input);
    fprintf(stdout, "Scientific string of float: %s\n", stringOfFloatVariable);
}
//=====================================================================================================
char double_convertToScientificString(char *outputScientificString, double inputDouble) {
    if (DBL_MIN > inputDouble || inputDouble > DBL_MAX) {
        return -1;
    }
    switch (sizeof(inputDouble)) {
        case 8:
            sprintf(outputScientificString, "%le", inputDouble);
            break;
    }
    return 0;
}
char double_convertToDecimalString(char *outputDecimalString, double inputDouble) {
    if (DBL_MIN > inputDouble || inputDouble > DBL_MAX) {
        return -1;
    }
    switch (sizeof(inputDouble)) {
        case 8:
            sprintf(outputDecimalString, "%lf", inputDouble);
            break;
    }
    return 0;
}
char double_convertToHexString(char *outputHexString, double inputDouble) {
    if (DBL_MIN > inputDouble || inputDouble > DBL_MAX) {
        return -1;
    }
    switch (sizeof(inputDouble)) {
        case 8:
            sprintf(outputHexString, "%lA", inputDouble);  //"%la" is lowwer case
            break;
    }
    return 0;
}
void test_double_convertToString(double input) {
    char stringOfDoubleVariable[100 + 1] = {0};

    memset(stringOfDoubleVariable, 0, sizeof(stringOfDoubleVariable));
    double_convertToHexString(stringOfDoubleVariable, input);
    fprintf(stdout, "Hex string of %lf: %s\n", input, stringOfDoubleVariable);

    memset(stringOfDoubleVariable, 0, sizeof(stringOfDoubleVariable));
    double_convertToDecimalString(stringOfDoubleVariable, input);
    fprintf(stdout, "Decimal string of %lf: %s\n", input, stringOfDoubleVariable);

    memset(stringOfDoubleVariable, 0, sizeof(stringOfDoubleVariable));
    double_convertToScientificString(stringOfDoubleVariable, input);
    fprintf(stdout, "Scientific string of %lf: %s\n", input, stringOfDoubleVariable);
}
//=====================================================================================================
char longDouble_convertToScientificString(char *outputHexString, long double inputLongDouble) {
    if (LDBL_MIN > inputLongDouble || inputLongDouble > LDBL_MAX) {
        return -1;
    }
    switch (sizeof(inputLongDouble)) {
        case 10:
            // sprintf(outputHexString, "%14.7Le", inputLongDouble);
            sprintf(outputHexString, "%Le", inputLongDouble);
            break;

        case 12:
            // sprintf(outputHexString, "%14.7Le", inputLongDouble);
            sprintf(outputHexString, "%Le", inputLongDouble);
            break;

        case 16:
            // sprintf(outputHexString, "%14.7Le", inputLongDouble);
            sprintf(outputHexString, "%Le", inputLongDouble);
            break;
    }
    return 0;
}
char longDouble_convertToDecimalString(char *outputDecimalString, long double inputLongDouble) {
    if (LDBL_MIN > inputLongDouble || inputLongDouble > LDBL_MAX) {
        return -1;
    }
    switch (sizeof(inputLongDouble)) {
        case 10:
            // sprintf(outputDecimalString, "%14.7Lf", inputLongDouble);
            sprintf(outputDecimalString, "%Lf", inputLongDouble);
            break;

        case 12:
            // sprintf(outputDecimalString, "%14.7Lf", inputLongDouble);
            sprintf(outputDecimalString, "%Lf", inputLongDouble);
            break;

        case 16:
            // sprintf(outputDecimalString, "%14.7Lf", inputLongDouble);
            sprintf(outputDecimalString, "%Lf", inputLongDouble);
            break;
    }
    return 0;
}
char longDouble_convertToHexString(char *outputDecimalString, long double inputLongDouble) {
    if (LDBL_MIN > inputLongDouble || inputLongDouble > LDBL_MAX) {
        return -1;
    }
    switch (sizeof(inputLongDouble)) {
        case 10:
            // sprintf(outputDecimalString, "%14.7LA", inputLongDouble);//"%La" is lowwer case
            sprintf(outputDecimalString, "%LA", inputLongDouble);  //"%La" is lowwer case
            break;

        case 12:
            // sprintf(outputDecimalString, "%14.7LA", inputLongDouble);//"%La" is lowwer case
            sprintf(outputDecimalString, "%LA", inputLongDouble);  //"%La" is lowwer case
            break;

        case 16:
            // sprintf(outputDecimalString, "%14.7LA", inputLongDouble);//"%La" is lowwer case
            sprintf(outputDecimalString, "%LA", inputLongDouble);  //"%La" is lowwer case
            break;
    }
    return 0;
}
void test_longDouble_convertToString(long double input) {
    char stringOfLongDoubleVariable[100 + 1] = {0};

    memset(stringOfLongDoubleVariable, 0, sizeof(stringOfLongDoubleVariable));
    longDouble_convertToHexString(stringOfLongDoubleVariable, input);
    fprintf(stdout, "Hex string of %LA: %s\n", input, stringOfLongDoubleVariable);

    memset(stringOfLongDoubleVariable, 0, sizeof(stringOfLongDoubleVariable));
    longDouble_convertToDecimalString(stringOfLongDoubleVariable, input);
    fprintf(stdout, "Decimal string of %LA: %s\n", input, stringOfLongDoubleVariable);

    memset(stringOfLongDoubleVariable, 0, sizeof(stringOfLongDoubleVariable));
    longDouble_convertToScientificString(stringOfLongDoubleVariable, input);
    fprintf(stdout, "Scientific string of %LA: %s\n", input, stringOfLongDoubleVariable);
}
//====================================================================================================================
int unsignedChar_getValidBitNumber(unsigned char *input, int bitNumber) {
    if (input == NULL) {
        return -1;
    }
    return (bitNumber % (sizeof(*input) * 8));
}
int unsignedShort_getValidBitNumber(unsigned short *input, int bitNumber) {
    if (input == NULL) {
        return -1;
    }
    return (bitNumber % (sizeof(*input) * 8));
}
int unsignedInt_getValidBitNumber(unsigned int *input, int bitNumber) {
    if (input == NULL) {
        return -1;
    }
    return (bitNumber % (sizeof(*input) * 8));
}
int unsignedLong_getValidBitNumber(unsigned long *input, int bitNumber) {
    if (input == NULL) {
        return -1;
    }
    return (bitNumber % (sizeof(*input) * 8));
}
int unsignedLongLong_getValidBitNumber(unsigned long long *input, int bitNumber) {
    if (input == NULL) {
        return -1;
    }
    return (bitNumber % (sizeof(*input) * 8));
}
void demo_bit_getValidBitNumberOfDataType() {
    unsigned char unsignedChar = 0x01;
    unsigned short unsignedShort = 0x0123;
    unsigned int unsignedInt = 0x01234567;
    unsigned long unsignedLong = 0x01234567;
    unsigned long long unsignedLongLong = 0x0123456789ABCDEF;
    fprintf(stdout, "Valid bit number of unsigned char: %d\n", unsignedChar_getValidBitNumber(&unsignedChar, 68));
    fprintf(stdout, "Valid bit number of unsigned short: %d\n", unsignedShort_getValidBitNumber(&unsignedShort, 68));
    fprintf(stdout, "Valid bit number of unsigned int: %d\n", unsignedInt_getValidBitNumber(&unsignedInt, 68));
    fprintf(stdout, "Valid bit number of unsigned long: %d\n", unsignedLong_getValidBitNumber(&unsignedLong, 68));
    fprintf(stdout, "Valid bit number of unsigned long long: %d\n", unsignedLongLong_getValidBitNumber(&unsignedLongLong, 68));
}
//====================================================================================================================
int unsignedChar_getBitValue(unsigned char *input, int bitNumber) {
    if (input == NULL) {
        return -1;
    }
    if (bitNumber < 0) {
        return -2;
    }
    return (*input >> unsignedChar_getValidBitNumber(input, bitNumber)) & 1ULL;
}
int unsignedShort_getBitValue(unsigned short *input, int bitNumber) {
    if (input == NULL) {
        return -1;
    }
    if (bitNumber < 0) {
        return -2;
    }
    return ((*input >> unsignedShort_getValidBitNumber(input, bitNumber)) & 1ULL);
}
int unsignedInt_getBitValue(unsigned int *input, int bitNumber) {
    if (!input) {
        return -1;
    }
    if (bitNumber < 0) {
        return -2;
    }
    return ((*input >> unsignedInt_getValidBitNumber(input, bitNumber)) & 1ULL);
}
int unsignedLong_getBitValue(unsigned long *input, int bitNumber) {
    if (input == NULL) {
        return -1;
    }
    if (bitNumber < 0) {
        return -2;
    }
    return ((*input >> unsignedLong_getValidBitNumber(input, bitNumber)) & 1ULL);
}
int unsignedLongLong_getBitValue(unsigned long long *input, int bitNumber) {
    if (input == NULL) {
        return -1;
    }
    if (bitNumber < 0) {
        return -2;
    }
    return ((*input >> unsignedLongLong_getValidBitNumber(input, bitNumber)) & 1ULL);
}

int unsignedChar_setBitValueTo1(unsigned char *input, int bitNumber) {
    if (input == NULL) {
        return -1;
    }
    if (bitNumber < 0) {
        return -2;
    }
    *input |= 1ULL << unsignedChar_getValidBitNumber(input, bitNumber);
    return 0;
}
int unsignedShort_setBitValueTo1(unsigned short *input, int bitNumber) {
    if (input == NULL) {
        return -1;
    }
    if (bitNumber < 0) {
        return -2;
    }
    *input |= 1ULL << unsignedShort_getValidBitNumber(input, bitNumber);
    return 0;
}
int unsignedInt_setBitValueTo1(unsigned int *input, int bitNumber) {
    if (input == NULL) {
        return -1;
    }
    if (bitNumber < 0) {
        return -2;
    }
    *input |= 1ULL << unsignedInt_getValidBitNumber(input, bitNumber);
    return 0;
}
int unsignedLong_setBitValueTo1(unsigned long *input, int bitNumber) {
    if (input == NULL) {
        return -1;
    }
    if (bitNumber < 0) {
        return -2;
    }
    *input |= 1ULL << unsignedLong_getValidBitNumber(input, bitNumber);
    return 0;
}
int unsignedLongLong_setBitValueTo1(unsigned long long *input, int bitNumber) {
    if (input == NULL) {
        return -1;
    }
    if (bitNumber < 0) {
        return -2;
    }
    *input |= 1ULL << unsignedLongLong_getValidBitNumber(input, bitNumber);
    return 0;
}

int unsignedChar_setBitValueTo0(unsigned char *input, int bitNumber) {
    if (input == NULL) {
        return -1;
    }
    if (bitNumber < 0) {
        return -2;
    }
    *input &= ~(1ULL << unsignedChar_getValidBitNumber(input, bitNumber));
    return 0;
}
int unsignedShort_setBitValueTo0(unsigned short *input, int bitNumber) {
    if (input == NULL) {
        return -1;
    }
    if (bitNumber < 0) {
        return -2;
    }
    *input &= ~(1ULL << unsignedShort_getValidBitNumber(input, bitNumber));
    return 0;
}
int unsignedInt_setBitValueTo0(unsigned int *input, int bitNumber) {
    if (input == NULL) {
        return -1;
    }
    if (bitNumber < 0) {
        return -2;
    }
    *input &= ~(1ULL << unsignedInt_getValidBitNumber(input, bitNumber));
    return 0;
}
int unsignedLong_setBitValueTo0(unsigned long *input, int bitNumber) {
    if (input == NULL) {
        return -1;
    }
    if (bitNumber < 0) {
        return -2;
    }
    *input &= ~(1ULL << unsignedLong_getValidBitNumber(input, bitNumber));
    return 0;
}
int unsignedLongLong_setBitValueTo0(unsigned long long *input, int bitNumber) {
    if (input == NULL) {
        return -1;
    }
    if (bitNumber < 0) {
        return -2;
    }
    *input &= ~(1ULL << unsignedLongLong_getValidBitNumber(input, bitNumber));
    return 0;
}

int unsignedChar_inverseBitValue(unsigned char *input, int bitNumber) {
    if (input == NULL) {
        return -1;
    }
    if (bitNumber < 0) {
        return -2;
    }
    *input ^= (1ULL << unsignedChar_getValidBitNumber(input, bitNumber));
    return 0;
}
int unsignedShort_inverseBitValue(unsigned short *input, int bitNumber) {
    if (input == NULL) {
        return -1;
    }
    if (bitNumber < 0) {
        return -2;
    }
    *input ^= (1ULL << unsignedShort_getValidBitNumber(input, bitNumber));
    return 0;
}
int unsignedInt_inverseBitValue(unsigned int *input, int bitNumber) {
    if (input == NULL) {
        return -1;
    }
    if (bitNumber < 0) {
        return -2;
    }
    *input ^= (1ULL << unsignedInt_getValidBitNumber(input, bitNumber));
    return 0;
}
int unsignedLong_inverseBitValue(unsigned long *input, int bitNumber) {
    if (input == NULL) {
        return -1;
    }
    if (bitNumber < 0) {
        return -2;
    }
    *input ^= (1ULL << unsignedLong_getValidBitNumber(input, bitNumber));
    return 0;
}
int unsignedLongLong_inverseBitValue(unsigned long long *input, int bitNumber) {
    if (input == NULL) {
        return -1;
    }
    if (bitNumber < 0) {
        return -2;
    }
    *input ^= (1ULL << unsignedLongLong_getValidBitNumber(input, bitNumber));
    return 0;
}

void demo_getBitValue() {
    int i = 0;
    {
        unsigned char input = 0x01;
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            fprintf(stdout, "%dth: %d\n", unsignedChar_getValidBitNumber(&input, i), unsignedChar_getBitValue(&input, i));
        }
    }
    fprintf(stdout, "-----------------------------\n");
    {
        unsigned short input = 0x0123;
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            fprintf(stdout, "%dth: %d\n", unsignedShort_getValidBitNumber(&input, i), unsignedShort_getBitValue(&input, i));
        }
    }
    fprintf(stdout, "-----------------------------\n");
    {
        unsigned int input = 0x01234567;
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            fprintf(stdout, "%dth: %d\n", unsignedInt_getValidBitNumber(&input, i), unsignedInt_getBitValue(&input, i));
        }
    }
    fprintf(stdout, "-----------------------------\n");
    {
        unsigned long input = 0x01234567;
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            fprintf(stdout, "%dth: %d\n", unsignedLong_getValidBitNumber(&input, i), unsignedLong_getBitValue(&input, i));
        }
    }
    fprintf(stdout, "-----------------------------\n");
    {
        unsigned long long input = 0x0123456789ABCDEF;
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            fprintf(stdout, "%dth: %d\n", unsignedLongLong_getValidBitNumber(&input, i), unsignedLongLong_getBitValue(&input, i));
        }
    }
    fprintf(stdout, "-----------------------------\n");
}
void demo_setBitValueTo1() {
    int i = 0;
    {
        unsigned char input = 0x01;
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            unsignedChar_setBitValueTo1(&input, i);
            fprintf(stdout, "%dth: %hhX\n", unsignedChar_getValidBitNumber(&input, i), input);
        }
    }
    fprintf(stdout, "-----------------------------\n");
    {
        unsigned short input = 0x0001;
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            unsignedShort_setBitValueTo1(&input, i);
            fprintf(stdout, "%dth: %hX\n", unsignedShort_getValidBitNumber(&input, i), input);
        }
    }
    fprintf(stdout, "-----------------------------\n");
    {
        unsigned int input = 0x00000001;
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            unsignedInt_setBitValueTo1(&input, i);
            fprintf(stdout, "%dth: %X\n", unsignedInt_getValidBitNumber(&input, i), input);
        }
    }
    fprintf(stdout, "-----------------------------\n");
    {
        unsigned long input = 0x00000001;
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            unsignedLong_setBitValueTo1(&input, i);
            fprintf(stdout, "%dth: %lX\n", unsignedLong_getValidBitNumber(&input, i), input);
        }
    }
    fprintf(stdout, "-----------------------------\n");
    {
        unsigned long long input = 0x0000000000000001;
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            unsignedLongLong_setBitValueTo1(&input, i);
            fprintf(stdout, "%dth: %llX\n", unsignedLongLong_getValidBitNumber(&input, i), input);
        }
    }
    fprintf(stdout, "-----------------------------\n");
}
void demo_setBitValueTo0() {
    int i = 0;
    {
        unsigned char input = 0xFF;
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            unsignedChar_setBitValueTo0(&input, i);
            fprintf(stdout, "%dth: %hhX\n", unsignedChar_getValidBitNumber(&input, i), input);
        }
    }
    fprintf(stdout, "-----------------------------\n");
    {
        unsigned short input = 0xFFFF;
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            unsignedShort_setBitValueTo0(&input, i);
            fprintf(stdout, "%dth: %hX\n", unsignedShort_getValidBitNumber(&input, i), input);
        }
    }
    fprintf(stdout, "-----------------------------\n");
    {
        unsigned int input = 0xFFFFFFFF;
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            unsignedInt_setBitValueTo0(&input, i);
            fprintf(stdout, "%dth: %X\n", unsignedInt_getValidBitNumber(&input, i), input);
        }
    }
    fprintf(stdout, "-----------------------------\n");
    {
        unsigned long input = 0xFFFFFFFF;
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            unsignedLong_setBitValueTo0(&input, i);
            fprintf(stdout, "%dth: %lX\n", unsignedLong_getValidBitNumber(&input, i), input);
        }
    }
    fprintf(stdout, "-----------------------------\n");
    {
        unsigned long long input = 0xFFFFFFFFFFFFFFFF;
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            unsignedLongLong_setBitValueTo0(&input, i);
            fprintf(stdout, "%dth: %llX\n", unsignedLongLong_getValidBitNumber(&input, i), input);
        }
    }
    fprintf(stdout, "-----------------------------\n");
}
void demo_inverseBitValue() {
    int i = 0;
    {
        unsigned char input = 0xAA;
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            unsignedChar_inverseBitValue(&input, i);
            fprintf(stdout, "%dth: %hhX\n", unsignedChar_getValidBitNumber(&input, i), input);
        }
    }
    fprintf(stdout, "-----------------------------\n");
    {
        unsigned short input = 0xAAAA;
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            unsignedShort_inverseBitValue(&input, i);
            fprintf(stdout, "%dth: %hX\n", unsignedShort_getValidBitNumber(&input, i), input);
        }
    }
    fprintf(stdout, "-----------------------------\n");
    {
        unsigned int input = 0xAAAAAAAA;
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            unsignedInt_inverseBitValue(&input, i);
            fprintf(stdout, "%dth: %X\n", unsignedInt_getValidBitNumber(&input, i), input);
        }
    }
    fprintf(stdout, "-----------------------------\n");
    {
        unsigned long input = 0xAAAAAAAA;
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            unsignedLong_inverseBitValue(&input, i);
            fprintf(stdout, "%dth: %lX\n", unsignedLong_getValidBitNumber(&input, i), input);
        }
    }
    fprintf(stdout, "-----------------------------\n");
    {
        unsigned long long input = 0xAAAAAAAAAAAAAAAA;
        for (i = 0; i < DATA_TYPE_SIZE_OF_BITS(input); i++) {
            unsignedLongLong_inverseBitValue(&input, i);
            fprintf(stdout, "%dth: %llX\n", unsignedLongLong_getValidBitNumber(&input, i), input);
        }
    }
    fprintf(stdout, "-----------------------------\n");
}
void demo_BitWiseFunctions() {
    demo_getBitValue();
    demo_setBitValueTo1();
    demo_setBitValueTo0();
    demo_inverseBitValue();
}
//=================================================================================================================================================

// void unsignedChar_setBitNumberTo1(unsigned char *thisVariable, int bitNumber) {
//	if (0 < bitNumber || bitNumber < (sizeof(unsigned char) * 8)) {
//		*thisVariable |= 1UL << bitNumber;
//	}
// }
// void unsignedChar_setBitNumberTo0(unsigned char *thisVariable, int bitNumber) {
//	if (0 < bitNumber || bitNumber < (sizeof(unsigned char) * 8)) {
//		*thisVariable &= ~(1UL << bitNumber);
//	}
// }
// void unsignedChar_inverseBit(unsigned char *thisVariable, int bitNumber) {
//	if (0 <= bitNumber || bitNumber <= sizeof(unsigned char) * 8) {
//		*thisVariable ^= 1UL << bitNumber;
//	}
// }
// int unsignedChar_getBitNumber(unsigned char *thisVariable, int bitNumber) {
//	if (0 < bitNumber || bitNumber < (sizeof(unsigned char) * 8)) {
//		int bitStatus = (*thisVariable >> bitNumber) & 1UL;
//		return bitStatus;
//	}
//	return -1;
// }
//
// void test_unsignedChar_setBitNumberTo1(unsigned char *input) {
//	for (int i = 0; i < (sizeof(unsigned char) * 8); ++i) {
//		unsignedChar_setBitNumberTo1(input, i);
//		printf("Value: %02hhX\n", *input);
//	}
// }
// void test_unsignedChar_setBitNumberTo0(unsigned char *input) {
//	for (int i = 0; i < (sizeof(unsigned char) * 8); ++i){
//		unsignedChar_setBitNumberTo0(input, i);
//		printf("Value: %02hhX\n", *input);
//	}
// }
// void test_unsignedChar_inverseBit(unsigned char *input) {
//	for (int i = 0; i < sizeof(unsigned char) * 8; ++i) {
//		unsignedChar_inverseBit(input, i);
//		printf("Value: %02hhX\n", *input);
//	}
// }
// void test_unsignedChar_getBitNumber(unsigned char *input) {
//	for (int i = 0; i < (sizeof(unsigned char) * 8); ++i) {
//		printf("%2dth: %d\n", i, unsignedChar_getBitNumber(input, i));
//	}
// }
// void test_unsignedChar_bitWise() {
//	unsigned char input= 0x00;
//	test_unsignedChar_setBitNumberTo1(&input);
//
//	input = 0xFF;
//	test_unsignedChar_setBitNumberTo0(&input);
//
//	input = 0x00;
//	test_unsignedChar_inverseBit(&input);
//
//	input = 0b00111001;
//	test_unsignedChar_getBitNumber(&input);
// }
////===========================================================================================
// void unsignedShort_setBitNumberTo1(unsigned short *thisVariable, int bitNumber) {
//	if (0 < bitNumber || bitNumber < (sizeof(unsigned short) * 8)) {
//		*thisVariable |= 1UL << bitNumber;
//	}
// }
//
// void unsignedChar_setBitNumberTo1(unsigned char *thisVariable, int bitNumber) {
//	*thisVariable |= 1UL << (((sizeof(unsigned char) * 8) - (bitNumber % (sizeof(unsigned char) * 8))) % (sizeof(unsigned char) * 8));
// }
//
// void unsignedShort_setBitNumberTo0(unsigned short *thisVariable, int bitNumber) {
//	if (0 < bitNumber || bitNumber < (sizeof(unsigned short) * 8)) {
//		*thisVariable &= ~(1UL << bitNumber);
//	}
// }
// void unsignedShort_inverseBit(unsigned short *thisVariable, int bitNumber) {
//	if (0 <= bitNumber || bitNumber <= sizeof(unsigned short) * 8) {
//		*thisVariable ^= 1UL << bitNumber;
//	}
// }
// int unsignedShort_getBitNumber(unsigned short *thisVariable, int bitNumber) {
//	if (0 < bitNumber || bitNumber < (sizeof(unsigned short) * 8)) {
//		int bitStatus = (*thisVariable >> bitNumber) & 1UL;
//		return bitStatus;
//	}
//	return -1;
// }
//
// void test_unsignedShort_setBitNumberTo1(unsigned short *input) {
//	for (int i = 0; i < (sizeof(unsigned short) * 8); ++i) {
//		unsignedShort_setBitNumberTo1(input, i);
//		printf("Value: %04hX\n", *input);
//	}
// }
// void test_unsignedShort_setBitNumberTo0(unsigned short *input) {
//	for (int i = 0; i < (sizeof(unsigned short) * 8); ++i){
//		unsignedShort_setBitNumberTo0(input, i);
//		printf("Value: %04hX\n", *input);
//	}
// }
// void test_unsignedShort_inverseBit(unsigned short *input) {
//	for (int i = 0; i < sizeof(unsigned short) * 8; ++i) {
//		unsignedShort_inverseBit(input, i);
//		printf("Value: %04hX\n", *input);
//	}
// }
// void test_unsignedShort_getBitNumber(unsigned short *input) {
//	for (int i = 0; i < (sizeof(unsigned short) * 8); ++i) {
//		printf("%2dth: %d\n", i, unsignedShort_getBitNumber(input, i));
//	}
// }
// void test_unsignedShort_bitWise(){
//	unsigned short unsignedShortVariable;
//
//	unsignedShortVariable = 0x0000;
//	test_unsignedShort_setBitNumberTo1(&unsignedShortVariable);
//
//	unsignedShortVariable = 0xFFFF;
//	test_unsignedShort_setBitNumberTo0(&unsignedShortVariable);
//
//	unsignedShortVariable = 0x0000;
//	test_unsignedShort_inverseBit(&unsignedShortVariable);
//
//	unsignedShortVariable = 0b0011100100111001;
//	test_unsignedShort_getBitNumber(&unsignedShortVariable);
// }
////==========================================================================================
// void unsignedInt_setBitNumberTo1(unsigned int *thisVariable, int bitNumber) {
//	if (0 < bitNumber || bitNumber < (sizeof(unsigned int) * 8)) {
//		*thisVariable |= 1UL << bitNumber;
//	}
// }
//
// void unsignedChar_setBitNumberTo1(unsigned char *thisVariable, int bitNumber) {
//	*thisVariable |= 1UL << (((sizeof(unsigned char) * 8) - (bitNumber % (sizeof(unsigned char) * 8))) % (sizeof(unsigned char) * 8));
// }
//
// void unsignedInt_setBitNumberTo0(unsigned int *thisVariable, int bitNumber) {
//	if (0 < bitNumber || bitNumber < (sizeof(unsigned int) * 8)) {
//		*thisVariable &= ~(1UL << bitNumber);
//	}
// }
// void unsignedInt_inverseBit(unsigned int *thisVariable, int bitNumber) {
//	if (0 <= bitNumber || bitNumber <= sizeof(unsigned int) * 8) {
//		*thisVariable ^= 1UL << bitNumber;
//	}
// }
// int unsignedInt_getBitNumber(unsigned int *thisVariable, int bitNumber) {
//	if (0 < bitNumber || bitNumber < (sizeof(unsigned int) * 8)) {
//		int bitStatus = (*thisVariable >> bitNumber) & 1UL;
//		return bitStatus;
//	}
//	return -1;
// }
// void test_unsignedInt_setBitNumberTo1(unsigned int *input) {
//	for (int i = 0; i < (sizeof(unsigned int) * 8); ++i) {
//		unsignedInt_setBitNumberTo1(input, i);
//		printf("Value: %08X\n", *input);
//	}
// }
// void test_unsignedInt_setBitNumberTo0(unsigned int *input) {
//	for (int i = 0; i < (sizeof(unsigned int) * 8); ++i){
//		unsignedInt_setBitNumberTo0(input, i);
//		printf("Value: %08X\n", *input);
//	}
// }
// void test_unsignedInt_inverseBit(unsigned int *input) {
//	for (int i = 0; i < sizeof(unsigned int) * 8; ++i) {
//		unsignedInt_inverseBit(input, i);
//		printf("Value: %08X\n", *input);
//	}
// }
// void test_unsignedInt_getBitNumber(unsigned int *input) {
//	for (int i = 0; i < (sizeof(unsigned int) * 8); ++i) {
//		printf("%2dth: %d\n", i, unsignedInt_getBitNumber(input, i));
//	}
// }
// void test_unsignedInt_bitWise() {
//	unsigned int unsignedIntVariable;
//
//	unsignedIntVariable = 0x00000000;
//	test_unsignedInt_setBitNumberTo1(&unsignedIntVariable);
//
//	unsignedIntVariable = 0xFFFFFFFF;
//	test_unsignedInt_setBitNumberTo0(&unsignedIntVariable);
//
//	unsignedIntVariable = 0x00000000;
//	test_unsignedInt_inverseBit(&unsignedIntVariable);
//
//	unsignedIntVariable = 0b00111001001110010011100100111001;
//	test_unsignedInt_getBitNumber(&unsignedIntVariable);
//
// }
////====================================================================================================================
// void unsignedLong_setBitNumberTo1(unsigned long *thisVariable, int bitNumber) {
//	if (0 < bitNumber || bitNumber < (sizeof(unsigned long) * 8)) {
//		switch (sizeof(unsigned long)) {
//			case 4:
//			*thisVariable |= 1UL << bitNumber;
//			break;
//
//			case 8:
//			*thisVariable |= 1ULL << bitNumber;
//			break;
//		}
//	}
// }
//
// void unsignedChar_setBitNumberTo1(unsigned char *thisVariable, int bitNumber) {
//	*thisVariable |= 1ULL << (((sizeof(unsigned char) * 8) - (bitNumber % (sizeof(unsigned char) * 8))) % (sizeof(unsigned char) * 8));
// }
//
// void unsignedLong_setBitNumberTo0(unsigned long *thisVariable, int bitNumber) {
//	if (0 < bitNumber || bitNumber < (sizeof(unsigned long) * 8)) {
//		switch (sizeof(unsigned long)) {
//			case 4:
//			*thisVariable &= ~(1UL << bitNumber);
//			break;
//
//			case 8:
//			*thisVariable &= ~(1ULL << bitNumber);
//			break;
//		}
//	}
// }
// void unsignedLong_inverseBit(unsigned long *thisVariable, int bitNumber) {
//	if (0 <= bitNumber || bitNumber <= sizeof(unsigned long) * 8) {
//		switch (sizeof(unsigned long)) {
//			case 4:
//			*thisVariable ^= 1UL << bitNumber;
//			break;
//
//			case 8:
//			*thisVariable ^= 1ULL << bitNumber;
//			break;
//		}
//	}
// }
// int unsignedLong_getBitNumber(unsigned long *thisVariable, int bitNumber) {
//	if (0 < bitNumber || bitNumber < (sizeof(unsigned long) * 8)) {
//		int bitStatus;
//		switch (sizeof(unsigned long)) {
//			case 4:
//			bitStatus = (*thisVariable >> bitNumber) & 1UL;
//			break;
//
//			case 8:
//			bitStatus = (*thisVariable >> bitNumber) & 1ULL;
//			break;
//		}
//		return bitStatus;
//	}
//	return -1;
// }
// void test_unsignedLong_setBitNumberTo1(unsigned long *input) {
//	for (int i = 0; i < (sizeof(unsigned long) * 8); ++i) {
//		unsignedLong_setBitNumberTo1(input, i);
//		switch (sizeof(unsigned long)) {
//			case 4:
//		printf("Value: %08llX\n", *input);
//			break;
//
//			case 8:
//		printf("Value: %016llX\n", *input);
//			break;
//		}
//	}
// }
// void test_unsignedLong_setBitNumberTo0(unsigned long *input) {
//	for (int i = 0; i < (sizeof(unsigned long) * 8); ++i){
//		unsignedLong_setBitNumberTo0(input, i);
//		switch (sizeof(unsigned long)) {
//			case 4:
//		printf("Value: %08llX\n", *input);
//			break;
//
//			case 8:
//		printf("Value: %016llX\n", *input);
//			break;
//		}
//	}
// }
// void test_unsignedLong_inverseBit(unsigned long *input) {
//	for (int i = 0; i < sizeof(unsigned long) * 8; ++i) {
//		unsignedLong_inverseBit(input, i);
//		switch (sizeof(unsigned long)) {
//			case 4:
//			printf("Value: %08llX\n", *input);
//			break;
//
//			case 8:
//			printf("Value: %016llX\n", *input);
//			break;
//		}
//	}
// }
// void test_unsigedLong_getBitNumber(unsigned long *input) {
//	for (int i = 0; i < (sizeof(unsigned long) * 8); ++i) {
//		printf("%2dth: %d\n", i, unsignedLong_getBitNumber(input, i));
//	}
// }
// void test_unsigedLong_bitWise() {
//
//	unsigned long long unsignedLongLongVariable;
//	unsignedLongLongVariable = 0x0000000000000000;
//	test_unsignedLongLong_setBitNumberTo1(&unsignedLongLongVariable);
//
//	unsignedLongLongVariable = 0xFFFFFFFFFFFFFFFF;
//	test_unsignedLongLong_setBitNumberTo0(&unsignedLongLongVariable);
//
//
//	unsignedLongLongVariable = 0x0000000000000000;
//	test_unsignedLongLong_inverseBit(&unsignedLongLongVariable);
//
//
//	unsignedLongLongVariable = 0b0011100100111001001110010011100100111001001110010011100100111001;
//	test_unsignedLongLong_getBitNumber(&unsignedLongLongVariable);
//
// }
////=====================================================================================================================
// void unsignedLongLong_setBitNumberTo1(unsigned long long *thisVariable, int bitNumber) {
//	if (0 < bitNumber || bitNumber < (sizeof(unsigned long long) * 8)) {
//		*thisVariable |= 1ULL << bitNumber;
//	}
// }
//
// void unsignedChar_setBitNumberTo1(unsigned char *thisVariable, int bitNumber) {
//	*thisVariable |= 1ULL << (((sizeof(unsigned char) * 8) - (bitNumber % (sizeof(unsigned char) * 8))) % (sizeof(unsigned char) * 8));
// }
//
// void unsignedLongLong_setBitNumberTo0(unsigned long long *thisVariable, int bitNumber) {
//	if (0 < bitNumber || bitNumber < (sizeof(unsigned long long) * 8)) {
//		*thisVariable &= ~(1ULL << bitNumber);
//	}
// }
// void unsignedLongLong_inverseBit(unsigned long long *thisVariable, int bitNumber) {
//	if (0 <= bitNumber || bitNumber <= sizeof(unsigned long long) * 8) {
//		*thisVariable ^= 1ULL << bitNumber;
//	}
// }
// int unsignedLongLong_getBitNumber(unsigned long long *thisVariable, int bitNumber) {
//	if (0 < bitNumber || bitNumber < (sizeof(unsigned long long) * 8)) {
//		int bitStatus = (*thisVariable >> bitNumber) & 1ULL;
//		return bitStatus;
//	}
//	return -1;
// }
// void test_unsignedLongLong_setBitNumberTo1(unsigned long long *input) {
//	for (int i = 0; i < (sizeof(unsigned long long) * 8); ++i) {
//		unsignedLongLong_setBitNumberTo1(input, i);
//		printf("Value: %016llX\n", *input);
//	}
// }
// void test_unsignedLongLong_setBitNumberTo0(unsigned long long *input) {
//	for (int i = 0; i < (sizeof(unsigned long long) * 8); ++i){
//		unsignedLongLong_setBitNumberTo0(input, i);
//		printf("Value: %016llX\n", *input);
//	}
// }
// void test_unsignedLongLong_inverseBit(unsigned long long *input) {
//	for (int i = 0; i < sizeof(unsigned long long) * 8; ++i) {
//		unsignedLongLong_inverseBit(input, i);
//		printf("Value: %016llX\n", *input);
//	}
// }
// void test_unsignedLongLong_getBitNumber(unsigned long long *input) {
//	for (int i = 0; i < (sizeof(unsigned long long) * 8); ++i) {
//		printf("%2dth: %d\n", i, unsignedLongLong_getBitNumber(input, i));
//	}
// }

//=========================================================================================================================

int number_isEven(long long input) {
    // return (((input % 2) == 0) ? (1) : (0));
    return (((input & 0b00000001) == false) ? (1) : (0));
}
void demo_number_isEven() {
    long long inputNumber;
    fprintf(stdout, "%lld isEvenResult: %d\n", inputNumber, number_isEven(inputNumber = 20));
    fprintf(stdout, "%lld isEvenResult: %d\n", inputNumber, number_isEven(inputNumber = 1147797409030816545));
    fprintf(stdout, "%lld isEvenResult: %d\n", inputNumber, number_isEven(inputNumber = -20));
    fprintf(stdout, "%lld isEvenResult: %d\n", inputNumber, number_isEven(inputNumber = -1147797409030816545));
}
//=========================================================================================================================

int number_getNumberOfByteOfValue(long long input) {
//    char hexString[30 + 1] = {0};
//    sprintf(hexString, "%llX", input);
//    int hexStringLength = string_length(hexString);
//    return ((hexStringLength % 2 == 0) ? (hexStringLength / 2) : ((hexStringLength / 2) + 1));
}
void demo_number_getNumberOfByteOfValue() {
    long long inputnumber = 0x987;
    int numberOfBytes;
    numberOfBytes = number_getNumberOfByteOfValue(inputnumber = 0x1);
    fprintf(stdout, "number of bytes of %llX: %d\n", inputnumber, numberOfBytes);
    numberOfBytes = number_getNumberOfByteOfValue(inputnumber = 0x12);
    fprintf(stdout, "number of bytes of %llX: %d\n", inputnumber, numberOfBytes);
    numberOfBytes = number_getNumberOfByteOfValue(inputnumber = 0x123);
    fprintf(stdout, "number of bytes of %llX: %d\n", inputnumber, numberOfBytes);
    numberOfBytes = number_getNumberOfByteOfValue(inputnumber = 0x1234);
    fprintf(stdout, "number of bytes of %llX: %d\n", inputnumber, numberOfBytes);
    numberOfBytes = number_getNumberOfByteOfValue(inputnumber = 0x12345);
    fprintf(stdout, "number of bytes of %llX: %d\n", inputnumber, numberOfBytes);
    numberOfBytes = number_getNumberOfByteOfValue(inputnumber = 0x123456);
    fprintf(stdout, "number of bytes of %llX: %d\n", inputnumber, numberOfBytes);
    numberOfBytes = number_getNumberOfByteOfValue(inputnumber = 0x1234567);
    fprintf(stdout, "number of bytes of %llX: %d\n", inputnumber, numberOfBytes);
    numberOfBytes = number_getNumberOfByteOfValue(inputnumber = 0x12345678);
    fprintf(stdout, "number of bytes of %llX: %d\n", inputnumber, numberOfBytes);
    numberOfBytes = number_getNumberOfByteOfValue(inputnumber = 0x123456789);
    fprintf(stdout, "number of bytes of %llX: %d\n", inputnumber, numberOfBytes);
    numberOfBytes = number_getNumberOfByteOfValue(inputnumber = 0x123456789A);
    fprintf(stdout, "number of bytes of %llX: %d\n", inputnumber, numberOfBytes);
    numberOfBytes = number_getNumberOfByteOfValue(inputnumber = 0x123456789AB);
    fprintf(stdout, "number of bytes of %llX: %d\n", inputnumber, numberOfBytes);
    numberOfBytes = number_getNumberOfByteOfValue(inputnumber = 0x123456789ABC);
    fprintf(stdout, "number of bytes of %llX: %d\n", inputnumber, numberOfBytes);
    numberOfBytes = number_getNumberOfByteOfValue(inputnumber = 0x123456789ABCD);
    fprintf(stdout, "number of bytes of %llX: %d\n", inputnumber, numberOfBytes);
    numberOfBytes = number_getNumberOfByteOfValue(inputnumber = 0x123456789ABCDE);
    fprintf(stdout, "number of bytes of %llX: %d\n", inputnumber, numberOfBytes);
    numberOfBytes = number_getNumberOfByteOfValue(inputnumber = 0x123456789ABCDEF);
    fprintf(stdout, "number of bytes of %llX: %d\n", inputnumber, numberOfBytes);
    numberOfBytes = number_getNumberOfByteOfValue(inputnumber = 0x123456789ABCDEF1);
    fprintf(stdout, "number of bytes of %llX: %d\n", inputnumber, numberOfBytes);
}
//=====================================================================================================================

//=====================================================================================================================

//============================================================================================

//=================================================================================================================================
int unsignedLongLong_convertToUnsignedCharArray(unsigned char outputArray[], int *outputArrayLength, unsigned long long input) {
    if (outputArray == NULL) {
        *outputArrayLength = 0;
        return 0;
    }
    int i = 0;
    for (i = 0; i < (sizeof(input) / sizeof(unsigned char)); i++) {
        outputArray[i] = (unsigned char)((input >> (i * (sizeof(unsigned char) * 8))) & 0xFF);
    }
    *outputArrayLength = (sizeof(input) / sizeof(unsigned char));
    return (sizeof(input) / sizeof(unsigned char));
}
int unsignedLong_convertToUnsignedCharArray(unsigned char outputArray[], int *outputArrayLength, unsigned long input) {
    if (outputArray == NULL) {
        *outputArrayLength = 0;
        return 0;
    }
    int i = 0;
    for (i = 0; i < (sizeof(input) / sizeof(unsigned char)); i++) {
        outputArray[i] = (unsigned char)((input >> (i * (sizeof(unsigned char) * 8))) & 0xFF);
    }
    *outputArrayLength = (sizeof(input) / sizeof(unsigned char));
    return (sizeof(input) / sizeof(unsigned char));
}
int unsignedInt_convertToUnsignedCharArray(unsigned char outputArray[], int *outputArrayLength, unsigned int input) {
    if (outputArray == NULL) {
        *outputArrayLength = 0;
        return 0;
    }
    int i = 0;
    for (i = 0; i < (sizeof(input) / sizeof(unsigned char)); i++) {
        outputArray[i] = (unsigned char)((input >> (i * (sizeof(unsigned char) * 8))) & 0xFF);
    }
    *outputArrayLength = (sizeof(input) / sizeof(unsigned char));
    return (sizeof(input) / sizeof(unsigned char));
}
int unsignedShort_convertToUnsignedCharArray(unsigned char outputArray[], int *outputArrayLength, unsigned short input) {
    if (outputArray == NULL) {
        *outputArrayLength = 0;
        return 0;
    }
    int i = 0;
    for (i = 0; i < (sizeof(input) / sizeof(unsigned char)); i++) {
        outputArray[i] = (unsigned char)((input >> (i * (sizeof(unsigned char) * 8))) & 0xFF);
    }
    *outputArrayLength = (sizeof(input) / sizeof(unsigned char));
    return (sizeof(input) / sizeof(unsigned char));
}
int unsignedChar_convertToUnsignedCharArray(unsigned char outputArray[], int *outputArrayLength, unsigned char input) {
    if (outputArray == NULL) {
        *outputArrayLength = 0;
        return 0;
    }
    int i = 0;
    for (i = 0; i < (sizeof(input) / sizeof(unsigned char)); i++) {
        outputArray[i] = (unsigned char)((input >> (i * (sizeof(unsigned char) * 8))) & 0xFF);
    }
    *outputArrayLength = (sizeof(input) / sizeof(unsigned char));
    return (sizeof(input) / sizeof(unsigned char));
}

int longLong_convertToCharArray(char outputArray[], int *outputArrayLength, long long input) {
    if (outputArray == NULL) {
        *outputArrayLength = 0;
        return 0;
    }
    int i = 0;
    for (i = 0; i < (sizeof(input) / sizeof(char)); i++) {
        outputArray[i] = (char)((input >> (i * (sizeof(char) * 8))) & 0xFF);
    }
    *outputArrayLength = (sizeof(input) / sizeof(char));
    return (sizeof(input) / sizeof(char));
}
int long_convertToCharArray(char outputArray[], int *outputArrayLength, long input) {
    if (outputArray == NULL) {
        *outputArrayLength = 0;
        return 0;
    }
    int i = 0;
    for (i = 0; i < (sizeof(input) / sizeof(char)); i++) {
        outputArray[i] = (char)((input >> (i * (sizeof(char) * 8))) & 0xFF);
    }
    *outputArrayLength = (sizeof(input) / sizeof(char));
    return (sizeof(input) / sizeof(char));
}
int int_convertToCharArray(char outputArray[], int *outputArrayLength, int input) {
    if (outputArray == NULL) {
        *outputArrayLength = 0;
        return 0;
    }
    int i = 0;
    for (i = 0; i < (sizeof(input) / sizeof(char)); i++) {
        outputArray[i] = (char)((input >> (i * (sizeof(char) * 8))) & 0xFF);
    }
    *outputArrayLength = (sizeof(input) / sizeof(char));
    return (sizeof(input) / sizeof(char));
}
int short_convertToCharArray(char outputArray[], int *outputArrayLength, short input) {
    if (outputArray == NULL) {
        *outputArrayLength = 0;
        return 0;
    }
    int i = 0;
    for (i = 0; i < (sizeof(input) / sizeof(char)); i++) {
        outputArray[i] = (char)((input >> (i * (sizeof(char) * 8))) & 0xFF);
    }
    *outputArrayLength = (sizeof(input) / sizeof(char));
    return (sizeof(input) / sizeof(char));
}
int char_convertToCharArray(char outputArray[], int *outputArrayLength, char input) {
    if (outputArray == NULL) {
        *outputArrayLength = 0;
        return 0;
    }
    int i = 0;
    for (i = 0; i < (sizeof(input) / sizeof(char)); i++) {
        outputArray[i] = (char)((input >> (i * (sizeof(char) * 8))) & 0xFF);
    }
    *outputArrayLength = (sizeof(input) / sizeof(char));
    return (sizeof(input) / sizeof(char));
}

int unsignedLongLong_convertToUnsignedShortArray(unsigned short outputArray[], int *outputArrayLength, unsigned long long input) {
    if (outputArray == NULL) {
        *outputArrayLength = 0;
        return 0;
    }
    int i = 0;
    for (i = 0; i < (sizeof(input) / sizeof(unsigned short)); i++) {
        outputArray[i] = (unsigned short)((input >> (i * (sizeof(unsigned short) * 8))) & 0xFFFF);
    }
    *outputArrayLength = (sizeof(input) / sizeof(unsigned short));
    return (sizeof(input) / sizeof(unsigned short));
}
int unsignedLong_convertToUnsignedShortArray(unsigned short outputArray[], int *outputArrayLength, unsigned long input) {
    if (outputArray == NULL) {
        *outputArrayLength = 0;
        return 0;
    }
    int i = 0;
    for (i = 0; i < (sizeof(input) / sizeof(unsigned short)); i++) {
        outputArray[i] = (unsigned short)((input >> (i * (sizeof(unsigned short) * 8))) & 0xFFFF);
    }
    *outputArrayLength = (sizeof(input) / sizeof(unsigned short));
    return (sizeof(input) / sizeof(unsigned short));
}
int unsignedInt_convertToUnsignedShortArray(unsigned short outputArray[], int *outputArrayLength, unsigned int input) {
    if (outputArray == NULL) {
        *outputArrayLength = 0;
        return 0;
    }
    int i = 0;
    for (i = 0; i < (sizeof(input) / sizeof(unsigned short)); i++) {
        outputArray[i] = (unsigned short)((input >> (i * (sizeof(unsigned short) * 8))) & 0xFFFF);
    }
    *outputArrayLength = (sizeof(input) / sizeof(unsigned short));
    return (sizeof(input) / sizeof(unsigned short));
}
int unsignedShort_convertToUnsignedShortArray(unsigned short outputArray[], int *outputArrayLength, unsigned short input) {
    if (outputArray == NULL) {
        *outputArrayLength = 0;
        return 0;
    }
    int i = 0;
    for (i = 0; i < (sizeof(input) / sizeof(unsigned short)); i++) {
        outputArray[i] = (unsigned short)((input >> (i * (sizeof(unsigned short) * 8))) & 0xFFFF);
    }
    *outputArrayLength = (sizeof(input) / sizeof(unsigned short));
    return (sizeof(input) / sizeof(unsigned short));
}

int longLong_convertToShortArray(short outputArray[], int *outputArrayLength, long long input) {
    if (outputArray == NULL) {
        *outputArrayLength = 0;
        return 0;
    }
    int i = 0;
    for (i = 0; i < (sizeof(input) / sizeof(short)); i++) {
        outputArray[i] = (unsigned short)((input >> (i * (sizeof(short) * 8))) & 0xFFFF);
    }
    *outputArrayLength = (sizeof(input) / sizeof(short));
    return (sizeof(input) / sizeof(short));
}
int long_convertToShortArray(short outputArray[], int *outputArrayLength, long input) {
    if (outputArray == NULL) {
        *outputArrayLength = 0;
        return 0;
    }
    int i = 0;
    for (i = 0; i < (sizeof(input) / sizeof(short)); i++) {
        outputArray[i] = (unsigned short)((input >> (i * (sizeof(short) * 8))) & 0xFFFF);
    }
    *outputArrayLength = (sizeof(input) / sizeof(short));
    return (sizeof(input) / sizeof(short));
}
int int_convertToShortArray(short outputArray[], int *outputArrayLength, int input) {
    if (outputArray == NULL) {
        *outputArrayLength = 0;
        return 0;
    }
    int i = 0;
    for (i = 0; i < (sizeof(input) / sizeof(short)); i++) {
        outputArray[i] = (short)((input >> (i * (sizeof(short) * 8))) & 0xFFFF);
    }
    *outputArrayLength = (sizeof(input) / sizeof(short));
    return (sizeof(input) / sizeof(short));
}
int short_convertToShortArray(short outputArray[], int *outputArrayLength, short input) {
    if (outputArray == NULL) {
        *outputArrayLength = 0;
        return 0;
    }
    int i = 0;
    for (i = 0; i < (sizeof(input) / sizeof(short)); i++) {
        outputArray[i] = (short)((input >> (i * (sizeof(short) * 8))) & 0xFFFF);
    }
    *outputArrayLength = (sizeof(input) / sizeof(short));
    return (sizeof(input) / sizeof(short));
}

int unsignedLongLong_convertToUnsignedIntArray(unsigned int outputArray[], int *outputArrayLength, unsigned long long input) {
    if (outputArray == NULL) {
        *outputArrayLength = 0;
        return 0;
    }
    int i = 0;
    for (i = 0; i < (sizeof(input) / sizeof(unsigned int)); i++) {
        outputArray[i] = (unsigned int)((input >> (i * (sizeof(unsigned int) * 8))) & 0xFFFFFFFF);
    }
    *outputArrayLength = (sizeof(input) / sizeof(unsigned int));
    return (sizeof(input) / sizeof(unsigned int));
}
int unsignedLong_convertToUnsignedIntArray(unsigned int outputArray[], int *outputArrayLength, unsigned long input) {
    if (outputArray == NULL) {
        *outputArrayLength = 0;
        return 0;
    }
    int i = 0;
    for (i = 0; i < (sizeof(input) / sizeof(unsigned int)); i++) {
        outputArray[i] = (unsigned int)((input >> (i * (sizeof(unsigned int) * 8))) & 0xFFFFFFFF);
    }
    *outputArrayLength = (sizeof(input) / sizeof(unsigned int));
    return (sizeof(input) / sizeof(unsigned int));
}
int unsignedInt_convertToUnsignedIntArray(unsigned int outputArray[], int *outputArrayLength, unsigned int input) {
    if (outputArray == NULL) {
        *outputArrayLength = 0;
        return 0;
    }
    int i = 0;
    for (i = 0; i < (sizeof(input) / sizeof(unsigned int)); i++) {
        outputArray[i] = (unsigned int)((input >> (i * (sizeof(unsigned int) * 8))) & 0xFFFFFFFF);
    }
    *outputArrayLength = (sizeof(input) / sizeof(unsigned int));
    return (sizeof(input) / sizeof(unsigned int));
}

int longLong_convertToIntArray(int outputArray[], int *outputArrayLength, long long input) {
    if (outputArray == NULL) {
        *outputArrayLength = 0;
        return 0;
    }
    int i = 0;
    for (i = 0; i < (sizeof(input) / sizeof(int)); i++) {
        outputArray[i] = (int)((input >> (i * (sizeof(int) * 8))) & 0xFFFFFFFF);
    }
    *outputArrayLength = (sizeof(input) / sizeof(int));
    return (sizeof(input) / sizeof(int));
}
int long_convertToIntArray(int outputArray[], int *outputArrayLength, long input) {
    if (outputArray == NULL) {
        *outputArrayLength = 0;
        return 0;
    }
    int i = 0;
    for (i = 0; i < (sizeof(input) / sizeof(int)); i++) {
        outputArray[i] = (int)((input >> (i * (sizeof(int) * 8))) & 0xFFFFFFFF);
    }
    *outputArrayLength = (sizeof(input) / sizeof(int));
    return (sizeof(input) / sizeof(int));
}
int int_convertToIntArray(int outputArray[], int *outputArrayLength, long input) {
    if (outputArray == NULL) {
        *outputArrayLength = 0;
        return 0;
    }
    int i = 0;
    for (i = 0; i < (sizeof(input) / sizeof(int)); i++) {
        outputArray[i] = (int)((input >> (i * (sizeof(int) * 8))) & 0xFFFFFFFF);
    }
    *outputArrayLength = (sizeof(input) / sizeof(int));
    return (sizeof(input) / sizeof(int));
}

int unsignedLongLong_convertToUnsignedLongArray(unsigned long outputArray[], int *outputArrayLength, unsigned long long input) {
    if (outputArray == NULL) {
        *outputArrayLength = 0;
        return 0;
    }
    int i = 0;
    for (i = 0; i < (sizeof(input) / sizeof(unsigned long)); i++) {
        outputArray[i] = (unsigned long)((input >> (i * (sizeof(unsigned long) * 8))) & 0xFFFFFFFF);
    }
    *outputArrayLength = (sizeof(input) / sizeof(unsigned long));
    return (sizeof(input) / sizeof(unsigned long));
}
int unsignedLong_convertToUnsignedLongArray(unsigned long outputArray[], int *outputArrayLength, unsigned long input) {
    if (outputArray == NULL) {
        *outputArrayLength = 0;
        return 0;
    }
    int i = 0;
    for (i = 0; i < (sizeof(input) / sizeof(unsigned long)); i++) {
        outputArray[i] = (unsigned long)((input >> (i * (sizeof(unsigned long) * 8))) & 0xFFFFFFFF);
    }
    *outputArrayLength = (sizeof(input) / sizeof(unsigned long));
    return (sizeof(input) / sizeof(unsigned long));
}

int longLong_convertToLongArray(long outputArray[], int *outputArrayLength, long long input) {
    if (outputArray == NULL) {
        *outputArrayLength = 0;
        return 0;
    }
    int i = 0;
    for (i = 0; i < (sizeof(input) / sizeof(long)); i++) {
        outputArray[i] = (long)((input >> (i * (sizeof(long) * 8))) & 0xFFFFFFFF);
    }
    *outputArrayLength = (sizeof(input) / sizeof(long));
    return (sizeof(input) / sizeof(long));
}
int long_convertToLongArray(unsigned long outputArray[], int *outputArrayLength, long input) {
    if (outputArray == NULL) {
        *outputArrayLength = 0;
        return 0;
    }
    int i = 0;
    for (i = 0; i < (sizeof(input) / sizeof(unsigned long)); i++) {
        outputArray[i] = (unsigned long)((input >> (i * (sizeof(unsigned long) * 8))) & 0xFFFFFFFF);
    }
    *outputArrayLength = (sizeof(input) / sizeof(unsigned long));
    return (sizeof(input) / sizeof(unsigned long));
}

int unsignedLongLong_convertToUnsignedLongLongArray(unsigned long long outputArray[], int *outputArrayLength, unsigned long long input) {
    if (outputArray == NULL) {
        *outputArrayLength = 0;
        return 0;
    }
    int i = 0;
    for (i = 0; i < (sizeof(input) / sizeof(unsigned long long)); i++) {
        outputArray[i] = (unsigned long long)((input >> (i * (sizeof(unsigned long long) * 8))) & 0xFFFFFFFFFFFFFFFF);
    }
    *outputArrayLength = (sizeof(input) / sizeof(unsigned long long));
    return (sizeof(input) / sizeof(unsigned long long));
}

int longLong_convertToLongLongArray(long long outputArray[], int *outputArrayLength, long long input) {
    if (outputArray == NULL) {
        *outputArrayLength = 0;
        return 0;
    }
    int i = 0;
    for (i = 0; i < (sizeof(input) / sizeof(long long)); i++) {
        outputArray[i] = (long long)((input >> (i * (sizeof(long long) * 8))) & 0xFFFFFFFFFFFFFFFF);
    }
    *outputArrayLength = (sizeof(input) / sizeof(long long));
    return (sizeof(input) / sizeof(long long));
}

void test_type_convertToArray() {
    {
        unsigned long long input = 0xFEDCBA9876543210;
        fprintf(stdout, "input: %llX\n", input);
        unsigned char outputArray[sizeof(input) / sizeof(unsigned char)] = {0};
        int outputArrayLength = 0;
        unsignedLongLong_convertToUnsignedCharArray(outputArray, &outputArrayLength, input);
        ////unsignedCharArray_writeAsHexadecimal(stdout, outputArray, outputArrayLength);
    }
    {
        unsigned long input = 0xFEDCBA98;
        fprintf(stdout, "input: %lX\n", input);
        unsigned char outputArray[sizeof(input) / sizeof(unsigned char)] = {0};
        int outputArrayLength = 0;
        unsignedLong_convertToUnsignedCharArray(outputArray, &outputArrayLength, input);
        ////unsignedCharArray_writeAsHexadecimal(stdout, outputArray, outputArrayLength);
    }
    {
        unsigned int input = 0xFEDCBA98;
        fprintf(stdout, "input: %X\n", input);
        unsigned char outputArray[sizeof(input) / sizeof(unsigned char)] = {0};
        int outputArrayLength = 0;
        unsignedInt_convertToUnsignedCharArray(outputArray, &outputArrayLength, input);
        ////unsignedCharArray_writeAsHexadecimal(stdout, outputArray, outputArrayLength);
    }
    {
        unsigned short input = 0xBA98;
        fprintf(stdout, "input: %hX\n", input);
        unsigned char outputArray[sizeof(input) / sizeof(unsigned char)] = {0};
        int outputArrayLength = 0;
        unsignedShort_convertToUnsignedCharArray(outputArray, &outputArrayLength, input);
        ////unsignedCharArray_writeAsHexadecimal(stdout, outputArray, outputArrayLength);
    }
    {
        unsigned char input = 0x98;
        fprintf(stdout, "input: %hhX\n", input);
        unsigned char outputArray[sizeof(input) / sizeof(unsigned char)] = {0};
        int outputArrayLength = 0;
        unsignedChar_convertToUnsignedCharArray(outputArray, &outputArrayLength, input);
        ////unsignedCharArray_writeAsHexadecimal(stdout, outputArray, outputArrayLength);
    }
    fprintf(stdout, "=======================================\n");
    {
        long long input = -1298965472963258744;  //=EDF925C8D8871688
        fprintf(stdout, "input: %llX\n", input);
        unsigned char outputArray[sizeof(input) / sizeof(char)] = {0};
        int outputArrayLength = 0;
        longLong_convertToCharArray((char *)(outputArray), &outputArrayLength, input);
//        charArray_writeAsHexadecimal(stdout, outputArray, outputArrayLength);
    }
    {
        long input = -1298965472;
        fprintf(stdout, "input: %lX\n", input);
        unsigned char outputArray[sizeof(input) / sizeof(char)] = {0};
        int outputArrayLength = 0;
        long_convertToCharArray((char *)(outputArray), &outputArrayLength, input);
//        charArray_writeAsHexadecimal(stdout, outputArray, outputArrayLength);
    }
    {
        int input = -1298965472;
        fprintf(stdout, "input: %X\n", input);
        unsigned char outputArray[sizeof(input) / sizeof(char)] = {0};
        int outputArrayLength = 0;
        int_convertToCharArray((char *)(outputArray), &outputArrayLength, input);
//        charArray_writeAsHexadecimal(stdout, outputArray, outputArrayLength);
    }
    {
        short input = -12989;
        fprintf(stdout, "input: %hX\n", input);
        unsigned char outputArray[sizeof(input) / sizeof(char)] = {0};
        int outputArrayLength = 0;
        short_convertToCharArray((char *)(outputArray), &outputArrayLength, input);
//        charArray_writeAsHexadecimal(stdout, outputArray, outputArrayLength);
    }
    {
        char input = -128;
        fprintf(stdout, "input: %hhX\n", input);
        unsigned char outputArray[sizeof(input) / sizeof(char)] = {0};
        int outputArrayLength = 0;
        char_convertToCharArray((char *)(outputArray), &outputArrayLength, input);
//        charArray_writeAsHexadecimal(stdout, outputArray, outputArrayLength);
    }
    fprintf(stdout, "=======================================\n");
    {
        unsigned long long input = 0xFEDCBA9876543210;
        fprintf(stdout, "input: %llX\n", input);
        unsigned short outputArray[sizeof(input) / sizeof(unsigned short)] = {0};
        int outputArrayLength = 0;
        unsignedLongLong_convertToUnsignedShortArray(outputArray, &outputArrayLength, input);
//        unsignedShortArray_writeAsHexadecimal(stdout, outputArray, outputArrayLength);
    }
    {
        unsigned long input = 0xFEDCBA98;
        fprintf(stdout, "input: %lX\n", input);
        unsigned short outputArray[sizeof(input) / sizeof(unsigned short)] = {0};
        int outputArrayLength = 0;
        unsignedLong_convertToUnsignedShortArray(outputArray, &outputArrayLength, input);
//        unsignedShortArray_writeAsHexadecimal(stdout, outputArray, outputArrayLength);
    }
    {
        unsigned int input = 0xFEDCBA98;
        fprintf(stdout, "input: %X\n", input);
        unsigned short outputArray[sizeof(input) / sizeof(unsigned short)] = {0};
        int outputArrayLength = 0;
        unsignedInt_convertToUnsignedShortArray(outputArray, &outputArrayLength, input);
//        unsignedShortArray_writeAsHexadecimal(stdout, outputArray, outputArrayLength);
    }
    {
        unsigned short input = 0xFEDC;
        fprintf(stdout, "input: %X\n", input);
        unsigned short outputArray[sizeof(input) / sizeof(unsigned short)] = {0};
        int outputArrayLength = 0;
        unsignedShort_convertToUnsignedShortArray(outputArray, &outputArrayLength, input);
//        unsignedShortArray_writeAsHexadecimal(stdout, outputArray, outputArrayLength);
    }
    fprintf(stdout, "=======================================\n");
    {
        long long input = 0xFEDCBA9876543210;
        fprintf(stdout, "input: %llX\n", input);
        short outputArray[sizeof(input) / sizeof(short)] = {0};
        int outputArrayLength = 0;
        longLong_convertToShortArray(outputArray, &outputArrayLength, input);
//        shortArray_writeAsHexadecimal(stdout, outputArray, outputArrayLength);
    }
    {
        long input = 0xFEDCBA98;
        fprintf(stdout, "input: %lX\n", input);
        short outputArray[sizeof(input) / sizeof(short)] = {0};
        int outputArrayLength = 0;
        long_convertToShortArray(outputArray, &outputArrayLength, input);
//        shortArray_writeAsHexadecimal(stdout, outputArray, outputArrayLength);
    }
    {
        int input = 0xFEDCBA98;
        fprintf(stdout, "input: %X\n", input);
        short outputArray[sizeof(input) / sizeof(short)] = {0};
        int outputArrayLength = 0;
        int_convertToShortArray(outputArray, &outputArrayLength, input);
//        shortArray_writeAsHexadecimal(stdout, outputArray, outputArrayLength);
    }
    {
        short input = 0xFEDC;
        fprintf(stdout, "input: %hX\n", input);
        short outputArray[sizeof(input) / sizeof(short)] = {0};
        int outputArrayLength = 0;
        short_convertToShortArray(outputArray, &outputArrayLength, input);
//        shortArray_writeAsHexadecimal(stdout, outputArray, outputArrayLength);
    }
    fprintf(stdout, "=======================================\n");
    {
        unsigned long long input = 0xFEDCBA9876543210;
        fprintf(stdout, "input: %llX\n", input);
        unsigned int outputArray[sizeof(input) / sizeof(unsigned int)] = {0};
        int outputArrayLength = 0;
        unsignedLongLong_convertToUnsignedIntArray(outputArray, &outputArrayLength, input);
        //unsignedintArray_writeAsHexadecimal(stdout, outputArray, outputArrayLength);
    }
    {
        unsigned long input = 0xFEDCBA98;
        fprintf(stdout, "input: %lX\n", input);
        unsigned int outputArray[sizeof(input) / sizeof(unsigned int)] = {0};
        int outputArrayLength = 0;
        unsignedLong_convertToUnsignedIntArray(outputArray, &outputArrayLength, input);
        //unsignedintArray_writeAsHexadecimal(stdout, outputArray, outputArrayLength);
    }
    {
        unsigned int input = 0xFEDCBA98;
        fprintf(stdout, "input: %lX\n", input);
        unsigned int outputArray[sizeof(input) / sizeof(unsigned int)] = {0};
        int outputArrayLength = 0;
        unsignedInt_convertToUnsignedIntArray(outputArray, &outputArrayLength, input);
        //unsignedintArray_writeAsHexadecimal(stdout, outputArray, outputArrayLength);
    }
    fprintf(stdout, "=======================================\n");
    {
        long long input = 0xFEDCBA9876543210;
        fprintf(stdout, "input: %llX\n", input);
        int outputArray[sizeof(input) / sizeof(int)] = {0};
        int outputArrayLength = 0;
        longLong_convertToIntArray(outputArray, &outputArrayLength, input);
        //intArray_writeAsHexadecimal(stdout, outputArray, outputArrayLength);
    }
    {
        long input = 0xFEDCBA98;
        fprintf(stdout, "input: %lX\n", input);
        int outputArray[sizeof(input) / sizeof(int)] = {0};
        int outputArrayLength = 0;
        long_convertToIntArray(outputArray, &outputArrayLength, input);
        //intArray_writeAsHexadecimal(stdout, outputArray, outputArrayLength);
    }
    {
        int input = 0xFEDCBA98;
        fprintf(stdout, "input: %lX\n", input);
        int outputArray[sizeof(input) / sizeof(unsigned int)] = {0};
        int outputArrayLength = 0;
        int_convertToIntArray(outputArray, &outputArrayLength, input);
        //intArray_writeAsHexadecimal(stdout, outputArray, outputArrayLength);
    }
    fprintf(stdout, "=======================================\n");
    {
        unsigned long long input = 0xFEDCBA9876543210;
        fprintf(stdout, "input: %llX\n", input);
        unsigned long outputArray[sizeof(input) / sizeof(unsigned long)] = {0};
        int outputArrayLength = 0;
        unsignedLongLong_convertToUnsignedLongArray(outputArray, &outputArrayLength, input);
        //longArray_writeAsHexadecimal(stdout, outputArray, outputArrayLength);
    }
    {
        unsigned long input = 0xFEDCBA98;
        fprintf(stdout, "input: %lX\n", input);
        unsigned long outputArray[sizeof(input) / sizeof(unsigned long)] = {0};
        int outputArrayLength = 0;
        unsignedLong_convertToUnsignedLongArray(outputArray, &outputArrayLength, input);
        //longArray_writeAsHexadecimal(stdout, outputArray, outputArrayLength);
    }
    fprintf(stdout, "=======================================\n");
    {
        long long input = 0xFEDCBA9876543210;
        fprintf(stdout, "input: %llX\n", input);
        long outputArray[sizeof(input) / sizeof(long)] = {0};
        int outputArrayLength = 0;
        longLong_convertToLongArray(outputArray, &outputArrayLength, input);
        //longArray_writeAsHexadecimal(stdout, outputArray, outputArrayLength);
    }
    {
        long input = 0xFEDCBA98;
        fprintf(stdout, "input: %lX\n", input);
        long outputArray[sizeof(input) / sizeof(long)] = {0};
        int outputArrayLength = 0;
        long_convertToLongArray((unsigned long *)(outputArray), &outputArrayLength, input);
        //longArray_writeAsHexadecimal(stdout, outputArray, outputArrayLength);
    }
    fprintf(stdout, "=======================================\n");
    {
        unsigned long long input = 0xFEDCBA9876543210;
        fprintf(stdout, "input: %llX\n", input);
        unsigned long long outputArray[sizeof(input) / sizeof(unsigned long long)] = {0};
        int outputArrayLength = 0;
        unsignedLongLong_convertToUnsignedLongLongArray(outputArray, &outputArrayLength, input);
        //unsignedlong//longArray_writeAsHexadecimal(stdout, outputArray, outputArrayLength);
    }
    fprintf(stdout, "=======================================\n");
    {
        long long input = 0xFEDCBA9876543210;
        fprintf(stdout, "input: %llX\n", input);
        long long outputArray[sizeof(input) / sizeof(long long)] = {0};
        int outputArrayLength = 0;
        longLong_convertToLongLongArray(outputArray, &outputArrayLength, input);
        //longlongArray_writeAsHexadecimal(stdout, outputArray, outputArrayLength);
    }
}
//=================================================================================================================================
unsigned int char_getNumberOfDigitsOfValue(char input) {
    unsigned int numberOfDigits = 0;
    do {
        input /= 10;
        ++numberOfDigits;
    } while (input != 0);
    return numberOfDigits;
}
unsigned int unsignedChar_getNumberOfDigitsOfValue(unsigned char input) {
    unsigned int numberOfDigits = 0;
    do {
        input /= 10;
        ++numberOfDigits;
    } while (input != 0);
    return numberOfDigits;
}

unsigned int short_getNumberOfDigitsOfValue(short input) {
    unsigned int numberOfDigits = 0;
    do {
        input /= 10;
        ++numberOfDigits;
    } while (input != 0);
    return numberOfDigits;
}
unsigned int unsignedShort_getNumberOfDigitsOfValue(unsigned short input) {
    unsigned int numberOfDigits = 0;
    do {
        input /= 10;
        ++numberOfDigits;
    } while (input != 0);
    return numberOfDigits;
}

unsigned int int_getNumberOfDigitsOfValue(int input) {
    unsigned int numberOfDigits = 0;
    do {
        input /= 10;
        ++numberOfDigits;
    } while (input != 0);
    return numberOfDigits;
}
unsigned int unsignedInt_getNumberOfDigitsOfValue(unsigned int input) {
    unsigned int numberOfDigits = 0;
    do {
        input /= 10;
        ++numberOfDigits;
    } while (input != 0);
    return numberOfDigits;
}

unsigned int long_getNumberOfDigitsOfValue(long input) {
    unsigned int numberOfDigits = 0;
    do {
        input /= 10;
        ++numberOfDigits;
    } while (input != 0);
    return numberOfDigits;
}
unsigned int unsignedLong_getNumberOfDigitsOfValue(unsigned long input) {
    unsigned int numberOfDigits = 0;
    do {
        input /= 10;
        ++numberOfDigits;
    } while (input != 0);
    return numberOfDigits;
}

unsigned int longLong_getNumberOfDigitsOfValue(long long input) {
    unsigned int numberOfDigits = 0;
    do {
        input /= 10;
        ++numberOfDigits;
    } while (input != 0);
    return numberOfDigits;
}
unsigned int unsignedLongLong_getNumberOfDigitsOfValue(unsigned long long input) {
    unsigned int numberOfDigits = 0;
    do {
        input /= 10;
        ++numberOfDigits;
    } while (input != 0);
    return numberOfDigits;
}

void test_getNumberOfDigitsOfValue() {
    unsigned int numberOfDigitsOfValue = 0;
    {
        char input;
        numberOfDigitsOfValue = char_getNumberOfDigitsOfValue(input = 0x7F);
        fprintf(stdout, "input(decimal) displaying: %hhd\n", input);
        fprintf(stdout, "input(hex) displaying: 0x%hhx\n", input);
        fprintf(stdout, "input(octal) displaying: %hho\n", input);
        fprintf(stdout, "numberOfDigitsOfValue: %u\n", numberOfDigitsOfValue);
        fprintf(stdout, "---------------------------------\n");
        numberOfDigitsOfValue = char_getNumberOfDigitsOfValue(input = 0x80);
        fprintf(stdout, "input(decimal) displaying: %hhd\n", input);
        fprintf(stdout, "input(hex) displaying: 0x%hhx\n", input);
        fprintf(stdout, "input(octal) displaying: %hho\n", input);
        fprintf(stdout, "numberOfDigitsOfValue: %u\n", numberOfDigitsOfValue);
    }
    fprintf(stdout, "=================================\n");
    {
        unsigned char input;
        numberOfDigitsOfValue = unsignedChar_getNumberOfDigitsOfValue(input = 0xFF);
        fprintf(stdout, "input(decimal) displaying: %hhu\n", input);
        fprintf(stdout, "input(hex) displaying: 0x%hhu\n", input);
        fprintf(stdout, "input(octal) displaying: %hho\n", input);
        fprintf(stdout, "numberOfDigitsOfValue: %u\n", numberOfDigitsOfValue);
        fprintf(stdout, "---------------------------------\n");
        numberOfDigitsOfValue = unsignedChar_getNumberOfDigitsOfValue(input = 0x00);
        fprintf(stdout, "input(decimal) displaying: %hhu\n", input);
        fprintf(stdout, "input(hex) displaying: 0x%hhX\n", input);
        fprintf(stdout, "input(octal) displaying: %hho\n", input);
        fprintf(stdout, "numberOfDigitsOfValue: %u\n", numberOfDigitsOfValue);
    }
    fprintf(stdout, "=================================\n");
    {
        short input;
        numberOfDigitsOfValue = short_getNumberOfDigitsOfValue(input = 0x7FFF);
        fprintf(stdout, "input(decimal) displaying: %hd\n", input);
        fprintf(stdout, "input(hex) displaying: 0x%hX\n", input);
        fprintf(stdout, "input(octal) displaying: %ho\n", input);
        fprintf(stdout, "numberOfDigitsOfValue: %u\n", numberOfDigitsOfValue);
        fprintf(stdout, "---------------------------------\n");
        numberOfDigitsOfValue = short_getNumberOfDigitsOfValue(input = 0x8000);
        fprintf(stdout, "input(decimal) displaying: %hd\n", input);
        fprintf(stdout, "input(hex) displaying: 0x%hX\n", input);
        fprintf(stdout, "input(octal) displaying: %ho\n", input);
        fprintf(stdout, "numberOfDigitsOfValue: %u\n", numberOfDigitsOfValue);
    }
    fprintf(stdout, "=================================\n");
    {
        unsigned short input;
        numberOfDigitsOfValue = unsignedShort_getNumberOfDigitsOfValue(input = 0xFFFF);
        fprintf(stdout, "input(decimal) displaying: %hu\n", input);
        fprintf(stdout, "input(hex) displaying: 0x%hu\n", input);
        fprintf(stdout, "input(octal) displaying: %ho\n", input);
        fprintf(stdout, "numberOfDigitsOfValue: %u\n", numberOfDigitsOfValue);
        fprintf(stdout, "---------------------------------\n");
        numberOfDigitsOfValue = unsignedShort_getNumberOfDigitsOfValue(input = 0x0000);
        fprintf(stdout, "input(decimal) displaying: %hu\n", input);
        fprintf(stdout, "input(hex) displaying: 0x%hX\n", input);
        fprintf(stdout, "input(octal) displaying: %ho\n", input);
        fprintf(stdout, "numberOfDigitsOfValue: %u\n", numberOfDigitsOfValue);
    }
    fprintf(stdout, "=================================\n");
    {
        int input;
        numberOfDigitsOfValue = int_getNumberOfDigitsOfValue(input = 0x7FFFFFFF);
        fprintf(stdout, "input(decimal) displaying: %d\n", input);
        fprintf(stdout, "input(hex) displaying: 0x%x\n", input);
        fprintf(stdout, "input(octal) displaying: %o\n", input);
        fprintf(stdout, "numberOfDigitsOfValue: %u\n", numberOfDigitsOfValue);
        fprintf(stdout, "---------------------------------\n");
        numberOfDigitsOfValue = int_getNumberOfDigitsOfValue(input = 0x80000000);
        fprintf(stdout, "input(decimal) displaying: %d\n", input);
        fprintf(stdout, "input(hex) displaying: 0x%X\n", input);
        fprintf(stdout, "input(octal) displaying: %o\n", input);
        fprintf(stdout, "numberOfDigitsOfValue: %u\n", numberOfDigitsOfValue);
    }
    fprintf(stdout, "=================================\n");
    {
        unsigned int input;
        numberOfDigitsOfValue = unsignedInt_getNumberOfDigitsOfValue(input = 0xFFFFFFFF);
        fprintf(stdout, "input(decimal) displaying: %u\n", input);
        fprintf(stdout, "input(hex) displaying: 0x%x\n", input);
        fprintf(stdout, "input(octal) displaying: %o\n", input);
        fprintf(stdout, "numberOfDigitsOfValue: %u\n", numberOfDigitsOfValue);
        fprintf(stdout, "---------------------------------\n");
        numberOfDigitsOfValue = unsignedInt_getNumberOfDigitsOfValue(input = 0x00000000);
        fprintf(stdout, "input(decimal) displaying: %u\n", input);
        fprintf(stdout, "input(hex) displaying: 0x%x\n", input);
        fprintf(stdout, "input(octal) displaying: %o\n", input);
        fprintf(stdout, "numberOfDigitsOfValue: %u\n", numberOfDigitsOfValue);
    }

    fprintf(stdout, "=================================\n");
    {
        long input;
        numberOfDigitsOfValue = long_getNumberOfDigitsOfValue(input = 0x7FFFFFFF);
        fprintf(stdout, "input(decimal) displaying: %ld\n", input);
        fprintf(stdout, "input(hex) displaying: 0x%lx\n", input);
        fprintf(stdout, "input(octal) displaying: %lo\n", input);
        fprintf(stdout, "numberOfDigitsOfValue: %u\n", numberOfDigitsOfValue);
        fprintf(stdout, "---------------------------------\n");
        numberOfDigitsOfValue = long_getNumberOfDigitsOfValue(input = 0x80000000);
        fprintf(stdout, "input(decimal) displaying: %ld\n", input);
        fprintf(stdout, "input(hex) displaying: 0x%lX\n", input);
        fprintf(stdout, "input(octal) displaying: %lo\n", input);
        fprintf(stdout, "numberOfDigitsOfValue: %u\n", numberOfDigitsOfValue);
    }
    fprintf(stdout, "=================================\n");
    {
        unsigned long input;
        numberOfDigitsOfValue = unsignedLong_getNumberOfDigitsOfValue(input = 0xFFFFFFFF);
        fprintf(stdout, "input(decimal) displaying: %lu\n", input);
        fprintf(stdout, "input(hex) displaying: 0x%lx\n", input);
        fprintf(stdout, "input(octal) displaying: %lo\n", input);
        fprintf(stdout, "numberOfDigitsOfValue: %u\n", numberOfDigitsOfValue);
        fprintf(stdout, "---------------------------------\n");
        numberOfDigitsOfValue = unsignedLong_getNumberOfDigitsOfValue(input = 0x00000000);
        fprintf(stdout, "input(decimal) displaying: %lu\n", input);
        fprintf(stdout, "input(hex) displaying: 0x%lx\n", input);
        fprintf(stdout, "input(octal) displaying: %lo\n", input);
        fprintf(stdout, "numberOfDigitsOfValue: %u\n", numberOfDigitsOfValue);
    }

    fprintf(stdout, "=================================\n");
    {
        long long input;
        numberOfDigitsOfValue = longLong_getNumberOfDigitsOfValue(input = 0x7FFFFFFFFFFFFFFF);
        fprintf(stdout, "input(decimal) displaying: %lld\n", input);
        fprintf(stdout, "input(hex) displaying: 0x%llx\n", input);
        fprintf(stdout, "input(octal) displaying: %llo\n", input);
        fprintf(stdout, "numberOfDigitsOfValue: %u\n", numberOfDigitsOfValue);
        fprintf(stdout, "---------------------------------\n");
        numberOfDigitsOfValue = longLong_getNumberOfDigitsOfValue(input = 0x8000000000000000);
        fprintf(stdout, "input(decimal) displaying: %lld\n", input);
        fprintf(stdout, "input(hex) displaying: 0x%llX\n", input);
        fprintf(stdout, "input(octal) displaying: %llo\n", input);
        fprintf(stdout, "numberOfDigitsOfValue: %u\n", numberOfDigitsOfValue);
    }
    fprintf(stdout, "=================================\n");
    {
        unsigned long long input;
        numberOfDigitsOfValue = unsignedLongLong_getNumberOfDigitsOfValue(input = 0xFFFFFFFFFFFFFFFF);
        fprintf(stdout, "input(decimal) displaying: %llu\n", input);
        fprintf(stdout, "input(hex) displaying: 0x%llx\n", input);
        fprintf(stdout, "input(octal) displaying: %llo\n", input);
        fprintf(stdout, "numberOfDigitsOfValue: %u\n", numberOfDigitsOfValue);
        fprintf(stdout, "---------------------------------\n");
        numberOfDigitsOfValue = unsignedLongLong_getNumberOfDigitsOfValue(input = 0x0000000000000000);
        fprintf(stdout, "input(decimal) displaying: %llu\n", input);
        fprintf(stdout, "input(hex) displaying: 0x%llx\n", input);
        fprintf(stdout, "input(octal) displaying: %llo\n", input);
        fprintf(stdout, "numberOfDigitsOfValue: %u\n", numberOfDigitsOfValue);
    }
}
//==================================================================================================
unsigned long long unsignedLongLong_changeEndianness(unsigned long long input) {
    unsigned long long result = 0;                                       // 0ULL;
    result |= (unsigned long long)((input & 0x00000000000000FF) << 56);  // 56ull
    result |= (unsigned long long)((input & 0x000000000000FF00) << 40);  // 40ull
    result |= (unsigned long long)((input & 0x0000000000FF0000) << 24);  // 24ull
    result |= (unsigned long long)((input & 0x00000000FF000000) << 8);   // 8ull
    result |= (unsigned long long)((input & 0x000000FF00000000) >> 8);   // 8ull
    result |= (unsigned long long)((input & 0x0000FF0000000000) >> 24);  // 24ull
    result |= (unsigned long long)((input & 0x00FF000000000000) >> 40);  // 40ull
    result |= (unsigned long long)((input & 0xFF00000000000000) >> 56);  // 56ull
    return result;
}
unsigned int unsignedInt_changeEndianness(unsigned int input) {
    unsigned int result = 0;                               // 0UL;
    result |= (unsigned int)((input & 0x000000ff) << 24);  // 24u
    result |= (unsigned int)((input & 0x0000ff00) << 8);   // 8u
    result |= (unsigned int)((input & 0x00ff0000) >> 8);   // 8u
    result |= (unsigned int)((input & 0xff000000) >> 24);  // 24u
    return result;
}
unsigned short unsignedshort_changeEndianness(unsigned short input) {
    unsigned int result = 0;
    result |= (unsigned short)((input & 0x00ff) << 8);  // 8u
    result |= (unsigned short)((input & 0xff00) >> 8);  // 8u
    return result;
}
void test_changeEndianness() {
    {
        unsigned short input = 0x1122;
        unsigned short result1 = unsignedshort_changeEndianness(input);
        fprintf(stdout, "input: 0x%X, result1: 0x%hX\n", input, result1);
    }
    fprintf(stdout, "=========================================\n");
    {
        unsigned int input = 0xFFEECCDD;
        unsigned int result1 = unsignedInt_changeEndianness(input);
        fprintf(stdout, "input: 0x%X, result1: 0x%X\n", input, result1);
    }
    fprintf(stdout, "=========================================\n");
    {
        unsigned long long input = 0xFFEEDDCCBBAA9988;
        unsigned long long result1 = unsignedLongLong_changeEndianness(input);
        fprintf(stdout, "input: 0x%llx, result1: 0x%llX\n", input, result1);
    }
}
//=================================================================================================================================







//=================================================================================================================================


//=================================================================================================================================
unsigned long long string_splittedCountsByCharacter(char *inputString, const char deliminatorCharacter) {
//    unsigned long long count = 0;
//    if (inputString == NULL)
//        return count;
//    if (strcmp(inputString, "") == 0)
//        return count;
//
//    char *pointerToString = inputString;
//    char *pointerToRemainOfString = NULL;
//    while ((pointerToRemainOfString = (char *)string_substring_from_first_character(pointerToString, deliminatorCharacter)) != NULL) {
//        pointerToString = pointerToRemainOfString + 1;  // pointerToString = pointerToRemainOfString + sizeof((char)deliminatorCharacter);
//        count++;
//    }
//    if (strcmp(pointerToString, "") == 0 || pointerToString == NULL) {
//        return count;
//    }
//    if (pointerToString != NULL) {
//        count++;
//    }
//    return count;
}
void demo_string_splittedCountsByCharacter() {
    {
        int tokens = string_splittedCountsByCharacter(NULL, '\0');
        fprintf(stdout, "tokens: %d\n", tokens);
    }
    {
        char inputString[100] = "";
        char deliminatorCharacter = '\0';
        int tokens = string_splittedCountsByCharacter(inputString, deliminatorCharacter);
        fprintf(stdout, "tokens: %d\n", tokens);
    }
    {
        char inputString[100] = "this*is*a*test*string";
        char deliminatorCharacter = '\0';
        int tokens = string_splittedCountsByCharacter(inputString, deliminatorCharacter);
        fprintf(stdout, "tokens: %d\n", tokens);
    }
    {
        char inputString[100] = "this*is*a*test*string";
        char deliminatorCharacter = '*';
        int tokens = string_splittedCountsByCharacter(inputString, deliminatorCharacter);
        fprintf(stdout, "tokens: %d\n", tokens);
    }
    {
        char inputString[100] = "this*is*a*test*string*";
        char deliminatorCharacter = '*';
        int tokens = string_splittedCountsByCharacter(inputString, deliminatorCharacter);
        fprintf(stdout, "tokens: %d\n", tokens);
    }
    {
        char inputString[100] = "this*is*a*test*string* ";
        char deliminatorCharacter = '*';
        int tokens = string_splittedCountsByCharacter(inputString, deliminatorCharacter);
        fprintf(stdout, "tokens: %d\n", tokens);
    }
}
char *string_splittedIndexByCharacter(char *outputString, unsigned long long outputStringTotalLength, const char *inputString, unsigned long long index, const char sepratorCharacter) {
//    if (outputString == NULL)
//        return NULL;
//    if (outputStringTotalLength <= 0)
//        return NULL;
//    if (inputString == NULL || strcmp(inputString, "") == 0 || strcmp(inputString, "\0") == 0)
//        return NULL;
//    char *pointerToInputString = NULL;
//    char *pointerToRemainOfInputString = NULL;
//    unsigned long long i = 0;
//
//    pointerToInputString = (char *)inputString;
//    for (i = 0; i < index; i++) {
//        if ((pointerToRemainOfInputString = (char *)string_substring_from_first_character(pointerToInputString, sepratorCharacter)) == NULL) {
//            return NULL;
//        }
//        pointerToInputString = pointerToRemainOfInputString + 1;
//    }
//
//    if ((pointerToRemainOfInputString = (char *)string_substring_from_first_character(pointerToInputString, sepratorCharacter)) == NULL) {
//        return string_copy(outputString, outputStringTotalLength, pointerToInputString);
//    } else {
//        unsigned long long len = (unsigned long long)(pointerToRemainOfInputString - pointerToInputString);
//        return string_copy_range(outputString, outputStringTotalLength, pointerToInputString, 0, len);
//    }
}
void demo_string_splittedIndexByCharacter() {
    {
        char *string = NULL;
        char deliminatorCharacter = '\0';
        char outputString[10][100] = {0};
        unsigned long long tokens = string_splittedCountsByCharacter(string, deliminatorCharacter);
        fprintf(stdout, "tokens: %llu\n", tokens);
        unsigned long long i = 0;
        for (i = 0; i < tokens; i++) {
            char *p = string_splittedIndexByCharacter(outputString[i], ARRAY_LENGTH(outputString[i]), string, i, deliminatorCharacter);
            fprintf(stdout, "p: %s\n", p);
            fprintf(stdout, "outputString[%llu]: %s\n", i, outputString[i]);
        }
    }
    fprintf(stdout, "\n\n\n");
    {
        char *string = "";
        char deliminatorCharacter = '\0';
        char outputString[10][100] = {0};
        unsigned long long tokens = string_splittedCountsByCharacter(string, deliminatorCharacter);
        fprintf(stdout, "tokens: %llu\n", tokens);
        unsigned long long i = 0;
        for (i = 0; i < tokens; i++) {
            char *p = string_splittedIndexByCharacter(outputString[i], ARRAY_LENGTH(outputString[i]), string, i, deliminatorCharacter);
            fprintf(stdout, "p: %s\n", p);
            fprintf(stdout, "outputString[%llu]: %s\n", i, outputString[i]);
        }
    }
    fprintf(stdout, "\n\n\n");
    {
        char *string = "this*is*a*test*string";
        char deliminatorCharacter = '\0';
        char outputString[10][100] = {0};
        unsigned long long tokens = string_splittedCountsByCharacter(string, deliminatorCharacter);
        fprintf(stdout, "tokens: %llu\n", tokens);
        unsigned long long i = 0;
        for (i = 0; i < tokens; i++) {
            char *p = string_splittedIndexByCharacter(outputString[i], ARRAY_LENGTH(outputString[i]), string, i, deliminatorCharacter);
            fprintf(stdout, "p: %s\n", p);
            fprintf(stdout, "outputString[%llu]: %s\n", i, outputString[i]);
        }
    }
    fprintf(stdout, "\n\n\n");
    {
        char *string = "this*is*a*test*string";
        char deliminatorCharacter = '*';
        char outputString[10][100] = {0};
        unsigned long long tokens = string_splittedCountsByCharacter(string, deliminatorCharacter);
        fprintf(stdout, "tokens: %llu\n", tokens);
        unsigned long long i = 0;
        for (i = 0; i < tokens; i++) {
            char *p = string_splittedIndexByCharacter(outputString[i], ARRAY_LENGTH(outputString[i]), string, i, deliminatorCharacter);
            fprintf(stdout, "p: %s\n", p);
            fprintf(stdout, "outputString[%llu]: %s\n", i, outputString[i]);
        }
    }
    fprintf(stdout, "\n\n\n");
    {
        char *string = "this*is*a*test*string*";
        char deliminatorCharacter = '*';
        char outputString[10][100] = {0};
        unsigned long long tokens = string_splittedCountsByCharacter(string, deliminatorCharacter);
        fprintf(stdout, "tokens: %llu\n", tokens);
        unsigned long long i = 0;
        for (i = 0; i < tokens; i++) {
            char *p = string_splittedIndexByCharacter(outputString[i], ARRAY_LENGTH(outputString[i]), string, i, deliminatorCharacter);
            fprintf(stdout, "p: %s\n", p);
            fprintf(stdout, "outputString[%llu]: %s\n", i, outputString[i]);
        }
    }
    fprintf(stdout, "\n\n\n");
    {
        char *string = "this*is*a*test*string*  OOPS";
        char deliminatorCharacter = '*';
        char outputString[10][100] = {0};
        unsigned long long tokens = string_splittedCountsByCharacter(string, deliminatorCharacter);
        fprintf(stdout, "tokens: %llu\n", tokens);
        unsigned long long i = 0;
        for (i = 0; i < tokens; i++) {
            char *p = string_splittedIndexByCharacter(outputString[i], ARRAY_LENGTH(outputString[i]), string, i, deliminatorCharacter);
            fprintf(stdout, "p: %s\n", p);
            fprintf(stdout, "outputString[%llu]: %s\n", i, outputString[i]);
        }
    }
    fprintf(stdout, "\n\n\n");
    {
        char *string = "this*is*a*test*string*  OOPS";
        char deliminatorCharacter = '*';
        char outputString[10][100] = {0};
        unsigned long long tokens = string_splittedCountsByCharacter(string, deliminatorCharacter);
        fprintf(stdout, "tokens: %llu\n", tokens);
        unsigned long long i = 0;
        for (i = 0; i < tokens; i++) {
            char *p = string_splittedIndexByCharacter(outputString[i], ARRAY_LENGTH(outputString[i]), string, i, deliminatorCharacter);
            fprintf(stdout, "p: %s\n", p);
            fprintf(stdout, "outputString[%llu]: %s\n", i, outputString[i]);
        }
    }
}
//=================================================================================================================================
//=================================================================================================================================

//=================================================================================================================================
unsigned char string_startsWithFromIndex(const char *thisString, const char *prefixString, int fromIndex) {
//    if (thisString == NULL)
//        return false;
//    if (prefixString == NULL)
//        return false;
//    if (fromIndex < 0)
//        return false;
//    unsigned long long thisStringLength = string_length(thisString);
//    unsigned long long prefixStringLength = string_length(prefixString);
//    if (prefixStringLength > thisStringLength)
//        return false;
//    return (strncmp(thisString + fromIndex, prefixString, strlen(prefixString)) == 0);
}
unsigned char string_startsWith(const char *thisString, const char *prefixString) {
    return string_startsWithFromIndex(thisString, prefixString, 0);
}
void demo_string_startsWith() {
    char temp1[100] = "Hello world. how are you?";
    fprintf(stdout, "%d\n", string_startsWith(temp1, "H"));
    fprintf(stdout, "%d\n", string_startsWith(temp1, "Hello world"));
}
unsigned char string_endsWithFromIndex(const char *thisString, const char *suffixString, int fromIndex) {
//    if (thisString == NULL)
//        return false;
//    if (suffixString == NULL)
//        return false;
//    if (fromIndex < 0)
//        return false;
//    unsigned long long thisStringLength = string_length(thisString);
//    unsigned long long suffixStringLength = string_length(suffixString);
//    if (suffixStringLength > thisStringLength)
//        return false;
//    return (strncmp(thisString + (fromIndex) + (thisStringLength - suffixStringLength), suffixString, suffixStringLength) == 0);
}
unsigned char string_endsWith(const char *thisString, const char *suffixString) {
    return string_endsWithFromIndex(thisString, suffixString, 0);
}

void demo_string_endsWith() {
    char temp1[100] = "Hello world. how are you?";
    fprintf(stdout, "%d\n", string_endsWith(temp1, "?"));
    fprintf(stdout, "%d\n", string_endsWith(temp1, "e you?"));
}
//=======================================================================================================================================
void demo_types() {
    printf("%hhi\n", SCHAR_MIN);
    printf("%hhi\n", 0x80);
    printf("%hhi\n", SCHAR_MAX);
    printf("%hhi\n", 0x7F);
    printf("%hhu\n", UCHAR_MAX);

    printf("%hd\n", SHRT_MIN);
    printf("%hd\n", 0x8000);
    printf("%hd\n", SHRT_MAX);
    printf("%hd\n", 0x7FFF);
    printf("%u\n", USHRT_MAX);

    printf("%d\n", INT_MIN);
    printf("%d\n", 0x80000000);
    printf("%d\n", INT_MAX);
    printf("%d\n", 0x7FFFFFFF);
    printf("%u\n", UINT_MAX);

    printf("%ld\n", LONG_MIN);
    printf("%ld\n", 0x80000000L);
    printf("%ld\n", LONG_MAX);
    printf("%ld\n", 0x7FFFFFFFL);
    printf("%lu\n", ULONG_MAX);

    printf("%lld\n", LLONG_MIN);
    printf("%lld\n", 0x8000000000000000);
    printf("%lld\n", LLONG_MAX);
    printf("%lld\n", 0x7FFFFFFFFFFFFFFF);
    printf("%llu\n", ULLONG_MAX);
    printf("%llu\n", 0xFFFFFFFFFFFFFFFF);

    // printf("%f\n", FLT_MIN);
    // printf("%f\n", FLT_MAX);

    // printf("%g\n", FLT_MIN);
    // printf("%g\n", FLT_MAX);

    // printf("%e\n", FLT_MIN);
    // printf("%e\n", FLT_MAX);

    // printf("%a\n", FLT_MIN);
    // printf("%a\n", FLT_MAX);

    // printf("%lg\n", DBL_MIN);
    // printf("%lg\n", DBL_MAX);

    // printf("%Lg\n", LDBL_MIN);
    // printf("%Lg\n", LDBL_MAX);

    printf("sizeof(123l): %zu\n", sizeof(123l));
    printf("sizeof(123L): %zu\n", sizeof(123L));
    // printf("sizeof(123i): %d\n", sizeof(123i));
    // printf("sizeof(123I): %d\n", sizeof(123I));
    printf("sizeof(123u): %zu\n", sizeof(123u));
    printf("sizeof(123U): %zu\n", sizeof(123U));
    printf("sizeof(123ll): %zu\n", sizeof(123ll));
    printf("sizeof(123LL): %zu\n", sizeof(123LL));

    char str[] = "Hello World";
    printf("%s\n", str);
    printf("%20s\n", str);     // shift to the right 20 characters including the string
    printf("%-20s\n", str);    // left align
    printf("%20.5s\n", str);   // shift to the right 20 characters including the string, and print string up to 5 character
    printf("%-20.5s\n", str);  // left align and print string up to 5 character

    char string[500] = {0};
    sprintf(string, "%20s", str);
    fprintf(stdout, "%s\n", string);
    fprintf(stdout, "%zu\n", strlen(string));
    sprintf(string, "%-20s", str);
    fprintf(stdout, "%s\n", string);
    fprintf(stdout, "%zu\n", strlen(string));

    sprintf(string, "%-20.5s", str);
    fprintf(stdout, "%s\n", string);
    fprintf(stdout, "%zu\n", strlen(string));

    sprintf(string, "%20.5s", str);
    fprintf(stdout, "%s\n", string);
    fprintf(stdout, "%zu\n", strlen(string));
}
//=================================================================================================================================
int char_swap(char *input1, char *input2) {
    if (input1 == NULL) {
        return -1;
    }
    if (input2 == NULL) {
        return -1;
    }
    char temp = *input2;
    *input2 = *input1;
    *input1 = temp;
    return 0;
}
int unsignedChar_swap(unsigned char *input1, unsigned char *input2) {
    if (input1 == NULL) {
        return -1;
    }
    if (input2 == NULL) {
        return -1;
    }
    unsigned char temp = *input2;
    *input2 = *input1;
    *input1 = temp;
    return 0;
}
int short_swap(short *input1, short *input2) {
    if (input1 == NULL) {
        return -1;
    }
    if (input2 == NULL) {
        return -1;
    }
    short temp = *input2;
    *input2 = *input1;
    *input1 = temp;
    return 0;
}
int unsignedShort_swap(unsigned short *input1, unsigned short *input2) {
    if (input1 == NULL) {
        return -1;
    }
    if (input2 == NULL) {
        return -1;
    }
    unsigned short temp = *input2;
    *input2 = *input1;
    *input1 = temp;
    return 0;
}
int int_swap(int *input1, int *input2) {
    if (input1 == NULL) {
        return -1;
    }
    if (input2 == NULL) {
        return -1;
    }
    int temp = *input2;
    *input2 = *input1;
    *input1 = temp;
    return 0;
}
int unsignedInt_swap(unsigned int *input1, unsigned int *input2) {
    if (input1 == NULL) {
        return -1;
    }
    if (input2 == NULL) {
        return -1;
    }
    unsigned int temp = *input2;
    *input2 = *input1;
    *input1 = temp;
    return 0;
}
int long_swap(long *input1, long *input2) {
    if (input1 == NULL) {
        return -1;
    }
    if (input2 == NULL) {
        return -1;
    }
    long temp = *input2;
    *input2 = *input1;
    *input1 = temp;
    return 0;
}
int unsignedLong_swap(unsigned long *input1, unsigned long *input2) {
    if (input1 == NULL) {
        return -1;
    }
    if (input2 == NULL) {
        return -1;
    }
    unsigned long temp = *input2;
    *input2 = *input1;
    *input1 = temp;
    return 0;
}
int longLong_swap(long long *input1, long long *input2) {
    if (input1 == NULL) {
        return -1;
    }
    if (input2 == NULL) {
        return -1;
    }
    long long temp = *input2;
    *input2 = *input1;
    *input1 = temp;
    return 0;
}
int unsignedLongLong_swap(unsigned long long *input1, unsigned long long *input2) {
    if (input1 == NULL) {
        return -1;
    }
    if (input2 == NULL) {
        return -1;
    }
    unsigned long long temp = *input2;
    *input2 = *input1;
    *input1 = temp;
    return 0;
}
int string_swap(char *string1, int string1TotalLength, char *string2, int string2TotalLength) {
//    //=============================================================================================================
//    if (string1 == NULL || string2 == NULL) {
//        return -1;
//    }
//    //=============================================================================================================
//    if (string1TotalLength == 0 || string2TotalLength == 0) {
//        return -1;
//    }
//    //=============================================================================================================
//    int string1Length = string_length(string1);
//    int string2Length = string_length(string2);
//    //=============================================================================================================
//    if (string1Length > string2TotalLength - 1) {
//        return -2;
//    }
//    if (string2Length > string1TotalLength - 1) {
//        return -2;
//    }
//    //=============================================================================================================
//    int tempStringTotalLength = (string1TotalLength + string2TotalLength + 1);
//    char *tempString = (char *)malloc((tempStringTotalLength) * sizeof(char));
//    if (tempString == NULL) {
//        return -3;
//    }
//    memset(tempString, 0, tempStringTotalLength);
//    //=============================================================================================================
//    string_copy(tempString, tempStringTotalLength, string2);
//    string_copy(string2, string2TotalLength, string1);
//    string_copy(string1, string1TotalLength, tempString);
//    //=============================================================================================================
//    free(tempString);
//    //=============================================================================================================
    return 0;
}
void demo_swap() {
    {
        char input1 = 'A';
        char input2 = 'B';
        fprintf(stdout, "input1: %c, input2: %c\n", input1, input2);
        char_swap(&input1, &input2);
        fprintf(stdout, "input1: %c, input2: %c\n", input1, input2);
    }
    {
        short input1 = 256;
        short input2 = 257;
        fprintf(stdout, "input1: %hd, input2: %hd\n", input1, input2);
        short_swap(&input1, &input2);
        fprintf(stdout, "input1: %hd, input2: %hd\n", input1, input2);
    }
    {
        int input1 = 256;
        int input2 = 257;
        fprintf(stdout, "input1: %d, input2: %d\n", input1, input2);
        int_swap(&input1, &input2);
        fprintf(stdout, "input1: %d, input2: %d\n", input1, input2);
    }
    {
        long input1 = 256;
        long input2 = 257;
        fprintf(stdout, "input1: %ld, input2: %ld\n", input1, input2);
        long_swap(&input1, &input2);
        fprintf(stdout, "input1: %ld, input2: %ld\n", input1, input2);
    }
    {
        long long input1 = 256;
        long long input2 = 257;
        fprintf(stdout, "input1: %lld, input2: %lld\n", input1, input2);
        longLong_swap(&input1, &input2);
        fprintf(stdout, "input1: %lld, input2: %lld\n", input1, input2);
    }
    {
        char input1[13 + 1] = "Javad Moslehi";
        char input2[16 + 1] = "Mahbubeh Zardehi";
        fprintf(stdout, "input1: %s, input2: %s\n", input1, input2);
        string_swap(input1, ARRAY_LENGTH(input1), input2, ARRAY_LENGTH(input2));
        fprintf(stdout, "input1: %s, input2: %s\n", input1, input2);
    }
    {
        char input1[13 + 1] = "Javad Moslehi";
        char input2[16 + 1] = "Mahbubeh Zardehi";
        fprintf(stdout, "input1: %s, input2: %s\n", input1, input2);
        string_swap(input1, 5, input2, ARRAY_LENGTH(input2));
        fprintf(stdout, "input1: %s, input2: %s\n", input1, input2);
    }
    {
        char input1[13 + 1] = "Javad Moslehi";
        char input2[16 + 1] = "Mahbubeh Zardehi";
        fprintf(stdout, "input1: %s, input2: %s\n", input1, input2);
        string_swap(input1, ARRAY_LENGTH(input1), input2, 6);
        fprintf(stdout, "input1: %s, input2: %s\n", input1, input2);
    }
    {
        char input1[13 + 1] = "Javad Moslehi";
        char input2[16 + 1] = "Mahbubeh Zardehi";
        fprintf(stdout, "input1: %s, input2: %s\n", input1, input2);
        string_swap(NULL, ARRAY_LENGTH(input1), input2, ARRAY_LENGTH(input2));
        fprintf(stdout, "input1: %s, input2: %s\n", input1, input2);
    }
    {
        char input1[13 + 1] = "Javad Moslehi";
        char input2[16 + 1] = "Mahbubeh Zardehi";
        fprintf(stdout, "input1: %s, input2: %s\n", input1, input2);
        string_swap(input1, ARRAY_LENGTH(input1), NULL, ARRAY_LENGTH(input2));
        fprintf(stdout, "input1: %s, input2: %s\n", input1, input2);
    }
    {
        char input1[13 + 1] = "Javad Moslehi";
        char input2[16 + 1] = "Mahbubeh Zardehi";
        fprintf(stdout, "input1: %s, input2: %s\n", input1, input2);
        string_swap(input1, 0, NULL, ARRAY_LENGTH(input2));
        fprintf(stdout, "input1: %s, input2: %s\n", input1, input2);
    }
    {
        char input1[13 + 1] = "Javad Moslehi";
        char input2[16 + 1] = "Mahbubeh Zardehi";
        fprintf(stdout, "input1: %s, input2: %s\n", input1, input2);
        string_swap(input1, ARRAY_LENGTH(input1), NULL, 0);
        fprintf(stdout, "input1: %s, input2: %s\n", input1, input2);
    }
    //{
    //	char input1[13 + 1] = "Javad Moslehi";
    //	char input2[16 + 1] = "Mahbubeh Zardehi";
    //	fprintf(stdout, "input1: %s, input2: %s\n", input1, input2);
    //	string_swap(&input1, 16+ 1, &input2, 16 + 1);//this occured error
    //	fprintf(stdout, "input1: %s, input2: %s\n", input1, input2);
    //}
    {
        char input1[13 + 3 + 1] = "Javad Moslehi";
        char input2[16 + 1] = "Mahbubeh Zardehi";
        fprintf(stdout, "input1: %s, input2: %s\n", input1, input2);
        string_swap(input1, ARRAY_LENGTH(input1), input2, ARRAY_LENGTH(input2));
        fprintf(stdout, "input1: %s, input2: %s\n", input1, input2);
    }
    {
        char *input1 = "Javad Moslehi";
        char *input2 = "Mahbubeh Zardehi";
        fprintf(stdout, "input1: %s, input2: %s\n", input1, input2);
        string_swap(input1, 13 + 1, input2, 16 + 1);
        fprintf(stdout, "input1: %s, input2: %s\n", input1, input2);
    }
    {
        char *input1 = "Javad Moslehi";
        char *input2 = "Mahbubeh Zardehi";
        fprintf(stdout, "input1: %s, input2: %s\n", input1, input2);
        string_swap(input1, 13 + 1, input2, 16 + 1);
        fprintf(stdout, "input1: %s, input2: %s\n", input1, input2);
    }
}
//================================================================================================================

//*****************************************************************************
//  Function        : bcd2BYTE
//  Description     : Convert packed BCD to binary.
//  Input           : packed BCD byte
//  Return          : binary value.
//  Note            : N/A
//  Globals Changed : N/A
//*****************************************************************************
 unsigned char bcd2BYTE(unsigned char aBcd) {
    return (unsigned char)((aBcd >> 4) * 10 + (aBcd & 0x0F));
}
//*****************************************************************************
//  Function        : unsignedLongToBcd
//  Description     : Convert unsigned long to packed BCD of 20-digit
//  Input           : dest buffer, DDWORD value
//  Return          : N/A
//  Note            : expect size of dest buffer is 10 unsigned char
//  Globals Changed : N/A
//*****************************************************************************
void unsignedLongToBcd(unsigned char *aDest, unsigned long aVal) {
    int i;
    memset(aDest, 0, 10);
    for (i = 9; (i >= 0) && aVal; i--) {
        aDest[i] = (unsigned char)(aVal % 10);
        aVal /= 10;
        aDest[i] += (unsigned char)((aVal % 10) * 16);
        aVal /= 10;
    }
}
//*****************************************************************************
//  Function        : bcd2DDWORD
//  Description     : Convert packed BCD  to binary unsigned long
//  Input           : dest buffer, len of packed bcd
//  Return          : N/A
//  Note            : N/A
//  Globals Changed : N/A
//*****************************************************************************
unsigned long bcdToUnsignedLong(unsigned char *aDest, unsigned int aLen) {
    int i;
    unsigned int tmp = 0;

    for (i = 0; i < aLen; i++) {
        tmp = tmp * 100 + bcd2BYTE(*aDest++);
    }
    return tmp;
}
//====================================================================================================================
//*****************************************************************************
// Function        : WPut
// Description     : Save WORD data to buffer.
// Input           : buffer pointer, WORD value
// Return          : N/A
// Note            : N/A
// Globals Changed : N/A
//*****************************************************************************
void insertUnsignedShortIntoArray(unsigned char *thisArray, unsigned short inputValue) {
    *(thisArray + 0) = (unsigned char)(inputValue >> 8);
    *(thisArray + 1) = (unsigned char)(inputValue & 0xff);
}

//====================================================================================================================
int int_generateRandomNumber(unsigned int inputFloor, unsigned int inputCeil) {
    srand((unsigned int)time(NULL));

    //============================================

    if (inputFloor == inputCeil) {
        if (inputFloor < 0) {
            inputFloor = 0;
        } else if (0 < inputFloor && inputFloor < UINT_MAX) {
            ;
        } else if (inputFloor > UINT_MAX) {
            inputFloor = UINT_MAX;
        }
        if (inputCeil < 0) {
            inputCeil = 0;
        } else if (0 < inputCeil && inputCeil < UINT_MAX) {
            ;
        } else if (inputCeil > UINT_MAX) {
            inputCeil = UINT_MAX;
        }
    }
    return ((rand() % (inputCeil - inputFloor)) + inputFloor);
}
void demo_int_generateRandomNumber() {
    char output[10];
    int outputLength;
    unsigned int floor = 0xAAAAAAAA;  // 1000000;//0//INT_MIN
    unsigned int ceil = 0xFFFFFFFF;   // 9999999;//UINT_MAX//INT_MAX

    // for (unsigned long long i = 0; i < 0xFFFFFFFFFFFFFFFF; i++)	{
    for (unsigned char i = 0; i < UCHAR_MAX; i++) {
        memset(output, 0, sizeof(output));

        char stringOfInteger[8 + 1] = {0};

        int randomNumber = int_generateRandomNumber(floor, ceil);
        if (randomNumber > ceil) {
            fprintf(stdout, "larger than > %d,\t", ceil);
        }
        fprintf(stdout, "randomnumber: %u,\t", randomNumber);
        unsignedInt_convertToHexString((unsigned char *)(stringOfInteger), randomNumber);
        fprintf(stdout, "stringOfInteger: %s\n", stringOfInteger);

        unsignedInt_convertToUnsignedCharArray((unsigned char *)(output), &outputLength, randomNumber);
        ////unsignedCharArray_writeAsHexadecimal(stdout, output, outputLength);
    }
}


//=================================================================================================================================
//=================================================================================================================================
//=================================================================================================================================
//=================================================================================================================================
//=================================================================================================================================
//=================================================================================================================================
//=================================================================================================================================
//=================================================================================================================================
//=================================================================================================================================
//=================================================================================================================================
//=================================================================================================================================
//=================================================================================================================================
