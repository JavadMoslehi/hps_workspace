#pragma once

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

/* =============================================
 * انواع ASSERT
 * ============================================= */

#define ASSERT_TRUE(x) \
    test_assert_true((x), #x, __FILE__, __LINE__)

#define ASSERT_FALSE(x) \
    test_assert_false((x), #x, __FILE__, __LINE__)

#define ASSERT_EQ(a,b) \
    test_assert_eq((long long)(a), (long long)(b), #a, #b, __FILE__, __LINE__)

#define ASSERT_NEQ(a,b) \
    test_assert_neq((long long)(a), (long long)(b), #a, #b, __FILE__, __LINE__)

#define ASSERT_NOT_NULL(ptr) \
    test_assert_not_null((ptr), #ptr, __FILE__, __LINE__)

#define ASSERT_NULL(ptr) \
    test_assert_null((ptr), #ptr, __FILE__, __LINE__)

#define ASSERT_STR_EQ(a,b) \
    test_assert_str_eq((a), (b), __FILE__, __LINE__)

#define ASSERT_STRN_EQ(a,b,n) \
    test_assert_strn_eq((a), (b), (n), __FILE__, __LINE__)

#define ASSERT_MEM_EQ(a,b,n) \
    test_assert_mem_eq((a), (b), (n), __FILE__, __LINE__)

#define ASSERT_FLOAT_EQ(a,b) \
    test_assert_float_eq((float)(a), (float)(b), __FILE__, __LINE__)

#define ASSERT_DOUBLE_EQ(a,b) \
    test_assert_double_eq((double)(a), (double)(b), __FILE__, __LINE__)


/* =============================================
 * تعریف تست
 * ============================================= */

typedef void (*test_func_t)(void);

typedef struct test_entry {
    const char* name;
    test_func_t fn;
} test_entry_t;

/* ثبت تست‌ها در جدول داینامیک */
void test_register(const char* name, test_func_t fn);

/* ماکروی TEST */
#define TEST(name) \
    static void name(void); \
    static void _register_##name(void) { test_register(#name, name); } \
    __attribute__((constructor)) static void _auto_##name(void) { _register_##name(); } \
    static void name(void)

/* =============================================
 * اجرای همه تست‌ها
 * ============================================= */

int test_run_all(const char* filter);

/* =============================================
 * ASSERT implementations
 * ============================================= */

void test_fail(const char* file, int line, const char* message);

void test_assert_true(bool value, const char* expr, const char* file, int line);
void test_assert_false(bool value, const char* expr, const char* file, int line);
void test_assert_not_null(const void* ptr, const char* expr, const char* file, int line);
void test_assert_null(const void* ptr, const char* expr, const char* file, int line);
void test_assert_eq(long long a, long long b, const char* as, const char* bs, const char* file, int line);
void test_assert_neq(long long a, long long b, const char* as, const char* bs, const char* file, int line);
void test_assert_str_eq(const char* a, const char* b, const char* file, int line);
void test_assert_strn_eq(const char* a, const char* b, size_t n, const char* file, int line);
void test_assert_mem_eq(const void* a, const void* b, size_t n, const char* file, int line);
void test_assert_float_eq(float a, float b, const char* file, int line);
void test_assert_double_eq(double a, double b, const char* file, int line);

