
#include "char.h"
#include "../../../tests/testframwork/test_framework.h"

/* ============================================================
 * TEST 1 — Binary, Octal, Decimal
 * ============================================================ */
TEST(test_char_numeric_classes)
{
    ASSERT_TRUE(char_is_binary('0'));
    ASSERT_TRUE(char_is_binary('1'));
    ASSERT_FALSE(char_is_binary('2'));

    for (char c = '0'; c <= '7'; c++)
        ASSERT_TRUE(char_is_octal(c));
    ASSERT_FALSE(char_is_octal('8'));
    ASSERT_FALSE(char_is_octal('9'));

    for (char c = '0'; c <= '9'; c++)
        ASSERT_TRUE(char_is_decimal(c));
    ASSERT_FALSE(char_is_decimal('A'));
}

/* ============================================================
 * TEST 2 — Hex lower / upper / combined
 * ============================================================ */
TEST(test_char_hex_classes)
{
    ASSERT_TRUE(char_is_hex_lower('a'));
    ASSERT_TRUE(char_is_hex_lower('f'));
    ASSERT_FALSE(char_is_hex_lower('g'));

    ASSERT_TRUE(char_is_hex_upper('A'));
    ASSERT_TRUE(char_is_hex_upper('F'));
    ASSERT_FALSE(char_is_hex_upper('G'));

    /* combined */
    ASSERT_TRUE(char_is_hex('0'));
    ASSERT_TRUE(char_is_hex('9'));
    ASSERT_TRUE(char_is_hex('A'));
    ASSERT_TRUE(char_is_hex('f'));
    ASSERT_FALSE(char_is_hex('z'));
}

/* ============================================================
 * TEST 3 — Alpha, alphanumeric
 * ============================================================ */
TEST(test_char_alpha_classes)
{
    ASSERT_TRUE(char_is_alpha_lower('a'));
    ASSERT_TRUE(char_is_alpha_lower('z'));
    ASSERT_FALSE(char_is_alpha_lower('A'));

    ASSERT_TRUE(char_is_alpha_upper('A'));
    ASSERT_TRUE(char_is_alpha_upper('Z'));
    ASSERT_FALSE(char_is_alpha_upper('a'));

    ASSERT_TRUE(char_is_alpha('a'));
    ASSERT_TRUE(char_is_alpha('Z'));
    ASSERT_FALSE(char_is_alpha('1'));

    ASSERT_TRUE(char_is_alphanumeric('a'));
    ASSERT_TRUE(char_is_alphanumeric('Z'));
    ASSERT_TRUE(char_is_alphanumeric('7'));
    ASSERT_FALSE(char_is_alphanumeric('$'));
}

/* ============================================================
 * TEST 4 — Whitespace
 * ============================================================ */
TEST(test_char_whitespace)
{
    ASSERT_TRUE(char_is_whitespace(' '));
    ASSERT_TRUE(char_is_whitespace('\n'));
    ASSERT_TRUE(char_is_whitespace('\r'));
    ASSERT_TRUE(char_is_whitespace('\f'));
    ASSERT_TRUE(char_is_whitespace('\v'));
    ASSERT_TRUE(char_is_whitespace('\t'));

    ASSERT_FALSE(char_is_whitespace('A'));
    ASSERT_FALSE(char_is_whitespace('1'));
}

/* ============================================================
 * TEST 5 — Printable & Control chars
 * ============================================================ */
TEST(test_char_printable_control)
{
    ASSERT_TRUE(char_is_printable('A'));
    ASSERT_TRUE(char_is_printable('z'));
    ASSERT_TRUE(char_is_printable('~'));
    ASSERT_TRUE(char_is_printable(' '));

    ASSERT_FALSE(char_is_printable('\n'));
    ASSERT_FALSE(char_is_printable('\0'));
    ASSERT_FALSE(char_is_printable(127));

    ASSERT_TRUE(char_is_control('\0'));
    ASSERT_TRUE(char_is_control('\n'));
    ASSERT_TRUE(char_is_control(127));
    ASSERT_FALSE(char_is_control('A'));
}

/* ============================================================
 * TEST 6 — Case conversion
 * ============================================================ */
TEST(test_char_case_conversion)
{
    ASSERT_EQ(char_to_lower('A'), 'a');
    ASSERT_EQ(char_to_lower('Z'), 'z');
    ASSERT_EQ(char_to_lower('a'), 'a'); // unchanged
    ASSERT_EQ(char_to_lower('1'), '1');

    ASSERT_EQ(char_to_upper('a'), 'A');
    ASSERT_EQ(char_to_upper('z'), 'Z');
    ASSERT_EQ(char_to_upper('A'), 'A'); // unchanged
    ASSERT_EQ(char_to_upper('!'), '!');
}

/* ============================================================
 * TEST 7 — Hex char → nibble
 * ============================================================ */
TEST(test_char_hex_to_nibble)
{
    ASSERT_EQ(char_hex_to_nibble('0'), 0);
    ASSERT_EQ(char_hex_to_nibble('9'), 9);
    ASSERT_EQ(char_hex_to_nibble('a'), 10);
    ASSERT_EQ(char_hex_to_nibble('f'), 15);
    ASSERT_EQ(char_hex_to_nibble('A'), 10);
    ASSERT_EQ(char_hex_to_nibble('F'), 15);

    ASSERT_EQ(char_hex_to_nibble('G'), -1);
    ASSERT_EQ(char_hex_to_nibble(' '), -1);
}

/* ============================================================
 * TEST 8 — nibble → hex chars (lowercase & uppercase)
 * ============================================================ */
TEST(test_char_nibble_to_hex)
{
    ASSERT_EQ(char_nibble_to_hex_lower(0x0), '0');
    ASSERT_EQ(char_nibble_to_hex_lower(0xA), 'a');
    ASSERT_EQ(char_nibble_to_hex_lower(0xF), 'f');

    ASSERT_EQ(char_nibble_to_hex_upper(0x0), '0');
    ASSERT_EQ(char_nibble_to_hex_upper(0xA), 'A');
    ASSERT_EQ(char_nibble_to_hex_upper(0xF), 'F');

    /* masking works */
    ASSERT_EQ(char_nibble_to_hex_lower(0x1F), 'f');
    ASSERT_EQ(char_nibble_to_hex_upper(0x2A), 'A');
}

/* ============================================================
 * TEST 9 — Extra helpers
 * ============================================================ */
TEST(test_char_helpers)
{
    ASSERT_TRUE(char_is_sign('+'));
    ASSERT_TRUE(char_is_sign('-'));
    ASSERT_FALSE(char_is_sign('*'));

    ASSERT_TRUE(char_is_path_separator('/'));
    ASSERT_TRUE(char_is_path_separator('\\'));
    ASSERT_FALSE(char_is_path_separator('|'));

    ASSERT_TRUE(char_is_line_ending('\n'));
    ASSERT_TRUE(char_is_line_ending('\r'));
    ASSERT_FALSE(char_is_line_ending('A'));
}
