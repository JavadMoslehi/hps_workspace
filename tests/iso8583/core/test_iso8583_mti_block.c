#include <mti/mti.h>
#include "bytearray.h"
#include "../../../../tests/testframwork/test_framework.h"

/* ============================================================
 * Test: ASCII pack / unpack
 * ============================================================ */
TEST(test_mti_ascii_pack_unpack)
{
    mti_t mti;
    mti_clear(&mti);

    mti_set_digits(
        &mti,
		FORMATTYPE_ASCII,
        MTIVERSION_0_1987,
        MTICLASS_FINANCIAL,
        MTIFUNCTION_REQUEST,
        MTIORIGIN_ACQUIRER
    );

    bytearray_t* out = bytearray_new_with_capacity(16);
    ASSERT_NOT_NULL(out);

    ASSERT_TRUE(mti_pack(&mti, out));
    ASSERT_EQ(bytearray_get_length(out), 4);

    ASSERT_MEM_EQ(out->data, (uint8_t*)"0200", 4);

    mti_t mti2;
    mti_clear(&mti2);
    mti_set_fromat(&mti2, FORMATTYPE_ASCII);

    size_t used = 0;
    ASSERT_TRUE(mti_unpack(&mti2, out->data, out->size, &used));
    ASSERT_EQ(used, 4);

    ASSERT_MEM_EQ(mti2.digits, (uint8_t*)"0200", 4);

    bytearray_delete(out);
}

/* ============================================================
 * Test: BCD pack / unpack
 * ============================================================ */
TEST(test_mti_bcd_pack_unpack)
{
    mti_t mti;
    mti_clear(&mti);

    mti_set_digits(
        &mti,
		FORMATTYPE_BCD,
        MTIVERSION_0_1987,
        MTICLASS_AUTHORIZATION,
        MTIFUNCTION_RESPONSE_TO_REQUEST,
        MTIORIGIN_ISSUER
    );

    bytearray_t* out = bytearray_new_with_capacity(8);
    ASSERT_NOT_NULL(out);

    ASSERT_TRUE(mti_pack(&mti, out));
    ASSERT_EQ(bytearray_get_length(out), 2);

    /* Expected BCD: 0x01 0x12 -> "0112" */
    ASSERT_EQ(out->data[0], 0x01);
    ASSERT_EQ(out->data[1], 0x12);

    mti_t mti2;
    mti_clear(&mti2);
    mti_set_fromat(&mti2, FORMATTYPE_BCD);

    size_t used = 0;
    ASSERT_TRUE(mti_unpack(&mti2, out->data, out->size, &used));
    ASSERT_EQ(used, 2);

    ASSERT_EQ(mti2.digits[0], MTIVERSION_0_1987);
    ASSERT_EQ(mti2.digits[1], MTICLASS_AUTHORIZATION);
    ASSERT_EQ(mti2.digits[2], MTIFUNCTION_RESPONSE_TO_REQUEST);
    ASSERT_EQ(mti2.digits[3], MTIORIGIN_ISSUER);

    bytearray_delete(out);
}

/* ============================================================
 * Test: Binary pack / unpack (same behavior as BCD here)
 * ============================================================ */
TEST(test_mti_binary_pack_unpack)
{
    mti_t mti;
    mti_clear(&mti);

    mti_set_digits(
        &mti,
		FORMATTYPE_BINARY,
        MTIVERSION_1_1993,
        MTICLASS_NETWORK_MANAGEMENT,
        MTIFUNCTION_NOTIFICATION,
        MTIORIGIN_OTHER
    );

    bytearray_t* out = bytearray_new_with_capacity(8);
    ASSERT_NOT_NULL(out);

    ASSERT_TRUE(mti_pack(&mti, out));
    ASSERT_EQ(bytearray_get_length(out), 2);

    mti_t mti2;
    mti_clear(&mti2);
    mti_set_fromat(&mti2, FORMATTYPE_BINARY);

    size_t used = 0;
    ASSERT_TRUE(mti_unpack(&mti2, out->data, out->size, &used));
    ASSERT_EQ(used, 2);

    ASSERT_EQ(mti2.digits[0], MTIVERSION_1_1993);
    ASSERT_EQ(mti2.digits[1], MTICLASS_NETWORK_MANAGEMENT);
    ASSERT_EQ(mti2.digits[2], MTIFUNCTION_NOTIFICATION);
    ASSERT_EQ(mti2.digits[3], MTIORIGIN_OTHER);

    bytearray_delete(out);
}

/* ============================================================
 * Test: Round-trip (ASCII)
 * ============================================================ */
TEST(test_mti_round_trip_ascii)
{
    mti_t mti1;
    mti_clear(&mti1);

    mti_set_digits(
        &mti1,
		FORMATTYPE_ASCII,
        MTIVERSION_2_2003,
        MTICLASS_FINANCIAL,
        MTIFUNCTION_ADVICE,
        MTIORIGIN_ACQUIRER_REPEAT
    );

    bytearray_t* out = bytearray_new_with_capacity(16);
    ASSERT_TRUE(mti_pack(&mti1, out));

    mti_t mti2;
    mti_clear(&mti2);
    mti_set_fromat(&mti2, FORMATTYPE_ASCII);

    size_t used = 0;
    ASSERT_TRUE(mti_unpack(&mti2, out->data, out->size, &used));

    ASSERT_MEM_EQ(mti1.digits, mti2.digits, 4);

    bytearray_delete(out);
}

/* ============================================================
 * Test: Invalid unpack length
 * ============================================================ */
TEST(test_mti_unpack_invalid_length)
{
    mti_t mti;
    mti_clear(&mti);

    mti_set_fromat(&mti, FORMATTYPE_ASCII);
    uint8_t bad[3] = { '0', '2', '0' };
    size_t used = 0;
    ASSERT_FALSE(mti_unpack(&mti, bad, sizeof(bad), &used));
}

/* ============================================================
 * Test: Clear resets digits and encoding
 * ============================================================ */
TEST(test_mti_clear)
{
    mti_t mti;
    mti_set_digits(&mti,FORMATTYPE_BINARY,MTIVERSION_9,MTICLASS_9,MTIFUNCTION_9,MTIORIGIN_7);
    mti_clear(&mti);

    ASSERT_EQ(mti.format, FORMATTYPE_BINARY);
    ASSERT_NEQ(mti.format, FORMATTYPE_ASCII);

    ASSERT_EQ(mti.digits[0], 0);
    ASSERT_EQ(mti.digits[1], 0);
    ASSERT_EQ(mti.digits[2], 0);
    ASSERT_EQ(mti.digits[3], 0);
}
