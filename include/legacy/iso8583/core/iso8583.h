#pragma once

#ifdef __cplusplus
extern "C" {
#endif
#include <core/mti/mti.h>
#include <core/bitmap/bitmap.h>
#include <core/dataelement/dataelement.h>

typedef struct {
	mti_t mti;
	bitmap_t bitmap;
	dataelement_t de;
} iso8583_t;
//=================================================================================================================================
typedef bool (*iso8583fieldvisitor_t)(fieldnumber_t number,const fieldvalue_t *value, void *user_ctx);
//=================================================================================================================================
iso8583_t * iso8583_init(iso8583_t *msg);
void iso8583_clear(iso8583_t *msg);
bool iso8583_pack(const iso8583_t* msg, const fieldformat_t iso8583_field_format_array[], size_t iso8583_field_format_array_length, bytearray_t* out);
bool iso8583_unpack(iso8583_t* msg, const fieldformat_t iso8583_field_format_array[], size_t iso8583_field_format_array_length, const uint8_t* data, size_t len);
//=================================================================================================================================
void iso8583_set_mti_format(iso8583_t *msg, formattype_t format);
formattype_t iso8583_get_mti_format(iso8583_t *msg) ;
void iso8583_set_mti(iso8583_t *msg, formattype_t enc, mtiversion_t ver, mticlass_t cls, mtifunction_t fn, mtiorigin_t or);
bool iso8583_pack_mti(iso8583_t *msg, bytearray_t *out);
bool iso8583_unpack_mti(iso8583_t*msg, const uint8_t *data, size_t len,size_t *consumed) ;
void iso8583_clear_mti(iso8583_t *msg) ;
//=================================================================================================================================
uint8_t iso8583_get_bitmap_count(iso8583_t *msg) ;
void iso8583_set_bitmap_format(iso8583_t *msg, formattype_t enc) ;
formattype_t iso8583_get_bitmap_format(iso8583_t *msg) ;
void iso8583_clear_bitmap(iso8583_t *msg) ;
bool iso8583_set_bitmap_field(iso8583_t *msg, fieldnumber_t number, bool val);
bool iso8583_get_bitmap_field(iso8583_t *msg, fieldnumber_t number);
bool iso8583_has_bitmap_secondary(iso8583_t *msg) ;
bool iso8583_pack_bitmap(iso8583_t *msg, bytearray_t *out);
bool iso8583_unpack_bitmap(iso8583_t*msg, const uint8_t *data, size_t len,size_t *consumed);
//=================================================================================================================================
bool iso8583_set_field(iso8583_t *msg, fieldownership_t ownership, fieldnumber_t number, const uint8_t*data, uint16_t data_length) ;
bool iso8583_set_field_binary(iso8583_t *msg, fieldownership_t ownership, fieldnumber_t number, const uint8_t*data, uint16_t data_length);
bool iso8583_set_field_string(iso8583_t *msg, fieldownership_t ownership, fieldnumber_t number, const uint8_t*data);
size_t iso8583_get_field(const iso8583_t *msg, fieldnumber_t number, uint8_t*output_data, uint16_t output_data_capacity) ;
void iso8583_clear_fields(iso8583_t *msg);
bool iso8583_has_field(const iso8583_t *msg, fieldnumber_t number);
bool iso8583_clear_field(iso8583_t *msg, fieldnumber_t number);
bool iso8583_put_field(iso8583_t *msg, fieldnumber_t number, const uint8_t *data, uint16_t len);
bool iso8583_put_field_binary(iso8583_t *msg, fieldnumber_t number, const uint8_t *data, uint16_t len);
bool iso8583_put_field_string(iso8583_t *msg, fieldnumber_t number, const uint8_t *data);
bool iso8583_foreach_field(const iso8583_t *msg, iso8583fieldvisitor_t cb,void *user_ctx);
void iso8583_reset_fields(iso8583_t *msg);
bool iso8583_clone_fields(iso8583_t *msg) ;
bool iso8583_is_detached(const iso8583_t *msg);
void iso8583_print(uint8_t* thisFile,uint8_t* thisFunction, size_t thisLine, iso8583_t *msg);
//=================================================================================================================================
#define iso8583_debug(msg) iso8583_print((uint8_t*)__FILE__, (uint8_t*)__func__, (size_t)__LINE__, msg)
//=================================================================================================================================

#ifdef __cplusplus
}
#endif
