#include <profile_fin_0210.h>
#include "test_framework.h"

TEST(test1_fin_0210_approved_valid) {
    iso8583_t msg;
    iso8583_init(&msg);

    iso8583_set_mti(&msg,
    		FORMATTYPE_ASCII,
        MTIVERSION_0_1987,
        MTICLASS_FINANCIAL,
        MTIFUNCTION_RESPONSE_TO_REQUEST,
        MTIORIGIN_ACQUIRER);

    iso8583_put_field(&msg, FIELDNUMBER_PROCESSING_CODE,      (uint8_t*)"000000", 6);
    iso8583_put_field(&msg, FIELDNUMBER_AMOUNT_TRANSACTION,   (uint8_t*)"000000010000", 12);
    iso8583_put_field(&msg, FIELDNUMBER_TRANSMISSION_DT,      (uint8_t*)"0101123456", 10);
    iso8583_put_field(&msg, FIELDNUMBER_STAN,                 (uint8_t*)"123456", 6);

    iso8583_put_field(&msg, FIELDNUMBER_RESPONSE_CODE,        (uint8_t*)"00", 2);
    iso8583_put_field(&msg, FIELDNUMBER_AUTH_ID_RESPONSE,     (uint8_t*)"ABC123", 6);

    fieldnumber_t failed = 0;
    validatoresult_t r = validatoresult_validate_transaction(&msg, &ISO8583_PROFILE_FIN_0210, &failed);

    ASSERT_EQ(r, VALIDATORRESULT_OK);
}

TEST(test2_fin_0210_approved_valid) {
    iso8583_t msg;
    iso8583_init(&msg);

    iso8583_set_mti(&msg,
    		FORMATTYPE_ASCII,
        MTIVERSION_0_1987,
        MTICLASS_FINANCIAL,
        MTIFUNCTION_RESPONSE_TO_REQUEST,
        MTIORIGIN_ACQUIRER);

    iso8583_put_field(&msg, FIELDNUMBER_PROCESSING_CODE,      (uint8_t*)"000000", 6);
    iso8583_put_field(&msg, FIELDNUMBER_AMOUNT_TRANSACTION,   (uint8_t*)"000000010000", 12);
    iso8583_put_field(&msg, FIELDNUMBER_TRANSMISSION_DT,      (uint8_t*)"0101123456", 10);
    iso8583_put_field(&msg, FIELDNUMBER_STAN,                 (uint8_t*)"123456", 6);

    iso8583_put_field(&msg, FIELDNUMBER_RESPONSE_CODE,        (uint8_t*)"00", 2);
    iso8583_put_field(&msg, FIELDNUMBER_AUTH_ID_RESPONSE,     (uint8_t*)"ABC123", 6);

    fieldnumber_t failed = 0;
    validatoresult_t r = validatoresult_validate_transaction(&msg, &ISO8583_PROFILE_FIN_0210, &failed);

    ASSERT_EQ(r, VALIDATORRESULT_OK);
}

TEST(test_fin_0210_approved_missing_38_fails) {
    iso8583_t msg;
    iso8583_init(&msg);

    iso8583_set_mti(&msg,
    		FORMATTYPE_ASCII,
			MTIVERSION_0_1987,
			MTICLASS_FINANCIAL,
			MTIFUNCTION_RESPONSE_TO_REQUEST,
			MTIORIGIN_ACQUIRER);

    iso8583_put_field(&msg, FIELDNUMBER_PROCESSING_CODE,      (uint8_t*)"000000", 6);
    iso8583_put_field(&msg, FIELDNUMBER_AMOUNT_TRANSACTION,   (uint8_t*)"000000010000", 12);
    iso8583_put_field(&msg, FIELDNUMBER_STAN,                 (uint8_t*)"123456", 6);

    iso8583_put_field(&msg, FIELDNUMBER_RESPONSE_CODE,        (uint8_t*)"00", 2);
    /* deliberately omit 38 */

    fieldnumber_t failed = 0;
    validatoresult_t r = validatoresult_validate_transaction(&msg, &ISO8583_PROFILE_FIN_0210, &failed);

    ASSERT_EQ(r, VALIDATORRESULT_CONDITION_FAILED);
    ASSERT_EQ(failed, FIELDNUMBER_AUTH_ID_RESPONSE);
}
TEST(test_fin_0210_declined_valid_without_38) {
    iso8583_t msg;
    iso8583_init(&msg);

    iso8583_set_mti(&msg,
    		FORMATTYPE_ASCII,
        MTIVERSION_0_1987,
        MTICLASS_FINANCIAL,
        MTIFUNCTION_RESPONSE_TO_REQUEST,
        MTIORIGIN_ACQUIRER);

    iso8583_put_field(&msg, FIELDNUMBER_PROCESSING_CODE,      (uint8_t*)"000000", 6);
    iso8583_put_field(&msg, FIELDNUMBER_AMOUNT_TRANSACTION,   (uint8_t*)"000000010000", 12);
    iso8583_put_field(&msg, FIELDNUMBER_STAN,                 (uint8_t*)"123456", 6);

    iso8583_put_field(&msg, FIELDNUMBER_RESPONSE_CODE,        (uint8_t*)"05", 2); /* Do not honor, for example */

    fieldnumber_t failed = 0;
    validatoresult_t r = validatoresult_validate_transaction(&msg, &ISO8583_PROFILE_FIN_0210, &failed);

    ASSERT_EQ(r, VALIDATORRESULT_OK);
}
TEST(test_fin_0210_mti_mismatch) {
    iso8583_t msg;
    iso8583_init(&msg);

    /* 0200 instead of 0210 */
    iso8583_set_mti(&msg,
    		FORMATTYPE_ASCII,
        MTIVERSION_0_1987,
        MTICLASS_FINANCIAL,
        MTIFUNCTION_REQUEST,
        MTIORIGIN_ACQUIRER);

    iso8583_put_field(&msg, FIELDNUMBER_RESPONSE_CODE, (uint8_t*)"00", 2);

    fieldnumber_t failed = 0;
    validatoresult_t r = validatoresult_validate_transaction(&msg, &ISO8583_PROFILE_FIN_0210, &failed);

    ASSERT_EQ(r, VALIDATORRESULT_MTI_MISMATCH);
}
