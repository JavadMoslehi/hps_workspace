//#include "TagCurrencyTypeAmountTest.h"
//#include "uint8array.h"
//void tagCurrencyTypeAmount_parseByTagAndCurrency_test() {
//    uint8_t* inputAsciiString = "0001364C0000025878170002364D000007777777";
//    uint8_t* inputSearchTag1 = "0001";
//    uint8_t* inputSearchCurrency1 = "364";
//    uint8_t* inputSearchTag2 = "0002";
//    uint8_t* inputSearchCurrency2 = "364";
//    {
//        TagCurrencyTypeAmount tagCurrencyTypeAmount;
//        TagCurrencyTypeAmount* __this__ = &tagCurrencyTypeAmount;
//        // //==============================================================================================================
//
//        if (tagCurrencyTypeAmount_parseByTagAndCurrency(__this__, inputAsciiString, inputSearchTag1, inputSearchCurrency1)) {
//            uint8_t o[200] = {0};
//            tagCurrencyTypeAmount_toString(__this__, o, ARRAY_LENGTH(o), true);
////            debug_sendToFileStream(true, __FILE__, __func__, __LINE__, NULL, "o: %s", o);
//            tagCurrencyTypeAmount_toString(__this__, o, ARRAY_LENGTH(o), false);
////            debug_sendToFileStream(true, __FILE__, __func__, __LINE__, NULL, "o: %s", o);
//        }
//        if (tagCurrencyTypeAmount_parseByTagAndCurrency(__this__, inputAsciiString, inputSearchTag2, inputSearchCurrency2)) {
//            uint8_t o[200] = {0};
//            tagCurrencyTypeAmount_toString(__this__, o, ARRAY_LENGTH(o), true);
//            debug_sendToFileStream(true, __FILE__, __func__, __LINE__, NULL, "o: %s", o);
//            tagCurrencyTypeAmount_toString(__this__, o, ARRAY_LENGTH(o), false);
//            debug_sendToFileStream(true, __FILE__, __func__, __LINE__, NULL, "o: %s", o);
//        }
//    }
//}
//void tagCurrencyTypeAmountArray_parseByTagsAndCurrencysArrays_test() {
//    uint8_t* inputAsciiString = "0001364C0000025878170002364D000007777777";
//    uint8_t* inputSearchTags[] = {"0001", "0002"};
//    uint8_t* inputSearchCurrencies[] = {"364", "364"};
//    TagCurrencyTypeAmount tagCurrencyTypeAmountArray[10];
//    size_t tagCurrencyTypeAmountArrayLngth = tagCurrencyTypeAmountArray_parseByTagsAndCurrencysArrays(tagCurrencyTypeAmountArray, ARRAY_LENGTH(tagCurrencyTypeAmountArray), inputAsciiString, inputSearchTags, ARRAY_LENGTH(inputSearchTags), inputSearchCurrencies, ARRAY_LENGTH(inputSearchCurrencies));
//    for (size_t i = 0; i < tagCurrencyTypeAmountArrayLngth; i++) {
//        uint8_t string[100 + 1] = {0};
//        tagCurrencyTypeAmount_toString(&tagCurrencyTypeAmountArray[i], string, ARRAY_LENGTH(string), false);
//        debug_sendToFileStream(true, __FILE__, __func__, __LINE__, NULL, "%s", string);
//    }
//}
