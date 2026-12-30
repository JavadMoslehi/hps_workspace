#pragma once

#ifdef __cplusplus
extern "C" {
#endif
#include <core/dataelement/field/fieldnumber.h>
#include <core/formattype/formattype.h>
typedef struct {
    struct {
	    uint8_t primary[8];
	    uint8_t secondary[8];
	    uint8_t tertiary[8];
	    uint8_t count; /* 1,2,3 */
	} value;
	formattype_t format;
}bitmap_t;
//--------------------------------------------added--------------------------------------------
uint8_t bitmap_get_count(const bitmap_t *bm);
void bitmap_set_format(bitmap_t *bm, formattype_t format);
formattype_t bitmap_get_format(bitmap_t *bm);
//--------------------------------------------added--------------------------------------------
void bitmap_clear(bitmap_t *bm);
bool bitmap_set_field(bitmap_t *bm, fieldnumber_t number, bool val);
bool bitmap_test_field(const bitmap_t *bm, fieldnumber_t number);
bool bitmap_has_secondary(const bitmap_t* bm) ;
bool bitmap_pack(const bitmap_t *bm, bytearray_t *out);
bool bitmap_unpack(bitmap_t *bm, const uint8_t *data, size_t len,size_t *used) ;
#ifdef __cplusplus
}
#endif
