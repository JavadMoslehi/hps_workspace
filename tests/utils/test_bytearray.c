#include "bytearray.h"
#include "../../../tests/testframwork/test_framework.h"




/* =============================
 * Helper macro
 * ============================= */
 
#define ASSERT_BYTEARRAY_EQ(ba, arr, len) \
    do { \
        ASSERT_EQ(bytearray_get_length(ba), (len)); \
        for (size_t _i = 0; _i < (len); _i++) { \
            ASSERT_EQ(ba->data[_i], arr[_i]); \
        } \
    } while (0)

/* =====================================================================
 * TEST 1 — ساخت، ظرفیت، طول، is_empty
 * ===================================================================== */


TEST(test_bytearray_new_with_capacity)
{
    bytearray_t *ba = NULL;
    {
        ba = bytearray_new_with_capacity(0);
        ASSERT_NOT_NULL(ba);
        ASSERT_NOT_NULL(ba->data);
    	ASSERT_TRUE(bytearray_is_empty(ba));
    	ASSERT_TRUE(bytearray_has_capacity(ba));
        {
			bytearray_delete(ba);
			ASSERT_NEQ(ba, NULL);
			ba=NULL;
			ASSERT_EQ(ba, NULL);
        }
    }
    {
    	ba = bytearray_new_with_capacity(0);
    	ASSERT_NOT_NULL(ba);
    	ASSERT_NEQ(ba->data, NULL);
    	ASSERT_EQ(bytearray_get_length(ba), 0);
    	ASSERT_EQ(bytearray_get_capacity(ba), 16);
    	ASSERT_TRUE(bytearray_is_empty(ba));
    	ASSERT_TRUE(bytearray_has_capacity(ba));
        {
			bytearray_delete(ba);
			ASSERT_NEQ(ba, NULL);
			ba=NULL;
			ASSERT_EQ(ba, NULL);
        }
    }
    {
    	ba = bytearray_new_with_capacity(32);
    	ASSERT_NOT_NULL(ba);
    	ASSERT_NOT_NULL(ba->data);
    	ASSERT_EQ(bytearray_get_length(ba), 0);
    	ASSERT_EQ(bytearray_get_capacity(ba), 32);
    	ASSERT_TRUE(bytearray_is_empty(ba));
    	ASSERT_TRUE(bytearray_has_capacity(ba));
        {
			bytearray_delete(ba);
			ASSERT_NEQ(ba, NULL);
			ba=NULL;
			ASSERT_EQ(ba, NULL);
        }
    }
    
}

