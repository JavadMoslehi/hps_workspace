#include <mustbeorganized/Debug.h>
#include <validator.h>

static const fieldrule_t *find_rule(const profile_t *profile, fieldnumber_t field) {
	size_t i;
    for (i = 0; i < profile->rule_count; ++i) {
        if (profile->rules[i].field == field) {
            return &profile->rules[i];
        }
    }
    return NULL;
}

validatoresult_t validatoresult_validate_transaction(const iso8583_t *msg, const profile_t *profile, fieldnumber_t *failed_field) {
    if (!msg || !profile) {
    	return VALIDATORRESULT_MTI_MISMATCH;
    }

    /* 1) MTI check */
    if (profile->mti_match) {
        if (!profile->mti_match(&msg->mti)) {
            return VALIDATORRESULT_MTI_MISMATCH;
        }
    }

    size_t i;
    /* 2) Check mandatory & conditional fields */
    for (i = 0; i < profile->rule_count; ++i) {
        const fieldrule_t *rule = &profile->rules[i];
        bool present = iso8583_has_field(msg, rule->field);

        switch (rule->presence) {

        case FIELDPRESENCE_MANDATORY:
            if (!present) {
                if (failed_field) {
                	*failed_field = rule->field;
                }
                return VALIDATORRESULT_MISSING_FIELD;
            }
            break;

        case FIELDPRESENCE_CONDITIONAL:
            if (rule->condition) {
                bool cond = rule->condition(msg, rule->condition_ctx);
                if (cond && !present) {
                    if (failed_field) {
                    	*failed_field = rule->field;
                    }
                    return VALIDATORRESULT_CONDITION_FAILED;
                }
            }
            break;


        case FIELDPRESENCE_OPTIONAL:
        default: {
        } break;
        }
    }

    /* 3) Check unexpected fields */
    for (i = 0; i < msg->de.count; ++i) {
    	fieldnumber_t fno = msg->de.fields[i].number;
        if (!find_rule(profile, fno)) {
            if (failed_field) {
            	*failed_field = fno;
            }
            return VALIDATORRESULT_UNEXPECTED_FIELD;
        }
    }
    return VALIDATORRESULT_OK;
}
