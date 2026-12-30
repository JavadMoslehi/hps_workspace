#ifndef _RESPONSEAPDU_H
#define _RESPONSEAPDU_H

#include <mustbeorganized/Debug.h>
#include <stdbool.h>
#include <stdint.h>

#define RESPONSE_APDU_MAXIMUM_OUTPUT_BUFFER_LENGTH 512


typedef struct {
    uint16_t LenOut;
    uint8_t DataOut[RESPONSE_APDU_MAXIMUM_OUTPUT_BUFFER_LENGTH];//outputData
    uint8_t SWA;
    uint8_t SWB;
} ResponseApdu;

ResponseApdu* responseApdu_reset(ResponseApdu* thisResponseApdu);
ResponseApdu* responseApdu_new();
void responseApdu_delete(ResponseApdu* thisResponseApdu);
uint8_t responseApdu_getSw1(ResponseApdu* thisResponseApdu);
uint8_t responseApdu_getSw2(ResponseApdu* thisResponseApdu);
uint16_t responseApdu_getOutputLength(ResponseApdu* thisResponseApdu);
void responseApdu_getOutput(ResponseApdu* thisResponseApdu, uint8_t outputData[], uint16_t* outputDataLength);
void responseApdu_parse(ResponseApdu* thisResponseApdu, uint16_t* outputDataLength, uint8_t outputData[], uint8_t* outputSw1, uint8_t* outputSw2);
bool responseApdu_isOk(ResponseApdu* thisResponseApdu);
uint8_t* responseApdu_getDescriptionOfSw1Sw2(ResponseApdu* thisResponseApdu, uint8_t* outputString);
ResponseApdu* responseApdu_convertUint8ArrayToReponseApdu(ResponseApdu* thisResponseApdu, uint8_t inputResponseApduByteArray[], size_t inputResponseApduByteArrayLength) ;
void responseApdu_debug(bool debugLevel, uint8_t* thisFile, const uint8_t* thisFunction, size_t thisLine, uint8_t* title, const ResponseApdu* const thisResponseApdu) ;


#endif
