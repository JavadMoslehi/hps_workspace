#include <core/iso8583.h>
#include "bytearray.h"
#include "../../../../tests/testframwork/test_framework.h"

/* ---------------------------------------------
 * Field format table
 * --------------------------------------------- */
static const fieldformat_t FIELDS1[] = {
		FIELDFORMAT_INIT(FIELDNUMBER_PAN,FIELDCONTENT_NUMERIC,19,FIELDLENGTH_LLVAR,FORMATTYPE_ASCII,FORMATTYPE_ASCII),
		FIELDFORMAT_INIT(FIELDNUMBER_STAN,FIELDCONTENT_NUMERIC,6,FIELDLENGTH_FIXED,FORMATTYPE_ASCII,FORMATTYPE_ASCII),
};

/* ============================================================
 * TEST: full message pack/unpack
 * ============================================================ */



TEST(test_iso8583_message_round_trip)
{
    iso8583_t msg = {0};
    //--------------------------------------------------------------------------------------
    iso8583_set_mti(&msg, FORMATTYPE_ASCII, MTIVERSION_0_1987, MTICLASS_FINANCIAL, MTIFUNCTION_REQUEST, MTIORIGIN_ACQUIRER);
    ASSERT_MEM_EQ(&msg.mti.digits, ((uint8_t[]) {'0', '2', '0', '0'}), 4);
    //--------------------------------------------------------------------------------------
    iso8583_set_bitmap_format(&msg, FORMATTYPE_ASCII);
    //--------------------------------------------------------------------------------------
    const uint8_t pan[]  = "4578123412341234";
    ASSERT_TRUE(iso8583_set_field(&msg, FIELDOWNERSHIP_BORROWED,FIELDNUMBER_PAN, pan, string_length(pan)));
    //--------------------------------------------------------------------------------------
    const uint8_t stan[] = "123456";
    ASSERT_TRUE(iso8583_set_field(&msg, FIELDOWNERSHIP_BORROWED, FIELDNUMBER_STAN, stan, string_length(stan)));
    //--------------------------------------------------------------------------------------
    bytearray_t* out = bytearray_new_with_capacity(128);
    ASSERT_NOT_NULL(out);
    ASSERT_NOT_NULL(out->data);
    ASSERT_EQ(out->size, 0);
    ASSERT_EQ(out->capacity, 128);
    //--------------------------------------------------------------------------------------
    ASSERT_TRUE(iso8583_pack(&msg, FIELDS1, ARRAY_LENGTH(FIELDS1), out));
    //BYTEARRAY_PRINT_HEX(out);
    ASSERT_EQ(out->size, 44);
    ASSERT_MEM_EQ(((uint8_t[]) {
    	0x30, 0x32, 0x30, 0x30,//mti
		0x34, 0x30, 0x32, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,//bitmap in ascii format
		//0x40 0x20 0x00 0x00 0x00 0x00 0x00 0x00 //bitmap in hex format
		//0100000000100000000000000000000000000000000000000000000000000000//bitmap in binary format
		0x31, 0x36,//16 pn length
		0x34, 0x35, 0x37, 0x38, 0x31, 0x32, 0x33, 0x34, 0x31, 0x32, 0x33, 0x34, 0x31, 0x32, 0x33, 0x34,//pan: 4578123412341234
		0x31, 0x32, 0x33, 0x34, 0x35, 0x36//stan
    }),	out->data, out->size);
    //--------------------------------------------------------------------------------------
    //--------------------------------------------------------------------------------------
    //--------------------------------------------------------------------------------------
    //--------------------------------------------------------------------------------------
    //--------------------------------------------------------------------------------------
    iso8583_t parsed = {0};
    //--------------------------------------------------------------------------------------
    mti_set_fromat(&parsed.mti, FORMATTYPE_ASCII);
    bitmap_set_format(&parsed.bitmap, FORMATTYPE_ASCII);
    //--------------------------------------------------------------------------------------
    ASSERT_TRUE(iso8583_unpack(&parsed, FIELDS1, ARRAY_LENGTH(FIELDS1), out->data, out->size));
    //--------------------------------------------------------------------------------------
    {
    	uint8_t buf[32];
    	//--------------------------------------------------------------------------------------
    	ASSERT_EQ(dataelement_get_field(&parsed.de, FIELDNUMBER_PAN, buf, sizeof(buf)), 16);
    	ASSERT_MEM_EQ(buf, pan, 16);
    	//--------------------------------------------------------------------------------------
    	ASSERT_EQ(dataelement_get_field(&parsed.de, FIELDNUMBER_STAN, buf, sizeof(buf)), 6);
    	ASSERT_MEM_EQ(buf, stan, 6);
    	//--------------------------------------------------------------------------------------
    }

    bytearray_delete(out);
}

//=========================================================================================================

//=========================================================================================================

//=========================================================================================================

//=========================================================================================================

//=========================================================================================================

//=========================================================================================================

//=========================================================================================================

//=========================================================================================================

//=========================================================================================================

//=========================================================================================================

//=========================================================================================================

//=========================================================================================================

//=========================================================================================================

//=========================================================================================================

//=========================================================================================================

//=========================================================================================================

