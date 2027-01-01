#include <core/iso8583.h>

iso8583_t * iso8583_init(iso8583_t *msg) {
	if(msg) memory_clear(iso8583_t, msg, 1);
	return msg;
}
void iso8583_clear(iso8583_t *msg) {
    if (!msg) { return; }
    dataelement_delete(&msg->de);
    bitmap_clear(&msg->bitmap);
    mti_clear(&msg->mti);
}




bool iso8583_pack(const iso8583_t* msg, const fieldformat_t iso8583_field_format_array[], size_t iso8583_field_format_array_length, bytearray_t* out) {
	debug_conditional_define(false);
    if (!msg || !iso8583_field_format_array || !out) {
    	debug_conditional_send("", "");
    	return false;
    }
    //================================MTI================================
    if (!mti_pack(&msg->mti, out)) {
    	debug_conditional_send("", "");
    	return false;
    }
    //================================MTI================================
    //================================Bitmap================================
    if (!bitmap_pack(&msg->bitmap, out)) {
    	debug_conditional_send("", "");
    	return false;
    }
    //================================Bitmap================================
    //================================data element================================
    /* Traverse fields in ascending order */
    fieldnumber_t number;
    for (number= 1; number <= (ARRAY_LENGTH(msg->de.fields)-1); ++number) {
        if (!bitmap_test_field(&msg->bitmap, number)) {
        	debug_conditional_send("", "");
        	continue;
        }
        /* find runtime value */
        const field_t* field = NULL;
        size_t i;
        for (i = 0; i < msg->de.count; ++i) {
            if (msg->de.fields[i].number == number) {
                field = &msg->de.fields[i];
                break;
            }
        }
        if (!field) {
        	debug_conditional_send("", "");
        	return false; /* bitmap says present, value missing */
        }
        const fieldformat_t*def = fieldformat_find_by_number(iso8583_field_format_array,
        		iso8583_field_format_array_length, number);
        if (!def) {
        	debug_conditional_send("", "");
        	return false; /* undefined field */
        }
        /* >>> FIX: pass encoding <<< */
        if (!field_pack(def, field, out)) {
        	debug_conditional_send("", "");
        	return false;
        }
    }
    //================================data element================================
    return true;
}
bool iso8583_unpack(iso8583_t* msg, const fieldformat_t iso8583_field_format_array[], size_t iso8583_field_format_array_length, const uint8_t* data, size_t len){
	debug_conditional_define(false);
    if (!msg || !data) {
    	debug_conditional_send("", "");
    	return false;
    }
    //====================================================================
    iso8583_clear(msg);
    //====================================================================
    size_t pos  = 0;
    size_t used = 0;
    //================================MTI================================
    if (!mti_unpack(&msg->mti, data, len, &used)) {
    	debug_conditional_send("", "");
    	return false;
    }
    pos += used;
    //================================MTI================================
    //================================Bitmap================================
    if (!bitmap_unpack(&msg->bitmap, data + pos, len - pos, &used)) {
    	debug_conditional_send("", "");
    	return false;
    }
    pos += used;
    //================================Bitmap================================
    //================================data element================================
    msg->de.count = 0;
    /* Traverse bitmap-defined fields */
    fieldnumber_t number;
    for (number = 1; number <= (ARRAY_LENGTH(msg->de.fields)-1); ++number) {

        if (!bitmap_test_field(&msg->bitmap, number)) {
        	debug_conditional_send("fieldnumber %d is off", number);
        	continue;
        }
        if (msg->de.count >= (ARRAY_LENGTH(msg->de.fields)-1)) {
        	debug_conditional_send("", "");
        	return false;
        }
        const fieldformat_t* def = fieldformat_find_by_number(iso8583_field_format_array, iso8583_field_format_array_length,number);
        if (!def) {
        	debug_conditional_send("", "");
        	return false; /* bitmap references unknown field */
        }
        field_t* field = &msg->de.fields[msg->de.count++];
        field->number = number;
        /* >>> FIX: pass encoding <<< */
        if (!field_unpack(def, field, data + pos, len - pos, &used)) {
        	debug_conditional_send("", "");
        	return false;
        }
        debug_conditional_send("fieldnumber: %d, parsed successfully", number);
        pos += used;
    }
    //================================data element================================
    debug_conditional_send("", "");
    return true;
}


//=================================================================================================================================
void iso8583_set_mti_format(iso8583_t *msg, formattype_t format) {
	if(msg) mti_set_fromat(&msg->mti, format);
}
formattype_t iso8583_get_mti_format(iso8583_t *msg) {
	return msg ? mti_get_format(&msg->mti):FORMATTYPE_ASCII;
}
void iso8583_set_mti(iso8583_t *msg, formattype_t enc, mtiversion_t ver, mticlass_t cls, mtifunction_t fn, mtiorigin_t or) {
	if(msg)mti_set_digits(&msg->mti, enc, ver, cls, fn,or);
}
bool iso8583_pack_mti(iso8583_t *msg, bytearray_t *out) {
	return msg ? mti_pack(&msg->mti, out) : false;
}
bool iso8583_unpack_mti(iso8583_t*msg, const uint8_t *data, size_t len,size_t *consumed) {
	return msg ? mti_unpack(&msg->mti, data, len, consumed) : false;
}
void iso8583_clear_mti(iso8583_t *msg) {
	if(msg) mti_clear(&msg->mti);
}

