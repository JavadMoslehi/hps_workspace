#include <core/iso8583.h>
#include <mustbeorganized/Debug.h>
#include "../../../tests/sep_transaction/sep.h"
#include "../../../tests/testframwork/test_framework.h"
TEST(test_making_mti_for_agent_authorize) {
	iso8583_t msg;
	iso8583_set_mti(&msg,
			FORMATTYPE_BINARY,
			MTIVERSION_0_1987,
			MTICLASS_FEE_COLLOCTION,
			MTIFUNCTION_REQUEST,
			MTIORIGIN_ACQUIRER);

    bytearray_t* out = bytearray_new_with_capacity(8);
    ASSERT_NOT_NULL(out);

    ASSERT_TRUE(iso8583_pack_mti(&msg, out));
    ASSERT_EQ(bytearray_get_length(out), 2);
    ASSERT_MEM_EQ(out->data, ((uint8_t[]) {0x07, 0x00}), 2);
}


//mande
//kharid
//995
//field dg saate va

//0x18 14 adada 4 sal 2 mah

TEST(test_making_processcode_for_agent_authorize) {
	iso8583_t msg;
	iso8583_init(&msg);

	iso8583_set_bitmap_format(&msg, FORMATTYPE_BINARY);
	ASSERT_EQ(iso8583_get_bitmap_format(&msg), FORMATTYPE_BINARY);
	ASSERT_TRUE(iso8583_set_field(&msg,
			FIELDOWNERSHIP_BORROWED,
			FIELDNUMBER_PROCESSING_CODE,
			SEP_PROCESS_CODE_AGENT_AUTHORIZE,
			string_length(SEP_PROCESS_CODE_AGENT_AUTHORIZE)));

	ASSERT_TRUE(iso8583_get_bitmap_field(&msg, FIELDNUMBER_PROCESSING_CODE));
	ASSERT_EQ(iso8583_get_bitmap_count(&msg), 1);


    bytearray_t* out = bytearray_new_with_capacity(8);
    ASSERT_NOT_NULL(out);
    ASSERT_TRUE(iso8583_pack_bitmap(&msg, out));
    ASSERT_EQ(bytearray_get_length(out), 8);
    ASSERT_MEM_EQ(out->data, ((uint8_t[]) {0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}), out->size);
//	iso8583_print_hex(&msg);
}
TEST(test_make_complete_agent_authorize_message) {
	iso8583_t msg;
	iso8583_init(&msg);
	iso8583_set_bitmap_format(&msg, FORMATTYPE_BINARY);
	ASSERT_EQ(iso8583_get_bitmap_format(&msg), FORMATTYPE_BINARY);
}
