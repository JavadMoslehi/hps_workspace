#include "bitwise.h"
#include "uint8array.h"

#include "../../../tests/testframwork/test_framework.h"
/* ============================================================================================
 * Helper: reset buffer
 * ============================================================================================ */
static void fill(uint8_t *buf, size_t n, uint8_t v) {
    for (size_t i = 0; i < n; i++)
        buf[i] = v;
}


TEST(test_bitwise_uint8array_has_bit) {
	uint8_t a[] = { 0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66 };
	for (size_t a_length  = 0; a_length < ARRAY_LENGTH(a); ++a_length) {
		for (size_t i	= 0; i < (a_length * 8); ++i) {
			ASSERT_EQ(bitwise_uint8array_has_bit(a,ARRAY_LENGTH(a), i), true);
		}
	}
}


TEST(test_bitwise_uint8array_read_bit) {
	uint8_t a[] = { 0x01,
			//0x22, 0x33, 0x44, 0x55, 0x66
	};
	ASSERT_EQ(bitwise_uint8array_read_bit(a, ARRAY_LENGTH(a),0, BIT_ORDER_LSB0),1);
	ASSERT_EQ(bitwise_uint8array_read_bit(a, ARRAY_LENGTH(a),0, BIT_ORDER_MSB0),0);
}

TEST(test_bitwise_uint8array_set_bit) {
	{
		uint8_t buf[2] = {0};
		ASSERT_TRUE(bitwise_uint8array_set_bit(buf, ARRAY_LENGTH(buf), 0, BIT_ORDER_LSB0));
		ASSERT_EQ(buf[0], 0x01);

		ASSERT_TRUE(bitwise_uint8array_set_bit(buf, ARRAY_LENGTH(buf), 1, BIT_ORDER_LSB0));
		ASSERT_EQ(buf[0], 0x03);
	}
	{
		uint8_t buf[2] = {0};
		ASSERT_TRUE(bitwise_uint8array_set_bit(buf, ARRAY_LENGTH(buf), 0, BIT_ORDER_MSB0));
		ASSERT_EQ(buf[0], 0x80);

		ASSERT_TRUE(bitwise_uint8array_set_bit(buf, ARRAY_LENGTH(buf), 1, BIT_ORDER_MSB0));
		ASSERT_EQ(buf[0], 0xC0);
	}
}
TEST(test_bitwise_uint8array_clear_bit) {
	uint8_t buf[2] = {0};
	for (size_t i	= 0; i < (ARRAY_LENGTH(buf) * 8); ++i) {
		ASSERT_EQ(bitwise_uint8array_read_bit(buf, ARRAY_LENGTH(buf),0, BIT_ORDER_LSB0),0);
	}
	fill(buf, 2, 0xff);
	for (size_t i	= 0; i < (ARRAY_LENGTH(buf) * 8); ++i) {
		ASSERT_EQ(bitwise_uint8array_read_bit(buf, ARRAY_LENGTH(buf),0, BIT_ORDER_LSB0),1);
	}
    ASSERT_TRUE(bitwise_uint8array_clear_bit(buf, ARRAY_LENGTH(buf), 0, BIT_ORDER_MSB0));
    ASSERT_EQ(buf[0], 0x7f);

    ASSERT_TRUE(bitwise_uint8array_clear_bit(buf, ARRAY_LENGTH(buf), 1, BIT_ORDER_MSB0));
    ASSERT_EQ(buf[0], 0x3f);

    ASSERT_TRUE(bitwise_uint8array_clear_bit(buf, ARRAY_LENGTH(buf), 6, BIT_ORDER_MSB0));
    ASSERT_EQ(buf[0], 0x3D);

}
TEST(test_bitwise_uint8array_toggle_bit) {
	uint8_t buf[2] = {0};
	for (size_t i	= 0; i < (ARRAY_LENGTH(buf) * 8); ++i) {
		ASSERT_EQ(bitwise_uint8array_read_bit(buf, ARRAY_LENGTH(buf),i, BIT_ORDER_LSB0),0);
	}
	fill(buf, 2, 0x7f);
	//ASSERT_EQ(bitwise_uint8array_read_bit(buf, ARRAY_LENGTH(buf),7, BIT_ORDER_LSB0),0);
	for (size_t i= 0; i < (ARRAY_LENGTH(buf) * 8); ++i) {
		uint8_t expexted = (i == 7) || (i == 15) ? 0 : 1;
		ASSERT_EQ(bitwise_uint8array_read_bit(buf, ARRAY_LENGTH(buf),i, BIT_ORDER_LSB0),expexted);
	}

	for (size_t i = 0; i < (ARRAY_LENGTH(buf) * 8); ++i) {
		ASSERT_EQ(bitwise_uint8array_toggle_bit(buf, ARRAY_LENGTH(buf),i, BIT_ORDER_LSB0), true);
	}

	uint8_t expected[] = {0x80, 0x80};
	ASSERT_MEM_EQ(buf, expected, ARRAY_LENGTH(buf));
}

