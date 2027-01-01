#include <mustbeorganized/BitParserTest.h>

void bitParserTest_demo1() {
    fprintf(stdout, "============================================\n");
    {
        uint8_t input = 0b11110000;
        fprintf(stdout, "input1: %X\n", input);
        for (int i = 0; i < (sizeof(input) * 8); ++i) {
            fprintf(stdout, "bit number %d: %d\n", i, bitParser_getBitNumberOfUintType(&input, sizeof(input), i));
        }
    }
    fprintf(stdout, "============================================\n");
    {
        uint16_t input = 0b1111000011110000;
        fprintf(stdout, "input1: %X\n", input);
        for (int i = 0; i < (sizeof(input) * 8); ++i) {
            fprintf(stdout, "bit number %d: %d\n", i, bitParser_getBitNumberOfUintType(&input, sizeof(input), i));
        }
    }
    fprintf(stdout, "============================================\n");
    {
        uint32_t input = 0b11110000111100001111000011110000;
        fprintf(stdout, "input1: %X\n", input);
        for (int i = 0; i < (sizeof(input) * 8); ++i) {
            fprintf(stdout, "bit number %d: %d\n", i, bitParser_getBitNumberOfUintType(&input, sizeof(input), i));
        }
    }
    fprintf(stdout, "============================================\n");
    {
        uint64_t input = 0b1111000011110000111100001111000011110000111100001111000011110000;
        fprintf(stdout, "input1: %llX\n", (unsigned long long)(input));
        for (int i = 0; i < (sizeof(input) * 8); ++i) {
            fprintf(stdout, "bit number %d: %d\n", i, bitParser_getBitNumberOfUintType(&input, sizeof(input), i));
        }
    }
    fprintf(stdout, "============================================\n");
}
