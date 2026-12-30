#pragma once

#ifdef __cplusplus
extern "C" {
#endif
#include <core/dataelement/field/field.h>
#include <core/bitmap/bitmap.h>
#define ISO8583_MAX_FIELDS 256
typedef struct {
	field_t fields[ISO8583_MAX_FIELDS + 1];
    uint16_t count;
} dataelement_t;

bool dataelement_set_field(dataelement_t *deb,fieldownership_t ownership, fieldnumber_t number, const uint8_t*data, uint16_t data_length);
size_t dataelement_get_field(const dataelement_t *deb,fieldnumber_t number, uint8_t*output_data, uint16_t output_data_capacity);
void dataelement_delete(dataelement_t *de);
#ifdef __cplusplus
}
#endif