TEST(test_bitwise_uint8array_set_bit_to) {
    uint8_t buf[1] = {0};

    ASSERT_TRUE(bitwise_uint8array_set_bit_to(buf, ARRAY_LENGTH(buf), 0, BIT_ORDER_LSB0, true));
    ASSERT_EQ(buf[0], 0x01);

    ASSERT_TRUE(bitwise_uint8array_set_bit_to(buf, ARRAY_LENGTH(buf), 0, BIT_ORDER_LSB0, false));
    ASSERT_EQ(buf[0], 0x00);


    ASSERT_TRUE(bitwise_uint8array_set_bit_to(buf, ARRAY_LENGTH(buf), 0, BIT_ORDER_MSB0, true));
    ASSERT_EQ(buf[0], 0x80);

    ASSERT_TRUE(bitwise_uint8array_set_bit_to(buf, ARRAY_LENGTH(buf), 0, BIT_ORDER_MSB0, false));
    ASSERT_EQ(buf[0], 0x00);
}

TEST(test_bitwise_uint8array_set_range)
{
    uint8_t buf[2] = {0};
    ASSERT_TRUE(bitwise_uint8array_set_range(buf, 2, 0, 16, BIT_ORDER_LSB0, true));
    ASSERT_MEM_EQ(buf, &((uint8_t[]){0xFF, 0xFF}), 2);


    ASSERT_TRUE(bitwise_uint8array_set_range(buf, 2, 0, 8, BIT_ORDER_LSB0, false));
    ASSERT_MEM_EQ(buf, &((uint8_t[]){0x00, 0xFF}), 2);

    fill(buf, 2, 0x00);
    ASSERT_MEM_EQ(buf, &((uint8_t[]){0x00, 0x00}), 2);

    ASSERT_TRUE(bitwise_uint8array_set_range(buf, 2, 0, 4, BIT_ORDER_MSB0, true));
    ASSERT_MEM_EQ(buf, &((uint8_t[]){0xf0, 0x00}), 2);

    ASSERT_TRUE(bitwise_uint8array_set_range(buf, 2, 12, 4, BIT_ORDER_MSB0, true));
    ASSERT_MEM_EQ(buf, &((uint8_t[]){0xf0, 0x0f}), 2);

}

TEST(test_bitwise_uint8array_clear_all)
{
    uint8_t buf[2];

    fill(buf, 2, 0xFF);
    ASSERT_MEM_EQ(buf, &((uint8_t[]){0xff, 0xff}), 2);

    ASSERT_TRUE(bitwise_uint8array_clear_all(buf, 2));
    ASSERT_MEM_EQ(buf, &((uint8_t[]){0x00, 0x00}), 2);
}
TEST(test_bitwise_uint8array_any_set) {
    uint8_t buf[2];

    fill(buf, 2, 0x00);
    ASSERT_MEM_EQ(buf, &((uint8_t[]){0x00, 0x00}), 2);
    ASSERT_FALSE(bitwise_uint8array_any_set(buf, 2));

    ASSERT_TRUE(bitwise_uint8array_set_bit_to(buf, ARRAY_LENGTH(buf), 0, BIT_ORDER_LSB0, true));
    ASSERT_MEM_EQ(buf, &((uint8_t[]){0x01, 0x00}), 2);

    ASSERT_TRUE(bitwise_uint8array_any_set(buf, 2));

}
TEST(test_bitwise_uint8array_popcount) {
    uint8_t buf[2] = {0xFF, 0x0F};
    ASSERT_EQ(bitwise_uint8array_popcount(buf, 2), (size_t)12);

    fill(buf, 2, 0x11);
    ASSERT_EQ(bitwise_uint8array_popcount(buf, 2), (size_t)4);
}
TEST(test_bitwise_uint8array_find_first_set) {
	uint8_t buf[2] = {0};

	size_t pos;

	ASSERT_FALSE(bitwise_uint8array_find_first_set(buf, 2, BIT_ORDER_LSB0, &pos));

	buf[0] = 0x10; // bit 4 set (LSB-first)
	ASSERT_TRUE(bitwise_uint8array_find_first_set(buf, 2, BIT_ORDER_LSB0, &pos));
	ASSERT_EQ(pos, 4);
}



