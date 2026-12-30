#include <dataelement/dataelement.h>
#include "../../../../tests/testframwork/test_framework.h"


/* ============================================================
 * TEST: set & get single field
 * ============================================================ */
TEST(test_de_block_single_field)
{
	dataelement_t de = {0};

    const uint8_t stan[] = "123456";

    ASSERT_TRUE(
    		dataelement_set_field(
            &de,
            FIELDOWNERSHIP_BORROWED,
            FIELDNUMBER_STAN,
            stan,
            sizeof(stan) - 1)
    );

    uint8_t out[16] = {0};
    size_t len = dataelement_get_field(
        &de, FIELDNUMBER_STAN, out, sizeof(out));

    ASSERT_EQ(len, 6);
    ASSERT_MEM_EQ(out, stan, 6);
}

/* ============================================================
 * TEST: multiple fields
 * ============================================================ */
TEST(test_de_block_multiple_fields)
{
	dataelement_t de = {0};

    const uint8_t pan[]  = "4111111111111111";
    const uint8_t stan[] = "654321";

    ASSERT_TRUE(
    		dataelement_set_field(
            &de, FIELDOWNERSHIP_BORROWED,
            FIELDNUMBER_PAN, pan, 16)
    );

    ASSERT_TRUE(
    		dataelement_set_field(
            &de, FIELDOWNERSHIP_BORROWED,
            FIELDNUMBER_STAN, stan, 6)
    );

    uint8_t buf[32];

    ASSERT_EQ(
    		dataelement_get_field(
            &de, FIELDNUMBER_PAN, buf, sizeof(buf)), 16);

    ASSERT_MEM_EQ(buf, pan, 16);

    ASSERT_EQ(
    		dataelement_get_field(
            &de, FIELDNUMBER_STAN, buf, sizeof(buf)), 6);

    ASSERT_MEM_EQ(buf, stan, 6);
}

/* ============================================================
 * TEST: delete releases owned memory
 * ============================================================ */
TEST(test_de_block_delete_owned)
{
	dataelement_t de = {0};

    uint8_t* dyn = memory_new(uint8_t, 6);
    memcpy(dyn, "999999", 6);

    ASSERT_TRUE(
    		dataelement_set_field(
            &de,
            FIELDOWNERSHIP_OWNED,
            FIELDNUMBER_STAN,
            dyn,
            6)
    );

    dataelement_delete(&de);
    ASSERT_EQ(de.count, 0);
}
