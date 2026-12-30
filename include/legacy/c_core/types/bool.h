#pragma once
//=========================================================================================================================
#ifdef __cplusplus
extern "C" {
#endif
//=========================================================================================================================
#include <stddef.h>   // size_t
#include <stdint.h>   // uint8_t
#include <stdbool.h>  // bool
#include <stdarg.h>   // va_list, va_start, va_end, va_copy
#include <stdio.h>    // vsnprintf
#include <stdlib.h>   // malloc, realloc, free
#include <string.h>   // memcpy, strlen
#include <errno.h>
#include <assert.h>
#include <ctype.h>
#include <assert.h>
#include <time.h>
#include <float.h>
#include <limits.h>
//=========================================================================================================================
#define TO_STRING(x) #x
#define CONCAT(a, b) a##b
//=========================================================================================================================
// ──────────────────────────────
// bool → other types
// ──────────────────────────────
static inline const uint8_t* bool_to_string(bool value) {
	return value ? (const uint8_t*) "true" : (const uint8_t*) "false";
}
static inline char bool_to_char(bool value) {
	return value ? '1' : '0';
}
static inline uint8_t bool_to_byte(bool value) {
	return value ? 1u : 0u;
}
static inline int32_t bool_to_int(bool value) {
	return value ? 1 : 0;
}

// ──────────────────────────────
// other types → bool
// ──────────────────────────────
static inline bool bool_from_string(const uint8_t *str) {
	if (!str)
		return false;
	// پشتیبانی از: "true", "True", "TRUE", "1", "yes", "on"
	while (*str && isspace((uint8_t) *str))
		str++;  // skip whitespace
	return (strcasecmp((char*)str, "true") == 0 ||
	strcasecmp((char*)str, "yes") == 0 ||
	strcasecmp((char*)str, "on") == 0 ||
	strcmp((char*)str, "1") == 0);
}

static inline bool bool_from_char(uint8_t c) {
	return (c == '1' || c == 't' || c == 'T' || c == 'y' || c == 'Y');
}
static inline bool bool_from_byte(uint8_t b) {
	return (b != 0);
}
static inline bool bool_from_int(int32_t i) {
	return (i != 0);
}
//=========================================================================================================================
#ifdef __cplusplus
}
#endif
//=========================================================================================================================
