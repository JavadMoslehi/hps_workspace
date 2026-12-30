#include <validator.h>
#include "../../../../tests/testframwork/test_framework.h"

static bool mti_0200_only_in_ascii(const mti_t *mti) {
    return (mti->digits[0] == '0' &&
            mti->digits[1] == '2' &&
            mti->digits[2] == '0' &&
            mti->digits[3] == '0');
}


static bool need_pan_if_amount(const iso8583_t *msg, void *ctx){
    (void)ctx;
    return iso8583_has_field(msg, FIELDNUMBER_AMOUNT_TRANSACTION);
}
TEST(test_validator_ok) {
    iso8583_t msg;
    iso8583_init(&msg);

    iso8583_set_mti(&msg, FORMATTYPE_ASCII,
                    MTIVERSION_0_1987,
                    MTICLASS_FINANCIAL,
                    MTIFUNCTION_REQUEST,
                    MTIORIGIN_ACQUIRER);

    uint8_t pan[] = "4111111111111111";
    iso8583_put_field(&msg, FIELDNUMBER_PAN, pan, string_length(pan));

    uint8_t amt[] = "000000010000";
    iso8583_put_field(&msg, FIELDNUMBER_AMOUNT_TRANSACTION, amt, string_length(amt));

    const fieldrule_t rules[] = {
        { FIELDNUMBER_PAN, FIELDPRESENCE_MANDATORY, NULL, NULL },
        { FIELDNUMBER_AMOUNT_TRANSACTION, FIELDPRESENCE_OPTIONAL, NULL, NULL }
    };

    profile_t profile = {
        .name = "FINANCIAL_0200",
        .mti_match = mti_0200_only_in_ascii,
        .rules = rules,
        .rule_count = ARRAY_LENGTH(rules)
    };

    fieldnumber_t failed;
    validatoresult_t r = validatoresult_validate_transaction(&msg, &profile, &failed);
    ASSERT_EQ(r, VALIDATORRESULT_OK);
}
TEST(test_validator_missing_field) {
    iso8583_t msg;
    iso8583_init(&msg);

    iso8583_set_mti(&msg, FORMATTYPE_ASCII,
                    MTIVERSION_0_1987,
                    MTICLASS_FINANCIAL,
                    MTIFUNCTION_REQUEST,
                    MTIORIGIN_ACQUIRER);

    const fieldrule_t rules[] = {
        { FIELDNUMBER_PAN, FIELDPRESENCE_MANDATORY, NULL, NULL }
    };

    profile_t profile = {
        .name = "FIN_0200",
        .mti_match = mti_0200_only_in_ascii,
        .rules = rules,
        .rule_count = 1
    };

    fieldnumber_t failed = 0;
    validatoresult_t r = validatoresult_validate_transaction(&msg, &profile, &failed);

    ASSERT_EQ(r, VALIDATORRESULT_MISSING_FIELD);
    ASSERT_EQ(failed, FIELDNUMBER_PAN);
}
TEST(test_validator_conditional_failed) {
    iso8583_t msg;
    iso8583_init(&msg);

    uint8_t amt[] = "000000010000";
    iso8583_put_field(&msg, FIELDNUMBER_AMOUNT_TRANSACTION, amt, string_length(amt));

    const fieldrule_t rules[] = {
    		FIELDRULE_INIT(FIELDNUMBER_PAN, FIELDPRESENCE_CONDITIONAL, need_pan_if_amount, NULL),
			FIELDRULE_INIT(FIELDNUMBER_AMOUNT_TRANSACTION, FIELDPRESENCE_OPTIONAL, NULL, NULL),
    };

    profile_t profile = {
        .name = "COND_TEST",
        .mti_match = NULL,
        .rules = rules,
        .rule_count = ARRAY_LENGTH(rules)
    };

    fieldnumber_t failed;
    validatoresult_t r = validatoresult_validate_transaction(&msg, &profile, &failed);

    ASSERT_EQ(r, VALIDATORRESULT_CONDITION_FAILED);
    ASSERT_EQ(failed, FIELDNUMBER_PAN);
}

TEST(test_validator_unexpected_field) {
    iso8583_t msg;
    iso8583_init(&msg);

    uint8_t stan[] = "123456";
    iso8583_put_field(&msg, FIELDNUMBER_STAN, stan, string_length(stan));

    const fieldrule_t rules[] = {
    		FIELDRULE_INIT(FIELDNUMBER_PAN, FIELDPRESENCE_OPTIONAL, NULL, NULL)
    };

    profile_t profile = {
        .name = "STRICT",
        .mti_match = NULL,
        .rules = rules,
        .rule_count = ARRAY_LENGTH(rules)
    };

    fieldnumber_t failed;
    validatoresult_t r = validatoresult_validate_transaction(&msg, &profile, &failed);

    ASSERT_EQ(r, VALIDATORRESULT_UNEXPECTED_FIELD);
    ASSERT_EQ(failed, FIELDNUMBER_STAN);
}
