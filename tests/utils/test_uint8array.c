#include "uint8array.h"
#include <string.h>
#include "../../../tests/testframwork/test_framework.h"

/* کوچیک‌تر کردن نوشتن ASSERT روی بافر */
#define ASSERT_BUF_EQ(buf, len, expect)                     \
    do {                                                    \
        ASSERT_EQ((len), sizeof(expect));                   \
        ASSERT_MEM_EQ((buf), (expect), sizeof(expect));     \
    } while (0)

/* =====================================================================
 * 1) Capacity / fill / is_hex
 * ===================================================================== */

TEST(test_uint8array_has_capacity_and_fill_and_is_hex)
{
    /* has_capacity */
    ASSERT_TRUE(uint8array_has_capacity(10, 3, 7));   /* دقیقاً پر می‌شود */
    ASSERT_FALSE(uint8array_has_capacity(10, 4, 7));  /* جا نمی‌شود */
    ASSERT_FALSE(uint8array_has_capacity(5, 6, 1));   /* used > total */

    /* fill */
    uint8_t buf[8] = {0};
    size_t w = uint8array_fill(buf, sizeof(buf), 0xAA, 5);
    ASSERT_EQ(w, 5);
    for (size_t i = 0; i < 5; ++i) {
        ASSERT_EQ(buf[i], 0xAA);
    }
    for (size_t i = 5; i < sizeof(buf); ++i) {
        ASSERT_EQ(buf[i], 0x00);
    }

    /* count > capacity => clamp */
    memset(buf, 0, sizeof(buf));
    w = uint8array_fill(buf, sizeof(buf), 0xBB, 16);
    ASSERT_EQ(w, sizeof(buf));
    for (size_t i = 0; i < sizeof(buf); ++i) {
        ASSERT_EQ(buf[i], 0xBB);
    }

    /* is_hex */
    const uint8_t hex1[] = "1A2b09Ff";
    ASSERT_TRUE(uint8array_is_hex(hex1, strlen((const char*)hex1)));

    const uint8_t not_hex1[] = "1X2Y";
    ASSERT_FALSE(uint8array_is_hex(not_hex1, strlen((const char*)not_hex1)));

    /* length==0 → false */
    ASSERT_FALSE(uint8array_is_hex((const uint8_t*)"12AB", 0));
}

/* =====================================================================
 * 2) Hex conversion (binary <-> ascii)
 * ===================================================================== */

TEST(test_uint8array_hex_conversion)
{
    uint8_t input[] = { 0x1A, 0x2B, 0xFF };
    uint8_t out_hex[16];

    size_t len = uint8array_convert_binaryhexarray_to_asciihexarray(
        out_hex, sizeof(out_hex), input, sizeof(input));
    ASSERT_EQ(len, 6);
    /* uppercase hex بر اساس پیاده‌سازی */
    ASSERT_STRN_EQ((char*)out_hex, "1A2BFF", len);

    /* to_hexstring – با '\0' */
    uint8_t hex_str[16];
    size_t len2 = uint8array_to_hexstring(
        hex_str, sizeof(hex_str), input, sizeof(input));
    ASSERT_EQ(len2, 6);
    ASSERT_STRN_EQ((char*)hex_str, "1A2BFF", len2);
    ASSERT_EQ(hex_str[len2], '\0');

    /* from_asciihexarray_with_lastnibble_padding – طول زوج */
    const uint8_t ascii1[] = "0A1B2C";
    uint8_t bin1[8];
    size_t bl1 = uint8array_from_asciihexarray_with_lastnibble_padding(
        bin1, sizeof(bin1), ascii1, strlen((const char*)ascii1), 0x0);
    ASSERT_EQ(bl1, 3);
    uint8_t expect1[] = { 0x0A, 0x1B, 0x2C };
    ASSERT_MEM_EQ(bin1, expect1, sizeof(expect1));

    /* طول فرد با padRightNibble */
    const uint8_t ascii2[] = "1A2B3";
    uint8_t bin2[8] = {0};
    size_t bl2 = uint8array_from_asciihexarray_with_lastnibble_padding(
        bin2, sizeof(bin2), ascii2, strlen((const char*)ascii2), 0x0);
    ASSERT_EQ(bl2, 3);
    uint8_t expect2[] = { 0x1A, 0x2B, 0x30 }; /* 0x3 + 0x0 */
    ASSERT_MEM_EQ(bin2, expect2, sizeof(expect2));
}

