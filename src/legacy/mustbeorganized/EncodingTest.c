#include <mustbeorganized/EncodingTest.h>
#include <mustbeorganized/libIntArray.h>
#include "mustbeorganized/libIntArray.h"
#include "uint8array.h"
void encoding_utf8ToIranSystem_demo() {
    {
        {
            {
                uint8_t utf8EncodingString[] = "\xd8\xaf\xd9\x85\xd8\xa7\xd9\x88\xd9\x86\xd8\xaf";  // damavand
                fprintf(stdout, "utf8EncodingString: %s\n", utf8EncodingString);
                uint8_t iranSystemEncodingString[6 + 1] = {0};
                encoding_utf8ToIranSystem(iranSystemEncodingString, ARRAY_LENGTH(iranSystemEncodingString), utf8EncodingString);
                fprintf(stdout, "string_length(iranSystemEncodingString)): %zu\n", string_length(iranSystemEncodingString));
//                uint8Array_writeAsHexadecimal(stdout, "iranSystemEncodingString byte array: ", iranSystemEncodingString, string_length(iranSystemEncodingString));
                fprintf(stdout, "iranSystemEncodingString code page: %s\n", iranSystemEncodingString);
            }
            fprintf(stdout, "================================================\n");
            {
                uint8_t utf8EncodingString[] = "دماوند";  // damavand
                fprintf(stdout, "utf8EncodingString: %s\n", utf8EncodingString);
                uint8_t iranSystemEncodingString[6 + 1] = {0};
                encoding_utf8ToIranSystem(iranSystemEncodingString, ARRAY_LENGTH(iranSystemEncodingString), utf8EncodingString);
                fprintf(stdout, "string_length(iranSystemEncodingString)): %zu\n", string_length(iranSystemEncodingString));
//                uint8Array_writeAsHexadecimal(stdout, "iranSystemEncodingString byte array: ", iranSystemEncodingString, string_length(iranSystemEncodingString));
                fprintf(stdout, "iranSystemEncodingString code page: %s\n", iranSystemEncodingString);
            }
            fprintf(stdout, "================================================\n");
            {
                uint8_t utf8EncodingHexString[] = "d8afd985d8a7d988d986d8af";  // damavand
                fprintf(stdout, "utf8EncodingHexString: %s\n", utf8EncodingHexString);
                uint8_t utf8EncodingByteArray[100] = {0};
                size_t utf8EncodingByteArrayLength = string_convert_hexstring_to_uint8array(utf8EncodingByteArray, ARRAY_LENGTH(utf8EncodingByteArray), utf8EncodingHexString);
                uint8_t iranSystemEncodingString[6 + 1] = {0};
                encoding_utf8ToIranSystem(iranSystemEncodingString, ARRAY_LENGTH(iranSystemEncodingString), utf8EncodingByteArray);
                fprintf(stdout, "string_length(iranSystemEncodingString)): %zu\n", string_length(iranSystemEncodingString));
//                uint8Array_writeAsHexadecimal(stdout, "iranSystemEncodingString byte array: ", iranSystemEncodingString, string_length(iranSystemEncodingString));
                fprintf(stdout, "iranSystemEncodingString code page: %s\n", iranSystemEncodingString);
            }
            fprintf(stdout, "================================================\n");
            fprintf(stdout, "================================================\n");
            fprintf(stdout, "================================================\n");
            {
                uint8_t utf8EncodingString[] = "\xd8\xaf\xd9\x85\xd8\xa7\xd9\x88\xd9\x86\xd8\xaf";  // damavand
                fprintf(stdout, "utf8EncodingString: %s\n", utf8EncodingString);
                uint8_t iranSystemEncodingString[5 + 1] = {0};
                encoding_utf8ToIranSystem(iranSystemEncodingString, ARRAY_LENGTH(iranSystemEncodingString), utf8EncodingString);
                fprintf(stdout, "string_length(iranSystemEncodingString)): %zu\n", string_length(iranSystemEncodingString));
//                uint8Array_writeAsHexadecimal(stdout, "iranSystemEncodingString byte array: ", iranSystemEncodingString, string_length(iranSystemEncodingString));
                fprintf(stdout, "iranSystemEncodingString code page: %s\n", iranSystemEncodingString);
            }
            fprintf(stdout, "================================================\n");
            {
                uint8_t utf8EncodingString[] = "دماوند";  // damavand
                fprintf(stdout, "utf8EncodingString: %s\n", utf8EncodingString);
                uint8_t iranSystemEncodingString[5 + 1] = {0};
                encoding_utf8ToIranSystem(iranSystemEncodingString, ARRAY_LENGTH(iranSystemEncodingString), utf8EncodingString);
                fprintf(stdout, "string_length(iranSystemEncodingString)): %zu\n", string_length(iranSystemEncodingString));
//                uint8Array_writeAsHexadecimal(stdout, "iranSystemEncodingString byte array: ", iranSystemEncodingString, string_length(iranSystemEncodingString));
                fprintf(stdout, "iranSystemEncodingString code page: %s\n", iranSystemEncodingString);
            }
            fprintf(stdout, "================================================\n");
            {
                uint8_t utf8EncodingHexString[] = "d8afd985d8a7d988d986d8af";  // damavand
                fprintf(stdout, "utf8EncodingHexString: %s\n", utf8EncodingHexString);
                uint8_t utf8EncodingByteArray[100] = {0};
                size_t utf8EncodingByteArrayLength = string_convert_hexstring_to_uint8array(utf8EncodingByteArray, ARRAY_LENGTH(utf8EncodingByteArray), utf8EncodingHexString);
                uint8_t iranSystemEncodingString[5 + 1] = {0};
                encoding_utf8ToIranSystem(iranSystemEncodingString, ARRAY_LENGTH(iranSystemEncodingString), utf8EncodingByteArray);
                fprintf(stdout, "string_length(iranSystemEncodingString)): %zu\n", string_length(iranSystemEncodingString));
//                uint8Array_writeAsHexadecimal(stdout, "iranSystemEncodingString byte array: ", iranSystemEncodingString, string_length(iranSystemEncodingString));
                fprintf(stdout, "iranSystemEncodingString code page: %s\n", iranSystemEncodingString);
            }
        }
    }
    
}
void encoding_iranSystemToUtf8_demo() {

    {
        {
            uint8_t* iranSystemEncodingString = (uint8_t *)("\xA2\xF5\x91\xF8\xF7\xA2");
            fprintf(stdout, "iranSystemEncodingString: %s\n", iranSystemEncodingString);
            uint8_t utf8EncodingString[100] = {0};
            encoding_iranSystemToUtf8(utf8EncodingString,ARRAY_LENGTH(utf8EncodingString), iranSystemEncodingString);
            fprintf(stdout, "utf8EncodingString: %s\n", utf8EncodingString);
            fprintf(stdout, "string_length(utf8EncodingString): %zu\n", string_length(utf8EncodingString));
//            uint8Array_writeAsHexadecimal(stdout, "utf8EncodingString byte array: ", utf8EncodingString, string_length(utf8EncodingString));
        }
        fprintf(stdout, "================================================\n");
        {
            // encoding_iranSystemHexStringTo
            uint8_t* iranSystemEncodingHexString = (uint8_t *)("A2F591F8F7A2");
            fprintf(stdout, "iranSystemEncodingHexString: %s\n", iranSystemEncodingHexString);
            uint8_t iranSystemEncodingByteArray[200] = {0};
            string_convert_hexstring_to_uint8array(iranSystemEncodingByteArray, ARRAY_LENGTH(iranSystemEncodingByteArray), iranSystemEncodingHexString);
            uint8_t utf8EncodingString[100] = {0};
            encoding_iranSystemToUtf8(utf8EncodingString,ARRAY_LENGTH(utf8EncodingString), iranSystemEncodingByteArray);
            fprintf(stdout, "utf8EncodingString: %s\n", utf8EncodingString);
            fprintf(stdout, "string_length(utf8EncodingString): %zu\n", string_length(utf8EncodingString));
//            uint8Array_writeAsHexadecimal(stdout, "utf8EncodingString byte array: ", utf8EncodingString, string_length(utf8EncodingString));
        }
    }
    {
        {
            uint8_t* iranSystemEncodingString = (uint8_t *)("\x90\xF3\xEE\x97\xA4\xF8\xF7\xFE\xED\xFF\xEE\x91\xA4\x96");
            fprintf(stdout, "iranSystemEncodingString: %s\n", iranSystemEncodingString);
            uint8_t utf8EncodingString[100] = {0};
            encoding_iranSystemToUtf8(utf8EncodingString,ARRAY_LENGTH(utf8EncodingString), iranSystemEncodingString);
            fprintf(stdout, "utf8EncodingString: %s\n", utf8EncodingString);
            fprintf(stdout, "string_length(utf8EncodingString): %zu\n", string_length(utf8EncodingString));
//            uint8Array_writeAsHexadecimal(stdout, "utf8EncodingString byte array: ", utf8EncodingString, string_length(utf8EncodingString));
        }
        fprintf(stdout, "================================================\n");
        {
            uint8_t* iranSystemEncodingHexString = (uint8_t *)("90F3EE97A4F8F7FEEDFFEE91A496");
            fprintf(stdout, "iranSystemEncodingHexString: %s\n", iranSystemEncodingHexString);
            uint8_t iranSystemEncodingByteArray[200] = {0};
            string_convert_hexstring_to_uint8array(iranSystemEncodingByteArray, ARRAY_LENGTH(iranSystemEncodingByteArray), iranSystemEncodingHexString);
            uint8_t utf8EncodingString[100] = {0};
            encoding_iranSystemToUtf8(utf8EncodingString,ARRAY_LENGTH(utf8EncodingString), iranSystemEncodingByteArray);
            fprintf(stdout, "utf8EncodingString: %s\n", utf8EncodingString);
            fprintf(stdout, "string_length(utf8EncodingString): %zu\n", string_length(utf8EncodingString));
//            uint8Array_writeAsHexadecimal(stdout, "utf8EncodingString byte array: ", utf8EncodingString, string_length(utf8EncodingString));
        }
        fprintf(stdout, "================================================\n");
        {
            uint8_t* iranSystemEncodingString = (uint8_t *)("\x96\xF3\xF5\x20\xED\xF7\x91\x93");
            fprintf(stdout, "iranSystemEncodingString: %s\n", iranSystemEncodingString);
            uint8_t utf8EncodingString[100] = {0};
            encoding_iranSystemToUtf8(utf8EncodingString,ARRAY_LENGTH(utf8EncodingString), iranSystemEncodingString);
            fprintf(stdout, "utf8EncodingString: %s\n", utf8EncodingString);
            fprintf(stdout, "string_length(utf8EncodingString): %zu\n", string_length(utf8EncodingString));
//            uint8Array_writeAsHexadecimal(stdout, "utf8EncodingString byte array: ", utf8EncodingString, string_length(utf8EncodingString));
        }
        fprintf(stdout, "================================================\n");
        {
            uint8_t* iranSystemEncodingString = (uint8_t *)("\x9A\xA4\xEE\x20\x90\xA2\xFA\xAA\x20\xF6\x90\xA2\xFE\xF5");
            fprintf(stdout, "iranSystemEncodingString: %s\n", iranSystemEncodingString);
            fprintf(stdout, "string_length(iranSystemEncodingString): %zu\n", string_length(iranSystemEncodingString));
//            uint8Array_writeAsHexadecimal(stdout, "iranSystemEncodingString byte array: ", iranSystemEncodingString, string_length(iranSystemEncodingString));
            uint8_t utf8EncodingString[100] = {0};
            encoding_iranSystemToUtf8(utf8EncodingString,ARRAY_LENGTH(utf8EncodingString), iranSystemEncodingString);
            fprintf(stdout, "utf8EncodingString: %s\n", utf8EncodingString);
            fprintf(stdout, "string_length(utf8EncodingString): %zu\n", string_length(utf8EncodingString));
//            uint8Array_writeAsHexadecimal(stdout, "utf8EncodingString byte array: ", utf8EncodingString, string_length(utf8EncodingString));
        }
    }
    {
        uint8_t* iranSystemEncodingString = (uint8_t *)("\x9A\xA4\xEE\x20\x90\xA2\xFA\xAA\x20\xF6\x90\xA2\xFE\xF5");
        fprintf(stdout, "iranSystemEncodingString: %s\n", iranSystemEncodingString);
        fprintf(stdout, "string_length(iranSystemEncodingString): %zu\n", string_length(iranSystemEncodingString));
//        uint8Array_writeAsHexadecimal(stdout, "iranSystemEncodingString byte array: ", iranSystemEncodingString, string_length(iranSystemEncodingString));
        uint8_t utf8EncodingString[26 + 1] = {0};
        encoding_iranSystemToUtf8(utf8EncodingString,ARRAY_LENGTH(utf8EncodingString), iranSystemEncodingString);
        fprintf(stdout, "utf8EncodingString: %s\n", utf8EncodingString);
        fprintf(stdout, "string_length(utf8EncodingString): %zu\n", string_length(utf8EncodingString));
//        uint8Array_writeAsHexadecimal(stdout, "utf8EncodingString byte array: ", utf8EncodingString, string_length(utf8EncodingString));
    }
    fprintf(stdout, "================================================\n");
    {
        uint8_t* iranSystemEncodingString = (uint8_t *)("\x9A\xA4\xEE\x20\x90\xA2\xFA\xAA\x20\xF6\x90\xA2\xFE\xF5");
        fprintf(stdout, "iranSystemEncodingString: %s\n", iranSystemEncodingString);
        fprintf(stdout, "string_length(iranSystemEncodingString): %zu\n", string_length(iranSystemEncodingString));
//        uint8Array_writeAsHexadecimal(stdout, "iranSystemEncodingString byte array: ", iranSystemEncodingString, string_length(iranSystemEncodingString));
        uint8_t utf8EncodingString[23 + 1] = {0};
        encoding_iranSystemToUtf8(utf8EncodingString, ARRAY_LENGTH(utf8EncodingString), iranSystemEncodingString);
        fprintf(stdout, "utf8EncodingString: %s\n", utf8EncodingString);
        fprintf(stdout, "string_length(utf8EncodingString): %zu\n", string_length(utf8EncodingString));
//        uint8Array_writeAsHexadecimal(stdout, "utf8EncodingString byte array: ", utf8EncodingString, string_length(utf8EncodingString));
    }

}




