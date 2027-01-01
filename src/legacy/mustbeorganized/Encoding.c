#include <mustbeorganized/Encoding.h>
//==========================================================================================================================================================================
int common_HexToInt(char c) {
    if (c >= 'A' && c <= 'F') {
        return (c + 10) - 'A';
    } else if (c >= 'a' && c <= 'f') {
        return (c + 10) - 'a';
    } else {
        return c - '0';
    }
}
char common_IntToHex(int num) {
    char sz[1 + 1] = {0};
    sprintf(sz, "%1.1X", num);
    return sz[0];
}
void common_HexStringToBinary(char* input, char* output, int inputlength) {
    int i;
    for (i = 0; i < inputlength; i += 2) {
        output[i >> 1] =
            (common_HexToInt(input[i]) << 4) | common_HexToInt(input[i + 1]);
    }
}
//==========================================================================================================================================================================
//==========================================================================================================================================================================
//==========================================================================================================================================================================
const uint8_t _BeforeChasban[] = {"\xD8\xA8\xD9\xBE\xD8\xAA\xD8\xAB\xD8\xAC\xDA\x86\xD8\xAD\xD8\xAE\xD8\xB3\xD8\xB4\xD8\xB5\xD8\xB6\xD8\xB7\xD8\xB8\xD8\xB9\xD8\xBA\xD9\x81\xD9\x82\xDA\xA9\xDA\xAF\xD9\x84\xD9\x85\xD9\x86\xD9\x87\xDB\x8C\xD8\xA6\0"};
static uint8_t _CharIsInBeforeChasban(uint8_t* _Char) {
    if (!strlen((const char *)((uint8_t*)_Char)))
        return 0;

    if (strstr((const char *)(_BeforeChasban), (const char *)((const uint8_t*)_Char)))
        return 1;

    return 0;
}
// static bool doesItStickToThePreviousOne(uint8_t* inputString) {
//     const uint8_t prevoiusSticky[] = {"\xD8\xA8\xD9\xBE\xD8\xAA\xD8\xAB\xD8\xAC\xDA\x86\xD8\xAD\xD8\xAE\xD8\xB3\xD8\xB4\xD8\xB5\xD8\xB6\xD8\xB7\xD8\xB8\xD8\xB9\xD8\xBA\xD9\x81\xD9\x82\xDA\xA9\xDA\xAF\xD9\x84\xD9\x85\xD9\x86\xD9\x87\xDB\x8C\xD8\xA6\0"};
//     return (string_has_content(inputString) && strstr(prevoiusSticky, (const uint8_t*)inputString));
// }
//==========================================================================================================================================================================
//==========================================================================================================================================================================
//==========================================================================================================================================================================
const uint8_t _AfterChasban[] = {"\xD8\xA7\xD8\xA8\xD9\xBE\xD8\xAA\xD8\xAB\xD8\xAC\xDA\x86\xD8\xAD\xD8\xAE\xD8\xB3\xD8\xB4\xD8\xB5\xD8\xB6\xD8\xB7\xD8\xB8\xD8\xB9\xD8\xBA\xD9\x81\xD9\x82\xDA\xA9\xDA\xAF\xD9\x84\xD9\x85\xD9\x86\xD9\x87\xDB\x8C\xD8\xA6\xD8\xAF\xD8\xB0\xD8\xB1\xD8\xB2\xDA\x98\xD9\x88\0"};
static uint8_t _CharIsInAfterChasban(uint8_t* _Char) {
    if (!strlen((const char *)((uint8_t*)_Char)))
        return (0);

    if (strstr((const char *)(_AfterChasban), (const char *)((const uint8_t*)_Char)))
        return (1);
    else
        return (0);
}
// static bool doesItStickToTheNextOne(uint8_t* inputString) {
//     const uint8_t nextSticky[] = {"\xD8\xA7\xD8\xA8\xD9\xBE\xD8\xAA\xD8\xAB\xD8\xAC\xDA\x86\xD8\xAD\xD8\xAE\xD8\xB3\xD8\xB4\xD8\xB5\xD8\xB6\xD8\xB7\xD8\xB8\xD8\xB9\xD8\xBA\xD9\x81\xD9\x82\xDA\xA9\xDA\xAF\xD9\x84\xD9\x85\xD9\x86\xD9\x87\xDB\x8C\xD8\xA6\xD8\xAF\xD8\xB0\xD8\xB1\xD8\xB2\xDA\x98\xD9\x88\0"};
//     return (string_has_content(inputString) && strstr(nextSticky, (const uint8_t*)inputString));
// }
//==========================================================================================================================================================================
//==========================================================================================================================================================================
//==========================================================================================================================================================================
static uint8_t _GetBeforeChar(uint8_t* _Utf8, uint8_t _idx, uint8_t* _BeforeChar) {
    uint8_t _Char[2 + 1] = {0};

    if (_idx == 0)
        return (0);

    if (_Utf8[_idx - 2] != 0xD8 && _Utf8[_idx - 2] != 0xD9 && _Utf8[_idx - 2] != 0xDA && _Utf8[_idx - 2] != 0xDB) {
        _Char[0] = _Utf8[_idx - 1];
        strcpy((char*)_BeforeChar, (char*)_Char);
        return (1);
    } else if (_idx == 1)
        return (0);
    else if (_Utf8[_idx - 2] == 0xD8 || _Utf8[_idx - 2] == 0xD9 || _Utf8[_idx - 2] == 0xDA || _Utf8[_idx - 2] == 0xDB) {
        _Char[0] = _Utf8[_idx - 2];
        _Char[1] = _Utf8[_idx - 1];
        strcpy((char*)_BeforeChar, (char*)_Char);
        return (1);
    }

    return (0);
}
static uint8_t _GetAfterChar(uint8_t* _Utf8, uint8_t _idx, uint8_t* _AfterChar) {
    uint8_t _Char[2 + 1] = {0};

    if (_idx >= strlen((char*)_Utf8))
        return (0);
    if (!_Utf8[_idx + 1])
        return (0);

    if (_Utf8[_idx + 1] != 0xD8 && _Utf8[_idx + 1] != 0xD9 && _Utf8[_idx + 1] != 0xDA && _Utf8[_idx + 1] != 0xDB) {
        _Char[0] = _Utf8[_idx + 1];
        strcpy((char*)_AfterChar, (char*)_Char);
        return (1);
    } else if (_idx == strlen((char*)_Utf8) - 1)
        return (0);
    else if (_Utf8[_idx + 1] == 0xD8 || _Utf8[_idx + 1] == 0xD9 || _Utf8[_idx + 1] == 0xDA || _Utf8[_idx + 1] == 0xDB) {
        _Char[0] = _Utf8[_idx + 1];
        _Char[1] = _Utf8[_idx + 2];
        strcpy((char*)_AfterChar, (char*)_Char);
        return (1);
    }

    return (0);
}
static uint8_t _GetThisChar(uint8_t* _Utf8, uint8_t _idx, uint8_t* _ThisChar) {
    uint8_t _Char[2 + 1] = {0};

    if (_idx > strlen((char*)_Utf8) - 1)
        return (0);

    if (_Utf8[_idx] != 0xD8 && _Utf8[_idx] != 0xD9 && _Utf8[_idx] != 0xDA && _Utf8[_idx] != 0xDB) {
        _Char[0] = _Utf8[_idx];
        strcpy((char*)_ThisChar, (char*)_Char);
        return (1);
    } else if (_Utf8[_idx] == 0xD8 || _Utf8[_idx] == 0xD9 || _Utf8[_idx] == 0xDA || _Utf8[_idx] == 0xDB) {
        _Char[0] = _Utf8[_idx];
        if (_idx <= strlen((char*)_Utf8) - 2)
            _Char[1] = _Utf8[_idx + 1];
        strcpy((char*)_ThisChar, (char*)_Char);
        return (1);
    }
    return (0);
}