/* =====================================================================
 * 3) Copy / Move / Reverse
 * ===================================================================== */

TEST(test_uint8array_copy_and_move)
{
    const uint8_t src[] = { 1, 2, 3, 4, 5 };
    uint8_t out[8] = {0};

    /* copy_range وسط آرایه */
    size_t c = uint8array_copy_range(out, sizeof(out), src, sizeof(src), 1, 3);
    ASSERT_EQ(c, 3);
    uint8_t exp1[] = { 2, 3, 4 };
    ASSERT_MEM_EQ(out, exp1, c);

    /* copy_range با length بزرگ‌تر از باقی‌مانده → clamp */
    memset(out, 0, sizeof(out));
    c = uint8array_copy_range(out, sizeof(out), src, sizeof(src), 3, 10);
    ASSERT_EQ(c, 2);
    uint8_t exp2[] = { 4, 5 };
    ASSERT_MEM_EQ(out, exp2, c);

    /* move_range مشابه copy ولی با memmove */
    memset(out, 0, sizeof(out));
    c = uint8array_move_range(out, sizeof(out), src, sizeof(src), 2, 16);
    ASSERT_EQ(c, 3);
    uint8_t exp3[] = { 3, 4, 5 };
    ASSERT_MEM_EQ(out, exp3, c);

    /* copy کل آرایه */
    memset(out, 0, sizeof(out));
    c = uint8array_copy(out, sizeof(out), src, sizeof(src));
    ASSERT_EQ(c, sizeof(src));
    ASSERT_MEM_EQ(out, src, sizeof(src));
}

TEST(test_uint8array_reverse_and_reverse_range)
{
    const uint8_t src[] = { 1, 2, 3, 4, 5 };
    uint8_t out[8] = {0};

    /* reverse کامل */
    size_t r = uint8array_reverse(out, sizeof(out), src, sizeof(src));
    ASSERT_EQ(r, sizeof(src));
    uint8_t exp_full[] = { 5, 4, 3, 2, 1 };
    ASSERT_MEM_EQ(out, exp_full, sizeof(exp_full));

    /* reverse زیر-بازه [1..4) → 2,3,4 */
    memset(out, 0, sizeof(out));
    r = uint8array_reverse_range(out, sizeof(out), src, sizeof(src), 1, 3);
    ASSERT_EQ(r, sizeof(src));
    /* کل src کپی می‌شود، ولی فقط 2,3,4 معکوس می‌شوند → 1,4,3,2,5 */
    uint8_t exp_sub[] = { 1, 4, 3, 2, 5 };
    ASSERT_MEM_EQ(out, exp_sub, sizeof(exp_sub));
}

/* =====================================================================
 * 4) index_of / last_index_of
 * ===================================================================== */

TEST(test_uint8array_index_of_variants)
{
    const uint8_t a[] = { 9, 1, 2, 3, 2, 1 };

    int64_t idx = uint8array_index_of_range(a, sizeof(a), 0, sizeof(a), 2);
    ASSERT_EQ(idx, 2);

    idx = uint8array_index_of_range(a, sizeof(a), 3, 3, 2); /* در بخش پایانی */
    ASSERT_EQ(idx, 4);

    idx = uint8array_index_of_range(a, sizeof(a), 3, 2, 9); /* وجود ندارد */
    ASSERT_EQ(idx, -1);

    /* last_index_of_range */
    int64_t last = uint8array_last_index_of_range(a, sizeof(a), 0, sizeof(a), 1);
    ASSERT_EQ(last, 5);

    last = uint8array_last_index_of_range(a, sizeof(a), 1, 4, 2); /* بین 1..4 */
    ASSERT_EQ(last, 4);

    last = uint8array_last_index_of_range(a, sizeof(a), 2, 2, 9);
    ASSERT_EQ(last, -1);
}

/* =====================================================================
 * 5) make_space / insert_range / insert
 * ===================================================================== */