TEST(test_bytearray_new_with_data) {
    bytearray_t *ba = NULL;
    {
        ba = bytearray_new_with_data((uint8_t[]){0x11, 0x22, 0x33, 0x44}, 4);
        ASSERT_NOT_NULL(ba);
        ASSERT_NOT_NULL(ba->data);
    	ASSERT_EQ(bytearray_get_length(ba), 4);
    	ASSERT_EQ(bytearray_get_capacity(ba), 4);
    	ASSERT_FALSE(bytearray_is_empty(ba));
    	ASSERT_FALSE(bytearray_has_capacity(ba));
    	//=============================================================================
   		ASSERT_BYTEARRAY_EQ(ba,((uint8_t[]){0x11, 0x22, 0x33, 0x44}),4);
   		//=============================================================================
   		uint8_t output[50] = { 0 };
    	size_t output_length = bytearray_get_data(ba,output, ARRAY_LENGTH(output));
    	ASSERT_MEM_EQ(output, ((uint8_t[]){0x11, 0x22, 0x33, 0x44}), output_length);
    	//=============================================================================
    	bytearray_clear(ba, false);
    	ASSERT_EQ(bytearray_get_length(ba), 0);
    	ASSERT_EQ(bytearray_get_capacity(ba), 4);
    	ASSERT_TRUE(bytearray_is_empty(ba));
    	ASSERT_TRUE(bytearray_has_capacity(ba));
    	//=============================================================================
    	bytearray_clear(ba, true);
    	ASSERT_EQ(bytearray_get_length(ba), 0);
    	ASSERT_EQ(bytearray_get_capacity(ba), 4);
    	ASSERT_TRUE(bytearray_is_empty(ba));
    	ASSERT_TRUE(bytearray_has_capacity(ba));
    	//=============================================================================
		bytearray_delete(ba);
		ASSERT_NEQ(ba, NULL);
		ba=NULL;
		ASSERT_EQ(ba, NULL);

    }
}
TEST(test_bytearray_new_with_string) {
	bytearray_t *ba = NULL;
	{
		uint8_t* p = (uint8_t*)"hello world";
		ba = bytearray_new_with_string(p);
		ASSERT_NOT_NULL(ba);
		ASSERT_NOT_NULL(ba->data);
		ASSERT_EQ(bytearray_get_length(ba), string_length(p));
		ASSERT_EQ(bytearray_get_capacity(ba), string_length(p));
		ASSERT_FALSE(bytearray_is_empty(ba));
		ASSERT_FALSE(bytearray_has_capacity(ba));
		ASSERT_BYTEARRAY_EQ(ba, p, string_length(p));
   		//=============================================================================
   		uint8_t output[50] = { 0 };
    	size_t output_length = bytearray_get_data(ba,output, ARRAY_LENGTH(output));
    	ASSERT_MEM_EQ(output, p, output_length);
    	ASSERT_EQ(output_length, string_length(p));
    	//=============================================================================
		bytearray_clear(ba, false);
		ASSERT_EQ(bytearray_get_length(ba), 0);
		ASSERT_EQ(bytearray_get_capacity(ba), string_length(p));
		ASSERT_TRUE(bytearray_is_empty(ba));
		ASSERT_TRUE(bytearray_has_capacity(ba));
		//=============================================================================
		bytearray_clear(ba, true);
		ASSERT_EQ(bytearray_get_length(ba), 0);
		ASSERT_EQ(bytearray_get_capacity(ba), string_length(p));
		ASSERT_TRUE(bytearray_is_empty(ba));
		ASSERT_TRUE(bytearray_has_capacity(ba));
		//=============================================================================
   		memory_clear(uint8_t, output, sizeof(output));
    	output_length = bytearray_get_data(ba,output, ARRAY_LENGTH(output));
    	ASSERT_MEM_EQ(output, NULL, output_length);
    	ASSERT_EQ(output_length, 0);
		//=============================================================================
		bytearray_delete(ba);
		ASSERT_NEQ(ba, NULL);
		ba=NULL;
		ASSERT_EQ(ba, NULL);
    }
}
TEST(test_bytearray_get_data) {
	bytearray_t *ba = NULL;
	uint8_t* p = (uint8_t*)"hello world";
	ba = bytearray_new_with_string(p);
	ASSERT_NOT_NULL(ba);
	ASSERT_NOT_NULL(ba->data);
	ASSERT_EQ(bytearray_get_length(ba), string_length(p));
	ASSERT_EQ(bytearray_get_capacity(ba), string_length(p));
	ASSERT_FALSE(bytearray_is_empty(ba));
	ASSERT_FALSE(bytearray_has_capacity(ba));
	ASSERT_BYTEARRAY_EQ(ba, p, string_length(p));
	//=============================================================================
	uint8_t output[50] = { 0 };
	size_t output_length = bytearray_get_data(ba,output, ARRAY_LENGTH(output));
	ASSERT_MEM_EQ(output, p, output_length);
	ASSERT_EQ(output_length, string_length(p));
	//=============================================================================
	bytearray_delete(ba);
	ASSERT_NEQ(ba, NULL);
	ba=NULL;
	ASSERT_EQ(ba, NULL);

}
TEST(test_bytearray_get_length) {
	bytearray_t *ba = NULL;
	{
		uint8_t* p = (uint8_t*)"hello world";
		ba = bytearray_new_with_string(p);
		ASSERT_NOT_NULL(ba);
		ASSERT_NOT_NULL(ba->data);
		ASSERT_EQ(bytearray_get_length(ba), string_length(p));
		//=============================================================================
		bytearray_clear(ba, false);
		ASSERT_EQ(bytearray_get_length(ba), 0);
		//=============================================================================
		bytearray_clear(ba, true);
		ASSERT_EQ(bytearray_get_length(ba), 0);
		//=============================================================================
		bytearray_delete(ba);
		ASSERT_NEQ(ba, NULL);
		ba=NULL;
		ASSERT_EQ(ba, NULL);
    }
}
TEST(test_bytearray_get_capacity) {
	bytearray_t *ba = NULL;
	{
		ba = bytearray_new_with_capacity(0);
		ASSERT_EQ(bytearray_get_length(ba), 0);
		ASSERT_EQ(bytearray_get_capacity(ba), 16);
		//=============================================================================
		bytearray_delete(ba);
		ASSERT_NEQ(ba, NULL);
		ba=NULL;
		ASSERT_EQ(ba, NULL);
		//=============================================================================
	}
	{
		ba = bytearray_new_with_capacity(5);
		ASSERT_EQ(bytearray_get_length(ba), 0);
		ASSERT_EQ(bytearray_get_capacity(ba), 5);
		//=============================================================================
		bytearray_delete(ba);
		ASSERT_NEQ(ba, NULL);
		ba = NULL;
		ASSERT_EQ(ba, NULL);
		//=============================================================================
	}
	{
		ba = bytearray_new_with_data((uint8_t[]){0, 1, 2, 3, 4}, 5);
		ASSERT_EQ(bytearray_get_length(ba), 5);
		ASSERT_EQ(bytearray_get_capacity(ba), 5);
		//=============================================================================
		bytearray_delete(ba);
		ASSERT_NEQ(ba, NULL);
		ba = NULL;
		ASSERT_EQ(ba, NULL);
		//=============================================================================
	}
	{
		uint8_t *p = (uint8_t*)"hello world";
		ba = bytearray_new_with_string(p);
		ASSERT_EQ(bytearray_get_length(ba), string_length(p));
		ASSERT_EQ(bytearray_get_capacity(ba), string_length(p));
		//=============================================================================
		bytearray_delete(ba);
		ASSERT_NEQ(ba, NULL);
		ba = NULL;
		ASSERT_EQ(ba, NULL);
		//=============================================================================
	}
}
TEST(test_bytearray_has_capacity) {
	bytearray_t *ba = NULL;
	{
		ba = bytearray_new_with_capacity(0);
		//BYTEARRAY_PRINT_HEX(ba);
		ASSERT_TRUE(bytearray_has_capacity(ba));
		bytearray_append_string(ba, (uint8_t*)"hello world!");
		//BYTEARRAY_PRINT_HEX(ba);
		ASSERT_TRUE(bytearray_has_capacity(ba));
		bytearray_append_string(ba, (uint8_t*)"How ");
		//BYTEARRAY_PRINT_HEX(ba);
		ASSERT_FALSE(bytearray_has_capacity(ba));
		bytearray_append_string(ba, (uint8_t*)"are you?");
		//BYTEARRAY_PRINT_HEX(ba);
		ASSERT_TRUE(bytearray_has_capacity(ba));
		//=============================================================================
		bytearray_delete(ba);
		ASSERT_NEQ(ba, NULL);
		ba=NULL;
		ASSERT_EQ(ba, NULL);
	}
}
TEST(test_bytearray_is_empty) {
	bytearray_t *ba = NULL;
	{
		ba = bytearray_new_with_capacity(0);
		//BYTEARRAY_PRINT_HEX(ba);
		ASSERT_TRUE(bytearray_is_empty(ba));
		bytearray_append_string(ba, (uint8_t*)"hello world!");
		//BYTEARRAY_PRINT_HEX(ba);
		ASSERT_FALSE(bytearray_is_empty(ba));
		bytearray_append_string(ba, (uint8_t*)"How ");
		//BYTEARRAY_PRINT_HEX(ba);
		//=============================================================================
		bytearray_delete(ba);
		ASSERT_NEQ(ba, NULL);
		ba=NULL;
		ASSERT_EQ(ba, NULL);
	}
}
TEST(test_bytearray_delete) {
	bytearray_t *ba = NULL;
	{
		ba = bytearray_new_with_capacity(0);
		//BYTEARRAY_PRINT_HEX(ba);
		bytearray_append_string(ba, (uint8_t*)"hello world!");
		//BYTEARRAY_PRINT_HEX(ba);
		//=============================================================================
		bytearray_delete(ba);
		ASSERT_NEQ(ba, NULL);
		ba=NULL;
		ASSERT_EQ(ba, NULL);
	}
}
TEST(test_bytearray_clear) {
	bytearray_t *ba = NULL;
	{
		ba = bytearray_new_with_capacity(0);
		//BYTEARRAY_PRINT_HEX(ba);
		bytearray_append_string(ba, (uint8_t*)"hello world!");
		//BYTEARRAY_PRINT_HEX(ba);
		ASSERT_EQ(bytearray_get_length(ba), string_length((uint8_t*)"hello world!"));
		bytearray_clear(ba, false);
		//BYTEARRAY_PRINT_HEX(ba);
		ASSERT_EQ(bytearray_get_length(ba), 0);
		bytearray_clear(ba, true);
		//BYTEARRAY_PRINT_HEX(ba);
		ASSERT_EQ(bytearray_get_length(ba), 0);
		//=============================================================================
		bytearray_delete(ba);
		ASSERT_NEQ(ba, NULL);
		ba=NULL;
		ASSERT_EQ(ba, NULL);
	}
}
TEST(test_bytearray_append_uint8array) {
	bytearray_t *ba = NULL;
	{
		ba = bytearray_new_with_capacity(0);
//		BYTEARRAY_PRINT_HEX(ba);
		bytearray_append_uint8array(ba, (uint8_t[]){0, 1,}, 2);
//		BYTEARRAY_PRINT_HEX(ba);
		ASSERT_EQ(bytearray_get_length(ba), 2);
		bytearray_append_uint8array(ba, (uint8_t[]){2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15}, 14);
//		BYTEARRAY_PRINT_HEX(ba);
		ASSERT_EQ(bytearray_get_length(ba), 2 + 14);
		bytearray_append_uint8array(ba, (uint8_t[]){0, 1,}, 2);
//		BYTEARRAY_PRINT_HEX(ba);
		ASSERT_EQ(bytearray_get_length(ba), 2 + 14 + 2);
		//=============================================================================
		bytearray_delete(ba);
		ASSERT_NEQ(ba, NULL);
		ba=NULL;
		ASSERT_EQ(ba, NULL);
	}
}

