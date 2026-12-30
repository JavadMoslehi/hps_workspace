#include <dataelement/dataelement.h>

bool dataelement_set_field(dataelement_t *deb,fieldownership_t ownership, fieldnumber_t number, const uint8_t*data, uint16_t data_length) {
	//data can be null and datalength can be 0 in iso8583
    if (!deb || (deb->count >= (ARRAY_LENGTH(deb->fields) - 1))) return false;
    /* فقط اگر len>0 بود data باید غیر NULL باشد */
    if (data_length > 0 && !data) return false;
    field_t *f = &deb->fields[deb->count++];
    return field_set(f, ownership, number, data, data_length);
}

size_t dataelement_get_field(const dataelement_t *deb,fieldnumber_t number, uint8_t*output_data, uint16_t output_data_capacity) {
	if(!deb || !output_data || output_data_capacity <= 0) { return 0; }
	for (size_t i = 0; i < deb->count; i++) {
		size_t len = field_get(&deb->fields[i], number, output_data, output_data_capacity);
	    if (len > 0) { return len; }
	}
	return 0;
}
void dataelement_delete(dataelement_t *de) {
	if(!de) { return; }
	//very important for defensive clamp
    if (de->count > ISO8583_MAX_FIELDS) {
        de->count = ISO8583_MAX_FIELDS; // defensive clamp
    }
    //very important for defensive clamp
    for (size_t i= 0; i < de->count; ++i) {
    	fieldvalue_delete(&de->fields[i].value);
    }
    de->count = 0;
}
