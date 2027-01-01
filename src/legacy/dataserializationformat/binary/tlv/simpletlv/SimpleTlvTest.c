#include "SimpleTlvTest.h"

void simpleTlv_toString_test() {
    SimpleTlv ecdTlv[20] = {0};
    size_t ecdTlvLength = 0;
    {
        simpleTlv_simpleTlv(&ecdTlv[ecdTlvLength], 0x01, string_length((const uint8_t *)("02")), (uint8_t *)("02"));
        ecdTlvLength++;
    }
    {
        simpleTlv_simpleTlv(&ecdTlv[ecdTlvLength], 0x40, string_length((const uint8_t *)("2")), (uint8_t *)("2"));
        ecdTlvLength++;
    }
    {
        simpleTlv_simpleTlv(&ecdTlv[ecdTlvLength], 0x43, string_length((const uint8_t *)("BPS1.2.0")), (uint8_t *)("BPS1.2.0"));
        ecdTlvLength++;
    }
    {
        simpleTlv_simpleTlv(&ecdTlv[ecdTlvLength], 0x35, string_length((const uint8_t *)("192.168.43.253")), (uint8_t *)("192.168.43.253"));
        ecdTlvLength++;
    }
    uint8_t hexString[1024 + 1] = {0};
    simpleTlvArray_toString(ecdTlv, ecdTlvLength, hexString, ARRAY_LENGTH(hexString));
    fprintf(stdout, "hexString: %s\n", hexString);
}

void simpleTlvArray_toString_test1() {
    SimpleTlv ecdTlvArray[20] = {0};
    size_t ecdTlvArrayLength = 0;
    {
        simpleTlvArray_setTagLengthValueAtIndex(ecdTlvArray, ARRAY_LENGTH(ecdTlvArray), ecdTlvArrayLength, 0x01, string_length((const uint8_t *)("02")), (uint8_t *)("02"));
        ecdTlvArrayLength++;
    }
    {
        simpleTlvArray_setTagLengthValueAtIndex(ecdTlvArray, ARRAY_LENGTH(ecdTlvArray), ecdTlvArrayLength, 0x40, string_length((const uint8_t *)("2")), (uint8_t *)("2"));
        ecdTlvArrayLength++;
    }
    {
        simpleTlvArray_setTagLengthValueAtIndex(ecdTlvArray, ARRAY_LENGTH(ecdTlvArray), ecdTlvArrayLength, 0x43, string_length((const uint8_t *)("BPS1.2.0")), (uint8_t *)("BPS1.2.0"));
        ecdTlvArrayLength++;
    }
    {
        simpleTlvArray_setTagLengthValueAtIndex(ecdTlvArray, ARRAY_LENGTH(ecdTlvArray), ecdTlvArrayLength, 0x35, string_length((const uint8_t *)("192.168.43.253")), (uint8_t *)("192.168.43.253"));
        ecdTlvArrayLength++;
    }
    uint8_t hexString[1024 + 1] = {0};
    simpleTlvArray_toString(ecdTlvArray, ecdTlvArrayLength, hexString, ARRAY_LENGTH(hexString));
    fprintf(stdout, "hexString: %s\n", hexString);
}
void simpleTlvArray_toString_test2() {
    SimpleTlv ecdTlvArray[20] = {0};
    size_t ecdTlvArrayLength = 0;
    {
        SimpleTlv ecdTlv;
        simpleTlv_simpleTlv(&ecdTlv, 0x01, string_length((const uint8_t *)("02")), (uint8_t *)("02"));
        simpleTlvArray_setSimpleTlvAtIndex(ecdTlvArray, ARRAY_LENGTH(ecdTlvArray), ecdTlvArrayLength, &ecdTlv);
        ecdTlvArrayLength++;
    }
    {
        SimpleTlv ecdTlv;
        simpleTlv_simpleTlv(&ecdTlv, 0x40, string_length((const uint8_t *)("2")), (uint8_t *)("2"));
        simpleTlvArray_setSimpleTlvAtIndex(ecdTlvArray, ARRAY_LENGTH(ecdTlvArray), ecdTlvArrayLength, &ecdTlv);
        ecdTlvArrayLength++;
    }
    {
        SimpleTlv ecdTlv;
        simpleTlv_simpleTlv(&ecdTlv, 0x43, string_length((const uint8_t *)("BPS1.2.0")), (uint8_t *)("BPS1.2.0"));
        simpleTlvArray_setSimpleTlvAtIndex(ecdTlvArray, ARRAY_LENGTH(ecdTlvArray), ecdTlvArrayLength, &ecdTlv);
        ecdTlvArrayLength++;
    }
    {
        SimpleTlv ecdTlv;
        simpleTlv_simpleTlv(&ecdTlv, 0x35, string_length((const uint8_t *)("192.168.43.253")), (uint8_t *)("192.168.43.253"));
        simpleTlvArray_setSimpleTlvAtIndex(ecdTlvArray, ARRAY_LENGTH(ecdTlvArray), ecdTlvArrayLength, &ecdTlv);
        ecdTlvArrayLength++;
    }
    uint8_t hexString[1024 + 1] = {0};
    simpleTlvArray_toString(ecdTlvArray, ecdTlvArrayLength, hexString, ARRAY_LENGTH(hexString));
    fprintf(stdout, "hexString: %s\n", hexString);
}

