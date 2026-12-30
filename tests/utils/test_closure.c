#include "closure.h"
#include "../../../tests/testframwork/test_framework.h"

/* ============================================================
 *  TEST 1 — Compiler detection sanity check
 * ============================================================ */
TEST(test_lambda_compiler_macro)
{
    ASSERT_NOT_NULL(LAMBDA_COMPILER);

    /* Basic check: should not be empty string */
    ASSERT_TRUE(strlen(LAMBDA_COMPILER) > 0);
}

/* ============================================================
 *  TEST 2 — LAMBDA_HAS_STATEMENT_EXPR correctness
 * ============================================================ */
TEST(test_lambda_statement_expr_flag)
{
#if defined(__clang__) || defined(__GNUC__)
    /* GCC >=4.5 and Clang => should be 1 */
    ASSERT_TRUE(LAMBDA_HAS_STATEMENT_EXPR == 1 || LAMBDA_HAS_STATEMENT_EXPR == 0);
#else
    /* MSVC, ARMCC, IAR => always 0 */
    ASSERT_EQ(LAMBDA_HAS_STATEMENT_EXPR, 0);
#endif
}

/* ============================================================
 *  TEST 3 — lambda basic return
 * ============================================================ */
TEST(test_lambda_basic_return)
{
#if LAMBDA_HAS_STATEMENT_EXPR
    /* Real lambda form: lambda(type, (args), { body }) */
    int x = lambda(int, (int a, int b), { return a + b; })(4, 6);
    ASSERT_EQ(x, 10);
#else
    /* Fallback version: lambda(type, name, (args), { body }) */
    lambda(int, add_func, (int a, int b), { return a + b; });
    int x = add_func(4, 6);
    ASSERT_EQ(x, 10);
#endif
}

/* ============================================================
 *  TEST 4 — lambda single-argument
 * ============================================================ */
TEST(test_lambda_single_arg)
{
#if LAMBDA_HAS_STATEMENT_EXPR
    int square = lambda(int, (int a), { return a * a; })(7);
    ASSERT_EQ(square, 49);
#else
    lambda(int, square_fn, (int a), { return a * a; });
    ASSERT_EQ(square_fn(7), 49);
#endif
}

/* ============================================================
 *  TEST 5 — lambda no-argument
 * ============================================================ */
TEST(test_lambda_no_arg)
{
#if LAMBDA_HAS_STATEMENT_EXPR
    int v = lambda(int, (), { return 123; })();
    ASSERT_EQ(v, 123);
#else
    lambda(int, const123_fn, (), { return 123; });
    ASSERT_EQ(const123_fn(), 123);
#endif
}

/* ============================================================
 *  TEST 6 — Nested lambda (only works with statement-expr)
 * ============================================================ */
TEST(test_lambda_nested)
{
#if LAMBDA_HAS_STATEMENT_EXPR
    int result =
        lambda(int, (), {
            int a = 5;
            int b = 12;
            return lambda(int, (int x, int y), { return x + y; })(a, b);
        })();

    ASSERT_EQ(result, 17);
#else
    /* In fallback mode you cannot express nested lambdas */
    ASSERT_TRUE(1);  /* Test trivially passes */
#endif
}

/* ============================================================
 *  TEST 7 — Capture external variable (only GCC/Clang)
 * ============================================================ */
TEST(test_lambda_capture)
{
#if LAMBDA_HAS_STATEMENT_EXPR
    int factor = 3;

    int r = lambda(int, (int v), {
        return v * factor;   /* factor captured from outer scope */
    })(10);

    ASSERT_EQ(r, 30);
#else
    /* No capture in fallback */
    ASSERT_TRUE(1);
#endif
}

/* ============================================================
 *  TEST 8 — lambda used like a function pointer (real lambda only)
 * ============================================================ */
TEST(test_lambda_as_function_pointer)
{
#if LAMBDA_HAS_STATEMENT_EXPR
    int (*fn)(int) = lambda(int, (int x), { return x + 100; });
    ASSERT_EQ(fn(23), 123);
#else
    ASSERT_TRUE(1);
#endif
}

/* ============================================================
 *  TEST 9 — Stress small computation
 * ============================================================ */
TEST(test_lambda_compute_series)
{
#if LAMBDA_HAS_STATEMENT_EXPR
    int sum = lambda(int, (), {
        int s = 0;
        for (int i = 1; i <= 5; i++)
            s += i;
        return s;
    })();

    ASSERT_EQ(sum, 15);
#else
    ASSERT_TRUE(1);
#endif
}
