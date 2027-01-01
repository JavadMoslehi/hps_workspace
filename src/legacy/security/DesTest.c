#include "DesTest.h"

void des_cryptoHexString_test() {
    fprintf(stdout, "============================================\n");
    {
        // encrypting
        uint8_t plainTextHexString[] = "0402CECEE7FA7ECD";
        uint8_t keyHexString[] = "02107A04C8468083";
        uint8_t cipherTextHexString[(2 * 8) + 1] = {0};
        pv_DES(1, 'H', plainTextHexString, keyHexString, cipherTextHexString);
        debug_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("cipherTextHexString: %s"), cipherTextHexString);
        des_cryptoHexString(cipherTextHexString, ARRAY_LENGTH(cipherTextHexString), plainTextHexString, keyHexString, true);
        debug_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("cipherTextHexString: %s"), cipherTextHexString);
    }
    fprintf(stdout, "============================================\n");
    {
        // decrypting
        uint8_t plainTextHexString[(2 * 8) + 1] = {0};
        uint8_t keyHexString[] = "02107A04C8468083";
        uint8_t cipherTextHexString[] = "D63C60DD8B5BED28";
        pv_DES(-1, 'H', cipherTextHexString, keyHexString, plainTextHexString);
        debug_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("plainTextHexString: %s"), plainTextHexString);
        des_cryptoHexString(plainTextHexString, ARRAY_LENGTH(plainTextHexString), cipherTextHexString, keyHexString, false);
        debug_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("plainTextHexString: %s"), plainTextHexString);
    }
    fprintf(stdout, "============================================\n");
}

