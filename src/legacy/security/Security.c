#include "Security.h"

static const uint8_t* const security_getPinBlockKey() {
    static uint8_t pinBlockKey[16 + 1];
    if (string_is_empty(pinBlockKey)) {
        memset(pinBlockKey, 0, sizeof(pinBlockKey));
        strncpy((char *)(pinBlockKey), "02107A04C8468083", string_length((const uint8_t *)("02107A04C8468083")));
    }
    return pinBlockKey;
}
static const uint8_t* const security_getMacKey() {
    static uint8_t macKey[32 + 1];
    if (string_is_empty(macKey)) {
        memset(macKey, 0, sizeof(macKey));
        strncpy((char *)(macKey), "DB4DA9AC3DBDA94808D869C803DB59C2", string_length((const uint8_t *)("DB4DA9AC3DBDA94808D869C803DB59C2")));
    }
    return macKey;
}

static char intToHex(int num) {
    char sz[2] = {0};
    sprintf(sz, "%1.1X", num);
    return sz[0];
}

static int hexToInt(char c) {
    if (c >= 'A' && c <= 'F') {
        return (c + 10) - 'A';
    } else if (c >= 'a' && c <= 'f') {
        return (c + 10) - 'a';
    } else {
        return c - '0';
    }
}
bool security_getPinBlock(int8_t* thisPin, size_t thisPinTotalLength, int8_t* track2, size_t track2TotalLength, int8_t track2FieldSeparatorCharacter, uint8_t* inputKeyHexString) {
    if (string_is_empty((const uint8_t *)(thisPin))) return false;
    if (string_length((const uint8_t *)(thisPin)) <= 0 || string_length((const uint8_t *)(thisPin)) > 16) return false;
    if ((int64_t)thisPinTotalLength != (16 + 1)) return false;
    if (string_is_empty((const uint8_t *)(track2))) return false;
    if (string_length((const uint8_t *)(track2)) <= 0 || string_length((const uint8_t *)(track2)) > 40) return false;
    if ((int64_t)track2TotalLength > (40 + 1)) return false;
    if (track2FieldSeparatorCharacter != 'D' && track2FieldSeparatorCharacter != '=') return false;

    int8_t stringOf_F_Characters[16 + 1] = {0};
    memset(stringOf_F_Characters, 'F', 16);
    stringOf_F_Characters[16 - (strlen((const char *)(thisPin)) + 2)] = '\0';

    int8_t temporaryEncryptedPin1[16 + 1] = {0};
    sprintf((char *)(temporaryEncryptedPin1), "%2.2zd%s%s", strlen((const char *)(thisPin)), thisPin, stringOf_F_Characters);

    strcpy((char *)(thisPin), (const char *)(temporaryEncryptedPin1));

    int8_t cardNumber[19 + 1] = {0};
    strncpy((char *)(cardNumber),
            (const char *)(track2),
            (track2FieldSeparatorCharacter == 'D')
                ? (strchr((const char *)(track2), 'D') - (char*)track2)
                : (strchr((const char *)(track2), '=') - (char*)track2));

    int8_t panToXor[16 + 1] = {0};
    strcpy((char *)(panToXor), "0000");
    strncat((char *)(panToXor), (const char *)(cardNumber + strlen((const char *)(cardNumber)) - 13), 12);

    uint8_t bPan;
    uint8_t bPin;
    int i;
    for (i = 0; i < 16; i += 2) {
        bPin = (hexToInt(thisPin[i]) << 4) | (hexToInt(thisPin[i + 1]) & 0x0F);
        bPan = (hexToInt(panToXor[i]) << 4) | (hexToInt(panToXor[i + 1]) & 0x0F);
        bPin ^= bPan;
        thisPin[i + 0] = intToHex(bPin >> 4);
        thisPin[i + 1] = intToHex(bPin & 0x0F);
    }
    //====================================================================================
    uint8_t keyHexString[(2 * 16) + 1] = {0};
    memset(keyHexString, 0, sizeof(keyHexString));
    memset(keyHexString, '0', sizeof(keyHexString) - 1);
    size_t inputKeyHexStringLength = string_length(inputKeyHexString);
    if (inputKeyHexStringLength > 0) {
        strncpy((char *)(keyHexString), (const char *)(inputKeyHexString), inputKeyHexStringLength);
    }
    //====================================================================================
    uint8_t key1HexString[16 + 1] = {0};
    uint8_t key2HexString[16 + 1] = {0};
    strncpy((char *)(key1HexString), (const char *)(keyHexString + 0), 16);
    strncpy((char *)(key2HexString), (const char *)(keyHexString + 16), 16);
    des_Encrypte((unsigned char*)thisPin, (unsigned char*)key1HexString);
    des_Decrypte((unsigned char*)thisPin, (unsigned char*)key2HexString);
    des_Encrypte((unsigned char*)thisPin, (unsigned char*)key1HexString);
    return true;
}
// AI
char* calculate_pin_block(const char* pin, const char* account_number) {
    int pin_length = strlen(pin);
    char pin_block[17];
    sprintf(pin_block, "06%02d%sFFFFFFFF", pin_length, pin);

    char account_number_padded[17];
    if (strlen(account_number) == 16) {
        sprintf(account_number_padded, "%-16.16s", account_number);
    } else if (strlen(account_number) == 19) {
        sprintf(account_number_padded, "%-16.16s", &account_number[3]);
    } else {
        // Handle invalid PAN length
        return NULL;
    }

    int i;
    for (i = 0; i < 16; i++) {
        pin_block[i] ^= account_number_padded[i];
    }

    static char result[17];
    sprintf(result, "%016llX", (unsigned long long)(*((unsigned long long*)pin_block)));

    return result;
}

