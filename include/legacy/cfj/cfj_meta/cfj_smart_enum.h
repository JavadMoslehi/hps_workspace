#ifndef CFJ_SMART_ENUM_H
#define CFJ_SMART_ENUM_H

#include <newapp/sdk/cfj/cfj_core/cfj_stddef.h>
#include <newapp/sdk/cfj/cfj_core/cfj_stdbool.h>
#include <newapp/sdk/cfj/cfj_data/cfj_cstr.h>

/*
 * cfj_smart_enum.h
 *
 * X-macro based enum helper generator.
 *
 * Example:
 *
 *     typedef enum {
 *         COLOR_RED = 0,
 *         COLOR_GREEN,
 *         COLOR_BLUE
 *     } color_t;
 *
 *     #define COLOR_ITEMS(X) \
 *         X(COLOR_RED,   "RED") \
 *         X(COLOR_GREEN, "GREEN") \
 *         X(COLOR_BLUE,  "BLUE")
 *
 *     CFJ_SMART_ENUM_DEFINE(color_t, color, COLOR_RED, COLOR_BLUE, "UNKNOWN", COLOR_ITEMS)
 *
 * Generates:
 *     color_to_cstr()
 *     color_is_valid()
 *     color_count()
 *     color_iterate()
 *     color_from_cstr()
 */

#ifdef __cplusplus
extern "C" {
#endif

#define CFJ_SMART_ENUM_NAME_CASE(value, text) \
	case value: return text;

#define CFJ_SMART_ENUM_FROM_CSTR_CASE(value, text) \
	if (cfj_cstr_equals(input_cstr, text)) { \
		if (out_value != NULL) { \
			*out_value = value; \
		} \
		return true; \
	}

#define CFJ_SMART_ENUM_DEFINE(enum_type, prefix, first_value, last_value, unknown_text, item_list_macro) \
	cfj_static_inline const char* prefix##_to_cstr(enum_type value) \
	{ \
		switch (value) { \
			item_list_macro(CFJ_SMART_ENUM_NAME_CASE) \
			default: return unknown_text; \
		} \
	} \
	cfj_static_inline bool prefix##_is_valid(enum_type value) \
	{ \
		return ((int)(first_value) <= (int)value) && ((int)value <= (int)(last_value)); \
	} \
	cfj_static_inline size_t prefix##_count(void) \
	{ \
		return (size_t)((int)(last_value) - (int)(first_value) + 1); \
	} \
	cfj_static_inline size_t prefix##_iterate(enum_type* output_items, size_t output_capacity) \
	{ \
		size_t count; \
		enum_type value; \
		if ((output_items == NULL) || (output_capacity == 0u)) { \
			return 0u; \
		} \
		count = 0u; \
		for (value = (first_value); value <= (last_value); value = (enum_type)((int)value + 1)) { \
			if (count >= output_capacity) { \
				break; \
			} \
			output_items[count] = value; \
			count++; \
		} \
		return count; \
	} \
	cfj_static_inline bool prefix##_from_cstr(const char* input_cstr, enum_type* out_value) \
	{ \
		if (input_cstr == NULL) { \
			return false; \
		} \
		item_list_macro(CFJ_SMART_ENUM_FROM_CSTR_CASE) \
		return false; \
	}

#ifdef __cplusplus
}
#endif

#endif /* CFJ_SMART_ENUM_H */
