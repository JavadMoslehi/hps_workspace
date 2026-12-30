#include "optional/optional_core.h"
#include "test_framework.h"

TEST(optional_basic)
{
    optional(int) x = optional_none(int);
    ASSERT_FALSE(optional_has(x));

    optional_set_some(x, 42);
    ASSERT_TRUE(optional_has(x));
    ASSERT_EQ(optional_get(x), 42);

    ASSERT_EQ(optional_get_or(x, -1), 42);

    optional_set_none(x);
    ASSERT_EQ(optional_get_or(x, 99), 99);
}
//
//TEST(optional_map_test)
//{
//    optional(int) a = optional_some(int, 5);
//
//    optional(int) b = optional_map(a, int, double);
//    ASSERT_TRUE(optional_has(b));
//    ASSERT_EQ(optional_get(b), 10);
//}
