#include "byte.h"
#include "../../../tests/testframwork/test_framework.h"

/* ============================================================
 * Test: byte_is_nibble
 * ============================================================ */
TEST(test_byte_is_nibble)
{
    for (uint8_t i=0; i<=15; i++)
        ASSERT_TRUE(byte_is_nibble(i));

    ASSERT_FALSE(byte_is_nibble(16));
    ASSERT_FALSE(byte_is_nibble(0xFF));
}

/* ============================================================
 * Test: hex / decimal / binary / octal chars
 * ============================================================ */
TEST(test_byte_char_classification)
{
    ASSERT_TRUE(byte_is_hex_char('0'));
    ASSERT_TRUE(byte_is_hex_char('9'));
    ASSERT_TRUE(byte_is_hex_char('A'));
    ASSERT_TRUE(byte_is_hex_char('F'));
    ASSERT_TRUE(byte_is_hex_char('a'));
    ASSERT_TRUE(byte_is_hex_char('f'));

    ASSERT_FALSE(byte_is_hex_char('G'));
    ASSERT_FALSE(byte_is_hex_char('z'));

    ASSERT_TRUE(byte_is_decimal_char('5'));
    ASSERT_FALSE(byte_is_decimal_char('x'));

    ASSERT_TRUE(byte_is_binary_char('0'));
    ASSERT_TRUE(byte_is_binary_char('1'));
    ASSERT_FALSE(byte_is_binary_char('2'));

    ASSERT_TRUE(byte_is_octal_char('7'));
    ASSERT_FALSE(byte_is_octal_char('8'));
}

/* ============================================================
 * Test: hex char → nibble, nibble → hex char
 * ============================================================ */
TEST(test_byte_hex_conversion)
{
    ASSERT_EQ(byte_hex_char_to_nibble('0'), 0);
    ASSERT_EQ(byte_hex_char_to_nibble('9'), 9);
    ASSERT_EQ(byte_hex_char_to_nibble('A'), 10);
    ASSERT_EQ(byte_hex_char_to_nibble('F'), 15);
    ASSERT_EQ(byte_hex_char_to_nibble('a'), 10);
    ASSERT_EQ(byte_hex_char_to_nibble('f'), 15);

    ASSERT_EQ(byte_hex_char_to_nibble('Z'), 0x10);

    ASSERT_EQ(byte_nibble_to_hex_char(0, true),  '0');
    ASSERT_EQ(byte_nibble_to_hex_char(9, true),  '9');
    ASSERT_EQ(byte_nibble_to_hex_char(10, true), 'A');
    ASSERT_EQ(byte_nibble_to_hex_char(15, true), 'F');

    ASSERT_EQ(byte_nibble_to_hex_char(10, false), 'a');
    ASSERT_EQ(byte_nibble_to_hex_char(15, false), 'f');

    ASSERT_EQ(byte_nibble_to_hex_char(99, true), '?');
}

/* ============================================================
 * Test: nibble get/set
 * ============================================================ */
TEST(test_byte_nibbles)
{
    uint8_t v = 0xAB;

    ASSERT_EQ(byte_get_left_nibble(v),  0x0A);
    ASSERT_EQ(byte_get_right_nibble(v), 0x0B);

    v = 0x00;
    byte_set_left_nibble(&v, 0x05);
    ASSERT_EQ(v, 0x50);

    byte_set_right_nibble(&v, 0x03);
    ASSERT_EQ(v, 0x53);

    byte_set_nibbles(&v, 0x0C, 0x0D);
    ASSERT_EQ(v, 0xCD);
}

/* ============================================================
 * Test: byte swap
 * ============================================================ */
TEST(test_byte_swap)
{
    uint8_t a = 10, b = 20;
    byte_swap(&a, &b);

    ASSERT_EQ(a, 20);
    ASSERT_EQ(b, 10);

    /* Swap with same pointer — must NOT crash */
    byte_swap(&a, &a);
    ASSERT_EQ(a, 20);
}

/* ============================================================
 * Test: reverse bits
 * ============================================================ */
TEST(test_byte_reverse_bits)
{
    ASSERT_EQ(byte_reverse_bits(0b00000001), 0b10000000);
    ASSERT_EQ(byte_reverse_bits(0b11110000), 0b00001111);
    ASSERT_EQ(byte_reverse_bits(0b10100000), 0b00000101);
    ASSERT_EQ(byte_reverse_bits(0b01010101), 0b10101010);
}

/* ============================================================
 * Test: byte_from_hex_str & byte_to_hex_str
 * ============================================================ */
TEST(test_byte_hex_string_conversion)
{
    ASSERT_EQ(byte_from_hex_str("00"), 0x00);
    ASSERT_EQ(byte_from_hex_str("0A"), 0x0A);
    ASSERT_EQ(byte_from_hex_str("FF"), 0xFF);
    ASSERT_EQ(byte_from_hex_str("af"), 0xAF);

    ASSERT_EQ(byte_from_hex_str(NULL), 0);
    ASSERT_EQ(byte_from_hex_str("A"),  0);

    char out[2];

    byte_to_hex_str(0xAF, out, true);
    ASSERT_STRN_EQ(out, "AF", 2);

    byte_to_hex_str(0xAF, out, false);
    ASSERT_STRN_EQ(out, "af", 2);
}

/* ============================================================
 * Test: byte_from_two_hex_chars
 * ============================================================ */
TEST(test_byte_from_two_hex_chars)
{
    ASSERT_EQ(byte_from_two_hex_chars('A','F'), 0xAF);
    ASSERT_EQ(byte_from_two_hex_chars('0','0'), 0x00);
    ASSERT_EQ(byte_from_two_hex_chars('f','f'), 0xFF);
}
