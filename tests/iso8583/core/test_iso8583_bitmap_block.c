#include <bitmap/bitmap.h>
#include "bytearray.h"
#include "../../../../tests/testframwork/test_framework.h"

static bytearray_t* ba_new(size_t cap) {
    bytearray_t* ba = bytearray_new_with_capacity(cap);
    ASSERT_NOT_NULL(ba);
    return ba;
}

/* ------------------------------------------------------------
 * 1) clear + set/test در primary
 * ------------------------------------------------------------ */
TEST(test_bitmap_primary_set_and_test)
{
	bitmap_t bm;
	bitmap_set_format(&bm, FORMATTYPE_BINARY);
    ASSERT_EQ(bitmap_get_format(&bm), FORMATTYPE_BINARY);
    bitmap_clear(&bm);
    ASSERT_EQ(bitmap_get_format(&bm), FORMATTYPE_BINARY);

    ASSERT_EQ(bitmap_get_count(&bm), 0); /* بعد از clear شما count را هم صفر می‌کنید */

    /* set field 2 */
    ASSERT_TRUE(bitmap_set_field(&bm, 2, true));
    ASSERT_TRUE(bitmap_test_field(&bm, 2));
    ASSERT_EQ(bitmap_get_count(&bm), 1);

    /* نباید secondary indicator روشن شود */
    ASSERT_FALSE(bitmap_has_secondary(&bm));

    /* یک فیلد دیگر */
    ASSERT_TRUE(bitmap_set_field(&bm, 3, true));
    ASSERT_TRUE(bitmap_test_field(&bm, 3));

    /* خاموش کردن field 2 */
    ASSERT_TRUE(bitmap_set_field(&bm, 2, false));
    ASSERT_FALSE(bitmap_test_field(&bm, 2));
    ASSERT_TRUE(bitmap_test_field(&bm, 3));
}

/* ------------------------------------------------------------
 * 2) secondary indicator باید با ست شدن یک فیلد >64 فعال شود
 *    (از 66 استفاده می‌کنیم تا با indicator tertiary تداخل نکند)
 * ------------------------------------------------------------ */
TEST(test_bitmap_secondary_indicator)
{
	bitmap_t bm;

	bitmap_set_format(&bm, FORMATTYPE_BINARY);
    ASSERT_EQ(bitmap_get_format(&bm), FORMATTYPE_BINARY);
    bitmap_clear(&bm);
    ASSERT_EQ(bitmap_get_format(&bm), FORMATTYPE_BINARY);

    /* با ست کردن field 66 باید secondary فعال شود */
    ASSERT_TRUE(bitmap_set_field(&bm, 66, true));
    ASSERT_TRUE(bitmap_test_field(&bm, 66));
    ASSERT_TRUE(bitmap_has_secondary(&bm));

    /* count باید 2 شود (primary + secondary) */
    ASSERT_EQ(bitmap_get_count(&bm), 2);

    /* خاموشش کنیم؛ چون payload دیگری نیست، باید secondary indicator خاموش شود */
    ASSERT_TRUE(bitmap_set_field(&bm, 66, false));
    ASSERT_FALSE(bitmap_test_field(&bm, 66));

    ASSERT_FALSE(bitmap_has_secondary(&bm));
    ASSERT_EQ(bitmap_get_count(&bm), 1);
}

/* ------------------------------------------------------------
 * 3) tertiary indicator باید وقتی فیلدی >128 ست می‌شود فعال شود
 *    (از field 130 استفاده می‌کنیم)
 * ------------------------------------------------------------ */
TEST(test_bitmap_tertiary_indicator)
{
	bitmap_t bm;
	bitmap_set_format(&bm, FORMATTYPE_BINARY);
	bitmap_clear(&bm);
	bitmap_set_format(&bm, FORMATTYPE_BINARY);


    ASSERT_TRUE(bitmap_set_field(&bm, 130, true));
    ASSERT_TRUE(bitmap_test_field(&bm, 130));

    /* باید secondary هم حاضر باشد چون tertiary بدون secondary معنی ندارد */
    ASSERT_TRUE(bitmap_has_secondary(&bm));

    /* count باید 3 شود (primary + secondary + tertiary) */
    ASSERT_EQ(bitmap_get_count(&bm), 3);

    /* خاموشش کنیم -> باید tertiary و secondary indicatorها ریست شوند */
    ASSERT_TRUE(bitmap_set_field(&bm, 130, false));
    ASSERT_FALSE(bitmap_test_field(&bm, 130));

    ASSERT_FALSE(bitmap_has_secondary(&bm));
    ASSERT_EQ(bitmap_get_count(&bm), 1);
}

/* ------------------------------------------------------------
 * 4) pack/unpack در حالت BINARY (primary-only)
 * ------------------------------------------------------------ */
