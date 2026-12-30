#pragma once
#ifdef __cplusplus
extern "C" {
#endif

#include "fieldrule.h"

typedef struct {
    /* Profile metadata */
    const char *name;
    /* MTI constraint */
    bool (*mti_match)(const mti_t *mti);
    /* Field rules */
    const fieldrule_t *rules;
    size_t rule_count;
} profile_t;
#ifdef __cplusplus
}
#endif