TEST(test_bytearray_append_string){
	bytearray_t *ba = NULL;
	{
		ba = bytearray_new_with_capacity(0);
//		BYTEARRAY_PRINT_STRING(ba);
		bytearray_append_string(ba, (const uint8_t* )"It ");
//		BYTEARRAY_PRINT_STRING(ba);
		ASSERT_EQ(bytearray_get_length(ba), string_length( (const uint8_t* )"It "));
		bytearray_append_string(ba,  (const uint8_t* )"is a demo");
//		BYTEARRAY_PRINT_STRING(ba);
		ASSERT_EQ(bytearray_get_length(ba), (string_length( (const uint8_t* )"It ") + string_length( (const uint8_t* )"is a demo")));
		//=============================================================================
		bytearray_delete(ba);
		ASSERT_NEQ(ba, NULL);
		ba=NULL;
		ASSERT_EQ(ba, NULL);
	}
}
TEST(test_bytearray_append_byte) {
	bytearray_t *ba = NULL;
	{
		ba = bytearray_new_with_capacity(0);
//		BYTEARRAY_PRINT_HEX(ba);
		bytearray_append_byte(ba, 0x11);
		ASSERT_EQ(bytearray_get_length(ba), 1);
//		BYTEARRAY_PRINT_HEX(ba);
		bytearray_append_byte(ba, 0x22);
//		BYTEARRAY_PRINT_HEX(ba);
		ASSERT_EQ(bytearray_get_length(ba), 2);
		//=============================================================================
		bytearray_delete(ba);
		ASSERT_NEQ(ba, NULL);
		ba=NULL;
		ASSERT_EQ(ba, NULL);
	}
}






 /* =====================================================================
  * TEST 2 — new_with_data
  * ===================================================================== */
 TEST(test2_bytearray_new_with_data)
 {
     uint8_t src[] = {1,2,3,4};
     bytearray_t *ba = bytearray_new_with_data(src, sizeof(src));

     ASSERT_NOT_NULL(ba);
     ASSERT_EQ(bytearray_get_length(ba), 4);

     ASSERT_BYTEARRAY_EQ(ba, src, 4);

     bytearray_delete(ba);
 }

 /* =====================================================================
  * TEST 3 — clear
  * ===================================================================== */
 TEST(test2_bytearray_clear)
 {
     bytearray_t *ba = bytearray_new_with_capacity(16);
     ASSERT_EQ(bytearray_get_length(ba), 0);

     uint8_t d[] = {10,20,30};
     bytearray_append_uint8array(ba, d, 3);
     ASSERT_EQ(bytearray_get_length(ba), 3);

     bytearray_clear(ba,true);
     ASSERT_EQ(bytearray_get_length(ba), 0);


     ASSERT_TRUE(bytearray_is_empty(ba));

     bytearray_delete(ba);
 }

 /* =====================================================================
  * TEST 4 — append_uint8array auto grow
  * ===================================================================== */
 TEST(test2_bytearray_append_uint8array)
 {
     bytearray_t *ba = bytearray_new_with_capacity(2);

     uint8_t part1[] = {1,2};
     uint8_t part2[] = {3,4,5};

     ASSERT_TRUE(bytearray_append_uint8array(ba, part1, 2));
     ASSERT_TRUE(bytearray_append_uint8array(ba, part2, 3));

     uint8_t full[] = {1,2,3,4,5};
     ASSERT_BYTEARRAY_EQ(ba, full, 5);

     ASSERT_TRUE(bytearray_get_capacity(ba) >= 5);

     bytearray_delete(ba);
 }

 /* =====================================================================
  * TEST 5 — append_string و append_string_n
  * ===================================================================== */
 TEST(test2_bytearray_append_string)
 {
     bytearray_t *ba = bytearray_new_with_capacity(4);
     ASSERT_TRUE(bytearray_append_string(ba, (uint8_t*)"HELLO"));
     ASSERT_STRN_EQ((char*)ba->data, "HELLO", bytearray_get_length(ba));

     uint8_t s[] = {'A','B','C','D','E'};
     ASSERT_TRUE(bytearray_append_string_n(ba, s, 3)); // ABC

     char expected[16] = "HELLOABC";
     ASSERT_STRN_EQ((char*)ba->data, expected, strlen(expected));

     bytearray_delete(ba);
 }

 /* =====================================================================
  * TEST 6 — appending bytes & numbers (LE/BE)
  * ===================================================================== */
 TEST(test_bytearray_append_integers)
 {
     bytearray_t *ba = bytearray_new_with_capacity(1);

     ASSERT_TRUE(bytearray_append_byte(ba, 0xAA));
     ASSERT_TRUE(bytearray_append_le16(ba, 0x1122));
     ASSERT_TRUE(bytearray_append_be16(ba, 0x3344));

     uint8_t expected[] = {
         0xAA,
         0x22,0x11,   /* LE16 */
         0x33,0x44    /* BE16 */
     };

     ASSERT_BYTEARRAY_EQ(ba, expected, sizeof(expected));

     bytearray_delete(ba);
 }

 /* =====================================================================
  * TEST 7 — Float & Double LE/BE
  * ===================================================================== */
 TEST(test_bytearray_append_float_double)
 {
     bytearray_t *ba = bytearray_new_with_capacity(1);

     float f = 3.14159f;
     double d = 2.718281828;

     ASSERT_TRUE(bytearray_append_float_le(ba, f));
     ASSERT_TRUE(bytearray_append_float_be(ba, f));

     ASSERT_TRUE(bytearray_append_double_le(ba, d));
     ASSERT_TRUE(bytearray_append_double_be(ba, d));

     ASSERT_EQ(bytearray_get_length(ba), 4+4+8+8);

     bytearray_delete(ba);
 }

 /* =====================================================================
  * TEST 8 — Safe Reading (LE/BE)
  * ===================================================================== */
 TEST(test_bytearray_read_integers)
 {
     bytearray_t *ba = bytearray_new_with_capacity(0);
//     BYTEARRAY_PRINT_HEX(ba);
     bytearray_append_le16(ba, 0x1122);
//     BYTEARRAY_PRINT_HEX(ba);
     bytearray_append_be16(ba, 0x3344);
//     BYTEARRAY_PRINT_HEX(ba);
     bytearray_append_le32(ba, 0x55667788);
//     BYTEARRAY_PRINT_HEX(ba);
     bytearray_append_be32(ba, 0x99AABBCC);
//     BYTEARRAY_PRINT_HEX(ba);

     size_t pos = 0;

     uint16_t le16;


     ASSERT_TRUE(bytearray_read_le16(ba, &pos, &le16));
     ASSERT_EQ(le16, 0x1122);

     uint16_t be16;
     ASSERT_TRUE(bytearray_read_be16(ba, &pos, &be16));
     ASSERT_EQ(be16, 0x3344);

     uint32_t le32;
     ASSERT_TRUE(bytearray_read_le32(ba, &pos, &le32));
     ASSERT_EQ(le32, 0x55667788);

     uint32_t be32;
     ASSERT_TRUE(bytearray_read_be32(ba, &pos, &be32));
     ASSERT_EQ(be32, 0x99AABBCC);

     ASSERT_TRUE(bytearray_eof(ba, pos));

     bytearray_delete(ba);
 }

 /* =====================================================================
  * TEST 9 — read_bytes, read_string, read_cstr
  * ===================================================================== */
 TEST(test_bytearray_read_strings)
 {
     bytearray_t *ba = bytearray_new_with_capacity(0);

     bytearray_append_string(ba, (uint8_t*)"HELLO");
     //BYTEARRAY_PRINT_HEX(ba);
     bytearray_append_byte(ba, 0x00);
     //BYTEARRAY_PRINT_HEX(ba);
     bytearray_append_string(ba, (uint8_t*)"WORLD");
     //BYTEARRAY_PRINT_HEX(ba);
     bytearray_append_byte(ba, 0x00);
     //BYTEARRAY_PRINT_HEX(ba);

     size_t pos = 0;
     char tmp[16] = {0};


     memset(tmp,0,sizeof tmp);
     ASSERT_TRUE(bytearray_read_string(ba, &pos, tmp, sizeof(tmp)));
     ASSERT_STR_EQ(tmp, "HELLO");

     pos = string_length((uint8_t*)"HELLO") + 1;
     ASSERT_TRUE(bytearray_read_string(ba, &pos, tmp, sizeof(tmp)));
     ASSERT_STR_EQ(tmp, "WORLD");

     //bytearray_clear(ba);
     ASSERT_TRUE(bytearray_eof(ba, pos));

     bytearray_clear(ba,true);









     bytearray_append_string(ba, (uint8_t*)"HELLO");
     bytearray_append_byte(ba, 0x00);
     bytearray_append_string(ba, (uint8_t*)"WORLD");
     bytearray_append_byte(ba, 0x00);

     pos = 0;

     const uint8_t *c1 = bytearray_read_cstr(ba, &pos);
     ASSERT_STR_EQ((char*)c1, "HELLO");
     c1 = bytearray_read_cstr(ba, &pos);
     ASSERT_STR_EQ((char*)c1, "WORLD");


     ASSERT_TRUE(bytearray_eof(ba, pos));

     bytearray_delete(ba);
 }

 TEST(test_bytearray_read_bytes) {
     bytearray_t *ba = bytearray_new_with_capacity(0);

     bytearray_append_uint8array(ba, (uint8_t[]){ 0x11, 0x22}, 2);
     //BYTEARRAY_PRINT_HEX(ba);
     bytearray_append_byte(ba, 0xFF);
     //BYTEARRAY_PRINT_HEX(ba);
     bytearray_append_uint8array(ba, (uint8_t[]){ 0x33, 0x44, 0x55}, 3);
     //BYTEARRAY_PRINT_HEX(ba);
     bytearray_append_byte(ba, 0xFF);
     //BYTEARRAY_PRINT_HEX(ba);

     size_t pos = 0;
     char tmp[50] = {0};



     memset(tmp,0,sizeof tmp);
     ASSERT_TRUE(bytearray_read_bytes(ba, &pos, tmp, 2));
     //PRINT_HEX("tmp: ", tmp);
     ASSERT_MEM_EQ(tmp, &((uint8_t[]){ 0x11, 0x22}), 2);

     memset(tmp,0,sizeof tmp);
     pos +=1;
     ASSERT_TRUE(bytearray_read_bytes(ba, &pos, tmp, 3));
//     PRINT_HEX_WITH_LENGTH("tmp: ", tmp, pos);
     ASSERT_MEM_EQ(tmp, &((uint8_t[]){ 0x33, 0x44, 0x55}), 3);


//
//     pos = string_length((uint8_t*)"HELLO") + 1;
//     ASSERT_TRUE(bytearray_read_string(ba, &pos, tmp, sizeof(tmp)));
//     ASSERT_STR_EQ(tmp, "WORLD");

//
//     ASSERT_TRUE(bytearray_eof(ba, pos));

     bytearray_delete(ba);
 }

 /* =====================================================================
  * TEST 10 — Skip
  * ===================================================================== */
 TEST(test_bytearray_skip)
 {
     bytearray_t *ba = bytearray_new_with_capacity(0);
     bytearray_append_string(ba, (uint8_t*)"ABCDEFG");

     size_t pos = 0;
     ASSERT_TRUE(bytearray_skip(ba, &pos, 3)); // Skip ABC

     uint8_t tmp[4];
     ASSERT_TRUE(bytearray_read_bytes(ba, &pos, tmp, 3)); // DEF
     ASSERT_MEM_EQ(tmp, "DEF", 3);

     bytearray_delete(ba);
 }
