#pragma once

#ifdef __cplusplus
extern "C" {
#endif
#include "utils.h"
#include <core/dataelement/field/fieldownership.h>
#include "mustbeorganized/Debug.h"
typedef struct {
    uint8_t* data;
    uint16_t length;
    fieldownership_t ownership;
} fieldvalue_t;
bool fieldvalue_set(fieldvalue_t *fv, fieldownership_t ownership, const uint8_t*data, uint16_t data_length);
size_t fieldvalue_get(const fieldvalue_t *fv, uint8_t*output_data, uint16_t output_data_capacity);
void fieldvalue_delete(fieldvalue_t *fv);
#ifdef __cplusplus
}
#endif
