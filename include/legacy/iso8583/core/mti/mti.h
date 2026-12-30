#pragma once

#ifdef __cplusplus
extern "C" {
#endif
#include <core/mti/mticlass.h>
#include <core/mti/mtifunction.h>
#include <core/mti/mtiorigin.h>
#include <core/mti/mtiversion.h>
#include <core/formattype/formattype.h>
typedef struct {
    uint8_t digits[4];
    formattype_t format;
}mti_t;

void mti_set_fromat(mti_t *mti, formattype_t format);
formattype_t mti_get_format(mti_t *mti);
void mti_set_digits(mti_t *mti, formattype_t format, mtiversion_t ver, mticlass_t cls, mtifunction_t fn, mtiorigin_t or);
bool mti_pack(const mti_t *mti, bytearray_t *out);
bool mti_unpack(mti_t *mti, const uint8_t *data, size_t len,size_t *consumed);
void mti_clear(mti_t *mtib);
void mti_print(int8_t* thisFile,int8_t* thisFunction, size_t thisLine, int8_t* title, mti_t *mti);


#ifdef __cplusplus
}
#endif
