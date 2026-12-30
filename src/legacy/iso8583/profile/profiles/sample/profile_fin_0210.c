#include <profile_fin_0210.h>



/* --- MTI match --- */
static bool mti_is_0210(const mti_t *mti) {
    if (!mti) return false;
    return (mti->digits[0] == '0' &&
            mti->digits[1] == '2' &&
            mti->digits[2] == '1' &&
            mti->digits[3] == '0');
}

/* --- Conditions --- */
static bool cond_auth_id_required_if_approved(const iso8583_t *msg, void *ctx) {
    (void)ctx;
    uint8_t rc[3] = {0};
    size_t n = iso8583_get_field((iso8583_t*)msg, FIELDNUMBER_RESPONSE_CODE, rc, sizeof(rc));
    if (n != 2) return false;
    return (rc[0] == '0' && rc[1] == '0');
}

static const fieldrule_t FIN_0210_RULES[] = {
    /* Core echo fields */
    { FIELDNUMBER_PROCESSING_CODE,      FIELDPRESENCE_MANDATORY,   NULL, NULL },
    { FIELDNUMBER_AMOUNT_TRANSACTION,   FIELDPRESENCE_MANDATORY,   NULL, NULL },
    { FIELDNUMBER_TRANSMISSION_DT,      FIELDPRESENCE_OPTIONAL,    NULL, NULL }, /* optional to be safe */
    { FIELDNUMBER_STAN,                FIELDPRESENCE_MANDATORY,   NULL, NULL },

    /* Response essentials */
    { FIELDNUMBER_RESPONSE_CODE,        FIELDPRESENCE_MANDATORY,   NULL, NULL },

    /* Conditional: Auth ID if approved */
    { FIELDNUMBER_AUTH_ID_RESPONSE,     FIELDPRESENCE_CONDITIONAL, cond_auth_id_required_if_approved, NULL },

    /* EMV */
    { FIELDNUMBER_ICC_DATA,             FIELDPRESENCE_OPTIONAL,    NULL, NULL },
};

const profile_t ISO8583_PROFILE_FIN_0210 = {
    .name = "FIN_0210",
    .mti_match = mti_is_0210,
    .rules = FIN_0210_RULES,
    .rule_count = sizeof(FIN_0210_RULES) / sizeof(FIN_0210_RULES[0]),
};
