#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include "char.h"
/* ============================================================
 *  Comparator Function Types
 * ============================================================ */

typedef int32_t (*compare_t)(const void *a, const void *b);
typedef bool (*equals_t)(const void *a, const void *b);

typedef struct {
	compare_t compare;
	equals_t equals;   // optional (may be NULL)
} comparator_t;
/* ============================================================
 *  Built-in Comparators
 * ============================================================ */

/* Compare pointer addresses */
static inline int32_t cmp_ptr(const void *a, const void *b) {
	return (a > b) - (a < b);
}

/* Compare signed integers (intptr_t allows arbitrary sizes) */
static inline int32_t cmp_int(const void *a, const void *b) {
	intptr_t x = *(const intptr_t*) a;
	intptr_t y = *(const intptr_t*) b;
	return (x > y) - (x < y);
}

/* Compare unsigned integers (uintptr_t allows arbitrary sizes) */
static inline int32_t cmp_uint(const void *a, const void *b) {
	uintptr_t x = *(const uintptr_t*) a;
	uintptr_t y = *(const uintptr_t*) b;
	return (x > y) - (x < y);
}

/* Compare strings (strcmp) */
static inline int32_t cmp_str(const void *a, const void *b) {
	const char *sa = *(const char* const*) a;
	const char *sb = *(const char* const*) b;
	return strcmp(sa, sb);
}

/* Compare strings, case-insensitive */
static inline int32_t cmp_str_case(const void *a, const void *b) {
	const char *sa = *(const char* const*) a;
	const char *sb = *(const char* const*) b;
	return strcasecmp(sa, sb);
}

/* Generic equals based on compare() */
static inline bool cmp_equals_default(const void *a, const void *b, comparator_t cmp) {
	return cmp.compare(a, b) == 0;
}

#ifdef __cplusplus
}
#endif