// bool security_pinBlock_calculate(uint8_t* outputPinBlock, size_t outputPinBlockTotalCapacity, uint8_t* thisPinAsciiString, uint8_t* cardNumber, uint8_t filterCharacter, uint8_t* keyHexString) {
//     if (!outputPinBlock) {
//         debug_sendToFileStream(DEBUG_LEVEL_ON_SECURITY_VALUE, __FILE__, __FUNCTION__, __LINE__, NULL, NULL);
//         return false;
//     }
//     if ((int64_t)outputPinBlockTotalCapacity < ((2 * 8) + 1)) {
//         debug_sendToFileStream(DEBUG_LEVEL_ON_SECURITY_VALUE, __FILE__, __FUNCTION__, __LINE__, NULL, NULL);
//         return false;
//     }
//     if (string_is_empty(thisPinAsciiString) || string_length(thisPinAsciiString) != 4) {
//         debug_sendToFileStream(DEBUG_LEVEL_ON_SECURITY_VALUE, __FILE__, __FUNCTION__, __LINE__, NULL, NULL);
//         return false;
//     }
//     // if ((int64_t)thisPinTotalLength != (16 + 1)) {
//     //     debug_sendToFileStream(DEBUG_LEVEL_ON_SECURITY_VALUE, __FILE__, __FUNCTION__, __LINE__, NULL, NULL);
//     //     return false;
//     // }
//     uint8_t temp[16] = {0};
//     strncpy(temp, thisPin, strlen(thisPin));
//     if (string_is_empty(track2)) {
//         debug_sendToFileStream(DEBUG_LEVEL_ON_SECURITY_VALUE, __FILE__, __FUNCTION__, __LINE__, NULL, NULL);
//         return false;
//     }
//     if (string_length(track2) <= 0 || string_length(track2) > 40) {
//         debug_sendToFileStream(DEBUG_LEVEL_ON_SECURITY_VALUE, __FILE__, __FUNCTION__, __LINE__, NULL, NULL);
//         return false;
//     }
//     // if ((int64_t)track2TotalLength > (40 + 1)) {
//     //     debug_sendToFileStream(DEBUG_LEVEL_ON_SECURITY_VALUE, __FILE__, __FUNCTION__, __LINE__, NULL, NULL);
//     //     return false;
//     // }
//     if (filterCharacter != (uint8_t)'0' && filterCharacter != (uint8_t)'F') {
//         debug_sendToFileStream(DEBUG_LEVEL_ON_SECURITY_VALUE, __FILE__, __FUNCTION__, __LINE__, NULL, NULL);
//         return false;
//     }
//     if (track2FieldSeparatorCharacter != 'D' && track2FieldSeparatorCharacter != '=') {
//         debug_sendToFileStream(DEBUG_LEVEL_ON_SECURITY_VALUE, __FILE__, __FUNCTION__, __LINE__, NULL, NULL);
//         return false;
//     }
//     //-------------------------------------------------------------------------------------------------------------------------
//     int8_t stringOf_F_Characters[16 + 1] = {0};
//     // memset(stringOf_F_Characters, 'F', 16);
//     memset(stringOf_F_Characters, filterCharacter, 16);
//     //-------------------------------------------------------------------------------------------------------------------------
//     // stringOf_F_Characters[16 - (strlen(thisPin) + 2)] = '\0';
//     stringOf_F_Characters[16 - (strlen(temp) + 2)] = '\0';
//     //-------------------------------------------------------------------------------------------------------------------------
//     int8_t temporaryEncryptedPin1[16 + 1] = {0};
//     // sprintf(temporaryEncryptedPin1, "%2.2d%s%s", strlen(thisPin), thisPin, stringOf_F_Characters);
//     sprintf(temporaryEncryptedPin1, "%2.2d%s%s", strlen(thisPin), temp, stringOf_F_Characters);
//     // strcpy(thisPin, temporaryEncryptedPin1);
//     strcpy(temp, temporaryEncryptedPin1);
//     int8_t cardNumber[19 + 1] = {0};
//     // strncpy(cardNumber, track2, strchr(track2, '=') - track2);
//     strncpy(cardNumber, track2,
//             (track2FieldSeparatorCharacter == 'D')
//                 ? strchr(track2, 'D') - (char*)track2
//                 : strchr(track2, '=') - (char*)track2);
//     int8_t panToXor[16 + 1] = {0};
//     strcpy(panToXor, "0000");
//     strncat(panToXor, cardNumber + strlen(cardNumber) - 13, 12);
//     uint8_t bPan;
//     uint8_t bPin;
//     int i;
//     for (i = 0; i < 16; i += 2) {
//         // bPin = (hexToInt(thisPin[i]) << 4) | (hexToInt(thisPin[i + 1]) & 0x0F);
//         bPin = (hexToInt(temp[i]) << 4) | (hexToInt(temp[i + 1]) & 0x0F);
//         bPan = (hexToInt(panToXor[i]) << 4) | (hexToInt(panToXor[i + 1]) & 0x0F);
//         bPin ^= bPan;
//         // thisPin[i + 0] = intToHex(bPin >> 4);
//         // thisPin[i + 1] = intToHex(bPin & 0x0F);
//         temp[i + 0] = intToHex(bPin >> 4);
//         temp[i + 1] = intToHex(bPin & 0x0F);
//     }
//     // //des_Encrypte(thisPin, keyHexString);
//     // des_Encrypte(temp, keyHexString);
//     // tripleDes_encrypteHexString(thisPin, thisPinTotalLength,thisPin,keyHexString);
//     debug_sendToFileStream(DEBUG_LEVEL_ON_SECURITY_VALUE, __FILE__, __FUNCTION__, __LINE__, NULL, "temp: %s", temp);
//     // return tripleDes_encrypteHexString(outputPinBlock, outputPinBlockTotalCapacity, temp, keyHexString);
//     des_Encrypte(temp, keyHexString);
//     des_Decrypte(temp, keyHexString);
//     des_Encrypte(temp, keyHexString);
//     strncpy(outputPinBlock, temp, STRING_GET_TOTAL_CAPACITY_CAN_BE_WRITTEN(outputPinBlockTotalCapacity, temp));
//     return true;
// }