TEST(test_bitwise_uint8array_find_first_clear) {
    uint8_t buf[2] = {0xFF, 0xff};
	size_t pos;

	ASSERT_FALSE(bitwise_uint8array_find_first_clear(buf, 2, BIT_ORDER_LSB0, &pos));

	buf[0]= 0xef;
	ASSERT_TRUE(bitwise_uint8array_find_first_clear(buf, 2, BIT_ORDER_LSB0, &pos));
	ASSERT_EQ(pos, 4);
}

//TEST(bitwise_uint8array_clear_all_any_set)
//{
//    uint8_t buf[2];
//
//    fill(buf, 2, 0xFF);
//
//    ASSERT_TRUE(bitwise_uint8array_any_set(buf, 2));
//
//    ASSERT_TRUE(bitwise_uint8array_clear_all(buf, 2));
//
//    ASSERT_FALSE(bitwise_uint8array_any_set(buf, 2));
//}

///* ============================================================================================
// * Test: bit64_* (scalar operations)
// * ============================================================================================ */
//TEST(test_bit64_set_to) {
//	uint64_t v = 0;
//	ASSERT_EQ(bit64_set_to(v, 0, true), 0X0000000000000001);
//	ASSERT_EQ(bit64_set_to(v, 1, true), 0X0000000000000002);
//	ASSERT_EQ(bit64_set_to(v, 2, true), 0X0000000000000004);
//	ASSERT_EQ(bit64_set_to(v, 3, true), 0X0000000000000008);
//	ASSERT_EQ(bit64_set_to(v, 4, true), 0X0000000000000010);
//}


//
//TEST(bit64_basic_set_clear_toggle)
//{
//    uint64_t v = 0;
//
//    v = bit64_set(v, 1);
//    ASSERT_EQ(v, 0x2);
//
//    v = bit64_set(v, 5);
//    ASSERT_EQ(v, 0x22);
//
//    v = bit64_clear(v, 1);
//    ASSERT_EQ(v, 0x20);
//
//    v = bit64_toggle(v, 5);
//    ASSERT_EQ(v, 0x00);
//
//    v = bit64_toggle(v, 0);
//    ASSERT_EQ(v, 0x01);
//}

