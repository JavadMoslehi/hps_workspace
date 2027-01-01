#include "_01_agent_authorize.h"


#include "bytearray.h"

#include "test_framework.h"

TEST(test_sep_field55_ascii_binary_length) {
    bytearray_t* out = bytearray_new_with_capacity(1000);


    iso8583_t msg;
    iso8583_init(&msg);

    iso8583_set_mti(&msg, FORMATTYPE_BINARY,
                    MTIVERSION_0_1987,
                    MTICLASS_FEE_COLLOCTION,
                    MTIFUNCTION_REQUEST,
                    MTIORIGIN_ACQUIRER);

    iso8583_set_bitmap_format(&msg, FORMATTYPE_BINARY);

    iso8583_put_field_string(&msg, FIELDNUMBER_ICC_DATA,
                             (uint8_t*)"10.055.00.002PO");

    ASSERT_TRUE(iso8583_pack(&msg, _01_AGENTAUTHORIZE_REQUEST, _01_AGENTAUTHORIZE_REQUEST_LENGTH, out));

    /* انتظار: 00 0F + ASCII */
    bytearray_delete(out);
}


void pack_sep_0700(bytearray_t *out) {
    iso8583_t msg;
    iso8583_init(&msg);

    /* ================= MTI ================= */
    iso8583_set_mti(&msg,FORMATTYPE_BINARY,MTIVERSION_0_1987,MTICLASS_FEE_COLLOCTION,MTIFUNCTION_REQUEST,MTIORIGIN_ACQUIRER);
    /* ================= Bitmap ================= */
    iso8583_set_bitmap_format(&msg, FORMATTYPE_BINARY);
    /* ================= DataElements ================= */
    iso8583_put_field_string(&msg, FIELDNUMBER_PROCESSING_CODE, (uint8_t*)"100007");
    iso8583_put_field_string(&msg, FIELDNUMBER_STAN, (uint8_t*)"000002");
    iso8583_put_field_string(&msg, FIELDNUMBER_TIME_LOCAL, (uint8_t*)"084944");
    iso8583_put_field_string(&msg, FIELDNUMBER_DATE_LOCAL, (uint8_t*)"0304");
    iso8583_put_field_string(&msg, FIELDNUMBER_POS_CONDITION_CODE, (uint8_t*)"14");
    iso8583_put_field_string(&msg, FIELDNUMBER_ACQUIRER_ID, (uint8_t*)"581672043");
    iso8583_put_field_string(&msg, FIELDNUMBER_TERMINAL_ID, (uint8_t*)"13625555");
    iso8583_put_field_string(&msg, FIELDNUMBER_ADDITIONAL_DATA_NATIONAL, (uint8_t*)"1");
    iso8583_put_field_string(&msg, FIELDNUMBER_ADDITIONAL_DATA_ISO, (uint8_t*)"");
    iso8583_put_field_string(&msg, FIELDNUMBER_ICC_DATA, (uint8_t*)"10.055.00.002PO");
    iso8583_put_field_string(&msg, FIELDNUMBER_RESERVED_ISO_56, (uint8_t*)"0800500535+POS");
    iso8583_put_field_string(&msg, FIELDNUMBER_RESERVED_ISO_57, (uint8_t*)"Q80-M0L-R84-07LU");
    iso8583_put_field_binary(&msg, FIELDNUMBER_MAC, (uint8_t[]) { 0x88,0xBC,0xC7,0xE2,0xBB,0x62,0x3C,0xC8 }, 8);


    iso8583_pack(&msg, _01_AGENTAUTHORIZE_REQUEST, _01_AGENTAUTHORIZE_REQUEST_LENGTH, out);

    //iso8583_debug("msg ", &msg);

    /* اگر می‌خواهی پیام مستقل از حافظه‌ی ورودی شود */
    iso8583_clone_fields(&msg);
}

void unpack_sep_0710(bytearray_t *out) {
	debug_conditional_define(false);
	uint8_t *response = (uint8_t *)
			"0700"//mti
			"2038018100830381"//bitmap
			"100008"//process code
			"000008"//stan
			"085147"//time
			"0304"//date
			"000"//F24
			"3"
			"14"
			"09581672043031333632353535"
			"35000131012031314E6574776F726B0000003039312E3234302E3138322E30343231383030"
			"30003137322E32362E34382E36360000003137322E32362E34382E31000000000000000000"
			"00000000000000000000000000000000000000000000000000000000000000000000000000"
			"000000000000000000000000000000001131302E3035372E3030504F001235343135323333"
			"322B504F530017533830302D4D304C2D3336332D30354C55FCA42F0812B91762";


	uint8_t bytearray_of_response[1000] = {0};
	size_t bytearray_of_response_length = string_convert_hexstring_to_uint8array(bytearray_of_response, 1000, response);
	debug_conditional_uint8array_send("bytearray_of_response: ", (int8_t *)(bytearray_of_response), bytearray_of_response_length);
//	fprintf(stdout, "response: %s\n", response);
	out = bytearray_new_with_data(bytearray_of_response, bytearray_of_response_length);
	bytearray_debug(out);
	iso8583_t msg;
	iso8583_init(&msg);

	iso8583_set_mti_format(&msg, FORMATTYPE_BINARY);
	iso8583_set_bitmap_format(&msg, FORMATTYPE_BINARY);

    bool result = iso8583_unpack(&msg, _01_AGENTAUTHORIZE_RESPONSE, _01_AGENTAUTHORIZE_RESPONSE_LENGTH, out->data, out->size);
    //iso8583_debug("msg after parsing ", &msg);
    fprintf(stdout, "result: %s\n", bool_to_string(result));
}
