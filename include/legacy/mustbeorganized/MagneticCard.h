#ifndef _MAGNETICCARD_H
#define _MAGNETICCARD_H

// #include <stdbool.h>
// #include <stdint.h>
// #include <string>
#include "utils/strutils.h"
#define MAGNETIC_CARD_MINIMUM_LENGTH_OF_PAN (16)
#define MAGNETIC_CARD_MAXIMUM_LENGTH_OF_PAN (19)

#define MAGNETIC_CARD_LENGTH_OF_EXPIRE_DATE (4)
#define MAGNETIC_CARD_LENGTH_OF_BINS (6)

uint8_t* magneticCard_getCardNumberByTrack2(uint8_t outputCardNumbr[], size_t outputCardNumbrTotalCapacity, uint8_t* inputTrack2) ;
uint8_t* magneticCard_getExpireDateByTrack2(uint8_t* outputExpireDate, size_t outputExpireDateTotalCapacity, uint8_t* inputTrack2) ;
uint8_t* magneticCard_getBinByCardNumber(uint8_t* outputBin, size_t outputBinTotalCapacity, uint8_t* inputCardNumber) ;
uint8_t* magneticCard_getBinByTrack2(uint8_t* outputBin, size_t outputBinTotalCapacity, uint8_t* inputTrack2) ;



#endif