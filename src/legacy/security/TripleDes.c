#include "TripleDes.h"

bool tripleDes_cryptoHexString(uint8_t* outputHexString, size_t outputHexStringTotalCapacity, uint8_t* inputHexString, uint8_t* keyHexString, bool isCryptoModeEncrypting) {
    if ((!outputHexString || outputHexStringTotalCapacity - 1 < (2 * 16)) ||
        (string_is_empty(inputHexString) || !string_is_hex((const int8_t *)(inputHexString))) ||
        (string_is_empty(keyHexString) || !string_is_hex((const int8_t *)(keyHexString)))) {
        debug_sendToFileStream(DEBUG_LEVEL_ON_SECURITY_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
        return false;
    }

    uint8_t inputByteArray[16] = {0};
    size_t inputByteArrayLength = string_convert_hexstring_to_uint8array(inputByteArray, ARRAY_LENGTH(inputByteArray), inputHexString);
    if (inputByteArrayLength < 16) {
        debug_sendToFileStream(DEBUG_LEVEL_ON_SECURITY_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
        return false;
    }

    uint8_t keyByteArray[16] = {0};
    size_t keyByteArrayLength = string_convert_hexstring_to_uint8array(keyByteArray, ARRAY_LENGTH(keyByteArray), keyHexString);
    if (keyByteArrayLength < 16) {
        debug_sendToFileStream(DEBUG_LEVEL_ON_SECURITY_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
        return false;
    }

    uint8_t outputByteArray[16] = {0};
    size_t outputByteArrayLength = 0;
    if (!tripleDes_cryptoByteArray(outputByteArray, ARRAY_LENGTH(outputByteArray), inputByteArray, inputByteArrayLength, keyByteArray, keyByteArrayLength, isCryptoModeEncrypting)) {
        debug_sendToFileStream(DEBUG_LEVEL_ON_SECURITY_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
        return false;
    }
    memset(outputHexString, 0, outputHexStringTotalCapacity);
    size_t outputCipherTextHexStringLength = uint8array_to_hexstring(outputHexString, outputHexStringTotalCapacity, outputByteArray, ARRAY_LENGTH(outputByteArray));
    if (outputCipherTextHexStringLength < (2 * 16)) {
        debug_sendToFileStream(DEBUG_LEVEL_ON_SECURITY_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
        return false;
    }
    debug_sendToFileStream(DEBUG_LEVEL_ON_SECURITY_VALUE, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, NULL);
    return true;
}
bool tripleDes_encrypteHexString(uint8_t* outputCipherTextHexString, size_t outputCipherTextHexStringTotalCapacity, uint8_t* inputPlainTextHexString, uint8_t* keyHexString) {
    return tripleDes_cryptoHexString(outputCipherTextHexString, outputCipherTextHexStringTotalCapacity, inputPlainTextHexString, keyHexString, true);
}
bool tripleDes_decrypteHexString(uint8_t* outputPlainTextHexString, size_t outputPlainTextHexStringTotalCapacity, uint8_t* inputCipherTextHexString, uint8_t* keyHexString) {
    return tripleDes_cryptoHexString(outputPlainTextHexString, outputPlainTextHexStringTotalCapacity, inputCipherTextHexString, keyHexString, false);
}
//========================================================================================================================================================================
bool tripleDes_cryptoByteArray(uint8_t outputByteArray[], size_t outputByteArrayTotalCapacity, uint8_t inputByteArray[], size_t inputByteArrayLength, uint8_t keyByteArray[], size_t keyByteArrayLength, bool isCryptoModeEncrypting) {
    if (
        (!outputByteArray || outputByteArrayTotalCapacity <= 0) ||
        (!inputByteArray || inputByteArrayLength <= 0) ||
        (outputByteArrayTotalCapacity < inputByteArrayLength) ||
        (!keyByteArray || keyByteArrayLength <= 0)) {
        return false;
    }
    uint8_t key1ByteArray[8] = {0};
    memmove(key1ByteArray, keyByteArray + 0, 8);
    uint8_t key2ByteArray[8] = {0};
    memmove(key2ByteArray, keyByteArray + 8, 8);
    //=============================================================================
    uint8_t inputByteArrayTemporary[8];
    uint8_t outputByteArrayTemporary[8];
    //=============================================================================
    size_t i;
    //=============================================================================
    for (i = 0; i < (inputByteArrayLength / 8); i++) {
        memset(inputByteArrayTemporary, 0, sizeof(inputByteArrayTemporary));
        memmove(inputByteArrayTemporary, inputByteArray + (i * 8), 8);
        memset(outputByteArrayTemporary, 0, sizeof(outputByteArrayTemporary));
        //----------------------------------------------------------------------------------------------------------------------------------------------------
        if (!des_cryptoByteArray(outputByteArrayTemporary, ARRAY_LENGTH(outputByteArrayTemporary), inputByteArrayTemporary, ARRAY_LENGTH(inputByteArrayTemporary), key1ByteArray, ARRAY_LENGTH(key1ByteArray), (isCryptoModeEncrypting))) {
            return false;
        }
        if (!des_cryptoByteArray(outputByteArrayTemporary, ARRAY_LENGTH(outputByteArrayTemporary), outputByteArrayTemporary, ARRAY_LENGTH(outputByteArrayTemporary), key2ByteArray, ARRAY_LENGTH(key2ByteArray), (!isCryptoModeEncrypting))) {
            return false;
        }
        if (!des_cryptoByteArray(outputByteArrayTemporary, ARRAY_LENGTH(outputByteArrayTemporary), outputByteArrayTemporary, ARRAY_LENGTH(outputByteArrayTemporary), key1ByteArray, ARRAY_LENGTH(key1ByteArray), (isCryptoModeEncrypting))) {
            return false;
        }
        //----------------------------------------------------------------------------------------------------------------------------------------------------
        memmove(outputByteArray + (i * 8), outputByteArrayTemporary, 8);
    }
    return true;
}

bool tripleDes_encrypteByteArray(uint8_t outputCipherTextByteArray[], size_t outputCipherTextByteArrayTotalCapacity, uint8_t inputPlainTextByteArray[], size_t inputPlainTextByteArrayLength, uint8_t keyByteArray[], size_t keyByteArrayLength) {
    return tripleDes_cryptoByteArray(outputCipherTextByteArray, outputCipherTextByteArrayTotalCapacity, inputPlainTextByteArray, inputPlainTextByteArrayLength, keyByteArray, keyByteArrayLength, true);
}
bool tripleDes_decrypteByteArray(uint8_t outputPlainTextByteArray[], size_t outputPlainTextByteArrayTotalCapacity, uint8_t inputCipherTextByteArray[], size_t inputCipherTextByteArrayLength, uint8_t keyByteArray[], size_t keyByteArrayLength) {
    return tripleDes_cryptoByteArray(outputPlainTextByteArray, outputPlainTextByteArrayTotalCapacity, inputCipherTextByteArray, inputCipherTextByteArrayLength, keyByteArray, keyByteArrayLength, false);
}
//========================================================================================================================================================================