//=================================================================================================================================
uint8_t iso8583_get_bitmap_count(iso8583_t *msg) {
	return msg ? bitmap_get_count(&msg->bitmap) : 0;
}
void iso8583_set_bitmap_format(iso8583_t *msg, formattype_t enc) {
	if(msg) bitmap_set_format(&msg->bitmap, enc);
}
formattype_t iso8583_get_bitmap_format(iso8583_t *msg) {
	return msg ? bitmap_get_format(&msg->bitmap) : FORMATTYPE_ASCII;
}
void iso8583_clear_bitmap(iso8583_t *msg) {
	if(msg) bitmap_clear(&msg->bitmap);
}
bool iso8583_set_bitmap_field(iso8583_t *msg, fieldnumber_t number, bool val) {
	return msg ? bitmap_set_field(&msg->bitmap, number, val) : false;
}
bool iso8583_get_bitmap_field(iso8583_t *msg, fieldnumber_t number) {
	return msg ? bitmap_test_field(&msg->bitmap, number) : false;
}
bool iso8583_has_bitmap_secondary(iso8583_t *msg) {
	return msg ? bitmap_has_secondary(&msg->bitmap) : false;
}
bool iso8583_pack_bitmap(iso8583_t *msg, bytearray_t *out) {
	return msg ? bitmap_pack(&msg->bitmap, out) : false;
}
bool iso8583_unpack_bitmap(iso8583_t*msg, const uint8_t *data, size_t len,size_t *consumed) {
	return msg ? bitmap_unpack(&msg->bitmap, data, len, consumed) : false;
}
//=================================================================================================================================
bool iso8583_set_field(iso8583_t *msg, fieldownership_t ownership, fieldnumber_t number, const uint8_t*data, uint16_t data_length) {

//	if(!msg || !data || data_length == 0) {
//		return false;
//	}
//	if (dataelement_set_field(&msg->de, ownership, number, data, data_length)){
//		return bitmap_set_field(&msg->bitmap, number, true);
//	}
//	return false;
    if (!msg) return false;

    /* اجازه بده len==0 برای “empty but present” */
    if (data_length == 0) {
        /* برای پیام‌های ISO واقعی، data می‌تواند NULL باشد */
        data = NULL;
    } else {
        if (!data) return false;
    }

    if (dataelement_set_field(&msg->de, ownership, number, data, data_length)) {
        return bitmap_set_field(&msg->bitmap, number, true);
    }
    return false;
}
bool iso8583_set_field_binary(iso8583_t *msg, fieldownership_t ownership, fieldnumber_t number, const uint8_t*data, uint16_t data_length) {
	return iso8583_set_field(msg, ownership, number, data, data_length);
}
bool iso8583_set_field_string(iso8583_t *msg, fieldownership_t ownership, fieldnumber_t number, const uint8_t*data) {
	return iso8583_set_field(msg, ownership, number, data, string_length(data));
}
size_t iso8583_get_field(const iso8583_t *msg, fieldnumber_t number, uint8_t*output_data, uint16_t output_data_capacity) {
	return msg ?dataelement_get_field(&msg->de,number,output_data, output_data_capacity):0;
}
void iso8583_clear_fields(iso8583_t *msg) {
	if(msg) dataelement_delete(&msg->de);
}
//bool iso8583_has_field__(const iso8583_t *msg, fieldnumber_t number) {
//    if (!msg) return false;
//    return bitmap_test_field(&msg->bitmap, number);
//}
bool iso8583_has_field(const iso8583_t *msg, fieldnumber_t number) {
    if (!msg) return false;

    /* 1) Check data elements (source of truth) */
    size_t i;
    for (i = 0; i < msg->de.count; ++i) {
        if (msg->de.fields[i].number == number) {
            return true;
        }
    }

    return false;
}