uint8_t* encoding_utf8ToIranSystem(uint8_t* outputIranSyatemString, size_t outputIranSyatemStringTotalCapacity, uint8_t* inputUtf8String) {
    size_t inputUtf8StringLength = 0;
//    if (ARRAY_IS_NOT_VALID(outputIranSyatemString, outputIranSyatemStringTotalCapacity) || ((inputUtf8StringLength = string_length(inputUtf8String)) == 0)) {
//        return outputIranSyatemString ? outputIranSyatemString : NULL;
//    }
    //--------------------------------------------------------------------------------------
    memset(outputIranSyatemString, 0, outputIranSyatemStringTotalCapacity);
    outputIranSyatemStringTotalCapacity--;  // for null char terminated
    size_t outputIranSyatemStringIndex = 0;
    //--------------------------------------------------------------------------------------
    for (size_t i = 0; i < inputUtf8StringLength; i++) {
        if (outputIranSyatemStringTotalCapacity <= 0) {
            break;
        }
        outputIranSyatemStringIndex++;
        outputIranSyatemStringTotalCapacity--;
        //------------------------------------------------------------------------------------------------
        uint8_t _ThisChar[2 + 1] = {0};
        _GetThisChar(inputUtf8String, i, _ThisChar);
        //------------------------------------------------------------------------------------------------
        if (strlen((const char *)((uint8_t*)_ThisChar)) == 1) {
            outputIranSyatemString[outputIranSyatemStringIndex - 1] = _ThisChar[0];
            continue;
        }
        //------------------------------------------------------------------------------------------------
        uint8_t _BeforeChar[2 + 1] = {0};
        uint8_t _AfterChar[2 + 1] = {0};
        _GetBeforeChar(inputUtf8String, i, _BeforeChar);
        if (strlen((const char *)((uint8_t*)_ThisChar)) == 1) {
            _GetAfterChar(inputUtf8String, i, _AfterChar);
        } else {
            _GetAfterChar(inputUtf8String, i + 1, _AfterChar);
        }
        //------------------------------------------------------------------------------------------------
        bool _BeGhabliMichasbe = _CharIsInBeforeChasban(_BeforeChar);
        bool _BeBaediMichasbe = _CharIsInAfterChasban(_AfterChar);
        //------------------------------------------------------------------------------------------------
        if (strlen((const char *)((uint8_t*)_ThisChar)) == 2) {
            i++;
        }
        //------------------------------------------------------------------------------------------------
        {
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xD8\xA2") == 0) {  // آ
                outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0x8D;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xD8\xA7") == 0) {  // ا
                if (_BeGhabliMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0x91;
                else
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0x90;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xd8\xa8") == 0) {  // ب
                if (_BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0x93;
                else
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0x92;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xd9\xbe") == 0) {  // پ
                if (_BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0x95;
                else
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0x94;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xd8\xaa") == 0) {  // ت
                if (_BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0x97;
                else
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0x96;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xd8\xab") == 0) {  // ث
                if (_BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0x99;
                else
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0x98;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xd8\xac") == 0) {  // ج
                if (_BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0x9B;
                else
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0x9A;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xda\x86") == 0) {  // چ
                if (_BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0x9D;
                else
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0x9C;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xd8\xad") == 0) {  // ح
                if (_BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0x9F;
                else
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0x9E;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xd8\xae") == 0) {  // خ
                if (_BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xA1;
                else
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xA0;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xd8\xaf") == 0) {  // د
                outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xA2;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xd8\xb0") == 0) {  // ذ
                outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xA3;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xd8\xb1") == 0) {  // ر
                outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xA4;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xd8\xb2") == 0) {  // ز
                outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xA5;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xda\x98") == 0) {  // ژ
                outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xA6;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xd8\xb3") == 0) {  // س
                if (_BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xA8;
                else
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xA7;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xd8\xb4") == 0) {  // ش
                if (_BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xAA;
                else
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xA9;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xd8\xb5") == 0) {  // ص
                if (_BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xAC;
                else
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xAB;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xd8\xb6") == 0) {  // ض
                if (_BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xAE;
                else
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xAD;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xd8\xb7") == 0) {  // ط
                outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xAF;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xd8\xb8") == 0) {  // ظ
                outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xE0;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xd8\xb9") == 0) {  // ع
                if (!_BeGhabliMichasbe && _BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xE4;
                if (_BeGhabliMichasbe && _BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xE3;
                if (_BeGhabliMichasbe && !_BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xE2;
                if (!_BeGhabliMichasbe && !_BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xE1;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xd8\xba") == 0) {  // غ
                if (!_BeGhabliMichasbe && _BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xE8;
                if (_BeGhabliMichasbe && _BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xE7;
                if (_BeGhabliMichasbe && !_BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xE6;
                if (!_BeGhabliMichasbe && !_BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xE5;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xd9\x81") == 0) {  // ف
                if (_BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xEA;
                else
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xE9;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xd9\x82") == 0) {  // ق
                if (_BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xEC;
                else
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xEB;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xda\xa9") == 0) {  // ک
                if (_BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xEE;
                else
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xED;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xda\xaf") == 0) {  // گ
                if (_BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xF0;
                else
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xEF;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xd9\x84") == 0) {  // ل
                if (_BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xF3;
                else
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xF1;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xd9\x85") == 0) {  // م
                if (_BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xF5;
                else
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xF4;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xd9\x86") == 0) {  // ن
                if (_BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xF7;
                else
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xF6;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xd9\x88") == 0) {  // و
                outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xF8;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xd9\x87") == 0) {  // ه
                if (!_BeGhabliMichasbe && _BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xFB;
                if (_BeGhabliMichasbe && _BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xFA;
                if (_BeGhabliMichasbe && !_BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xF9;
                if (!_BeGhabliMichasbe && !_BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xF9;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xdb\x8c") == 0) {  // ی
                if (!_BeGhabliMichasbe && _BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xFE;
                if (_BeGhabliMichasbe && _BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xFE;
                if (_BeGhabliMichasbe && !_BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xFC;
                if (!_BeGhabliMichasbe && !_BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xFD;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xdb\x8c") == 0) {  // ی
                if (!_BeGhabliMichasbe && _BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0x8E;
                if (_BeGhabliMichasbe && _BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0x8E;
                if (_BeGhabliMichasbe && !_BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xC6;
                if (!_BeGhabliMichasbe && !_BeBaediMichasbe)
                    outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0xC7;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xd8\x8c") == 0) {  // ،
                outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0x8A;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xd8\xa1") == 0) {  // ء
                outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0x8F;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xd8\x9f") == 0) {  // ؟
                outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0x8C;
                continue;
            }
            if (strcmp((const char *)(((uint8_t*)_ThisChar)), "\xd8\x9b") == 0) {  //:
                outputIranSyatemString[outputIranSyatemStringIndex - 1] = ';';
                continue;
            }
            //==============for numbers==============
            if (strcmp((const char *)((uint8_t*)_ThisChar), "\xDB\xB0") == 0) {  // 0
                outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0x80;
                continue;
            }
            if (strcmp((const char *)((uint8_t*)_ThisChar), "\xDB\xB1") == 0) {  // 1
                outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0x81;
                continue;
            }
            if (strcmp((const char *)((uint8_t*)_ThisChar), "\xDB\xB2") == 0) {  // 2
                outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0x82;
                continue;
            }
            if (strcmp((const char *)((uint8_t*)_ThisChar), "\xDB\xB3") == 0) {  // 3
                outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0x83;
                continue;
            }
            if (strcmp((const char *)((uint8_t*)_ThisChar), "\xDB\xB4") == 0) {  // 4
                outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0x84;
                continue;
            }
            if (strcmp((const char *)((uint8_t*)_ThisChar), "\xDB\xB5") == 0) {  // 5
                outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0x85;
                continue;
            }
            if (strcmp((const char *)((uint8_t*)_ThisChar), "\xDB\xB6") == 0) {  // 6
                outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0x86;
                continue;
            }
            if (strcmp((const char *)((uint8_t*)_ThisChar), "\xDB\xB7") == 0) {  // 7
                outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0x87;
                continue;
            }
            if (strcmp((const char *)((uint8_t*)_ThisChar), "\xDB\xB8") == 0) {  // 8
                outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0x88;
                continue;
            }
            if (strcmp((const char *)((uint8_t*)_ThisChar), "\xDB\xB9") == 0) {  // 9
                outputIranSyatemString[outputIranSyatemStringIndex - 1] = 0x89;
                continue;
            }
            //==============for numbers==============
        }
    }
    //*(outputIranSyatemString + outputIranSyatemStringIndex )='\0';
    return outputIranSyatemString;
}

//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
// Example partial mapping from Iran System to Unicode
static uint32_t iranSystemToUnicode[] = {
    // Fill this array with actual Iran System to Unicode mappings.
    // Example partial mapping (hypothetical values for demonstration):
    // [0x20] = 0x0020, // Space
    // [0x80] = 0x0627, // Alef
    // [0x81] = 0x0628, // Beh

    [0x20] = 0x0020,  // Space

    // [0x80] = 0x0660,  // 0
    // [0x81] = 0x0661,  // 1
    // [0x82] = 0x0662,  // 2
    // [0x83] = 0x0663,  // 3
    // [0x84] = 0x0664,  // 4
    // [0x85] = 0x0665,  // 5
    // [0x86] = 0x0666,  // 6
    // [0x87] = 0x0667,  // 7
    // [0x88] = 0x0668,  // 8
    // [0x89] = 0x0669,  // 9

    [0x80] = 0x06F0,  // 0
    [0x81] = 0x06F1,  // 1
    [0x82] = 0x06F2,  // 2
    [0x83] = 0x06F3,  // 3
    [0x84] = 0x06F4,  // 4
    [0x85] = 0x06F5,  // 5
    [0x86] = 0x06F6,  // 6
    [0x87] = 0x06F7,  // 7
    [0x88] = 0x06F8,  // 8
    [0x89] = 0x06F9,  // 9

    [0x8A] = 0x060C,  // ،

    [0x8B] = 0x0640,  // -

    [0x8C] = 0x061F,  // ؟

    [0x8D] = 0x0627,  // Alef (ا)

    [0x8E] = 0x0627,  // Hamze (ئ)
    [0x8F] = 0x0627,  // Hamze (ئ)

    [0x90] = 0x0627,  // Alef (ا)
    [0x91] = 0x0627,  // Alef (ا)

    [0x92] = 0x0628,  // Be (ب)
    [0x93] = 0x0628,  // Be (ب)

    [0x94] = 0x067E,  // Pe (پ)
    [0x95] = 0x067E,  // Pe (پ)

    [0x96] = 0x062A,  // Te (ت)
    [0x97] = 0x062A,  // Te (ت)

    [0x98] = 0x062B,  // Se (ث)
    [0x99] = 0x062B,  // Se (ث)

    [0x9A] = 0x062C,  // Jim (ج)
    [0x9B] = 0x062C,  // Jim (ج)

    [0x9C] = 0x0686,  // Che (چ)
    [0x9D] = 0x0686,  // Che (چ)

    [0x9E] = 0x062D,  // He (ح)
    [0x9F] = 0x062D,  // He (ح)

    [0xA0] = 0x062E,  // Khe (خ)
    [0xA1] = 0x062E,  // Khe (خ)

    [0xA2] = 0x062F,  // Dal (د)

    [0xA3] = 0x0630,  // Zal (ذ)

    [0xA4] = 0x0631,  // Re (ر)

    [0xA5] = 0x0632,  // Ze (ز)

    [0xA6] = 0x0698,  // Je (ژ)

    [0xA7] = 0x0633,  // Sin (س)
    [0xA8] = 0x0633,  // Sin (س)

    [0xA9] = 0x0634,  // Shin (ش)
    [0xAA] = 0x0634,  // Shin (ش)

    [0xAB] = 0x0635,  // Sad (ص)
    [0xAC] = 0x0635,  // Sad (ص)

    [0xAD] = 0x0636,  // Zad (ض)
    [0xAE] = 0x0636,  // Zad (ض)

    [0xAF] = 0x0637,  // Ta (ط)

    [0xE0] = 0x0638,  // Za (ظ)

    [0xE1] = 0x0639,  // Ain (ع)
    [0xE2] = 0x0639,  // Ain (ع)
    [0xE3] = 0x0639,  // Ain (ع)
    [0xE4] = 0x0639,  // Ain (ع)

    [0xE5] = 0x063A,  // Ghain (غ)
    [0xE6] = 0x063A,  // Ghain (غ)
    [0xE7] = 0x063A,  // Ghain (غ)
    [0xE8] = 0x063A,  // Ghain (غ)

    [0xE9] = 0x0641,  // Fe (ف)
    [0xEA] = 0x0641,  // Fe (ف)

    [0xEB] = 0x0642,  // Ghaf (ق)
    [0xEC] = 0x0642,  // Ghaf (ق)

    [0xED] = 0x06A9,  // Kaf (ک)
    [0xEE] = 0x06A9,  // Kaf (ک)

    [0xEF] = 0x06AF,  // Gaf (گ)
    [0xF0] = 0x06AF,  // Gaf (گ)

    [0xF1] = 0x0644,  // Lam (ل)
    [0xF2] = 0x0644,  // Lam (ل)
    [0xF3] = 0x0644,  // Lam (ل)

    [0xF4] = 0x0645,  // Mim (م)
    [0xF5] = 0x0645,  // Mim (م)

    [0xF6] = 0x0646,  // Nun (ن)
    [0xF7] = 0x0646,  // Nun (ن)

    [0xF8] = 0x0648,  // Vav (و)

    [0xF9] = 0x0647,  // He (ه)
    [0xFA] = 0x0647,  // He (ه)
    [0xFB] = 0x0647,  // He (ه)

    [0xFC] = 0x06CC,  // Ye (ی)
    [0xFD] = 0x06CC,  // Ye (ی)
    [0xFE] = 0x06CC,  // Ye (ی)

    [0xff] = 0x0020,  // Space

};

static void utf8_encode(uint32_t codepoint, uint8_t* buffer, int32_t* length) {
    if (codepoint <= 0x7F) {
        buffer[0] = codepoint;
        *length = 1;
    } else if (codepoint <= 0x7FF) {
        buffer[0] = 0xC0 | (codepoint >> 6);
        buffer[1] = 0x80 | (codepoint & 0x3F);
        *length = 2;
    } else if (codepoint <= 0xFFFF) {
        buffer[0] = 0xE0 | (codepoint >> 12);
        buffer[1] = 0x80 | ((codepoint >> 6) & 0x3F);
        buffer[2] = 0x80 | (codepoint & 0x3F);
        *length = 3;
    } else if (codepoint <= 0x10FFFF) {
        buffer[0] = 0xF0 | (codepoint >> 18);
        buffer[1] = 0x80 | ((codepoint >> 12) & 0x3F);
        buffer[2] = 0x80 | ((codepoint >> 6) & 0x3F);
        buffer[3] = 0x80 | (codepoint & 0x3F);
        *length = 4;
    }
}

// uint8_t* encoding_iranSystemToUtf8(uint8_t* outputUtf8String, const uint8_t* const inputIranSystemString) {
//     if (!outputUtf8String || string_is_empty(inputIranSystemString)) {
//         return outputUtf8String ? outputUtf8String : NULL;
//     }
//     size_t inputIranSystemStringLength = string_length(inputIranSystemString);
//
//     uint8_t* utf8Ptr = outputUtf8String;
//     for (size_t i = 0; i < inputIranSystemStringLength; ++i) {
//         uint8_t iranSystemChar = inputIranSystemString[i];
//         uint32_t unicodeChar = iranSystemToUnicode[iranSystemChar];
//         uint8_t utf8Buffer[4] = {0};
//         int32_t utf8Len;
//         utf8_encode(unicodeChar, utf8Buffer, &utf8Len);
//
//         memcpy(utf8Ptr, utf8Buffer, utf8Len);
//         utf8Ptr += utf8Len;
//     }
//     *utf8Ptr = '\0';
//     return outputUtf8String;
// }

uint8_t* encoding_iranSystemToUtf8(uint8_t* outputUtf8String, size_t outputUtf8StringTotalCapacity, const uint8_t* const inputIranSystemString) {
    size_t inputIranSystemStringLength = 0;
//    if (ARRAY_IS_NOT_VALID(outputUtf8String, outputUtf8StringTotalCapacity) || ((inputIranSystemStringLength = string_length(inputIranSystemString)) == 0)) {
//        return outputUtf8String ? outputUtf8String : NULL;
//    }
    //-----------------------------------------------------------------------------
    memset(outputUtf8String, 0, outputUtf8StringTotalCapacity);
    outputUtf8StringTotalCapacity--;
    //-----------------------------------------------------------------------------
    uint8_t* utf8Ptr = outputUtf8String;
    for (size_t i = 0; i < inputIranSystemStringLength; ++i) {
        uint8_t iranSystemChar = inputIranSystemString[i];
        uint32_t unicodeChar = iranSystemToUnicode[iranSystemChar];
        uint8_t utf8Buffer[4] = {0};
        int32_t utf8Len;
        utf8_encode(unicodeChar, utf8Buffer, &utf8Len);
        if (outputUtf8StringTotalCapacity < utf8Len) {
            break;
        }

        memmove(utf8Ptr, utf8Buffer, utf8Len);
        utf8Ptr += utf8Len;
        outputUtf8StringTotalCapacity -= utf8Len;
    }
    *utf8Ptr = '\0';
    return outputUtf8String;
}
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================

char _cnvTable[] = {
    0x8D, 0xC2,
    0x8E, 0xC6,
    0x8F, 0xC1,
    0x90, 0xC7,
    0x91, 0xC7,
    0x92, 0xC8,
    0x93, 0xC8,
    0x94, 0x81,
    0x95, 0x81,
    0x96, 0xCA,
    0x97, 0xCA,
    0x98, 0xCB,
    0x99, 0xCB,
    0x9A, 0xCC,
    0x9B, 0xCC,
    0x9C, 0x8D,
    0x9D, 0x8D,
    0x9E, 0xCD,
    0x9F, 0xCD,
    0xA0, 0xCE,
    0xA1, 0xCE,
    0xA2, 0xCF,
    0xA3, 0xD0,
    0xA4, 0xD1,
    0xA5, 0xD2,
    0xA6, 0x8E,
    0xA7, 0xD3,
    0xA8, 0xD3,
    0xA9, 0xD4,
    0xAA, 0xD4,
    0xAB, 0xD5,
    0xAC, 0xD5,
    0xAD, 0xD6,
    0xAE, 0xD6,
    0xAF, 0xD8,
    0xE0, 0xD9,
    0xE1, 0xDA,
    0xE2, 0xDA,
    0xE3, 0xDA,
    0xE4, 0xDA,
    0xE5, 0xDB,
    0xE6, 0xDB,
    0xE7, 0xDB,
    0xE8, 0xDB,
    0xE9, 0xDD,
    0xEA, 0xDD,
    0xEB, 0xDE,
    0xEC, 0xDE,
    0xED, 0xDF,
    0xEE, 0xDF,
    0xEF, 0x90,
    0xF0, 0x90,
    0xF1, 0xE1,
    0xF2, 0xE1,
    0xF3, 0xE1,
    0xF4, 0xE3,
    0xF5, 0xE3,
    0xF6, 0xE4,
    0xF7, 0xE4,
    0xF8, 0xE6,
    0xF9, 0xE5,
    0xFA, 0xE5,
    0xFB, 0xE5,
    0xFC, 0xED,
    0xFD, 0xED,
    0xFE, 0xED,
    0x80, 0x30,
    0x81, 0x31,
    0x82, 0x32,
    0x83, 0x33,
    0x84, 0x34,
    0x85, 0x35,
    0x86, 0x36,
    0x87, 0x37,
    0x88, 0x38,
    0x89, 0x39,
    0x29, 0x28,
    0x29, 0x28,
    0x29, 0x28,
    '(', ')',
    ')', '('};

char cnv_Convert2Ascii(char c) {
    int i;
    for (i = 0; i < sizeof(_cnvTable) / 2; i++) {
        if (c == _cnvTable[i * 2 + 1])
            return _cnvTable[i * 2];
    }
    return c;
}
void cnv_Convert2AsciiS(char* szText, int nLen, int bRev) {
    int i, nScan = (nLen >= 0) ? nLen : strlen(szText);
    char szTemp[1024];
    strncpy(szTemp, szText, nScan);
    if (bRev) {
        for (i = 0; i < nScan; i++) {
            szTemp[i] = cnv_Convert2Ascii(szText[nScan - (i + 1)]);
        }
    } else {
        for (i = 0; i < nScan; i++) {
            szTemp[i] = cnv_Convert2Ascii(szText[i]);
        }
    }
    strncpy(szText, szTemp, nScan);
}

char cnv_Convert2PAXCP(char c) {
    int i;
    for (i = 0; i < sizeof(_cnvTable) / 2; i++) {
        if (c == _cnvTable[i * 2]) {
            return _cnvTable[i * 2 + 1];
        }
    }
    return c;
}

void cnv_Convert2PAXCPS(char* szText, int nLen, int bRev) {
    int i;
    int nScan = (nLen >= 0) ? nLen : strlen(szText);
    char szTemp[1024];

    strncpy(szTemp, szText, nScan);
    if (bRev) {
        for (i = 0; i < nScan; i++) {
            szTemp[i] = cnv_Convert2PAXCP(szText[nScan - (i + 1)]);
        }
        for (i = 0; i < nScan; i++) {
            szTemp[i] = cnv_Convert2PAXCP(szText[nScan - (i + 1)]);
        }
    } else {
        for (i = 0; i < nScan; i++) {
            szTemp[i] = cnv_Convert2PAXCP(szText[i]);
        }
    }
    strncpy(szText, szTemp, nScan);
}

//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
//============================================================================================================================================================================================================================
