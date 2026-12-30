#include "stringbuilder.h"
#include "../../../tests/testframwork/test_framework.h"


/* ======================================================================
 * Helper macro
 * ====================================================================== */
#define ASSERT_SB_EQ(sb, expected) \
    ASSERT_STR_EQ((char*)stringbuilder_data(sb), expected); \
    ASSERT_EQ(stringbuilder_length(sb), strlen(expected));


/* ======================================================================
 * TEST 1 — init / init_with_capacity
 * ====================================================================== */
TEST(test_stringbuilder_init)
{
    stringbuilder_t sb;
    stringbuilder_init(&sb);

    ASSERT_EQ(stringbuilder_length(&sb), 0);
    ASSERT_EQ(stringbuilder_capacity(&sb), 0);
    ASSERT_NULL(sb.data);

    bool ok = stringbuilder_init_with_capacity(&sb, 32);
    ASSERT_TRUE(ok);
    ASSERT_NOT_NULL(sb.data);
    ASSERT_EQ(stringbuilder_capacity(&sb), 32);
    ASSERT_STR_EQ((char*)sb.data, "");

    stringbuilder_free(&sb);
}


/* ======================================================================
 * TEST 2 — append_bytes + auto-grow
 * ====================================================================== */
TEST(test_stringbuilder_append_bytes)
{
    stringbuilder_t sb;
    stringbuilder_init(&sb);

    uint8_t a[] = {'A','B','C'};
    uint8_t b[] = {'D','E','F','G'};

    ASSERT_TRUE(stringbuilder_append_bytes(&sb, a, sizeof(a)));
    ASSERT_SB_EQ(&sb, "ABC");

    ASSERT_TRUE(stringbuilder_append_bytes(&sb, b, sizeof(b)));
    ASSERT_SB_EQ(&sb, "ABCDEFG");

    ASSERT_TRUE(stringbuilder_capacity(&sb) >= stringbuilder_length(&sb));

    stringbuilder_free(&sb);
}


/* ======================================================================
 * TEST 3 — append_char
 * ====================================================================== */
TEST(test_stringbuilder_append_char)
{
    stringbuilder_t sb;
    stringbuilder_init(&sb);

    ASSERT_TRUE(stringbuilder_append_char(&sb, 'X'));
    ASSERT_TRUE(stringbuilder_append_char(&sb, 'Y'));
    ASSERT_TRUE(stringbuilder_append_char(&sb, 'Z'));

    ASSERT_SB_EQ(&sb, "XYZ");

    stringbuilder_free(&sb);
}


/* ======================================================================
 * TEST 4 — append_cstr / append_u8str
 * ====================================================================== */
TEST(test_stringbuilder_append_strings)
{
    stringbuilder_t sb;
    stringbuilder_init(&sb);

    ASSERT_TRUE(stringbuilder_append_cstr(&sb, "Hello"));
    ASSERT_TRUE(stringbuilder_append_u8str(&sb, (uint8_t*)"World"));

    ASSERT_SB_EQ(&sb, "HelloWorld");

    stringbuilder_free(&sb);
}


/* ======================================================================
 * TEST 5 — append_format / vformat
 * ====================================================================== */
TEST(test_stringbuilder_append_format)
{
    stringbuilder_t sb;
    stringbuilder_init(&sb);

    ASSERT_TRUE(stringbuilder_append_format(&sb, "%d + %d = %d", 2, 3, 5));

    ASSERT_SB_EQ(&sb, "2 + 3 = 5");

    stringbuilder_free(&sb);
}


/* ======================================================================
 * TEST 6 — append integers / double / bool
 * ====================================================================== */
