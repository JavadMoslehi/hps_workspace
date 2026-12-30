#include "testframwork/test_framework.h"

#include <stdlib.h>

#define COLOR_RESET "\033[0m"
#define COLOR_RED   "\033[31m"
#define COLOR_GREEN "\033[32m"
#define COLOR_YELLOW "\033[33m"
#define COLOR_CYAN "\033[36m"

/* لیست داینامیک تست‌ها */
static test_entry_t* tests = NULL;
static size_t tests_count = 0;
static size_t tests_capacity = 0;

static int tests_run = 0;
static int tests_failed = 0;

/* ==============================================================
 * ثبت تست
 * ============================================================== */
void test_register(const char* name, test_func_t fn)
{
    if (tests_count == tests_capacity) {
        size_t new_cap = tests_capacity ? tests_capacity * 2 : 32;
        test_entry_t* new_list = realloc(tests, new_cap * sizeof(test_entry_t));
        if (!new_list) {
            fprintf(stderr, "FATAL: cannot allocate test registry.\n");
            exit(1);
        }
        tests = new_list;
        tests_capacity = new_cap;
    }

    tests[tests_count].name = name;
    tests[tests_count].fn = fn;
    tests_count++;
}

/* ==============================================================
 * FAIL handler
 * ============================================================== */
void test_fail(const char* file, int line, const char* msg)
{
    printf(COLOR_RED "[FAILED] %s:%d -> %s\n" COLOR_RESET, file, line, msg);
    tests_failed++;
}

/* ==============================================================
 * ASSERT implementations
 * ============================================================== */
void test_assert_true(bool value, const char* expr, const char* f, int ln)
{
    if (!value) test_fail(f, ln, expr);
}

void test_assert_false(bool value, const char* expr, const char* f, int ln)
{
    if (value) test_fail(f, ln, expr);
}

void test_assert_not_null(const void* ptr, const char* expr, const char* f, int ln)
{
    if (!ptr) test_fail(f, ln, expr);
}

void test_assert_null(const void* ptr, const char* expr, const char* f, int ln)
{
    if (ptr) test_fail(f, ln, expr);
}

void test_assert_eq(long long a, long long b, const char* as, const char* bs,
                    const char* f, int ln)
{
    if (a != b) {
        char buf[256];
        snprintf(buf, sizeof(buf), "%s != %s (%lld != %lld)", as, bs, a, b);
        test_fail(f, ln, buf);
    }
}

void test_assert_neq(long long a, long long b, const char* as, const char* bs,
                     const char* f, int ln)
{
    if (a == b) {
        char buf[256];
        snprintf(buf, sizeof(buf), "%s == %s (%lld == %lld)", as, bs, a, b);
        test_fail(f, ln, buf);
    }
}

void test_assert_str_eq(const char* a, const char* b, const char* f, int ln)
{
    if (!a || !b || strcmp(a,b)!=0) {
        char buf[256];
        snprintf(buf, sizeof(buf), "\"%s\" != \"%s\"", a, b);
        test_fail(f, ln, buf);
    }
}

void test_assert_strn_eq(const char* a, const char* b, size_t n, const char* f, int ln)
{
    if (!a || !b || strncmp(a,b,n)!=0) {
        test_fail(f, ln, "string prefix mismatch");
    }
}

void test_assert_mem_eq(const void* a, const void* b, size_t n, const char* f, int ln)
{
    if (memcmp(a,b,n)!=0) {
        char buf[128];
        snprintf(buf, sizeof(buf), "memory mismatch (%zu bytes)", n);
        test_fail(f, ln, buf);
    }
}

void test_assert_float_eq(float a, float b, const char* f, int ln)
{
    if (fabsf(a - b) > 1e-6f)
        test_fail(f, ln, "float mismatch");
}

void test_assert_double_eq(double a, double b, const char* f, int ln)
{
    if (fabs(a - b) > 1e-9)
        test_fail(f, ln, "double mismatch");
}

/* ==============================================================
 * اجرای همه تست‌ها
 * ============================================================== */
int test_run_all(const char* filter)
{
    printf(COLOR_CYAN "Running unit tests...\n" COLOR_RESET);

    for (size_t i = 0; i < tests_count; i++) {
        if (!filter || strstr(tests[i].name, filter)) {
            printf(COLOR_YELLOW "[TEST] %s\n" COLOR_RESET, tests[i].name);

            tests_run++;
            tests[i].fn();
        }
    }

    printf("\n======================================\n");
    printf("Tests Run: %d\n", tests_run);
    printf("Tests Failed: %d\n", tests_failed);

    if (tests_failed == 0)
        printf(COLOR_GREEN "ALL TESTS PASSED\n" COLOR_RESET);
    else
        printf(COLOR_RED "%d TEST(S) FAILED\n" COLOR_RESET, tests_failed);

    printf("======================================\n");

    return tests_failed ? 1 : 0;
}



