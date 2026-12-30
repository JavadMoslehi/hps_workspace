#include <dataelement/field/fieldvalue.h>

bool fieldvalue_set(fieldvalue_t *fv, fieldownership_t ownership, const uint8_t*data, uint16_t data_length) {
	//data can be null and datalength can be 0 in iso8583
    if (!fv) return false;

    if (data_length == 0) {
        fv->data = NULL;
        fv->length = 0;
        fv->ownership = FIELDOWNERSHIP_BORROWED;
        return true;
    }

    if (!data) return false;

    uint8_t *p = NULL;
    if (ownership == FIELDOWNERSHIP_OWNED) {
        p = memory_new(uint8_t, data_length);
        if (!p) return false;
        memory_move(uint8_t, p, data, data_length);
    } else {
        p = (uint8_t*)data;
    }

    fv->data = p;
    fv->length = data_length;
    fv->ownership = ownership;
    return true;

}
size_t fieldvalue_get(const fieldvalue_t *fv, uint8_t*output_data, uint16_t output_data_capacity) {
	if(!fv || !output_data || output_data_capacity <=0) return 0;
	if (output_data_capacity >= fv->length) {
		memmove(output_data, fv->data, fv->length);
		return fv->length;
	}
	return 0;
}
void fieldvalue_delete(fieldvalue_t *fv) {
	if(!fv){ return; }
    if (fv->ownership == FIELDOWNERSHIP_OWNED && fv->data) {
    	memory_delete(fv->data);
    }
    fv->data = NULL;
    fv->length = 0;
    fv->ownership = FIELDOWNERSHIP_BORROWED;
}
