#include "c_core/optional/optional_ref.h"
#include "test_framework.h"

TEST(optional_ref_basic)
{
    int x = 10;
    optional_ref(int) o = optional_ref_some(int, &x);

    ASSERT_TRUE(optional_ref_has(o));
    ASSERT_EQ(optional_ref_get(o), 10);

    optional_ref_set_none(o);
    ASSERT_FALSE(optional_ref_has(o));
}
