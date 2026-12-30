#ifndef _ENCODING_H
#define _ENCODING_H


#include <stdint.h>
#include <stdbool.h>

#include "utils/strutils.h"



uint8_t* encoding_utf8ToIranSystem(uint8_t* outputIranSyatemString, size_t outputIranSyatemStringTotalCapacity, uint8_t* inputUtf8String) ;

uint8_t* encoding_iranSystemToUtf8(uint8_t* outputUtf8String, size_t outputUtf8StringTotalCapacity, const uint8_t* const inputIranSystemString) ;








#endif