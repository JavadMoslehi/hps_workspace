#include <dataelement/field/field.h>
static bool pack_length(uint16_t len, fieldlength_t lt, formattype_t enc,bytearray_t* out) {
    if (lt == FIELDLENGTH_FIXED) { return true; }

    if (enc == FORMATTYPE_ASCII) {
        if (lt == FIELDLENGTH_LLVAR) {
            uint8_t b[2] = {
                (uint8_t)('0' + (len / 10)),
                (uint8_t)('0' + (len % 10))
            };
            return bytearray_append_uint8array(out, b, 2);
        }
        if (lt == FIELDLENGTH_LLLVAR) {
            uint8_t b[3] = {
                (uint8_t)('0' + (len / 100)),
                (uint8_t)('0' + ((len / 10) % 10)),
                (uint8_t)('0' + (len % 10))
            };
            return bytearray_append_uint8array(out, b, 3);
        }
    }
    if (enc == FORMATTYPE_BCD) {
        if (lt == FIELDLENGTH_LLVAR) {
            uint8_t b = (uint8_t)(((len / 10) << 4) | (len % 10));
            return bytearray_append_uint8array(out, &b, 1);
        }
        if (lt == FIELDLENGTH_LLLVAR) {
            uint8_t b[2];
            b[0] = (uint8_t)(((len / 100) << 4) | ((len / 10) % 10));
            b[1] = (uint8_t)((len % 10) << 4); /* low nibble = padding */
            return bytearray_append_uint8array(out, b, 2);
        }
    }
    /* BINARY length */
    uint8_t b[2] = {(uint8_t)(len >> 8), (uint8_t)(len & 0xFF) };
    return bytearray_append_uint8array(out, b, 2);
}
static bool pack_bcd_from_ascii_digits(bytearray_t* out, const uint8_t* digits, uint16_t ndigits) {
    if (!out || !digits || ndigits == 0) return false;

    for (uint16_t i = 0; i < ndigits; ) {
        uint8_t hi = digits[i++];
        if (hi < '0' || hi > '9') return false;
        uint8_t hib = (uint8_t)(hi - '0');

        uint8_t lob = 0x0F; /* padding for odd digits */
        if (i < ndigits) {
            uint8_t lo = digits[i++];
            if (lo < '0' || lo > '9') return false;
            lob = (uint8_t)(lo - '0');
        }
        uint8_t b = (uint8_t)((hib << 4) | (lob & 0x0F));
        if (!bytearray_append_uint8array(out, &b, 1)) return false;
    }
    return true;
}
static bool pack_fieldvalue(const fieldformat_t* def, const field_t* field, bytearray_t* out) {
    if (!def || !field || !out) { return false; }
    ////data can be null and data_length can be zero
    //if (!field->value.data || field->value.length == 0) { return false; }

    /* اگر طول صفر است، چیزی pack نکن */
    if (field->value.length == 0) {
        return true;
    }

    switch (def->value_format) {
    case FORMATTYPE_ASCII:
        return bytearray_append_uint8array(out, field->value.data, field->value.length);

    case FORMATTYPE_BINARY:
        return bytearray_append_uint8array(out, field->value.data, field->value.length);

    case FORMATTYPE_BCD:
        /* اینجا فرض می‌کنیم داده ورودی digits ASCII است (مثل "100007") */
        return pack_bcd_from_ascii_digits(out, field->value.data, field->value.length);

    default: break;
    }
    return false;
}
bool field_pack(const fieldformat_t* def, const field_t* field, bytearray_t* out) {
	debug_conditional_define(false);
    if (!def || !field || !out) {
    	debug_conditional_send("", "");
    	return false;
    }
    if (field->value.length > def->max_len) {
    	debug_conditional_send("", "");
    	return false;
    }
    if (!pack_length(field->value.length, def->length, def->length_frmat, out)) {
        return false;
    }

    /* اگر length صفر است، کار تمام است */
    if (field->value.length == 0) {//data can be null and data_length can be zero
        return true;
    }

    return pack_fieldvalue(def, field, out);
}
static bool unpack_length(uint16_t* len, fieldlength_t lt, formattype_t enc, const uint8_t* data, size_t avail, size_t* used){
    *used = 0;
    if (lt == FIELDLENGTH_FIXED) {
    	return true;
    }
    if (enc == FORMATTYPE_ASCII) {
        if (lt == FIELDLENGTH_LLVAR) {
            if (avail < 2) { return false; }
            *len = (data[0] - '0') * 10 + (data[1] - '0');
            *used = 2;
            return true;
        }
        if (lt == FIELDLENGTH_LLLVAR) {
            if (avail < 3) return false;
            *len = (data[0] - '0') * 100 + (data[1] - '0') * 10 + (data[2] - '0');
            *used = 3;
            return true;
        }
    }
    if (enc == FORMATTYPE_BCD) {
        if (lt == FIELDLENGTH_LLVAR) {
            if (avail < 1) { return false; }
            *len = ((data[0] >> 4) & 0x0F) * 10 +  (data[0] & 0x0F);
            *used = 1;
            return true;
        }
        if (lt == FIELDLENGTH_LLLVAR) {
            if (avail < 2) { return false; }
            /* BCD LLLVAR assumes low nibble padding */
            *len = ((data[0] >> 4) & 0x0F) * 100 + (data[0] & 0x0F) * 10 + ((data[1] >> 4) & 0x0F);
            *used = 2;
            return true;
        }
    }
    /* BINARY */
    if (avail < 2) { return false; }
    *len = ((uint16_t)data[0] << 8) | data[1];
    *used = 2;
    return true;
}
static bool unpack_bcd_to_ascii_digits(uint8_t* out_digits, uint16_t ndigits,  const uint8_t* in_bcd, size_t bcd_len) {
    if (!out_digits || !in_bcd) return false;
    /* bcd_len باید حداقل ceil(ndigits/2) باشد */
    size_t need = (ndigits + 1u) / 2u;
    if (bcd_len < need) return false;

    uint16_t di = 0;
    for (size_t bi = 0; bi < need; ++bi) {
        uint8_t b = in_bcd[bi];
        uint8_t hi = (b >> 4) & 0x0F;
        uint8_t lo = b & 0x0F;

        if (di < ndigits) out_digits[di++] = (uint8_t)('0' + hi);
        if (di < ndigits) out_digits[di++] = (uint8_t)('0' + lo);
    }
    return true;
}
bool field_unpack(const fieldformat_t* def, field_t* field, const uint8_t* data, size_t len, size_t* consumed) {
	//debug_conditional_define(def->number == 48 ? true : false);
	debug_conditional_define(false);
    if (!def || !field || !data || !consumed) {
    	debug_conditional_send("");
    	return false;
    }
    uint16_t flen = def->max_len;  /* این flen برای VAR از header می‌آید، برای FIXED همان max_len */
    size_t lused = 0;
    if (!unpack_length(&flen, def->length, def->length_frmat, data, len, &lused)) {
    	debug_conditional_send("");
    	return false;
    }
    debug_conditional_send("lused: %d, flen: %d, len: %d", lused, flen, len);
    switch (def->value_format) {

    case FORMATTYPE_BCD: {
    	debug_conditional_send("");
        /* flen = تعداد digits */
        size_t bytes = (flen + 1u) / 2u;
        if (lused + bytes > len) {
        	debug_conditional_send("");
        	return false;
        }

        uint8_t* digits = memory_new(uint8_t, flen);
        if (!digits) {
        	debug_conditional_send("");
        	return false;
        }

        if (!unpack_bcd_to_ascii_digits(digits, flen, data + lused, len - lused)) {
        	debug_conditional_send("");
            memory_delete(digits);
            return false;
        }

        field->value.data = digits;
        field->value.length = flen;
        field->value.ownership = FIELDOWNERSHIP_OWNED;
        *consumed = lused + bytes;
    } break;

    case FORMATTYPE_BINARY:
    case FORMATTYPE_ASCII: {
//        if (lused + flen > len) {
//        	debug_conditional_send("");
//        	return false;
//        }
        field->value.data = (uint8_t*)(data + lused);
        field->value.length = flen;
        field->value.ownership = FIELDOWNERSHIP_BORROWED;
        *consumed = lused + flen;
    } break;

    }
    debug_conditional_send("");
    return true;
}

bool field_set(field_t *field, fieldownership_t ownership, fieldnumber_t number , const uint8_t*data, uint16_t data_length) {
//	if(!field || !data || data_length == 0) {
//		return false;
//	}
//	fieldvalue_set(&field->value, ownership,data,data_length);
//	field->number = number;
//	return true;
	if(!field) {
		return false;
	}
	fieldvalue_set(&field->value, ownership,data,data_length);
	field->number = number;
	return true;
}
size_t field_get(const field_t *field,fieldnumber_t number, uint8_t*output_data, uint16_t output_data_capacity) {
	if(!field || !output_data || output_data_capacity <=0) { return 0; }
	memory_clear(uint8_t, output_data, output_data_capacity);
	if (field->number == number) {
		return fieldvalue_get(&field->value,output_data,output_data_capacity);
	}
	return 0;
}