bool iso8583_clear_field(iso8583_t *msg, fieldnumber_t number){
    if (!msg) return false;
    /* clear bitmap */
    bitmap_set_field(&msg->bitmap, number, false);
    /* remove from data element block */
    for (size_t i = 0; i < msg->de.count; ++i) {
        if (msg->de.fields[i].number == number) {
        	fieldvalue_delete(&msg->de.fields[i].value);
            /* compact array */
            memmove(&msg->de.fields[i],
                    &msg->de.fields[i + 1],
                    (msg->de.count - i - 1) * sizeof(field_t));
            msg->de.count--;
            return true;
        }
    }
    return true; /* bitmap cleared even if value not present */
}
bool iso8583_put_field(iso8583_t *msg, fieldnumber_t number, const uint8_t *data, uint16_t len){
    return iso8583_set_field(msg, FIELDOWNERSHIP_BORROWED, number, data,len);
}
bool iso8583_put_field_binary(iso8583_t *msg, fieldnumber_t number, const uint8_t *data, uint16_t len){
    return iso8583_set_field_binary(msg, FIELDOWNERSHIP_BORROWED, number, data, len);
}
bool iso8583_put_field_string(iso8583_t *msg, fieldnumber_t number, const uint8_t *data){
    return iso8583_set_field_binary(msg, FIELDOWNERSHIP_BORROWED, number, data, string_length(data));
}
bool iso8583_foreach_field(const iso8583_t *msg, iso8583fieldvisitor_t cb,void *user_ctx){
    if (!msg || !cb) return false;
    size_t i;
    for (i = 0; i < msg->de.count; ++i) {
        if (!cb(msg->de.fields[i].number, &msg->de.fields[i].value, user_ctx)) {
            return false;
        }
    }
    return true;
}
void iso8583_reset_fields(iso8583_t *msg) {
    if (!msg) return;
    dataelement_delete(&msg->de);
    bitmap_clear(&msg->bitmap);
}
/**
 * @brief Clone all BORROWED field values into OWNED memory.
 *
 * After this call, the message becomes independent of input buffer lifetime.
 */
bool iso8583_clone_fields(iso8583_t *msg) {
    if (!msg) return false;
    for (size_t i = 0; i < msg->de.count; ++i) {
    	fieldvalue_t *fv = &msg->de.fields[i].value;
        if (fv->ownership == FIELDOWNERSHIP_BORROWED) {
            if (!fv->data || fv->length == 0) {
                return false;
            }
            uint8_t *copy = memory_new(uint8_t, fv->length);
            if (!copy) {
                return false;
            }

            memory_move(uint8_t, copy, fv->data, fv->length);

            fv->data = copy;
            fv->ownership = FIELDOWNERSHIP_OWNED;
            //It must not be memory_delete
        }
    }
    return true;
}
bool iso8583_is_detached(const iso8583_t *msg){
    if (!msg) return false;
    for (size_t i = 0; i < msg->de.count; ++i) {
        if (msg->de.fields[i].value.ownership == FIELDOWNERSHIP_BORROWED)  return false;
    }
    return true;
}

void iso8583_print(uint8_t* thisFile,uint8_t* thisFunction, size_t thisLine, iso8583_t *msg) {
	int8_t title[20] = { 0 };
	//------------------------------------------------------------------------------------------------------------
	debug_uint8Array_sendToFileStream(true,
			(int8_t *)(thisFile),
			(const int8_t *)(thisFunction),
			thisLine,
			(int8_t*)"mti: ",
			(int8_t*)msg->mti.digits,
			ARRAY_LENGTH(msg->mti.digits),
			NULL);
	//------------------------------------------------------------------------------------------------------------
	size_t i;
	for (i	= 0; i < msg->bitmap.value.count; ++i) {
		switch (i) {
		case 0:
		case 1:
			debug_uint8Array_sendToFileStream(true,
					(int8_t*)thisFile,
					(int8_t*)thisFunction,
					thisLine,
					(int8_t*)"bitmap primary: ",
					(int8_t*)msg->bitmap.value.primary,
					ARRAY_LENGTH(msg->bitmap.value.primary),
					NULL);
			break;
		case 2:
			debug_uint8Array_sendToFileStream(true,
					(int8_t*)thisFile,
					(int8_t*)thisFunction,
					thisLine,
					(int8_t*)"bitmap secondary: ",
					(int8_t*)msg->bitmap.value.secondary,
					ARRAY_LENGTH(msg->bitmap.value.secondary),
					NULL);
			break;
		case 3:
			debug_uint8Array_sendToFileStream(true,
					(int8_t*)thisFile,
					(int8_t*)thisFunction,
					thisLine,
					(int8_t*)"bitmap tertiary: ",
					(int8_t*)msg->bitmap.value.tertiary,
					ARRAY_LENGTH(msg->bitmap.value.tertiary),
					NULL);
			break;
		}
	}
	//------------------------------------------------------------------------------------------------------------
	for (i = 0; i < msg->de.count; ++i) {
		if (iso8583_get_bitmap_field(msg, msg->de.fields[i].number)
				||(msg->de.fields[i].value.length > 0 && msg->de.fields[i].value.data)) {
			memory_clear(int8_t, title, sizeof(title));
			sprintf((char*)title, "field[%03hu]: ", msg->de.fields[i].number);
			debug_uint8Array_sendToFileStream(true,
					(int8_t*)thisFile,
					(int8_t*)thisFunction,
					thisLine,
					(int8_t*)title,
					(int8_t*)msg->de.fields[i].value.data,
					msg->de.fields[i].value.length,
					NULL);
		}
	}
	//------------------------------------------------------------------------------------------------------------
}
