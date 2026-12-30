#pragma once
#include "profile.h"
typedef enum {
	VALIDATORRESULT_OK = 0,
	VALIDATORRESULT_MISSING_FIELD,
	VALIDATORRESULT_CONDITION_FAILED,
	VALIDATORRESULT_UNEXPECTED_FIELD,
    VALIDATORRESULT_MTI_MISMATCH
} validatoresult_t;

validatoresult_t validatoresult_validate_transaction(const iso8583_t *msg, const profile_t *profile,fieldnumber_t *failed_field /* optional */);
#ifdef __cplusplus
}
#endif