void simpleTlvArray_toString_test3() {
    SimpleTlv ecdTlvArray[20] = {0};
    size_t ecdTlvArrayLength = 0;
    {
        SimpleTlv ecdTlv;
        simpleTlv_simpleTlv(&ecdTlv, 0x01, string_length((const uint8_t *)("02")), (uint8_t *)("02"));
        simpleTlvArray_setSimpleTlvAtIndex(ecdTlvArray, ARRAY_LENGTH(ecdTlvArray), ecdTlvArrayLength, &ecdTlv);
        ecdTlvArrayLength++;
    }
    {
        SimpleTlv ecdTlv;
        simpleTlv_simpleTlv(&ecdTlv, 0x40, string_length((const uint8_t *)("2")), (uint8_t *)("2"));
        simpleTlvArray_setSimpleTlvAtIndex(ecdTlvArray, ARRAY_LENGTH(ecdTlvArray), ecdTlvArrayLength, &ecdTlv);
        ecdTlvArrayLength++;
    }
    {
        SimpleTlv ecdTlv;
        simpleTlv_simpleTlv(&ecdTlv, 0x43, string_length((const uint8_t *)("BPS1.2.0")), (uint8_t *)("BPS1.2.0"));
        simpleTlvArray_setSimpleTlvAtIndex(ecdTlvArray, ARRAY_LENGTH(ecdTlvArray), ecdTlvArrayLength, &ecdTlv);
        ecdTlvArrayLength++;
    }
    {
        SimpleTlv ecdTlv;
        simpleTlv_simpleTlv(&ecdTlv, 0x35, string_length((const uint8_t *)("192.168.43.253")), (uint8_t *)("192.168.43.253"));
        simpleTlvArray_setSimpleTlvAtIndex(ecdTlvArray, ARRAY_LENGTH(ecdTlvArray), ecdTlvArrayLength, &ecdTlv);
        ecdTlvArrayLength++;
    }
    uint8_t hexString[1024 + 1] = {0};
    memset(hexString, 0, sizeof(hexString));
    simpleTlvArray_toString(ecdTlvArray, ecdTlvArrayLength, hexString, ARRAY_LENGTH(hexString));
    fprintf(stdout, "hexString: %s\n", hexString);

    simpleTlvArray_resetIndex(ecdTlvArray, ARRAY_LENGTH(ecdTlvArray), 0);

    memset(hexString, 0, sizeof(hexString));
    simpleTlvArray_toString(ecdTlvArray, ecdTlvArrayLength, hexString, ARRAY_LENGTH(hexString));
    fprintf(stdout, "hexString: %s\n", hexString);

    {
        SimpleTlv ecdTlv;
        simpleTlv_simpleTlv(&ecdTlv, 0x40, string_length((const uint8_t *)("2")), (uint8_t *)("2"));
        simpleTlvArray_setSimpleTlvAtIndex(ecdTlvArray, ARRAY_LENGTH(ecdTlvArray), 1, &ecdTlv);
    }
    memset(hexString, 0, sizeof(hexString));
    simpleTlvArray_toString(ecdTlvArray, ecdTlvArrayLength, hexString, ARRAY_LENGTH(hexString));
    fprintf(stdout, "hexString: %s\n", hexString);
}
void simpleTlvArray_toString_test4() {
    SimpleTlv ecdTlvArray[20] = {0};
    size_t ecdTlvArrayLength = 0;
    // 4002020102004307BPS3.186D010350E192.168.43.157440C0021NexgoN56C010
    {
        SimpleTlv ecdTlv;
        simpleTlv_simpleTlv(&ecdTlv, 0x01, string_length((const uint8_t *)("02")), (uint8_t *)("02"));
        simpleTlvArray_setSimpleTlvAtIndex(ecdTlvArray, ARRAY_LENGTH(ecdTlvArray), ecdTlvArrayLength, &ecdTlv);
        ecdTlvArrayLength++;
    }
    {
        SimpleTlv ecdTlv;
        simpleTlv_simpleTlv(&ecdTlv, 0x40, string_length((const uint8_t *)("2")), (uint8_t *)("2"));
        simpleTlvArray_setSimpleTlvAtIndex(ecdTlvArray, ARRAY_LENGTH(ecdTlvArray), ecdTlvArrayLength, &ecdTlv);
        ecdTlvArrayLength++;
    }
    {
        SimpleTlv ecdTlv;
        simpleTlv_simpleTlv(&ecdTlv, 0x43, string_length((const uint8_t *)("BPS1.2.0")), (uint8_t *)("BPS1.2.0"));
        simpleTlvArray_setSimpleTlvAtIndex(ecdTlvArray, ARRAY_LENGTH(ecdTlvArray), ecdTlvArrayLength, &ecdTlv);
        ecdTlvArrayLength++;
    }
    {
        SimpleTlv ecdTlv;
        simpleTlv_simpleTlv(&ecdTlv, 0x35, string_length((const uint8_t *)("192.168.43.253")), (uint8_t *)("192.168.43.253"));
        simpleTlvArray_setSimpleTlvAtIndex(ecdTlvArray, ARRAY_LENGTH(ecdTlvArray), ecdTlvArrayLength, &ecdTlv);
        ecdTlvArrayLength++;
    }
    uint8_t hexString[1024 + 1] = {0};
    memset(hexString, 0, sizeof(hexString));
    simpleTlvArray_toString(ecdTlvArray, ecdTlvArrayLength, hexString, ARRAY_LENGTH(hexString));
    fprintf(stdout, "hexString: %s\n", hexString);
}

