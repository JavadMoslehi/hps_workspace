#pragma once


#include <stdio.h>
#include <stdbool.h>
#include <string.h>

/* ======================================
 *   COLORS (ANSI)
 * ====================================== */
#define MU_COLOR_RED     "\x1B[31m"
#define MU_COLOR_GREEN   "\x1B[32m"
#define MU_COLOR_YELLOW  "\x1B[33m"
#define MU_COLOR_BLUE    "\x1B[34m"
#define MU_COLOR_RESET   "\x1B[0m"

/* ======================================
 *  Test execution counters
 * ====================================== */
static int mu_tests_run = 0;
static int mu_tests_failed = 0;

/* ======================================
 *  ASSERT macros
 * ====================================== */

#define mu_assert(message, test) \
    do { \
        if (!(test)) { \
            printf(MU_COLOR_RED "[FAIL]" MU_COLOR_RESET " %s (line %d)\n", message, __LINE__); \
            mu_tests_failed++; \
            return false; \
        } \
    } while (0)

#define mu_assert_true(expr) \
    mu_assert("Expected TRUE: " #expr, (expr))

#define mu_assert_false(expr) \
    mu_assert("Expected FALSE: " #expr, !(expr))

#define mu_assert_eq(a, b) \
    mu_assert("Expected " #a " == " #b, ((a) == (b)))

#define mu_assert_str_eq(a, b) \
    mu_assert("Expected strings equal", strcmp((const char*)(a), (const char*)(b)) == 0)

/* ======================================
 *  Test Runner Wrapper
 * ====================================== */

#define MU_RUN_TEST(test) \
    do { \
        mu_tests_run++; \
        printf(MU_COLOR_BLUE "[RUN ]" MU_COLOR_RESET " %s\n", #test); \
        if (test()) { \
            printf(MU_COLOR_GREEN "[PASS]" MU_COLOR_RESET " %s\n", #test); \
        } \
    } while (0)

/* ======================================
 *  Final Report
 * ====================================== */

#define MU_REPORT() \
    do { \
        printf("\n==============================\n"); \
        printf("Tests run:   %d\n", mu_tests_run); \
        printf("Tests failed:%d\n", mu_tests_failed); \
        if (mu_tests_failed == 0) { \
            printf(MU_COLOR_GREEN "ALL TESTS PASSED\n" MU_COLOR_RESET); \
        } else { \
            printf(MU_COLOR_RED "TESTS FAILED\n" MU_COLOR_RESET); \
        } \
        printf("==============================\n"); \
    } while (0)


