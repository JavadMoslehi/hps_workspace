#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include <core/dataelement/field/fieldnumber.h>
#include <core/dataelement/field/fieldvalue.h>
#include <core/dataelement/field/fieldformat.h>
#include <core/formattype/formattype.h>

/* Single field runtime representation */
typedef struct {
	fieldnumber_t number;
	fieldvalue_t value;
} field_t;
bool field_pack(const fieldformat_t* def, const field_t* field, bytearray_t* out);
bool field_unpack(const fieldformat_t* def, field_t* field, const uint8_t* data, size_t len, size_t* consumed);
bool field_set(field_t *field, fieldownership_t ownership, fieldnumber_t number , const uint8_t*data, uint16_t data_length);
size_t field_get(const field_t *field,fieldnumber_t number, uint8_t*output_data, uint16_t output_data_capacity);

#ifdef __cplusplus
}
#endif
