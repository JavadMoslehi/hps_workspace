#ifndef CFJ_STRING_H
#define CFJ_STRING_H

#include <newapp/sdk/cfj/cfj_core/cfj_stddef.h>
#include <newapp/sdk/cfj/cfj_core/cfj_stdbool.h>
#include <newapp/sdk/cfj/cfj_data/cfj_types.h>
#include <newapp/sdk/cfj/cfj_config/cfj_attr.h>

/*
 * cfj_string.h
 *
 * Tiny C-string helpers.
 *
 * This header avoids <string.h> so it can be used on small embedded/POS
 * toolchains and in freestanding-like environments.
 */

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
	char* data;
	size_t size;     /* number of valid characters, not including '\0' */
	size_t capacity; /* total buffer capacity, including room for '\0' */
} cfj_string_t;

typedef struct {
	const char* data;
	size_t size;     /* number of valid characters, not including '\0' */
} cfj_string_view_t;

cfj_static_inline bool cfj_cstr_is_null(const char* str)
{
	return str == NULL;//cfj_is_null
}

cfj_static_inline bool cfj_cstr_is_empty(const char* str)
{
	return (str == NULL) || (str[0] == '\0');
}

cfj_static_inline size_t cfj_cstr_len(const char* str)
{
	size_t len;

	if (str == NULL) {
		return 0u;
	}

	len = 0u;

	while (str[len] != '\0') {
		len++;
	}

	return len;
}

cfj_static_inline bool cfj_cstr_equals(const char* left, const char* right)
{
	size_t i;
	if (left == right) {
		return true;
	}

	if ((left == NULL) || (right == NULL)) {
		return false;
	}

	i = 0u;

	while ((left[i] != '\0') && (right[i] != '\0')) {
		if (left[i] != right[i]) {
			return false;
		}

		i++;
	}

	return left[i] == right[i];
}

cfj_static_inline bool cfj_cstr_copy_safe(char* dst, size_t dst_capacity, const char* src)
{
	size_t i;

	if ((dst == NULL) || (dst_capacity == 0u)) {
		return false;
	}

	dst[0] = '\0';

	if (src == NULL) {
		return false;
	}

	i = 0u;

	while ((i + 1u < dst_capacity) && (src[i] != '\0')) {
		dst[i] = src[i];
		i++;
	}

	dst[i] = '\0';

	return src[i] == '\0';
}

cfj_static_inline cfj_string_view_t cfj_string_view_from_cstr(const char* str)
{
	cfj_string_view_t view;

	view.data = str;
	view.size = cfj_cstr_len(str);

	return view;
}

#ifdef __cplusplus
}
#endif

#endif /* CFJ_STRING_H */