TEST(test_stringbuilder_append_numbers)
{
    stringbuilder_t sb;
    stringbuilder_init(&sb);

    ASSERT_TRUE(stringbuilder_append_int32(&sb, -12));
    ASSERT_TRUE(stringbuilder_append_char(&sb, ','));

    ASSERT_TRUE(stringbuilder_append_uint32(&sb, 55));
    ASSERT_TRUE(stringbuilder_append_char(&sb, ','));

    ASSERT_TRUE(stringbuilder_append_int64(&sb, -99999));
    ASSERT_TRUE(stringbuilder_append_char(&sb, ','));

    ASSERT_TRUE(stringbuilder_append_uint64(&sb, 99999));
    ASSERT_TRUE(stringbuilder_append_char(&sb, ','));

    ASSERT_TRUE(stringbuilder_append_double(&sb, 3.14));
    ASSERT_TRUE(stringbuilder_append_char(&sb, ','));

    ASSERT_TRUE(stringbuilder_append_bool(&sb, true));
    ASSERT_TRUE(stringbuilder_append_char(&sb, ','));

    ASSERT_TRUE(stringbuilder_append_bool(&sb, false));

    /* رشته خروجی باید دقیقاً این باشد (فرمت %f ماشین تست ۶ رقم اعشار دارد) */
    ASSERT_SB_EQ(&sb, "-12,55,-99999,99999,3.140000,true,false");

    stringbuilder_free(&sb);
}


/* ======================================================================
 * TEST 7 — append_quoted
 * ====================================================================== */
TEST(test_stringbuilder_append_quoted)
{
    stringbuilder_t sb;
    stringbuilder_init(&sb);

    ASSERT_TRUE(stringbuilder_append_quoted(&sb, "ABC"));
    ASSERT_SB_EQ(&sb, "\"ABC\"");

    stringbuilder_free(&sb);
}


/* ======================================================================
 * TEST 8 — append_json_escaped
 * ====================================================================== */
TEST(test_stringbuilder_append_json_escaped)
{
    stringbuilder_t sb;
    stringbuilder_init(&sb);

    const uint8_t *input = (uint8_t*)"A\"B\\C\nD\tE";

    ASSERT_TRUE(stringbuilder_append_json_escaped(&sb, input));

    ASSERT_SB_EQ(&sb, "A\\\"B\\\\C\\nD\\tE");

    stringbuilder_free(&sb);
}


/* ======================================================================
 * TEST 9 — clear
 * ====================================================================== */
TEST(test_stringbuilder_clear)
{
    stringbuilder_t sb;
    stringbuilder_init(&sb);

    stringbuilder_append_cstr(&sb, "TestData");

    ASSERT_EQ(stringbuilder_length(&sb), 8);

    stringbuilder_clear(&sb);

    ASSERT_EQ(stringbuilder_length(&sb), 0);
    ASSERT_STR_EQ((char*)sb.data, "");

    stringbuilder_free(&sb);
}


/* ======================================================================
 * TEST 10 — shrink_to_fit
 * ====================================================================== */
TEST(test_stringbuilder_shrink_to_fit)
{
    stringbuilder_t sb;
    stringbuilder_init_with_capacity(&sb, 64);

    stringbuilder_append_cstr(&sb, "Hello");

    ASSERT_TRUE(stringbuilder_shrink_to_fit(&sb));

    ASSERT_EQ(stringbuilder_capacity(&sb), strlen("Hello") + 1);
    ASSERT_SB_EQ(&sb, "Hello");

    stringbuilder_free(&sb);
}


/* ======================================================================
 * TEST 11 — stringbuilder_cstr + data
 * ====================================================================== */
TEST(test_stringbuilder_cstr)
{
    stringbuilder_t sb;
    stringbuilder_init(&sb);

    ASSERT_STR_EQ(stringbuilder_cstr(&sb), "");

    stringbuilder_append_cstr(&sb, "XYZ");

    ASSERT_STR_EQ(stringbuilder_cstr(&sb), "XYZ");
    ASSERT_STR_EQ((char*)stringbuilder_data(&sb), "XYZ");

    stringbuilder_free(&sb);
}


/* ======================================================================
 * TEST 12 — invalid arguments
 * ====================================================================== */
TEST(test_stringbuilder_invalid_inputs)
{
    ASSERT_FALSE(stringbuilder_append_cstr(NULL, "abc"));
    ASSERT_FALSE(stringbuilder_append_u8str(NULL, (uint8_t*)"abc"));
    ASSERT_FALSE(stringbuilder_append_format(NULL, "%d", 1));

    stringbuilder_t sb;
    stringbuilder_init(&sb);

    ASSERT_FALSE(stringbuilder_append_cstr(&sb, NULL));
    ASSERT_FALSE(stringbuilder_append_u8str(&sb, NULL));

    stringbuilder_free(&sb);
}