TEST(test_uint8array_make_space_and_insert)
{
    uint8_t buf[16] = { 1, 2, 3, 4, 5, 0,0,0,0,0,0,0,0,0,0,0 };
    size_t len = 5;

    /* make_space_range از وسط */
    len = uint8array_make_space_range(buf, sizeof(buf), len, 2, 2, 0xFF);
    ASSERT_EQ(len, 7);
    uint8_t exp1[] = { 1, 2, 0xFF, 0xFF, 3, 4, 5 };
    ASSERT_MEM_EQ(buf, exp1, len);

    /* insert_range روی همین بافر – با داده واقعی */
    const uint8_t src[] = { 8, 9 };
    len = uint8array_insert_range(buf, sizeof(buf), len, 3, src, sizeof(src), 0x00);
    ASSERT_EQ(len, 9);
    ////must be fixed from here
//    uint8_t exp2[] = { 1, 2, 0xFF, 8, 9, 3, 4, 5, 0x00 }; /* آخرین جای آزاد بدون مقدار خاص */
//    ASSERT_MEM_EQ(buf, exp2, len);
//
//    /* insert – wrapper ساده */
//    const uint8_t src2[] = { 7, 7, 7 };
//    len = uint8array_insert(buf, sizeof(buf), len, 0, src2, sizeof(src2));
//    ASSERT_EQ(len, 12);
//    uint8_t exp3[] = { 7,7,7, 1,2,0xFF,8,9,3,4,5,0x00 };
//    ASSERT_MEM_EQ(buf, exp3, len);
}

/* =====================================================================
 * 6) is_consist_of
 * ===================================================================== */

TEST(test_uint8array_is_consist_of)
{
    const uint8_t allowed[] = "ABC123";
    const uint8_t ok[]      = "A1B2C3";
    const uint8_t bad[]     = "A1X2";

    ASSERT_TRUE(uint8array_is_consist_of(ok,  strlen((const char*)ok),
                                         allowed, strlen((const char*)allowed)));
    ASSERT_FALSE(uint8array_is_consist_of(bad, strlen((const char*)bad),
                                          allowed, strlen((const char*)allowed)));

    /* length == 0 → false */
    ASSERT_FALSE(uint8array_is_consist_of((const uint8_t*)"A", 0, allowed, strlen((const char*)allowed)));
}

/* =====================================================================
 * 7) delete_* و insert_at / insert_bytes / replace_range / overwrite
 * ===================================================================== */

TEST(test_uint8array_delete_variants)
{
    uint8_t a[16] = { 0,1,2,3,4,5,6,7,8,9,0,0,0,0,0,0 };
    size_t len = 10;

    /* delete_from_index_to_length */
    len = uint8array_delete_from_index_to_length(a, sizeof(a), len, 2, 3);
    /* حذف 2,3,4 → [0,1,5,6,7,8,9] */
    ASSERT_EQ(len, 7);
    uint8_t exp1[] = { 0,1,5,6,7,8,9 };
    ASSERT_MEM_EQ(a, exp1, len);

    /* delete_range با start,end */
    len = uint8array_delete_range(a, sizeof(a), len, 1, 3);
    /* حذف 1,5 → [0,6,7,8,9] */
    ASSERT_EQ(len, 5);
    uint8_t exp2[] = { 0,6,7,8,9 };
    ASSERT_MEM_EQ(a, exp2, len);

    /* delete_at */
    len = uint8array_delete_at(a, sizeof(a), len, 0);
    /* حذف 0 → [6,7,8,9] */
    ASSERT_EQ(len, 4);
    uint8_t exp3[] = { 6,7,8,9 };
    ASSERT_MEM_EQ(a, exp3, len);

    /* delete_value – حذف اولین 8 */
    len = uint8array_delete_value(a, sizeof(a), len, 8);
    ASSERT_EQ(len, 3);
    uint8_t exp4[] = { 6,7,9 };
    ASSERT_MEM_EQ(a, exp4, len);

    /* delete_all_value – حذف همه 7 */
    a[0] = 7; a[1] = 7; a[2] = 9; a[3] = 7; a[4] = 0;
    len = 4;
    len = uint8array_delete_all_value(a, sizeof(a), len, 7);
    ASSERT_EQ(len, 1);
    uint8_t exp5[] = { 9 };
    ASSERT_MEM_EQ(a, exp5, len);
}

