#include <bool.h>
#include "../../../tests/testframwork/test_framework.h"

/* ============================================================
 * Test: bool_to_string
 * ============================================================ */
TEST(test_bool_to_string)
{
    ASSERT_STR_EQ((char*)bool_to_string(true),  "true");
    ASSERT_STR_EQ((char*)bool_to_string(false), "false");
}

/* ============================================================
 * Test: bool_to_char
 * ============================================================ */
TEST(test_bool_to_char)
{
    ASSERT_EQ(bool_to_char(true),  '1');
    ASSERT_EQ(bool_to_char(false), '0');
}

/* ============================================================
 * Test: bool_to_byte
 * ============================================================ */
TEST(test_bool_to_byte)
{
    ASSERT_EQ(bool_to_byte(true),  1u);
    ASSERT_EQ(bool_to_byte(false), 0u);
}

/* ============================================================
 * Test: bool_to_int
 * ============================================================ */
TEST(test_bool_to_int)
{
    ASSERT_EQ(bool_to_int(true),  1);
    ASSERT_EQ(bool_to_int(false), 0);
}

/* ============================================================
 * Test: bool_from_string
 * ============================================================ */
TEST(test_bool_from_string)
{
    ASSERT_TRUE(bool_from_string((uint8_t*)"true"));
    ASSERT_TRUE(bool_from_string((uint8_t*)"True"));
    ASSERT_TRUE(bool_from_string((uint8_t*)"TRUE"));

    ASSERT_TRUE(bool_from_string((uint8_t*)"yes"));
    ASSERT_TRUE(bool_from_string((uint8_t*)"YES"));

    ASSERT_TRUE(bool_from_string((uint8_t*)"on"));
    ASSERT_TRUE(bool_from_string((uint8_t*)"ON"));

    ASSERT_TRUE(bool_from_string((uint8_t*)"1"));

    ASSERT_TRUE(bool_from_string((uint8_t*)"  true"));
    ASSERT_TRUE(bool_from_string((uint8_t*)"\t yes"));

    /* false cases */
    ASSERT_FALSE(bool_from_string((uint8_t*)"false"));
    ASSERT_FALSE(bool_from_string((uint8_t*)"0"));
    ASSERT_FALSE(bool_from_string((uint8_t*)"off"));
    ASSERT_FALSE(bool_from_string((uint8_t*)"no"));
    ASSERT_FALSE(bool_from_string((uint8_t*)"xyz"));
    ASSERT_FALSE(bool_from_string((uint8_t*)""));
    ASSERT_FALSE(bool_from_string(NULL));
}

/* ============================================================
 * Test: bool_from_char
 * ============================================================ */
TEST(test_bool_from_char)
{
    ASSERT_TRUE(bool_from_char('1'));
    ASSERT_TRUE(bool_from_char('t'));
    ASSERT_TRUE(bool_from_char('T'));
    ASSERT_TRUE(bool_from_char('y'));
    ASSERT_TRUE(bool_from_char('Y'));

    ASSERT_FALSE(bool_from_char('0'));
    ASSERT_FALSE(bool_from_char('f'));
    ASSERT_FALSE(bool_from_char('n'));
    ASSERT_FALSE(bool_from_char('X'));
}

/* ============================================================
 * Test: bool_from_byte
 * ============================================================ */
TEST(test_bool_from_byte)
{
    ASSERT_TRUE(bool_from_byte(5));
    ASSERT_TRUE(bool_from_byte(255));
    ASSERT_TRUE(bool_from_byte(1));

    ASSERT_FALSE(bool_from_byte(0));
}

/* ============================================================
 * Test: bool_from_int
 * ============================================================ */
TEST(test_bool_from_int)
{
    ASSERT_TRUE(bool_from_int(1));
    ASSERT_TRUE(bool_from_int(12345));
    ASSERT_TRUE(bool_from_int(-55));

    ASSERT_FALSE(bool_from_int(0));
}
