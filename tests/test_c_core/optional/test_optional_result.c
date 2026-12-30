#include "c_core/optional/optional_result.h"
#include "test_framework.h"

TEST(result_ok_test)
{
    result(int, int) r = result_ok(int, 123);

    ASSERT_TRUE(result_is_ok(r));
    ASSERT_EQ(result_unwrap(r), 123);
}

TEST(result_error_test)
{
//    result(int, int) r = result_err(int, -5);
//
//    ASSERT_FALSE(result_is_err(r));
//    ASSERT_EQ(result_error(r), -5);
}
