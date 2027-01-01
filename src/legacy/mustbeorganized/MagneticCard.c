#include <mustbeorganized/MagneticCard.h>
#include "uint8array.h"
uint8_t* magneticCard_getCardNumberByTrack2(uint8_t outputCardNumbr[], size_t outputCardNumbrTotalCapacity, uint8_t* inputTrack2) {
//    if ((ARRAY_IS_NOT_VALID(outputCardNumbr, outputCardNumbrTotalCapacity) || ARRAY_LENGTH_IS_LESS_THAN(outputCardNumbrTotalCapacity - 1, MAGNETIC_CARD_MAXIMUM_LENGTH_OF_PAN)) || (string_length(inputTrack2) < MAGNETIC_CARD_MINIMUM_LENGTH_OF_PAN)) {
//        return outputCardNumbr ? outputCardNumbr : NULL;
//    }
    uint8_t speractors[] = {'=', 'D'};
    size_t length = 0;
    for (size_t i = 0; i < ARRAY_LENGTH(speractors); i++) {
        int64_t index = -1;
        if (((index = string_index_Of_character(inputTrack2, speractors[i])) != -1) && ((MAGNETIC_CARD_MINIMUM_LENGTH_OF_PAN <= ((int64_t)index)) && (((int64_t)index) <= MAGNETIC_CARD_MAXIMUM_LENGTH_OF_PAN))) {
            length = index;
            break;
        }
    }
    memset(outputCardNumbr, 0, outputCardNumbrTotalCapacity);
    strncpy((char *)(outputCardNumbr), (const char *)(inputTrack2), length);
    return outputCardNumbr;
}
uint8_t* magneticCard_getExpireDateByTrack2(uint8_t* outputExpireDate, size_t outputExpireDateTotalCapacity, uint8_t* inputTrack2) {
//    if ((ARRAY_IS_NOT_VALID(outputExpireDate, outputExpireDateTotalCapacity) ||        ARRAY_LENGTH_IS_LESS_THAN(outputExpireDateTotalCapacity - 1, MAGNETIC_CARD_LENGTH_OF_EXPIRE_DATE)) ||        string_is_empty(inputTrack2)) {
//        return outputExpireDate ? outputExpireDate : NULL;
//    }
    uint8_t outputCardNumber[MAGNETIC_CARD_MAXIMUM_LENGTH_OF_PAN + 1] = {0};
    magneticCard_getCardNumberByTrack2(outputCardNumber, ARRAY_LENGTH(outputCardNumber), inputTrack2);
    memset(outputExpireDate, 0, outputExpireDateTotalCapacity);
    strncpy((char *)(outputExpireDate), (const char *)(inputTrack2 + string_length(outputCardNumber) + 1), MAGNETIC_CARD_LENGTH_OF_EXPIRE_DATE);
    outputExpireDate[MAGNETIC_CARD_LENGTH_OF_EXPIRE_DATE] = '\0';
    return outputExpireDate;
}
uint8_t* magneticCard_getBinByCardNumber(uint8_t* outputBin, size_t outputBinTotalCapacity, uint8_t* inputCardNumber) {
//    if (ARRAY_IS_NOT_VALID(outputBin, outputBinTotalCapacity) || ARRAY_LENGTH_IS_LESS_THAN(outputBinTotalCapacity - 1, MAGNETIC_CARD_LENGTH_OF_BINS) || string_length(inputCardNumber) < MAGNETIC_CARD_MINIMUM_LENGTH_OF_PAN) {
//        return outputBin ? outputBin : NULL;
//    }
    string_copy_range(outputBin, ARRAY_LENGTH(outputBin), inputCardNumber, 0, MAGNETIC_CARD_LENGTH_OF_BINS);
    return outputBin;
}
uint8_t* magneticCard_getBinByTrack2(uint8_t* outputBin, size_t outputBinTotalCapacity, uint8_t* inputTrack2) {
    uint8_t cardNumber[MAGNETIC_CARD_MAXIMUM_LENGTH_OF_PAN + 1] = {0};
    magneticCard_getCardNumberByTrack2(cardNumber, ARRAY_LENGTH(cardNumber), inputTrack2);
    return magneticCard_getBinByCardNumber(outputBin, outputBinTotalCapacity, cardNumber);
}
