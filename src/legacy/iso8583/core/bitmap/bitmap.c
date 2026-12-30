#include <bitmap/bitmap.h>
static void bitmap_set_count(bitmap_t *bm, uint8_t count) {
	if(bm) bm->value.count = count;
}
uint8_t bitmap_get_count(const bitmap_t *bm) {
	return bm ? bm->value.count : 0;
}
void bitmap_set_format(bitmap_t *bm, formattype_t enc) {if(bm) bm->format =enc;}
formattype_t bitmap_get_format(bitmap_t *bm) {return bm ? bm->format : FORMATTYPE_ASCII;}
void bitmap_clear(bitmap_t *bm){
    if (!bm) return;
    formattype_t ft = bitmap_get_format(bm); /* preserve encoding */
    memory_clear(bitmap_t, bm, 1);
    bitmap_set_format(bm, ft);
}
static inline uint8_t* bitmap_select(bitmap_t *bm, uint16_t field) {
	if (field <= 64) { return bm->value.primary; }
	if (field <= 128) { return bm->value.secondary; }
	return bm->value.tertiary;
}
static bool bitmap_any_set_except_indicator(const uint8_t b[8]) {
    /* آیا غیر از بیت 1 (indicator) چیزی ست هست؟ */
    for (int i = 0; i < 8; ++i) {
        uint8_t v = b[i];
        if (i == 0) {v &= 0x7F; /* clear MSB (bit1) */}
        if (v != 0) { return true; }
    }
    return false;
}
static uint8_t bitmap_detect_count(const uint8_t *primary, const uint8_t *secondary){
    if (primary[0] & 0x80) {
        if (secondary && (secondary[0] & 0x80)) { return 3; }
        return 2;
    }
    return 1;
}
bool bitmap_set_field(bitmap_t *bm, fieldnumber_t number, bool val) {
	debug_conditional_define(false);
    if (!bm || number == 0 || number > 256) {
    	debug_conditional_send("", "");
    	return false;
    }
    size_t bit_index = (size_t)(number - 1);
    uint8_t *buf = bitmap_select(bm, number);
    /* set/clear requested field bit */
    bitwise_uint8array_set_bit_to(buf, 8, bit_index % 64, BIT_ORDER_MSB0, val);

    /* recompute indicators based on actual content */
    bool has_secondary_payload = bitmap_any_set_except_indicator(bm->value.secondary) ||
    		bitmap_any_set_except_indicator(bm->value.tertiary);
    bool has_tertiary_payload = bitmap_any_set_except_indicator(bm->value.tertiary);
    /* primary bit1 => secondary present */
    bitwise_uint8array_set_bit_to(bm->value.primary, ARRAY_LENGTH(bm->value.primary), 0, BIT_ORDER_MSB0, has_secondary_payload);
    /* secondary bit1 => tertiary present (only meaningful if secondary exists) */
    bitwise_uint8array_set_bit_to(bm->value.secondary, ARRAY_LENGTH(bm->value.secondary), 0, BIT_ORDER_MSB0, has_tertiary_payload);
    bitmap_set_count(bm,bitmap_detect_count(bm->value.primary, bm->value.secondary));

    return true;
}
bool bitmap_test_field(const bitmap_t *bm, fieldnumber_t number) {
	if (!bm || number == 0 || number > 256) { return false; }
	size_t bit_index = (size_t) (number - 1);
	const uint8_t *buf = (number <= 64) ? (bm->value.primary) : ((number <= 128) ? bm->value.secondary : bm->value.tertiary);
	return bitwise_uint8array_read_bit(buf, 8, bit_index % 64, BIT_ORDER_MSB0);
}
bool bitmap_has_secondary(const bitmap_t* bm) {
	if (!bm) { return false; }
	return (bm->value.primary[0] & 0x80) != 0;
}
static bool bitmap_binary_pack(const bitmap_t *bm, size_t bytes, bytearray_t *out){
	return bytearray_append_uint8array(out, bm->value.primary, bytes);
}
static bool bitmap_ascii_pack(const bitmap_t *bm, size_t bytes, bytearray_t *out){
    /* ASCII hex: needs bytes*2 */
    uint8_t tmp[24 * 2]; /* 24*2 = 48 max for tertiary */
    if (bytes > 24) { return false; /* defensive */}
    size_t n = uint8array_convert_binaryhexarray_to_asciihexarray(tmp, sizeof(tmp), bm->value.primary, bytes);
    return bytearray_append_uint8array(out, tmp, n);
}
bool bitmap_pack(const bitmap_t *bm, bytearray_t *out) {
	if (!bm || !out) { return false; }
    size_t bytes = ((size_t)bitmap_get_count(bm)) * 8;
    return (bm->format == FORMATTYPE_BINARY) ?
    		bitmap_binary_pack(bm,bytes, out) :
			bitmap_ascii_pack(bm,bytes, out);
}
static bool bitmap_binary_unpack(bitmap_t *bm, const uint8_t *data, size_t len,size_t *used) {
	debug_conditional_define(false);
    if (len < 8) {
    	debug_conditional_send("");
    	return false;
    }
    memcpy(bm->value.primary, data, 8);
    bitmap_set_count(bm, 1);
    *used = 8;
    if (bm->value.primary[0] & 0x80) {
        if (len < 16) {
        	debug_conditional_send("");
        	return false;
        }
        memcpy(bm->value.secondary, data + 8, 8);
        bitmap_set_count(bm, 2);
        *used = 16;
        if (bm->value.secondary[0] & 0x80) {
            if (len < 24) {
            	debug_conditional_send("");
            	return false;
            }
            memcpy(bm->value.tertiary, data + 16, 8);
            bitmap_set_count(bm, 3);
            *used = 24;
            debug_conditional_send("");
        }
    }
    return true;
}
static bool bitmap_ascii_unpack(bitmap_t *bm, const uint8_t *data, size_t len, size_t *used) {
	debug_conditional_define(false);
    if (len < 16) {
    	debug_conditional_send("");
    	return false; /* primary needs 16 hex chars */
    }
    /* decode up to 24 bytes (48 hex chars max) */
    uint8_t bin[24];
    size_t bytes = uint8array_from_asciihexarray_with_lastnibble_padding(bin, sizeof(bin), data, len, 0);
    if (bytes < 8) {
    	debug_conditional_send("");
    	return false;
    }
    memcpy(bm->value.primary, bin, 8);
    bitmap_set_count(bm, 1);
    *used = 16;

    /* if secondary indicated in primary */
    if (bm->value.primary[0] & 0x80) {
        if (len < 32) {
        	debug_conditional_send("");
        	return false;  /* need 32 hex chars for 16 bytes */
        }
        if (bytes < 16) {
        	debug_conditional_send("");
        	return false;
        }
        memcpy(bm->value.secondary, bin + 8, 8);
        bitmap_set_count(bm, 2);
        *used = 32;

        /* if tertiary indicated in secondary */
        if (bm->value.secondary[0] & 0x80) {
            if (len < 48) {
            	debug_conditional_send("");
            	return false; /* need 48 hex chars for 24 bytes */
            }
            if (bytes < 24) {
            	debug_conditional_send("");
            	return false;
            }
            memcpy(bm->value.tertiary, bin + 16, 8);
            bitmap_set_count(bm, 3);
            *used = 48;
        }
    }
    return true;
}
bool bitmap_unpack(bitmap_t *bm, const uint8_t *data, size_t len,size_t *used) {
	debug_conditional_define(false);
    if (!bm || !data || !used) {
    	debug_conditional_send("");
    	return false;
    }
    bitmap_clear(bm);
    debug_conditional_send("bitmap format: %s", formattype_to_name(bm->format));
    bool result= (bm->format == FORMATTYPE_BINARY) ?
    		bitmap_binary_unpack(bm, data, len, used) :
			bitmap_ascii_unpack(bm, data, len, used);
    debug_conditional_send("result: %s", bool_to_string(result));
    return result;
}
void bitmap_print(int8_t* thisFile, int8_t* thisFunction, size_t thisLine, int8_t* title, bitmap_t *bm) {
	debug_sendToFileStream(true, thisFile, thisFunction, thisLine, title, (int8_t*)"bitmap format type: %s", formattype_to_name(bm->format));
	for (size_t i = 0; i < bm->value.count; ++i) {
		int8_t t[2000] = { 0 };
		sprintf((char*)t, "%s%s", title, "bitmap ");
		switch (i) {
		case 0:
			strcat((char*)t, "primary ");
			debug_uint8Array_sendToFileStream(true, thisFile, thisFunction, thisLine, t, (int8_t*) bm->value.primary, 8, NULL);
			break;
		case 1:
			strcat((char*)t, "secondary ");
			debug_uint8Array_sendToFileStream(true, thisFile, thisFunction, thisLine, t, (int8_t*) bm->value.secondary, 8, NULL);
			break;
		case 2:
			strcat((char*)t, "tertiary ");
			debug_uint8Array_sendToFileStream(true, thisFile, thisFunction, thisLine, t, (int8_t*) bm->value.tertiary, 8, NULL);
			break;
		}
	}
}
