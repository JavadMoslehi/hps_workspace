#ifndef _SECURITY_H
#define _SECURITY_H



#include <mustbeorganized/Debug.h>
#include "DES.h"
#include "TripleDes.h"
#include "c_core/types/bool.h"
#include "../utils/strutils.h"

bool security_getPinBlock(int8_t* thisPin, size_t thisPinTotalLength, int8_t* track2, size_t track2TotalLength, int8_t track2FieldSeparatorCharacter, uint8_t* inputKeyHexString) ;



size_t security_getMac(uint8_t outputMac[], size_t outputMacTotalCapacity, uint8_t inputData[], size_t inputDataLength, uint8_t inputKeyByteArray[], size_t inputKeyByteArrayLength);
void security_getMac_test1();
void security_getMac_test2();



#endif
