#pragma once
#ifdef __cplusplus
extern "C" {
#endif


#include "conditionalrule.h"
typedef struct {
	fieldnumber_t field;
	fieldpresence_t presence;

    /* فقط برای CONDITIONAL */
	conditionalrule_t condition;
    void* condition_ctx;
} fieldrule_t;

#define FIELDRULE_INIT(field_number, field_presence, condition_rule, condition_ctx) \
		(fieldrule_t){ field_number, field_presence, condition_rule, condition_ctx }

#ifdef __cplusplus
}
#endif
