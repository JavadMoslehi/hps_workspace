#include <profile_fin_0200.h>
#include "test_framework.h"

TEST(test_fin_0200_valid) {
    iso8583_t msg;
    iso8583_init(&msg);
    iso8583_set_mti(&msg,
    		FORMATTYPE_ASCII,
			MTIVERSION_0_1987,
			MTICLASS_FINANCIAL,
			MTIFUNCTION_REQUEST,
			MTIORIGIN_ACQUIRER);
    iso8583_put_field(&msg, FIELDNUMBER_PROCESSING_CODE, (uint8_t*)"000000", string_length((uint8_t*)"000000"));
    iso8583_put_field(&msg, FIELDNUMBER_PAN, (uint8_t*)"6219861034567890", string_length((uint8_t*)"6219861034567890"));
    iso8583_put_field(&msg, FIELDNUMBER_AMOUNT_TRANSACTION, (uint8_t*)"000000010000", string_length((uint8_t*)"000000010000"));
    iso8583_put_field(&msg, FIELDNUMBER_TRANSMISSION_DT, (uint8_t*)"0101123456", string_length((uint8_t*)"0101123456"));
    iso8583_put_field(&msg, FIELDNUMBER_STAN, (uint8_t*)"123456", string_length((uint8_t*)"123456"));
    iso8583_put_field(&msg, FIELDNUMBER_POS_ENTRY_MODE, (uint8_t*)"051", string_length((uint8_t*)"051"));
    iso8583_put_field(&msg, FIELDNUMBER_TERMINAL_ID, (uint8_t*)"TERMID01", string_length((uint8_t*)"TERMID01"));
    iso8583_put_field(&msg, FIELDNUMBER_CURRENCY_TRANSACTION, (uint8_t*)"364", string_length((uint8_t*)"364"));
    iso8583_put_field(&msg, FIELDNUMBER_ICC_DATA, (uint8_t*)"EMVDATA", string_length((uint8_t*)"EMVDATA"));

    fieldnumber_t failed;
    validatoresult_t r = validatoresult_validate_transaction(&msg, &ISO8583_PROFILE_FIN_0200, &failed);
    ASSERT_TRUE(iso8583_has_field(&msg, FIELDNUMBER_PAN));
    ASSERT_EQ(r, VALIDATORRESULT_OK);


}
