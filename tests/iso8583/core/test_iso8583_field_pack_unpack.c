#include <dataelement/field/field.h>
#include "bytearray.h"
#include "../../../../tests/testframwork/test_framework.h"

/* ---------------------------------------------
 * Field format samples
 * --------------------------------------------- */
static const fieldformat_t FIELD_PAN = {
    .number     = FIELDNUMBER_PAN,
    .content    = FIELDCONTENT_NUMERIC,
    .max_len    = 19,
    .length     = FIELDLENGTH_LLVAR,
    .length_frmat = FORMATTYPE_ASCII,
    .value_format  = FORMATTYPE_ASCII
};

static const fieldformat_t FIELD_STAN = {
    .number     = FIELDNUMBER_STAN,
    .content    = FIELDCONTENT_NUMERIC,
    .max_len    = 6,
    .length     = FIELDLENGTH_FIXED,
    .length_frmat = FORMATTYPE_ASCII,
    .value_format  = FORMATTYPE_ASCII
};

/* ============================================================
 * TEST: Fixed length pack/unpack
 * ============================================================ */
TEST(test_field_fixed_pack_unpack)
{
	field_t field;
    const uint8_t stan[] = "123456";

    ASSERT_TRUE(field_set(&field,FIELDOWNERSHIP_BORROWED,FIELDNUMBER_STAN,stan,sizeof(stan) - 1));

    bytearray_t* out = bytearray_new_with_capacity(16);
    ASSERT_TRUE(field_pack(&FIELD_STAN, &field, out));

    ASSERT_EQ(out->size, 6);
    ASSERT_MEM_EQ(out->data, stan, 6);

    field_t unpacked;
    size_t used = 0;

    ASSERT_TRUE(field_unpack(&FIELD_STAN, &unpacked,out->data, out->size, &used));

    ASSERT_EQ(used, 6);
    ASSERT_EQ(unpacked.value.length, 6);
    ASSERT_MEM_EQ(unpacked.value.data, stan, 6);

    bytearray_delete(out);
}

/* ============================================================
 * TEST: LLVAR pack/unpack
 * ============================================================ */
TEST(test_field_llvar_pack_unpack)
{
	field_t field;
    const uint8_t pan[] = "4578123412341234";

    ASSERT_TRUE(field_set(&field,FIELDOWNERSHIP_BORROWED,FIELDNUMBER_PAN,pan,sizeof(pan) - 1));

    bytearray_t* out = bytearray_new_with_capacity(32);
    ASSERT_TRUE(field_pack(&FIELD_PAN, &field, out));

    /* "16" + PAN */
    ASSERT_EQ(out->size, 2 + 16);
    ASSERT_MEM_EQ(out->data, "16", 2);
    ASSERT_MEM_EQ(out->data + 2, pan, 16);

    field_t unpacked;
    size_t used = 0;

    ASSERT_TRUE(field_unpack(&FIELD_PAN,&unpacked,out->data,out->size,&used));

    ASSERT_EQ(used, 18);
    ASSERT_EQ(unpacked.value.length, 16);
    ASSERT_MEM_EQ(unpacked.value.data, pan, 16);

    bytearray_delete(out);
}