TEST(test_uint8array_insert_and_replace_and_overwrite)
{
    uint8_t a[16] = {1,2,3,4,5,0,0,0,0,0,0,0,0,0,0,0};
    size_t len = 5;

    /* insert_at */
    len = uint8array_insert_at(a, sizeof(a), len, 2, 0xAA);
    ASSERT_EQ(len, 6);
    uint8_t exp1[] = {1,2,0xAA,3,4,5};
    ASSERT_MEM_EQ(a, exp1, len);

    /* insert_bytes */
    const uint8_t src[] = { 9,9 };
    len = uint8array_insert_bytes(a, sizeof(a), len, 1, src, sizeof(src));
    ASSERT_EQ(len, 8);
    uint8_t exp2[] = {1,9,9,2,0xAA,3,4,5};
    ASSERT_MEM_EQ(a, exp2, len);

    /* overwrite_range – فقط روی بخشی از بافر */
    const uint8_t src2[] = {8,8,8};
    len = uint8array_overwrite_range(a, sizeof(a), len, 4, src2, sizeof(src2));
    ASSERT_EQ(len, 8);
    uint8_t exp3[] = {1,9,9,2,8,8,8,5};
    ASSERT_MEM_EQ(a, exp3, len);

    /* replace_range – طول متفاوت */
    const uint8_t rpl[] = { 0x11, 0x22 };
    len = uint8array_replace_range(a, sizeof(a), len, 1, 3, rpl, sizeof(rpl));
    /* حذف [9,9,2] و گذاشتن [11,22] → [1,11,22,8,8,8,5] */
    ASSERT_EQ(len, 7);
    uint8_t exp4[] = {1,0x11,0x22,8,8,8,5};
    ASSERT_MEM_EQ(a, exp4, len);
}

/* =====================================================================
 * 8) trim / contains / starts_with / ends_with
 * ===================================================================== */

TEST(test_uint8array_trim_and_contains_and_prefix_suffix)
{
    uint8_t a[16] = { 0,0,1,2,3,0,0,0,0,0,0,0,0,0,0,0 };
    size_t len = 6;

    len = uint8array_trim_left(a, sizeof(a), len, 0);
    ASSERT_EQ(len, 4);
    uint8_t exp1[] = {1,2,3,0};
    ASSERT_MEM_EQ(a, exp1, len);

    len = uint8array_trim_right(a, sizeof(a), len, 0);
    ASSERT_EQ(len, 3);
    uint8_t exp2[] = {1,2,3};
    ASSERT_MEM_EQ(a, exp2, len);

    /* دوباره اضافه کنیم برای تست trim کامل */
    a[3] = 0; a[4] = 0;
    len = 5;
    len = uint8array_trim(a, sizeof(a), len, 0);
    ASSERT_EQ(len, 3);
    ASSERT_MEM_EQ(a, exp2, len);

    /* contains */
    ASSERT_TRUE(uint8array_contains(a, len, 2));
    ASSERT_FALSE(uint8array_contains(a, len, 9));

    /* starts_with / ends_with */
    const uint8_t prefix[] = {1,2};
    const uint8_t suffix[] = {2,3};
    const uint8_t bad[]    = {2,1};

    ASSERT_TRUE(uint8array_starts_with(a, len, prefix, sizeof(prefix)));
    ASSERT_FALSE(uint8array_starts_with(a, len, bad,   sizeof(bad)));

    ASSERT_TRUE(uint8array_ends_with(a, len, suffix, sizeof(suffix)));
    ASSERT_FALSE(uint8array_ends_with(a, len, bad,   sizeof(bad)));
}

/* =====================================================================
 * 9) find_subarray / find_last_subarray
 * ===================================================================== */