void simpleTlvArray_parseAsciiStringOfEcdTlvByTagHexStringArray_test() {
    uint8_t terminalMacKey[32 + 1] = {0};   // D9F80D3D25BF8F07F2CC0F752EC937CA
    uint8_t terminalPinKey[32 + 1] = {0};   // 79467073A0A081DB818C011CB0B895E3
    uint8_t terminalDataKey[32 + 1] = {0};  // 0E45EA27109EF57B2E3B0E9F33A0E84D
    //=================================================================================
    uint8_t* inputHexStringTag[] = {(uint8_t *)("45"), (uint8_t *)("46"), (uint8_t *)("47")};
    //=================================================================================
    SimpleTlv thisEcdTlvArray[3] = {0};
    size_t thisEcdTlvArrayTotalCapacity = ARRAY_LENGTH(thisEcdTlvArray);
    //================================================================================================================================
    uint8_t* field48AsciiString = (uint8_t *)("45465DA7EC5A2DE7B4E116CE0E7F0C03C64C,KCV: 1AFB8B6655604E2FC645A07830E8106E46469B1E946E418AD4E5957DB5ED52EEDB51,KCV: FF35816354EC92E59269F9ACC50C47F04746F07247F13E726A4AA1FF2BBD1BA3C864,KCV: B4B677DE8778A987E086E2EE540D8305");
    //================================================================================================================================
    size_t thisEcdTlvArrayLength = simpleTlvArray_parseAsciiStringOfSimpleTlvByTagHexStringArray(thisEcdTlvArray, ARRAY_LENGTH(thisEcdTlvArray), field48AsciiString, inputHexStringTag, ARRAY_LENGTH(inputHexStringTag));
    //================================================================================================================================
    int64_t foundIndex;
    for (size_t i = 0; i < thisEcdTlvArrayLength; i++) {
        if ((foundIndex = simpleTlvArray_findSimpleTlvByTagHexString(thisEcdTlvArray, thisEcdTlvArrayLength, inputHexStringTag[i])) >= 0) {
            uint8_t value[SIMPLE_TLV_MAXIMUM_LENGTH_OF_VALUE + 1];
            simpleTlv_getValue(&thisEcdTlvArray[foundIndex], value, ARRAY_LENGTH(value));
            debug_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("value: %s"), value);
            if (strcmp((const char *)(inputHexStringTag[i]), "45") == 0) {
                strncpy((char *)(terminalMacKey), (const char *)(value), sizeof(terminalMacKey) - 1);
                debug_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("terminalMacKey: %s"), terminalMacKey);
                // terminalConfig_security_setMacKey(terminalMacKey);
            }
            if (strcmp((const char *)(inputHexStringTag[i]), "46") == 0) {
                strncpy((char *)(terminalPinKey), (const char *)(value), sizeof(terminalPinKey) - 1);
                debug_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("terminalPinKey: %s"), terminalPinKey);
                // terminalConfig_security_setPinKey(terminalPinKey);
            }
            if (strcmp((const char *)(inputHexStringTag[i]), "47") == 0) {
                strncpy((char *)(terminalDataKey), (const char *)(value), sizeof(terminalDataKey) - 1);
                debug_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("terminalDataKey: %s"), terminalDataKey);
                // terminalConfig_security_setDataKey(terminalDataKey);
            }
        }
    }
    // terminalConfig_save();

    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_ISO8583_VALUE, "terminalConfig_security_getMacKey(): %s", terminalConfig_security_getMacKey());
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_ISO8583_VALUE, "terminalConfig_security_getPinKey(): %s", terminalConfig_security_getPinKey());
    // debug_sendToCoolWatcher(DEBUG_LEVEL_ON_ISO8583_VALUE, "terminalConfig_security_getDataKey(): %s", terminalConfig_security_getDataKey());
}