//TEST(bit64_test_and_set_to)
//{
//    uint64_t v = 0;
//
//    ASSERT_FALSE(bit64_test(v, 3));
//
//    v = bit64_set_to(v, 3, true);
//    ASSERT_TRUE(bit64_test(v, 3));
//
//    v = bit64_set_to(v, 3, false);
//    ASSERT_FALSE(bit64_test(v, 3));
//}
//
///* ============================================================================================
// * Test: bitbuf basic single-bit operations
// * ============================================================================================ */
//
//TEST(bitwise_uint8array_read_write_lsb0)
//{
//    uint8_t buf[2] = {0};
//
//    ASSERT_TRUE(bitwise_uint8array_set_bit(buf, 2, 0, BIT_ORDER_LSB0));
//    ASSERT_EQ(buf[0], 0x01);
//
//    ASSERT_TRUE(bitwise_uint8array_set_bit(buf, 2, 7, BIT_ORDER_LSB0));
//    ASSERT_EQ(buf[0], 0x81);
//
//    ASSERT_TRUE(bitwise_uint8array_clear_bit(buf, 2, 0, BIT_ORDER_LSB0));
//    ASSERT_EQ(buf[0], 0x80);
//
//    ASSERT_TRUE(bitwise_uint8array_toggle_bit(buf, 2, 7, BIT_ORDER_LSB0));
//    ASSERT_EQ(buf[0], 0x00);
//
//    ASSERT_EQ(bitwise_uint8array_read_bit(buf, 2, 0, BIT_ORDER_LSB0), 0);
//}
//
//TEST(bitwise_uint8array_read_write_msb0)
//{
//    uint8_t buf[2] = {0};
//
//    ASSERT_TRUE(bitwise_uint8array_set_bit(buf, 2, 0, BIT_ORDER_MSB0));
//    ASSERT_EQ(buf[0], 0x80);
//
//    ASSERT_TRUE(bitwise_uint8array_set_bit(buf, 2, 7, BIT_ORDER_MSB0));
//    ASSERT_EQ(buf[0], 0x81);
//
//    ASSERT_TRUE(bitwise_uint8array_clear_bit(buf, 2, 0, BIT_ORDER_MSB0));
//    ASSERT_EQ(buf[0], 0x01);
//
//    ASSERT_TRUE(bitwise_uint8array_toggle_bit(buf, 2, 7, BIT_ORDER_MSB0));
//    ASSERT_EQ(buf[0], 0x00);
//
//    ASSERT_EQ(bitwise_uint8array_read_bit(buf, 2, 0, BIT_ORDER_MSB0), 0);
//}
//

//
//
//
//
//
//TEST(bitwise_uint8array_invalid)
//{
//    uint8_t buf[1] = {0};
//
//    ASSERT_FALSE(bitwise_uint8array_set_bit(NULL, 1, 0, BIT_ORDER_LSB0));
//    ASSERT_FALSE(bitwise_uint8array_clear_bit(NULL, 1, 0, BIT_ORDER_LSB0));
//    ASSERT_FALSE(bitwise_uint8array_toggle_bit(NULL, 1, 0, BIT_ORDER_LSB0));
//
//    ASSERT_EQ(bitwise_uint8array_read_bit(NULL, 1, 0, BIT_ORDER_LSB0), 0);
//
//    // invalid bit index
//    ASSERT_FALSE(bitwise_uint8array_set_bit(buf, 1, 9, BIT_ORDER_LSB0));
//}
//
///* ============================================================================================
// * Test: range operations
// * ============================================================================================ */
//



//
///* ============================================================================================
// * Test: ISO8583 helpers
// * ============================================================================================ */
//
//TEST(iso8583_field_to_bit_index_basic)
//{
//    size_t idx;
//
//    ASSERT_TRUE(iso8583_field_to_bit_index(1, 8, &idx));
//    ASSERT_EQ(idx, 0);
//
//    ASSERT_TRUE(iso8583_field_to_bit_index(64, 8, &idx));
//    ASSERT_EQ(idx, 63);
//
//    ASSERT_FALSE(iso8583_field_to_bit_index(65, 8, &idx));
//    ASSERT_FALSE(iso8583_field_to_bit_index(0, 8, &idx));
//}
//
//TEST(iso8583_set_get_field)
//{
//    uint8_t bitmap[16] = {0};
//
//    ASSERT_TRUE(iso8583_set_field(bitmap, 16, 1, true));  // MSB of byte 0
//    ASSERT_EQ(bitmap[0], 0x80);
//
//    ASSERT_TRUE(iso8583_set_field(bitmap, 16, 8, true));  // LSB of byte 0
//    ASSERT_EQ(bitmap[0], 0x81);
//
//    ASSERT_EQ(iso8583_get_field(bitmap, 16, 1), 1);
//    ASSERT_EQ(iso8583_get_field(bitmap, 16, 8), 1);
//
//    ASSERT_TRUE(iso8583_set_field(bitmap, 16, 1, false));
//    ASSERT_EQ(iso8583_get_field(bitmap, 16, 1), 0);
//}
//
////TEST(iso8583_has_secondary)
////{
////    uint8_t bitmap[8] = {0};
////
////    ASSERT_FALSE(iso8583_has_secondary(bitmap, 8));
////
////    iso8583_set_field(bitmap, 8, 1, true); // secondary bitmap flag
////    ASSERT_TRUE(iso8583_has_secondary(bitmap, 8));
////}