TEST(test_bitmap_pack_unpack_binary_primary_only)
{
	bitmap_t bm;
	bitmap_set_format(&bm, FORMATTYPE_BINARY);
	bitmap_clear(&bm);
	bitmap_set_format(&bm, FORMATTYPE_BINARY);

    ASSERT_TRUE(bitmap_set_field(&bm, 2, true)); /* bit2 => 0x40 در byte0 */
    ASSERT_MEM_EQ(bm.value.primary,((uint8_t[]) {0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}), 8);
    ASSERT_EQ(bm.value.count,1);

    bytearray_t* out = ba_new(64);
    ASSERT_TRUE(bitmap_pack(&bm, out));

    ASSERT_EQ(bytearray_get_length(out), 8);
    ASSERT_EQ(out->data[0], 0x40); /* فقط field2 ست */

    /* حالا unpack */
    bitmap_t bm2;
    bitmap_clear(&bm2);
    bm2.format = FORMATTYPE_BINARY;

    size_t used = 0;
    ASSERT_TRUE(bitmap_unpack(&bm2, out->data, out->size, &used));
    ASSERT_EQ(used, 8);

    ASSERT_TRUE(bitmap_test_field(&bm2, 2));
    ASSERT_FALSE(bitmap_has_secondary(&bm2));

    bytearray_delete(out);
}

/* ------------------------------------------------------------
 * 5) pack/unpack در حالت ASCII-HEX (primary-only)
 *    انتظار: 0x40........ => "4000000000000000"
 * ------------------------------------------------------------ */
TEST(test_bitmap_pack_unpack_ascii_primary_only)
{
	bitmap_t bm;
	bitmap_set_format(&bm, FORMATTYPE_ASCII);
	bitmap_clear(&bm);
	bitmap_set_format(&bm, FORMATTYPE_ASCII);

    ASSERT_TRUE(bitmap_set_field(&bm, 2, true));

    bytearray_t* out = ba_new(64);
    ASSERT_TRUE(bitmap_pack(&bm, out));

    ASSERT_EQ(bytearray_get_length(out), 16);

    const uint8_t expected[] = "4000000000000000";
    ASSERT_MEM_EQ(out->data, expected, 16);

    /* unpack */
    bitmap_t bm2;
    bitmap_set_format(&bm2, FORMATTYPE_ASCII);
    bitmap_clear(&bm2);
    bitmap_set_format(&bm2, FORMATTYPE_ASCII);

    size_t used = 0;
    ASSERT_TRUE(bitmap_unpack(&bm2, out->data, out->size, &used));
    ASSERT_EQ(used, 16);

    ASSERT_TRUE(bitmap_test_field(&bm2, 2));
    ASSERT_FALSE(bitmap_has_secondary(&bm2));

    bytearray_delete(out);
}

/* ------------------------------------------------------------
 * 6) pack/unpack secondary در BINARY
 *    fields: 2 و 66
 *    primary byte0: indicator(0x80) + field2(0x40) => 0xC0
 *    secondary byte0: field66 => bit2 (index1) => 0x40
 * ------------------------------------------------------------ */
TEST(test_bitmap_pack_unpack_binary_with_secondary)
{
	bitmap_t bm;
	bitmap_set_format(&bm, FORMATTYPE_BINARY);
	bitmap_clear(&bm);
	bitmap_set_format(&bm, FORMATTYPE_BINARY);

    ASSERT_TRUE(bitmap_set_field(&bm, 2, true));
    ASSERT_TRUE(bitmap_set_field(&bm, 66, true));

    ASSERT_EQ(bitmap_get_count(&bm), 2);

    bytearray_t* out = ba_new(64);
    ASSERT_TRUE(bitmap_pack(&bm, out));
    ASSERT_EQ(bytearray_get_length(out), 16);

    ASSERT_EQ(out->data[0], 0xC0);     /* primary[0] */
    ASSERT_EQ(out->data[8], 0x40);     /* secondary[0] */

    /* unpack */
    bitmap_t bm2;
    bitmap_set_format(&bm2, FORMATTYPE_BINARY);
    bitmap_clear(&bm2);
    bitmap_set_format(&bm2, FORMATTYPE_BINARY);

    size_t used = 0;
    ASSERT_TRUE(bitmap_unpack(&bm2, out->data, out->size, &used));
    ASSERT_EQ(used, 16);

    ASSERT_TRUE(bitmap_test_field(&bm2, 2));
    ASSERT_TRUE(bitmap_test_field(&bm2, 66));
    ASSERT_TRUE(bitmap_has_secondary(&bm2));
    ASSERT_EQ(bm2.value.count, 2);

    bytearray_delete(out);
}

/* ------------------------------------------------------------
 * 7) pack/unpack tertiary در BINARY
 *    field: 130 (یعنی tertiary payload)
 *    انتظار count=3
 * ------------------------------------------------------------ */
TEST(test_bitmap_pack_unpack_binary_with_tertiary)
{
	bitmap_t bm;
	bitmap_set_format(&bm, FORMATTYPE_BINARY);
	bitmap_clear(&bm);
	bitmap_set_format(&bm, FORMATTYPE_BINARY);

    ASSERT_TRUE(bitmap_set_field(&bm, 130, true));
    ASSERT_EQ(bitmap_get_count(&bm), 3);

    bytearray_t* out = ba_new(64);
    ASSERT_TRUE(bitmap_pack(&bm, out));
    ASSERT_EQ(bytearray_get_length(out), 24);

    /* unpack */
    bitmap_t bm2;
    bitmap_set_format(&bm2, FORMATTYPE_BINARY);
    bitmap_clear(&bm2);
    bitmap_set_format(&bm2, FORMATTYPE_BINARY);

    size_t used = 0;
    ASSERT_TRUE(bitmap_unpack(&bm2, out->data, out->size, &used));
    ASSERT_EQ(used, 24);

    ASSERT_TRUE(bitmap_test_field(&bm2, 130));
    ASSERT_EQ(bitmap_get_count(&bm2), 3);

    bytearray_delete(out);
}