//===================================================================================================================================================================
static int security_Asc2Hex(char* Dest, char* Src, int SrcLen) {
    int i = 0;
    int temp = 0;
    char szTemp[10] = {0};

    for (i = 0; i < SrcLen / 2; i++) {
        memset(szTemp, 0, sizeof(szTemp));
        memcpy(szTemp, Src + i * 2, 2);
        /*sscanf(Src + i * 2,"%02X", &temp);*/
        sscanf(szTemp, "%02X", &temp);
        Dest[i] = temp;
    }
    return true;
}
static int security_Hex2Asc(char* Dest, char* Src, int SrcLen) {
    int i = 0;
    for (i = 0; i < SrcLen; i++) {
        sprintf(Dest + i * 2, "%02X", (unsigned char)Src[i]);
    }
    Dest[i * 2] = 0;
    return true;
}
size_t security_getMac(uint8_t outputMac[], size_t outputMacTotalCapacity, uint8_t inputData[], size_t inputDataLength, uint8_t inputKeyByteArray[], size_t inputKeyByteArrayLength) {
    if (!outputMac || outputMacTotalCapacity < 8 || !inputData || inputDataLength <= 0 || !inputKeyByteArray || inputKeyByteArrayLength < 16) {
        return 0;
    }
    int i = 0;
    int j = 0;
    char _DataBlock[8] = {0};
    char _Result[8] = {0};

    char _LeftMacKey[8] = {0};
    char _RightMacKey[8] = {0};

    int _Remain = inputDataLength % 8;
    int _LoopCount = inputDataLength / 8;

    memcpy(_LeftMacKey, inputKeyByteArray + 0, 8);
    memcpy(_RightMacKey, inputKeyByteArray + 8, 8);

    if (_Remain == 0) {
        _LoopCount--;
        _Remain = 8;
    }

    memcpy(_Result, inputData, 8);

    {
        char result[16 + 1] = {0};
        char leftKey[16 + 1] = {0};
        security_Hex2Asc(result, _Result, sizeof(_Result));
        security_Hex2Asc(leftKey, _LeftMacKey, sizeof(_LeftMacKey));
        des_Encrypte((unsigned char *)(result), (unsigned char *)(leftKey));
        memset(_Result, 0, sizeof(_Result));
        security_Asc2Hex(_Result, result, strlen(result));
    }

    for (i = 1; i < _LoopCount; i++) {
        memset(_DataBlock, 0, sizeof(_DataBlock));
        memcpy(_DataBlock, inputData + i * 8, 8);

        for (j = 0; j < 8; j++) {
            _DataBlock[j] ^= _Result[j];
        }

        memset(_Result, 0, sizeof(_Result));
        memcpy(_Result, _DataBlock, 8);

        {
            char result[16 + 1] = {0};
            char leftKey[16 + 1] = {0};
            security_Hex2Asc(result, _Result, sizeof(_Result));
            security_Hex2Asc(leftKey, _LeftMacKey, sizeof(_LeftMacKey));
            des_Encrypte((unsigned char *)(result), (unsigned char *)(leftKey));
            memset(_Result, 0, sizeof(_Result));
            security_Asc2Hex(_Result, result, strlen(result));
        }
    }

    memset(_DataBlock, 0, sizeof(_DataBlock));
    memcpy(_DataBlock, inputData + inputDataLength - _Remain, _Remain);

    for (j = 0; j < 8; j++) {
        _DataBlock[j] ^= _Result[j];
    }

    memset(_Result, 0, sizeof(_Result));
    memcpy(_Result, _DataBlock, 8);

    {
        char result[16 + 1] = {0};
        char leftKey[16 + 1] = {0};
        security_Hex2Asc(result, _Result, sizeof(_Result));
        security_Hex2Asc(leftKey, _LeftMacKey, sizeof(_LeftMacKey));
        des_Encrypte((unsigned char *)(result), (unsigned char *)(leftKey));
        // memset(_Result, 0, sizeof(_Result));
        security_Asc2Hex(_Result, result, strlen(result));
    }
    {
        char result[16 + 1] = {0};
        char rightKey[16 + 1] = {0};
        security_Hex2Asc(result, _Result, sizeof(_Result));
        security_Hex2Asc(rightKey, _RightMacKey, sizeof(_RightMacKey));
        des_Decrypte((unsigned char *)(result), (unsigned char *)(rightKey));
        // memset(_Result, 0, sizeof(_Result));
        security_Asc2Hex(_Result, result, strlen(result));
    }
    {
        char result[16 + 1] = {0};
        char leftKey[16 + 1] = {0};
        security_Hex2Asc(result, _Result, sizeof(_Result));
        security_Hex2Asc(leftKey, _LeftMacKey, sizeof(_LeftMacKey));
        des_Encrypte((unsigned char *)(result), (unsigned char *)(leftKey));
        // memset(_Result, 0, sizeof(_Result));
        security_Asc2Hex(_Result, result, strlen(result));
    }
    size_t outputMacRealLength = 8;
    memset(outputMac, 0, outputMacTotalCapacity);
    memcpy(outputMac, _Result, outputMacRealLength);
    return outputMacRealLength;
}
void security_getMac_test1() {
    uint8_t* rawDataHexString = (uint8_t *)("01006038008020C01009165894631565189974310000000004120653071424375894631565189974D04075061537738600030032303030303030313230303031373337393030303030312FF07FB23DF60431001350323630333030303030303636");
    uint8_t rawDataByteArray[500] = {0};
    size_t rawDataByteArrayLength = 0;
    rawDataByteArrayLength = string_convert_hexstring_to_uint8array(rawDataByteArray, ARRAY_LENGTH(rawDataByteArray), rawDataHexString);
    debug_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("rawDataHexString: %s, rawDataByteArrayLength: %llu"), rawDataHexString, rawDataByteArrayLength);
    debug_uint8Array_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("rawDataHexString: "), (int8_t *)(rawDataByteArray), rawDataByteArrayLength, NULL);

    uint8_t* keyHexString = (uint8_t *)("1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C1C");
    uint8_t keyByteArray[16] = {0};
    size_t keyByteArrayLength = string_convert_hexstring_to_uint8array(keyByteArray, ARRAY_LENGTH(keyByteArray), keyHexString);
    debug_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("keyHexString: %s, keyByteArrayLength: %llu"), keyHexString, keyByteArrayLength);
    debug_uint8Array_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("keyByteArray: "), (int8_t *)(keyByteArray), keyByteArrayLength, NULL);
    uint8_t mac[8] = {0};
    size_t macLength = security_getMac(mac, ARRAY_LENGTH(mac), rawDataByteArray, rawDataByteArrayLength, keyByteArray, keyByteArrayLength);
    debug_uint8Array_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("mac: "), (int8_t *)(mac), macLength, NULL);
}
//
void security_getMac_test2() {
    uint8_t* rawDataHexString = (uint8_t *)("01006038008020C01009165894631565189974310000000004120653071424375894631565189974D04075061537738600030032303030303030313230303031373337393030303030312FF07FB23DF60431001350323630333030303030303636");
    uint8_t rawDataByteArray[500] = {0};
    size_t rawDataByteArrayLength = 0;
    rawDataByteArrayLength = string_convert_hexstring_to_uint8array(rawDataByteArray, ARRAY_LENGTH(rawDataByteArray), rawDataHexString);
    debug_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("rawDataHexString: %s, rawDataByteArrayLength: %llu"), rawDataHexString, rawDataByteArrayLength);
    debug_uint8Array_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("rawDataHexString: "), (int8_t *)(rawDataByteArray), rawDataByteArrayLength, NULL);

    uint8_t* keyHexString = (uint8_t *)("1E1E1E1E1E1E1E1E2D2D2D2D2D2D2D2D");
    uint8_t keyByteArray[16] = {0};
    size_t keyByteArrayLength = string_convert_hexstring_to_uint8array(keyByteArray, ARRAY_LENGTH(keyByteArray), keyHexString);
    debug_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("keyHexString: %s, keyByteArrayLength: %llu"), keyHexString, keyByteArrayLength);
    debug_uint8Array_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("keyByteArray: "), (int8_t *)(keyByteArray), keyByteArrayLength, NULL);
    uint8_t mac[8] = {0};
    size_t macLength = security_getMac(mac, ARRAY_LENGTH(mac), rawDataByteArray, rawDataByteArrayLength, keyByteArray, keyByteArrayLength);
    debug_uint8Array_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("mac: "), (int8_t *)(mac), macLength, NULL);
}
