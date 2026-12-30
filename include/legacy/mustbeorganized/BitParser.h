#ifndef _BITPARSER_H
#define _BITPARSER_H

#include <stdint.h>


/*
 * input: can be uint8_t or uint16_t or uint32_t or uint64_t
 * inputSize: is sizeof input based on bytes
 * bitNumber: is bit number that caller want to know
 * returnValue:
 *              if >= 0: is answered
 *              if < 0:
 *                      -1 means bitNumber is out of bound
 *                      -2 means input is not from uint8_t or uint16_t or uint32_t or uint64_t
 */
int bitParser_getBitNumberOfUintType(void* input, uint64_t inputSize, uint8_t bitNumber);


#endif