#pragma once

#ifdef __cplusplus
extern "C" {
#endif
#include <core/dataelement/field/fieldnumber.h>
#include <core/dataelement/field/fieldcontent.h>
#include <core/dataelement/field/fieldlength.h>
#include <core/formattype/formattype.h>
typedef struct {
	//========================================================================
	fieldnumber_t number;
    fieldcontent_t content;
    //========================================================================
    uint16_t max_len;
    fieldlength_t length;
    formattype_t length_frmat;   /* ASCII / BCD / BINARY */
    //========================================================================
    formattype_t value_format;    /* ASCII / BINARY */
    //========================================================================
} fieldformat_t;
#define FIELDFORMAT_INIT(number, content, max_len, length, length_frmat, value_format)\
		(fieldformat_t){number, content, max_len, length, length_frmat, value_format}

const fieldformat_t* fieldformat_find_by_number(const fieldformat_t fieldformat_array[], size_t fieldformat_array_length, fieldnumber_t number);

#ifdef __cplusplus
}
#endif