TEST(test_uint8array_find_subarray_variants)
{
    const uint8_t a[]   = { 1,2,3,2,3,2,3,4 };
    const uint8_t pat[] = { 2,3 };

    int64_t idx = uint8array_find_subarray(a, sizeof(a), pat, sizeof(pat));
    ASSERT_EQ(idx, 1);

    int64_t last = uint8array_find_last_subarray(a, sizeof(a), pat, sizeof(pat));
    ASSERT_EQ(last, 5);

    /* pattern بزرگ‌تر از آرایه */
    const uint8_t pat2[] = { 1,2,3,4,5,6,7,8,9 };
    idx  = uint8array_find_subarray(a, sizeof(a), pat2, sizeof(pat2));
    last = uint8array_find_last_subarray(a, sizeof(a), pat2, sizeof(pat2));
    ASSERT_EQ(idx,  -1);
    ASSERT_EQ(last, -1);

    /* pattern خالی – رفتار خاص در پیاده‌سازی */
    int64_t idx_empty = uint8array_find_subarray(a, sizeof(a), (const uint8_t*)"", 0);
    ASSERT_EQ(idx_empty, 0); /* طبق کد: pattern_len == 0 → 0 */

    int64_t last_empty = uint8array_find_last_subarray(a, sizeof(a), (const uint8_t*)"", 0);
    ASSERT_EQ(last_empty, (int64_t)(sizeof(a) - 1)); /* طبق پیاده‌سازی */
}

/* =====================================================================
 * 10) bit_read / bit_set / bit_clear / bit_toggle
 * ===================================================================== */

TEST(test_uint8array_bit_operations)
{
    uint8_t bits[2] = { 0x00, 0x00 };

    /* قبل از هرچیز → همه صفر */
    ASSERT_EQ(uint8array_bit_read(bits, 2, 0), 0);
    ASSERT_EQ(uint8array_bit_read(bits, 2, 15), 0);

    /* set bit 3 (byte0) → 00001000 */
    ASSERT_TRUE(uint8array_bit_set(bits, 2, 3));
    ASSERT_EQ(uint8array_bit_read(bits, 2, 3), 1);
    ASSERT_EQ(bits[0], (uint8_t)0x08);

    /* toggle همان بیت → صفر شود */
    ASSERT_TRUE(uint8array_bit_toggle(bits, 2, 3));
    ASSERT_EQ(uint8array_bit_read(bits, 2, 3), 0);
    ASSERT_EQ(bits[0], (uint8_t)0x00);

    /* set بیت 12 (byte1, bit4) */
    ASSERT_TRUE(uint8array_bit_set(bits, 2, 12));
    ASSERT_EQ(uint8array_bit_read(bits, 2, 12), 1);
    ASSERT_EQ(bits[1], (uint8_t)0x10);

    /* clear همان بیت */
    ASSERT_TRUE(uint8array_bit_clear(bits, 2, 12));
    ASSERT_EQ(uint8array_bit_read(bits, 2, 12), 0);
    ASSERT_EQ(bits[1], (uint8_t)0x00);

    /* out-of-range → عمل نکند */
    ASSERT_FALSE(uint8array_bit_set(bits, 2, 16));
    ASSERT_EQ(uint8array_bit_read(bits, 2, 16), 0);
}

/* =====================================================================
 * 11) copy_from_index_* / reverse_from_index_*
 * ===================================================================== */

TEST(test_uint8array_copy_from_index_variants)
{
    const uint8_t src[] = { 10,20,30,40,50 };
    uint8_t out[8] = {0};

    size_t c = uint8array_copy_from_index_to_index(
        out, sizeof(out), src, sizeof(src), 1, 4);
    ASSERT_EQ(c, 3);
    uint8_t exp1[] = {20,30,40};
    ASSERT_MEM_EQ(out, exp1, c);

    memset(out, 0, sizeof(out));
    c = uint8array_copy_from_index(
        out, sizeof(out), src, sizeof(src), 2);
    ASSERT_EQ(c, 3);
    uint8_t exp2[] = {30,40,50};
    ASSERT_MEM_EQ(out, exp2, c);
}

TEST(test_uint8array_reverse_from_index_variants)
{
    const uint8_t src[] = { 1,2,3,4,5 };
    uint8_t out[8] = {0};

    size_t r = uint8array_reverse_from_index_to_index(
        out, sizeof(out), src, sizeof(src), 1, 4);
    ASSERT_EQ(r, sizeof(src));
    uint8_t exp1[] = {1,4,3,2,5};
    ASSERT_MEM_EQ(out, exp1, r);

    memset(out, 0, sizeof(out));
    r = uint8array_reverse_from_index(
        out, sizeof(out), src, sizeof(src), 2);
    ASSERT_EQ(r, sizeof(src));
    /* از index=2 تا آخر معکوس می‌شود: 1,2,5,4,3 */
    uint8_t exp2[] = {1,2,5,4,3};
    ASSERT_MEM_EQ(out, exp2, r);
}
