#include <mti/mti.h>
void mti_set_fromat(mti_t *mti, formattype_t format) {
	if (!mti || !formattype_is_valid(format))return;
	mti->format = format;
}
formattype_t mti_get_format(mti_t *mti) {
	return mti ? mti->format : FORMATTYPE_ASCII;
}
void mti_set_digits(mti_t *mti, formattype_t format, mtiversion_t ver, mticlass_t cls, mtifunction_t fn, mtiorigin_t or) {
	if (!mti || !formattype_is_valid(format))return;
	mti_set_fromat(mti,format);
	if(mti_get_format(mti) == FORMATTYPE_ASCII) {
		mti->digits[0] = byte_nibble_to_hex_char(ver, true);
		mti->digits[1] = byte_nibble_to_hex_char(cls, true);
		mti->digits[2] = byte_nibble_to_hex_char(fn, true);
		mti->digits[3] = byte_nibble_to_hex_char(or, true);
	} else {
		mti->digits[0] = ver;
		mti->digits[1] = cls;
		mti->digits[2] = fn;
		mti->digits[3] = or;
	}
}
static bool mti_binary_pack(const mti_t *mti, bytearray_t *out) {
	/* BCD or Binary → 2 bytes */
	uint8_t bcd[2];
	bcd[0] = (mti->digits[0] << 4) | mti->digits[1];
	bcd[1] = (mti->digits[2] << 4) | mti->digits[3];
	return bytearray_append_uint8array(out, bcd, 2);
}
static bool mti_ascii_pack(const mti_t *mti, bytearray_t *out) {
	return bytearray_append_uint8array(out, mti->digits, 4);
}
bool mti_pack(const mti_t *mti, bytearray_t *out) {
	if (!mti || !out)return false;
	return (mti->format == FORMATTYPE_ASCII) ? mti_ascii_pack(mti, out) : mti_binary_pack(mti, out);
}
static bool mti_binary_unpack(mti_t *mti, const uint8_t *data, size_t len,size_t *consumed) {
	debug_conditional_define(false);
	if (len < 2) {
		debug_conditional_send("");
		return false;
	}
	mti->digits[0] = byte_get_left_nibble(data[0]);
	mti->digits[1] = byte_get_right_nibble(data[0]);
	mti->digits[2] = byte_get_left_nibble(data[1]);
	mti->digits[3] = byte_get_right_nibble(data[1]);
	*consumed = 2;
	debug_conditional_uint8array_send("mti:", (int8_t *)(mti->digits), 4);
	return true;
}
static bool mti_ascii_unpack(mti_t *mti, const uint8_t *data, size_t len,size_t *consumed) {
	debug_conditional_define(false);
	if (len < 4) {
		debug_conditional_send("");
		return false;
	}
	debug_conditional_send("");
	memcpy(mti->digits, data, 4);
	*consumed = 4;
	debug_conditional_uint8array_send("mti:", (int8_t *)(mti->digits), *consumed);
	return true;
}
bool mti_unpack(mti_t *mti, const uint8_t *data, size_t len,size_t *consumed) {
	debug_conditional_define(false);
	if (!mti || !data || !consumed) {
		debug_conditional_send("");
		return false;
	}
	debug_conditional_send("mti->format: %s", formattype_to_name(mti->format));
	return (mti->format == FORMATTYPE_ASCII) ?
			mti_ascii_unpack(mti, data, len, consumed) :
			mti_binary_unpack(mti, data, len, consumed);
}
void mti_clear(mti_t *mti) {
	if(!mti) {
		return;
	}
	formattype_t ft = mti_get_format(mti); /* preserve encoding */
	memory_clear(uint8_t,mti->digits, ARRAY_LENGTH(mti->digits));
    mti_set_fromat(mti, ft);

}
void mti_print(int8_t* thisFile,int8_t* thisFunction, size_t thisLine, int8_t* title, mti_t *mti) {
	debug_uint8Array_sendToFileStream(true,thisFile,thisFunction,thisLine,title,(int8_t *)(mti->digits),sizeof(mti->digits) , NULL);


}
