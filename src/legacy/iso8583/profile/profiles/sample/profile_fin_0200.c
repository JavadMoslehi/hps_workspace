#include <profile_fin_0200.h>

static bool cond_pan_required(const iso8583_t *msg, void *ctx) {
    (void)ctx;
    /* اگر Track2 نباشد، PAN لازم است */
    return !iso8583_has_field(msg, FIELDNUMBER_TRACK2);
}

static bool cond_pin_required(const iso8583_t *msg, void *ctx)
{
    (void)ctx;
    uint8_t pem[3] = {0};
    if (iso8583_get_field(msg, FIELDNUMBER_POS_ENTRY_MODE, pem, sizeof(pem)) != 3)
        return false;

    /* مثال: xx1 = PIN */
    return pem[2] == '1';
}
static bool cond_emv_required(const iso8583_t *msg, void *ctx) {
    (void)ctx;
    uint8_t pem[3] = {0};
    if (iso8583_get_field(msg, FIELDNUMBER_POS_ENTRY_MODE, pem, sizeof(pem)) != 3) {
    	return false;
    }
    /* 05x = ICC */
    return (pem[0] == '0') && pem[1] == '5';
}

static bool mti_0200(const mti_t *mti){
    return (mti->digits[0] == '0' &&
            mti->digits[1] == '2' &&
            mti->digits[2] == '0' &&
            mti->digits[3] == '0');
}


static const fieldrule_t fin_0200_rules[] = {
		FIELDRULE_INIT(FIELDNUMBER_PAN, FIELDPRESENCE_CONDITIONAL, cond_pan_required, NULL),
		FIELDRULE_INIT(FIELDNUMBER_PROCESSING_CODE,FIELDPRESENCE_MANDATORY, NULL, NULL),
		FIELDRULE_INIT(FIELDNUMBER_AMOUNT_TRANSACTION, FIELDPRESENCE_MANDATORY, NULL, NULL),
		FIELDRULE_INIT(FIELDNUMBER_TRANSMISSION_DT,FIELDPRESENCE_MANDATORY, NULL, NULL),
		FIELDRULE_INIT(FIELDNUMBER_STAN, FIELDPRESENCE_MANDATORY, NULL, NULL),
		FIELDRULE_INIT(FIELDNUMBER_POS_ENTRY_MODE, FIELDPRESENCE_MANDATORY, NULL, NULL),
		FIELDRULE_INIT(FIELDNUMBER_TERMINAL_ID,FIELDPRESENCE_MANDATORY, NULL, NULL),
		FIELDRULE_INIT(FIELDNUMBER_CURRENCY_TRANSACTION,FIELDPRESENCE_MANDATORY, NULL, NULL),
		FIELDRULE_INIT(FIELDNUMBER_PIN_DATA,FIELDPRESENCE_OPTIONAL,cond_pin_required, NULL),
		FIELDRULE_INIT(FIELDNUMBER_ICC_DATA, FIELDPRESENCE_CONDITIONAL,cond_emv_required, NULL),
};

const profile_t ISO8583_PROFILE_FIN_0200 = {
    .name = "FINANCIAL_REQUEST_0200",
    .mti_match = mti_0200,
    .rules = fin_0200_rules,
    .rule_count = ARRAY_LENGTH(fin_0200_rules)
};