static const fieldformat_t FIELDS[] = {
		FIELDFORMAT_INIT(
        FIELDNUMBER_PAN,
		FIELDCONTENT_NUMERIC,
        19,
		FIELDLENGTH_LLVAR,
		FORMATTYPE_ASCII,
		FORMATTYPE_ASCII
    ),
	FIELDFORMAT_INIT(
        FIELDNUMBER_STAN,
		FIELDCONTENT_NUMERIC,
        6,
		FIELDLENGTH_FIXED,
		FORMATTYPE_ASCII,
		FORMATTYPE_ASCII
    ),
};
#define FIELD_COUNT (ARRAY_LENGTH(FIELDS))

TEST(test_iso8583_init_and_clear) {
    iso8583_t msg;
    ASSERT_NOT_NULL(iso8583_init(&msg));
    ASSERT_EQ(msg.de.count, 0);
    ASSERT_EQ(iso8583_get_bitmap_count(&msg), 0);
    iso8583_clear(&msg);
    ASSERT_EQ(msg.de.count, 0);
    ASSERT_EQ(iso8583_get_bitmap_count(&msg), 0);
}
TEST(test_iso8583_set_get_field_and_bitmap)
{
    iso8583_t msg;
    iso8583_init(&msg);

    uint8_t pan[]  = "4123456789012345";
    uint8_t stan[] = "123456";

    ASSERT_TRUE(iso8583_set_field(&msg, FIELDOWNERSHIP_BORROWED,
                                  FIELDNUMBER_PAN, pan, 16));
    ASSERT_TRUE(iso8583_set_field(&msg, FIELDOWNERSHIP_BORROWED,
                                  FIELDNUMBER_STAN, stan, 6));

    ASSERT_TRUE(iso8583_has_field(&msg, FIELDNUMBER_PAN));
    ASSERT_TRUE(iso8583_has_field(&msg, FIELDNUMBER_STAN));

    uint8_t buf[32];

    ASSERT_EQ(iso8583_get_field(&msg, FIELDNUMBER_PAN, buf, sizeof(buf)), 16);
    ASSERT_MEM_EQ(buf, pan, string_length(pan));

    ASSERT_EQ(iso8583_get_field(&msg, FIELDNUMBER_STAN, buf, sizeof(buf)), 6);
    ASSERT_MEM_EQ(buf, stan, string_length(stan));
}
TEST(test_iso8583_pack_unpack_roundtrip)
{
    iso8583_t msg;
    iso8583_init(&msg);

    iso8583_set_mti(&msg,
    		FORMATTYPE_ASCII,
        MTIVERSION_2_2003,
        MTICLASS_FINANCIAL,
        MTIFUNCTION_REQUEST,
        MTIORIGIN_ACQUIRER
    );

    uint8_t pan[]  = "4123456789012345";
    uint8_t stan[] = "123456";

    ASSERT_TRUE(iso8583_set_field(&msg, FIELDOWNERSHIP_BORROWED,
                                  FIELDNUMBER_PAN, pan, string_length(pan)));
    ASSERT_TRUE(iso8583_set_field(&msg, FIELDOWNERSHIP_BORROWED,
                                  FIELDNUMBER_STAN, stan, string_length(stan)));

    bytearray_t *out = bytearray_new_with_capacity(128);
    ASSERT_TRUE(iso8583_pack(&msg, FIELDS, FIELD_COUNT, out));

    iso8583_t parsed;
    iso8583_init(&parsed);
    ASSERT_TRUE(iso8583_unpack(&parsed,
                               FIELDS, FIELD_COUNT,
                               out->data, out->size));

    uint8_t buf[32];
    ASSERT_EQ(iso8583_get_field(&parsed, FIELDNUMBER_PAN, buf, sizeof(buf)), 16);
    ASSERT_MEM_EQ(buf, pan, 16);

    ASSERT_EQ(iso8583_get_field(&parsed, FIELDNUMBER_STAN, buf, sizeof(buf)), 6);
    ASSERT_MEM_EQ(buf, stan, 6);

    bytearray_delete(out);
}

TEST(test_iso8583_clone_and_detach)
{
    iso8583_t msg, parsed;
    iso8583_init(&msg);
    iso8583_init(&parsed);

    uint8_t pan[] = "4123456789012345";

    iso8583_set_field(&msg, FIELDOWNERSHIP_BORROWED, FIELDNUMBER_PAN, pan, string_length(pan));

    bytearray_t *out = bytearray_new_with_capacity(64);
    ASSERT_TRUE(iso8583_pack(&msg, FIELDS, FIELD_COUNT, out));

    ASSERT_TRUE(iso8583_unpack(&parsed,
                               FIELDS, FIELD_COUNT,
                               out->data, out->size));

    /* after unpack → borrowed */
    ASSERT_FALSE(iso8583_is_detached(&parsed));

    ASSERT_TRUE(iso8583_clone_fields(&parsed));
    ASSERT_TRUE(iso8583_is_detached(&parsed));

    /* simulate input buffer gone */
    bytearray_delete(out);

    uint8_t buf[32];
    ASSERT_EQ(iso8583_get_field(&parsed, FIELDNUMBER_PAN, buf, sizeof(buf)), 16);
    ASSERT_MEM_EQ(buf, pan, 16);
}
TEST(test_iso8583_clear_field)
{
    iso8583_t msg;
    iso8583_init(&msg);

    uint8_t stan[] = "123456";

    ASSERT_TRUE(iso8583_set_field(&msg,
        FIELDOWNERSHIP_BORROWED,
        FIELDNUMBER_STAN,
        stan, 6));

    ASSERT_TRUE(iso8583_clear_field(&msg, FIELDNUMBER_STAN));
    ASSERT_FALSE(iso8583_has_field(&msg, FIELDNUMBER_STAN));
}
