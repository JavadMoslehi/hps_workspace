#include <mustbeorganized/BitParser.h>


static int bitParser_getBitNumberOfUint8(uint8_t input, uint8_t bitNumber) {
    typedef union {
        uint8_t data;
        struct {
            uint8_t bit0: 1;
            uint8_t bit1: 1;
            uint8_t bit2: 1;
            uint8_t bit3: 1;
            uint8_t bit4: 1;
            uint8_t bit5: 1;
            uint8_t bit6: 1;
            uint8_t bit7: 1;
        } bits;
    } Uint8BitParser;
    Uint8BitParser uint8BitParser = {.data = input};
    switch (bitNumber) {
        case 0:
            return uint8BitParser.bits.bit0;
        case 1:
            return uint8BitParser.bits.bit1;
        case 2:
            return uint8BitParser.bits.bit2;
        case 3:
            return uint8BitParser.bits.bit3;
        case 4:
            return uint8BitParser.bits.bit4;
        case 5:
            return uint8BitParser.bits.bit5;
        case 6:
            return uint8BitParser.bits.bit6;
        case 7:
            return uint8BitParser.bits.bit7;
        default:
            break;
    }
    return -1;
}
static int bitParser_getBitNumberOfUint16(uint16_t input, uint8_t bitNumber) {
    typedef union {
        uint16_t data;
        struct {
            uint16_t bit0: 1;
            uint16_t bit1: 1;
            uint16_t bit2: 1;
            uint16_t bit3: 1;
            uint16_t bit4: 1;
            uint16_t bit5: 1;
            uint16_t bit6: 1;
            uint16_t bit7: 1;
            uint16_t bit8: 1;
            uint16_t bit9: 1;
            uint16_t bit10: 1;
            uint16_t bit11: 1;
            uint16_t bit12: 1;
            uint16_t bit13: 1;
            uint16_t bit14: 1;
            uint16_t bit15: 1;
        } bits;
    } Uint16BitParser;
    Uint16BitParser uint16BitParser = {.data = input};
    switch (bitNumber) {
        case 0:
            return uint16BitParser.bits.bit0;
        case 1:
            return uint16BitParser.bits.bit1;
        case 2:
            return uint16BitParser.bits.bit2;
        case 3:
            return uint16BitParser.bits.bit3;
        case 4:
            return uint16BitParser.bits.bit4;
        case 5:
            return uint16BitParser.bits.bit5;
        case 6:
            return uint16BitParser.bits.bit6;
        case 7:
            return uint16BitParser.bits.bit7;
        case 8:
            return uint16BitParser.bits.bit8;
        case 9:
            return uint16BitParser.bits.bit9;
        case 10:
            return uint16BitParser.bits.bit10;
        case 11:
            return uint16BitParser.bits.bit11;
        case 12:
            return uint16BitParser.bits.bit12;
        case 13:
            return uint16BitParser.bits.bit13;
        case 14:
            return uint16BitParser.bits.bit14;
        case 15:
            return uint16BitParser.bits.bit15;
        default:
            break;
    }
    return -1;
}
static int bitParser_getBitNumberOfUint32(uint32_t input, uint8_t bitNumber) {
    typedef union {
        uint32_t data;
        struct {
            uint32_t bit0: 1;
            uint32_t bit1: 1;
            uint32_t bit2: 1;
            uint32_t bit3: 1;
            uint32_t bit4: 1;
            uint32_t bit5: 1;
            uint32_t bit6: 1;
            uint32_t bit7: 1;
            uint32_t bit8: 1;
            uint32_t bit9: 1;
            uint32_t bit10: 1;
            uint32_t bit11: 1;
            uint32_t bit12: 1;
            uint32_t bit13: 1;
            uint32_t bit14: 1;
            uint32_t bit15: 1;
            uint32_t bit16: 1;
            uint32_t bit17: 1;
            uint32_t bit18: 1;
            uint32_t bit19: 1;
            uint32_t bit20: 1;
            uint32_t bit21: 1;
            uint32_t bit22: 1;
            uint32_t bit23: 1;
            uint32_t bit24: 1;
            uint32_t bit25: 1;
            uint32_t bit26: 1;
            uint32_t bit27: 1;
            uint32_t bit28: 1;
            uint32_t bit29: 1;
            uint32_t bit30: 1;
            uint32_t bit31: 1;
        } bits;
    } Uint32BitParser;
    Uint32BitParser uint32BitParser = {.data = input};
    switch (bitNumber) {
        case 0: return uint32BitParser.bits.bit0;
        case 1: return uint32BitParser.bits.bit1;
        case 2: return uint32BitParser.bits.bit2;
        case 3: return uint32BitParser.bits.bit3;
        case 4: return uint32BitParser.bits.bit4;
        case 5: return uint32BitParser.bits.bit5;
        case 6: return uint32BitParser.bits.bit6;
        case 7: return uint32BitParser.bits.bit7;
        case 8: return uint32BitParser.bits.bit8;
        case 9: return uint32BitParser.bits.bit9;
        case 10: return uint32BitParser.bits.bit10;
        case 11: return uint32BitParser.bits.bit11;
        case 12: return uint32BitParser.bits.bit12;
        case 13: return uint32BitParser.bits.bit13;
        case 14: return uint32BitParser.bits.bit14;
        case 15: return uint32BitParser.bits.bit15;
        case 16: return uint32BitParser.bits.bit16;
        case 17: return uint32BitParser.bits.bit17;
        case 18: return uint32BitParser.bits.bit18;
        case 19: return uint32BitParser.bits.bit19;
        case 20: return uint32BitParser.bits.bit20;
        case 21: return uint32BitParser.bits.bit21;
        case 22: return uint32BitParser.bits.bit22;
        case 23: return uint32BitParser.bits.bit23;
        case 24: return uint32BitParser.bits.bit24;
        case 25: return uint32BitParser.bits.bit25;
        case 26: return uint32BitParser.bits.bit26;
        case 27: return uint32BitParser.bits.bit27;
        case 28: return uint32BitParser.bits.bit28;
        case 29: return uint32BitParser.bits.bit29;
        case 30: return uint32BitParser.bits.bit30;
        case 31: return uint32BitParser.bits.bit31;
        default:
            break;
    }
    return -1;
}
static int bitParser_getBitNumberOfUint64(uint64_t input, uint8_t bitNumber) {
    typedef union {
        uint64_t data;
        struct {
            uint64_t bit0: 1;
            uint64_t bit1: 1;
            uint64_t bit2: 1;
            uint64_t bit3: 1;
            uint64_t bit4: 1;
            uint64_t bit5: 1;
            uint64_t bit6: 1;
            uint64_t bit7: 1;
            uint64_t bit8: 1;
            uint64_t bit9: 1;
            uint64_t bit10: 1;
            uint64_t bit11: 1;
            uint64_t bit12: 1;
            uint64_t bit13: 1;
            uint64_t bit14: 1;
            uint64_t bit15: 1;
            uint64_t bit16: 1;
            uint64_t bit17: 1;
            uint64_t bit18: 1;
            uint64_t bit19: 1;
            uint64_t bit20: 1;
            uint64_t bit21: 1;
            uint64_t bit22: 1;
            uint64_t bit23: 1;
            uint64_t bit24: 1;
            uint64_t bit25: 1;
            uint64_t bit26: 1;
            uint64_t bit27: 1;
            uint64_t bit28: 1;
            uint64_t bit29: 1;
            uint64_t bit30: 1;
            uint64_t bit31: 1;
            uint64_t bit32: 1;
            uint64_t bit33: 1;
            uint64_t bit34: 1;
            uint64_t bit35: 1;
            uint64_t bit36: 1;
            uint64_t bit37: 1;
            uint64_t bit38: 1;
            uint64_t bit39: 1;
            uint64_t bit40: 1;
            uint64_t bit41: 1;
            uint64_t bit42: 1;
            uint64_t bit43: 1;
            uint64_t bit44: 1;
            uint64_t bit45: 1;
            uint64_t bit46: 1;
            uint64_t bit47: 1;
            uint64_t bit48: 1;
            uint64_t bit49: 1;
            uint64_t bit50: 1;
            uint64_t bit51: 1;
            uint64_t bit52: 1;
            uint64_t bit53: 1;
            uint64_t bit54: 1;
            uint64_t bit55: 1;
            uint64_t bit56: 1;
            uint64_t bit57: 1;
            uint64_t bit58: 1;
            uint64_t bit59: 1;
            uint64_t bit60: 1;
            uint64_t bit61: 1;
            uint64_t bit62: 1;
            uint64_t bit63: 1;
        } bits;
    } Uint64BitParser;
    Uint64BitParser uint64BitParser = {.data = input};
    switch (bitNumber) {
        case 0:  return uint64BitParser.bits.bit0;
        case 1:  return uint64BitParser.bits.bit1;
        case 2:  return uint64BitParser.bits.bit2;
        case 3:  return uint64BitParser.bits.bit3;
        case 4:  return uint64BitParser.bits.bit4;
        case 5:  return uint64BitParser.bits.bit5;
        case 6:  return uint64BitParser.bits.bit6;
        case 7:  return uint64BitParser.bits.bit7;
        case 8:  return uint64BitParser.bits.bit8;
        case 9:  return uint64BitParser.bits.bit9;
        case 10: return uint64BitParser.bits.bit10;
        case 11: return uint64BitParser.bits.bit11;
        case 12: return uint64BitParser.bits.bit12;
        case 13: return uint64BitParser.bits.bit13;
        case 14: return uint64BitParser.bits.bit14;
        case 15: return uint64BitParser.bits.bit15;
        case 16: return uint64BitParser.bits.bit16;
        case 17: return uint64BitParser.bits.bit17;
        case 18: return uint64BitParser.bits.bit18;
        case 19: return uint64BitParser.bits.bit19;
        case 20: return uint64BitParser.bits.bit20;
        case 21: return uint64BitParser.bits.bit21;
        case 22: return uint64BitParser.bits.bit22;
        case 23: return uint64BitParser.bits.bit23;
        case 24: return uint64BitParser.bits.bit24;
        case 25: return uint64BitParser.bits.bit25;
        case 26: return uint64BitParser.bits.bit26;
        case 27: return uint64BitParser.bits.bit27;
        case 28: return uint64BitParser.bits.bit28;
        case 29: return uint64BitParser.bits.bit29;
        case 30: return uint64BitParser.bits.bit30;
        case 31: return uint64BitParser.bits.bit31;
        case 32: return uint64BitParser.bits.bit32;
        case 33: return uint64BitParser.bits.bit33;
        case 34: return uint64BitParser.bits.bit34;
        case 35: return uint64BitParser.bits.bit35;
        case 36: return uint64BitParser.bits.bit36;
        case 37: return uint64BitParser.bits.bit37;
        case 38: return uint64BitParser.bits.bit38;
        case 39: return uint64BitParser.bits.bit39;
        case 40: return uint64BitParser.bits.bit40;
        case 41: return uint64BitParser.bits.bit41;
        case 42: return uint64BitParser.bits.bit42;
        case 43: return uint64BitParser.bits.bit43;
        case 44: return uint64BitParser.bits.bit44;
        case 45: return uint64BitParser.bits.bit45;
        case 46: return uint64BitParser.bits.bit46;
        case 47: return uint64BitParser.bits.bit47;
        case 48: return uint64BitParser.bits.bit48;
        case 49: return uint64BitParser.bits.bit49;
        case 50: return uint64BitParser.bits.bit50;
        case 51: return uint64BitParser.bits.bit51;
        case 52: return uint64BitParser.bits.bit52;
        case 53: return uint64BitParser.bits.bit53;
        case 54: return uint64BitParser.bits.bit54;
        case 55: return uint64BitParser.bits.bit55;
        case 56: return uint64BitParser.bits.bit56;
        case 57: return uint64BitParser.bits.bit57;
        case 58: return uint64BitParser.bits.bit58;
        case 59: return uint64BitParser.bits.bit59;
        case 60: return uint64BitParser.bits.bit60;
        case 61: return uint64BitParser.bits.bit61;
        case 62: return uint64BitParser.bits.bit62;
        case 63: return uint64BitParser.bits.bit63;
        default:
            break;
    }
    return -1;
}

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
int bitParser_getBitNumberOfUintType(void* input, uint64_t inputSize, uint8_t bitNumber) {
    switch (inputSize) {
        case sizeof(uint8_t): {
            uint8_t temporary = *((uint8_t *) (input));
            return bitParser_getBitNumberOfUint8(temporary, bitNumber);
        }
        case sizeof(uint16_t): {
            uint16_t temporary = *((uint16_t *) (input));
            return bitParser_getBitNumberOfUint16(temporary, bitNumber);
        }
        case sizeof(uint32_t): {
            uint32_t temporary = *((uint32_t *) (input));
            return bitParser_getBitNumberOfUint32(temporary, bitNumber);
        }
        case sizeof(uint64_t): {
            uint64_t temporary = *((uint64_t *) (input));
            return bitParser_getBitNumberOfUint64(temporary, bitNumber);
        }
        default:
            break;
    }
    return -2;

}
