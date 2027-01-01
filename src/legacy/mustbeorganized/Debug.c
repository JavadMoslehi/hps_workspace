/*
 * Debug.c
 *
 *  Created on: ۱۴ سپتامبر ۲۰۲۳
 *      Author: J.Moslehi
 */
#include <mustbeorganized/Debug.h>
#include "uint8array.h"
void debug_sendToFileStream(bool debugLevel, int8_t* thisFile,const int8_t* thisFunction, size_t thisLine, int8_t* title, int8_t* description, ...) {
#ifndef REALEASE
    //------------------------------------------------------------------------------------------------------------------------------
    if (debugLevel) {
        //------------------------------------------------------------------------------------------------------------------------------
        int8_t location[200] = {0};
        strcpy((char *)(location), "(");
        //------------------------------------------------------------------------------------------------------------------------------
        int8_t file[80 + 1] = {0};
        // string_has_content(thisFile) ? sprintf(file, "File: %s", thisFile) : NULL;
        // string_has_content(file) ? strcat(location, file) : NULL;
        if (string_has_content((const uint8_t *)(thisFile))) {
            sprintf((char *)(file), "File: %s", thisFile);
        }
        if (string_has_content((const uint8_t *)(file))) {
            strcat((char *)(location), (const char *)(file));
        }
        //------------------------------------------------------------------------------------------------------------------------------
        strcat((char *)(location), ", ");
        //------------------------------------------------------------------------------------------------------------------------------
        int8_t function[80 + 1] = {0};
        // string_has_content(thisFunction) ? sprintf(function, "Function: %s", thisFunction) : NULL;
        // string_has_content(function) ? strcat(location, function) : NULL;
        if (string_has_content((const uint8_t *)(thisFunction))) {
            sprintf((char *)(function), "Function: %s()", thisFunction);
        }
        if (string_has_content((const uint8_t *)(function))) {
            strcat((char *)(location), (const char *)(function));
        }
        //------------------------------------------------------------------------------------------------------------------------------
        strcat((char *)(location), ", ");
        //------------------------------------------------------------------------------------------------------------------------------
        int8_t line[20 + 1] = {0};
        // (thisLine > 0) ? (sprintf(line, "Line: %ld", thisLine)) : NULL;
        // string_has_content(line) ? strcat(location, line) : NULL;
        if (thisLine > 0) {
            (sprintf((char *)(line), "Line: %zu", thisLine));
        }
        if (string_has_content((const uint8_t *)(line))) {
            strcat((char *)(location), (const char *)(line));
        }
        //------------------------------------------------------------------------------------------------------------------------------
        strcat((char *)(location), ")");
        //------------------------------------------------------------------------------------------------------------------------------
        int8_t output[DEBUG_MAXIMUM_BUFFER_LENGTH] = {0};
        {
            va_list args;
            va_start(args, description);
            vsprintf((char *)(output), (const char *)(description), args);
            va_end(args);
        }
        //------------------------------------------------------------------------------------------------------------------------------
        int8_t str[2 * DEBUG_MAXIMUM_BUFFER_LENGTH] = {0};
        {
            //------------------------------------------------------------------------------------------------------------------------------
            string_has_content((const uint8_t *)(location)) ? strcat((char *)(str), (const char *)(location)) : NULL;
            //------------------------------------------------------------------------------------------------------------------------------
            string_has_content((const uint8_t *)(title)) ? strcat((char *)(str), (const char *)(title)) : NULL;
            //------------------------------------------------------------------------------------------------------------------------------
            string_has_content((const uint8_t *)(output)) ? strcat((char *)(str), (const char *)(output)) : NULL;
            //------------------------------------------------------------------------------------------------------------------------------
            strcat((char *)(str), "\n");
            //------------------------------------------------------------------------------------------------------------------------------
            if(string_has_content((const uint8_t *)(str))){
                fprintf(stdout, "%s", (const char *)(str));
			}
            //------------------------------------------------------------------------------------------------------------------------------
        }
        //------------------------------------------------------------------------------------------------------------------------------
    }
    //------------------------------------------------------------------------------------------------------------------------------
#endif
}
int8_t* const debug_prepareUint8ArrayAsHexString(int8_t* const outputString, size_t outputStringTotalCapacity, const int8_t inputArray[], const size_t inputArrayLength) {
#ifndef REALEASE
    if (!outputString || outputStringTotalCapacity <= 0 || !inputArray || inputArrayLength <= 0) {
        return outputString ? outputString : NULL;
    }
    size_t i;
    int8_t temporary[10] = {0};
    for (i = 0; i < inputArrayLength; i++) {
        if (string_length((const uint8_t *)(outputString)) > (outputStringTotalCapacity - 1)) {
            break;
        }
        sprintf((char *)(temporary), "%02hhX ", (int8_t)(*(inputArray+i)));
        strcat((char *)(outputString), (const char *)(temporary));
        // outputStringTotalCapacity--;
        outputStringTotalCapacity -= strlen((const char *)(temporary));
    }
    *(outputString + outputStringTotalCapacity) = '\0';
#endif
    return outputString;
}
void debug_uint8Array_sendToFileStream(bool debugLevel, int8_t* thisFile,const int8_t* thisFunction, size_t thisLine, int8_t* title, int8_t thisArray[], size_t thisArrayLength, int8_t* description, ...) {
#ifndef REALEASE
    //==================================================================================================
    int8_t str[2 * 2 * DEBUG_MAXIMUM_BUFFER_LENGTH] = {0};
    strcpy((char *)(str), "");
    //==================================================================================================
    int8_t hexString[2 * DEBUG_MAXIMUM_BUFFER_LENGTH] = {0};
    debug_prepareUint8ArrayAsHexString(hexString, ARRAY_LENGTH(hexString), thisArray, thisArrayLength);
    string_has_content((const uint8_t *)(hexString)) ? strcat((char *)(str), (const char *)(hexString)) : NULL;
    //==================================================================================================
    if (string_length((const uint8_t *)(description))) {
    	int8_t output[DEBUG_MAXIMUM_BUFFER_LENGTH] = {0};
    	//--------------------------------------------------------
    	va_list args;
        va_start(args, description);
        vsprintf((char *)(output), (const char *)(description), args);
        va_end(args);
        //--------------------------------------------------------
        string_has_content((const uint8_t *)(output)) ? strcat((char *)(str), (const char *)(output)) : NULL;
    }
	    //==================================================================================================
	debug_sendToFileStream(debugLevel, thisFile, thisFunction, thisLine, title, (int8_t *)("%s"), str);
#endif
}



void writeLog(const uint8_t* buffer, const size_t bufferLength) {
//	if (ARRAY_IS_NOT_VALID(buffer, bufferLength)) {
//		return;
//	}
	fprintf(stdout, "%s", buffer);
}

void trace(const uint8_t* string, ...) {
#ifdef DEBUG_ALL
//	//if (isDebugEnable == 1) {
		uint8_t buffer[DEBUG_MAXIMUM_BUFFER_LENGTH] = { 0 };
		va_list args;
		va_start(args, string);
		int32_t bufferLength = vsprintf((char *)(buffer), (const char *)(string), args);
		va_end(args);
		if (bufferLength < 0) {
			return;
		}
		writeLog(buffer, bufferLength);

//	//}
#endif
}



