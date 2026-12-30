#include <dataelement/field/fieldformat.h>
const fieldformat_t* fieldformat_find_by_number(const fieldformat_t fieldformat_array[], size_t fieldformat_array_length, fieldnumber_t number) {
	for (size_t i = 0; i < fieldformat_array_length; ++i) {
        if (fieldformat_array[i].number == number) {
        	return &fieldformat_array[i];
        }
    }
    return NULL;
}