void des_encrypteHexString_test() {
    fprintf(stdout, "============================================\n");
    {
        uint8_t plainTextHexString[] = "0402CECEE7FA7ECD";
        uint8_t keyHexString[] = "02107A04C8468083";
        uint8_t cipherTextHexString[(2 * 8) + 1] = {0};
        pv_DES(1, 'H', plainTextHexString, keyHexString, cipherTextHexString);
        debug_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("cipherTextHexString: %s"), cipherTextHexString);
        des_cryptoHexString(cipherTextHexString, ARRAY_LENGTH(cipherTextHexString), plainTextHexString, keyHexString, true);
        debug_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("cipherTextHexString: %s"), cipherTextHexString);
        des_encrypteHexString(cipherTextHexString, ARRAY_LENGTH(cipherTextHexString), plainTextHexString, keyHexString);
        debug_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("cipherTextHexString: %s"), cipherTextHexString);
    }
    fprintf(stdout, "============================================\n");
}
void des_decrypteHexString_test() {
    fprintf(stdout, "============================================\n");
    {
        // decrypting
        uint8_t plainTextHexString[(2 * 8) + 1] = {0};
        uint8_t keyHexString[] = "02107A04C8468083";
        uint8_t cipherTextHexString[] = "D63C60DD8B5BED28";
        pv_DES(-1, 'H', cipherTextHexString, keyHexString, plainTextHexString);
        debug_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("plainTextHexString: %s"), plainTextHexString);
        des_cryptoHexString(plainTextHexString, ARRAY_LENGTH(plainTextHexString), cipherTextHexString, keyHexString, false);
        debug_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("plainTextHexString: %s"), plainTextHexString);
        des_decrypteHexString(plainTextHexString, ARRAY_LENGTH(plainTextHexString), cipherTextHexString, keyHexString);
        debug_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, NULL, (int8_t *)("plainTextHexString: %s"), plainTextHexString);
    }
    fprintf(stdout, "============================================\n");
}
void des_cryptoByteArray_test() {
    fprintf(stdout, "============================================\n");
    {
        //encrypting
        uint8_t plainText[] = {0x04, 0x02, 0xCE, 0xCE, 0xE7, 0xFA, 0x7E, 0xCD};
        uint8_t key[] = {0x02, 0x10, 0x7A, 0x04, 0xC8, 0x46, 0x80, 0x83};
        uint8_t cipherText[8] = {0};
        pv_DES(1, 'C', plainText, key, cipherText);
        debug_uint8Array_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("cipherText: "), (int8_t *)(cipherText), 8, NULL);
        des_cryptoByteArray(cipherText, ARRAY_LENGTH(cipherText), plainText, ARRAY_LENGTH(plainText), key, ARRAY_LENGTH(key), true);
        debug_uint8Array_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("cipherText: "), (int8_t *)(cipherText), 8, NULL);
    }
    fprintf(stdout, "============================================\n");
    {
        //decrypting
        uint8_t plainText[8] = {0};
        uint8_t key[] = {0x02, 0x10, 0x7A, 0x04, 0xC8, 0x46, 0x80, 0x83};
        uint8_t cipherText[] = {0xD6, 0x3C, 0x60, 0xDD, 0x8B, 0x5B, 0xED, 0x28};
        pv_DES(-1, 'C', cipherText, key, plainText);
        debug_uint8Array_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("plainText: "), (int8_t *)(plainText), 8, NULL);
        des_cryptoByteArray(plainText, ARRAY_LENGTH(plainText), cipherText, ARRAY_LENGTH(cipherText), key, ARRAY_LENGTH(key), false);
        debug_uint8Array_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("plainText: "), (int8_t *)(plainText), 8, NULL);
    }
    fprintf(stdout, "============================================\n");
}
void des_encrypteByteArray_test() {
        fprintf(stdout, "============================================\n");
    {
        //encrypting
        uint8_t plainText[] = {0x04, 0x02, 0xCE, 0xCE, 0xE7, 0xFA, 0x7E, 0xCD};
        uint8_t key[] = {0x02, 0x10, 0x7A, 0x04, 0xC8, 0x46, 0x80, 0x83};
        uint8_t cipherText[8] = {0};
        pv_DES(1, 'C', plainText, key, cipherText);
        debug_uint8Array_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("cipherText: "), (int8_t *)(cipherText), 8, NULL);
        des_cryptoByteArray(cipherText, ARRAY_LENGTH(cipherText), plainText, ARRAY_LENGTH(plainText), key, ARRAY_LENGTH(key), true);
        debug_uint8Array_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("cipherText: "), (int8_t *)(cipherText), 8, NULL);
        des_encrypteByteArray(cipherText, ARRAY_LENGTH(cipherText), plainText, ARRAY_LENGTH(plainText), key, ARRAY_LENGTH(key));
        debug_uint8Array_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("cipherText: "), (int8_t *)(cipherText), 8, NULL);
    }
    fprintf(stdout, "============================================\n");
}
void des_decrypteByteArray_test() {
    fprintf(stdout, "============================================\n");
    {
        //decrypting
        uint8_t plainText[8] = {0};
        uint8_t key[] = {0x02, 0x10, 0x7A, 0x04, 0xC8, 0x46, 0x80, 0x83};
        uint8_t cipherText[] = {0xD6, 0x3C, 0x60, 0xDD, 0x8B, 0x5B, 0xED, 0x28};
        pv_DES(-1, 'C', cipherText, key, plainText);
        debug_uint8Array_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("plainText: "), (int8_t *)(plainText), 8, NULL);
        des_cryptoByteArray(plainText, ARRAY_LENGTH(plainText), cipherText, ARRAY_LENGTH(cipherText), key, ARRAY_LENGTH(key), false);
        debug_uint8Array_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("plainText: "), (int8_t *)(plainText), 8, NULL);
        des_decrypteByteArray(plainText, ARRAY_LENGTH(plainText), cipherText, ARRAY_LENGTH(cipherText), key, ARRAY_LENGTH(key));
        debug_uint8Array_sendToFileStream(true, (int8_t *)(__FILE__), (const int8_t *)(__FUNCTION__), __LINE__, (int8_t *)("plainText: "), (int8_t *)(plainText), 8, NULL);
    }
    fprintf(stdout, "============================================\n");
}
