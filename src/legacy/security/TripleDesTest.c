#include "TripleDesTest.h"
void tripleDes_cryptoByteArray_test() {
    uint8_t plainText[] = {0x10, 0xdd, 0x47, 0xf0, 0xba, 0xe2, 0x50, 0x7c, 0x19, 0x8f, 0xc6, 0x79, 0x84, 0x10, 0x01, 0x37};
    // uint8_t key[] = {0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c};
    uint8_t key[] = {0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF, 0xFE, 0xDC, 0xBA, 0x98, 0x76, 0x54, 0x32, 0x10};
    uint8_t cipherText[16] = {0};
    tripleDes_cryptoByteArray(cipherText, ARRAY_LENGTH(cipherText), plainText, ARRAY_LENGTH(plainText), key, ARRAY_LENGTH(key), true);
    debug_uint8Array_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("cipherText: "), (int8_t *)(cipherText), ARRAY_LENGTH(cipherText), NULL);
}
void tripleDes_encrypteByteArray_test() {
    uint8_t plainText[] = {0x10, 0xdd, 0x47, 0xf0, 0xba, 0xe2, 0x50, 0x7c, 0x19, 0x8f, 0xc6, 0x79, 0x84, 0x10, 0x01, 0x37};
    // uint8_t key[] = {0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c};
    uint8_t key[] = {0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF, 0xFE, 0xDC, 0xBA, 0x98, 0x76, 0x54, 0x32, 0x10};
    uint8_t cipherText[16] = {0};
    tripleDes_cryptoByteArray(cipherText, ARRAY_LENGTH(cipherText), plainText, ARRAY_LENGTH(plainText), key, ARRAY_LENGTH(key), true);
    debug_uint8Array_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("cipherText: "), (int8_t *)(cipherText), ARRAY_LENGTH(cipherText), NULL);
    tripleDes_encrypteByteArray(cipherText, ARRAY_LENGTH(cipherText), plainText, ARRAY_LENGTH(plainText), key, ARRAY_LENGTH(key));
    debug_uint8Array_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("cipherText: "), (int8_t *)(cipherText), ARRAY_LENGTH(cipherText), NULL);
}
void tripleDes_decrypteByteArray_test() {
    uint8_t plainText[16] = {0};  //{0x10, 0xdd, 0x47, 0xf0, 0xba, 0xe2, 0x50, 0x7c, 0x19, 0x8f, 0xc6, 0x79, 0x84, 0x10, 0x01, 0x37};
    // uint8_t key[] = {0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c};
    uint8_t key[] = {0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF, 0xFE, 0xDC, 0xBA, 0x98, 0x76, 0x54, 0x32, 0x10};
    uint8_t cipherText[] = {0x7C, 0x93, 0x2E, 0xB1, 0x9E, 0xDE, 0x40, 0x25, 0xA1, 0xCE, 0xEA, 0x03, 0x70, 0x97, 0x70, 0x64};
    tripleDes_cryptoByteArray(plainText, ARRAY_LENGTH(plainText), cipherText, ARRAY_LENGTH(cipherText), key, ARRAY_LENGTH(key), false);
    debug_uint8Array_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("plainText: "), (int8_t *)(plainText), ARRAY_LENGTH(plainText), NULL);
    tripleDes_decrypteByteArray(plainText, ARRAY_LENGTH(plainText), cipherText, ARRAY_LENGTH(cipherText), key, ARRAY_LENGTH(key));
    debug_uint8Array_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("plainText: "), (int8_t *)(plainText), ARRAY_LENGTH(plainText), NULL);
}

void tripleDes_cryptoHexString_test() {
    fprintf(stdout, "============================================\n");
    {
        uint8_t inputHexString[] = "10dd47f0bae2507c198fc67984100137";
        // uint8_t key[] = {0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c};
        uint8_t keyHexString[] = "0123456789ABCDEFFEDCBA9876543210";
        uint8_t outputHexString[(2 * 16) + 1] = {0};  //"7C932EB19EDE4025A1CEEA0370977064"
        tripleDes_cryptoHexString(outputHexString, ARRAY_LENGTH(outputHexString), inputHexString, keyHexString, true);
        debug_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("outputHexString: %s"), outputHexString);
        tripleDes_encrypteHexString(outputHexString, ARRAY_LENGTH(outputHexString), inputHexString, keyHexString);
        debug_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("outputHexString: %s"), outputHexString);
    }
    fprintf(stdout, "============================================\n");
    {
        uint8_t inputHexString[] = "7C932EB19EDE4025A1CEEA0370977064";
        // uint8_t key[] = {0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c};
        uint8_t keyHexString[] = "0123456789ABCDEFFEDCBA9876543210";
        uint8_t outputHexString[(2 * 16) + 1] = {0};  //"10dd47f0bae2507c198fc67984100137"
        tripleDes_cryptoHexString(outputHexString, ARRAY_LENGTH(outputHexString), inputHexString, keyHexString, false);
        debug_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("outputHexString: %s"), outputHexString);
        tripleDes_decrypteHexString(outputHexString, ARRAY_LENGTH(outputHexString), inputHexString, keyHexString);
        debug_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("outputHexString: %s"), outputHexString);
    }
    fprintf(stdout, "============================================\n");
}

void tripleDes_encrypteHexString_test() {
    fprintf(stdout, "============================================\n");
    {
        uint8_t inputHexString[] = "10dd47f0bae2507c198fc67984100137";
        // uint8_t key[] = {0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c};
        uint8_t keyHexString[] = "0123456789ABCDEFFEDCBA9876543210";
        uint8_t outputHexString[(2 * 16) + 1] = {0};  //"7C932EB19EDE4025A1CEEA0370977064"
        tripleDes_cryptoHexString(outputHexString, ARRAY_LENGTH(outputHexString), inputHexString, keyHexString, true);
        debug_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("outputHexString: %s"), outputHexString);
        tripleDes_encrypteHexString(outputHexString, ARRAY_LENGTH(outputHexString), inputHexString, keyHexString);
        debug_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("outputHexString: %s"), outputHexString);
    }
    fprintf(stdout, "============================================\n");
}
void tripleDes_decrypteHexString_test() {
    fprintf(stdout, "============================================\n");
    {
        uint8_t inputHexString[] = "7C932EB19EDE4025A1CEEA0370977064";
        // uint8_t key[] = {0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c, 0x1c};
        uint8_t keyHexString[] = "0123456789ABCDEFFEDCBA9876543210";
        uint8_t outputHexString[(2 * 16) + 1] = {0};  //"10dd47f0bae2507c198fc67984100137"
        tripleDes_cryptoHexString(outputHexString, ARRAY_LENGTH(outputHexString), inputHexString, keyHexString, false);
        debug_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("outputHexString: %s"), outputHexString);
        tripleDes_decrypteHexString(outputHexString, ARRAY_LENGTH(outputHexString), inputHexString, keyHexString);
        debug_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("outputHexString: %s"), outputHexString);
    }
    fprintf(stdout, "============================================\n");
}

