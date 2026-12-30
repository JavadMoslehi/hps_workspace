#pragma once
#ifdef __cplusplus
extern "C" {
#endif
#include "utils.h"
typedef enum {
    FORMATTYPE_ASCII = 0,
	FORMATTYPE_BCD   = 1,
	FORMATTYPE_BINARY= 2
} formattype_t;
#define formattype_names(x) \
		x(FORMATTYPE_ASCII, "ASCII")\
		x(FORMATTYPE_BCD, "BCD")\
		x(FORMATTYPE_BINARY, "BINARY")
smartenum_generate_methods(formattype_t,
		formattype,
		FORMATTYPE_ASCII,
		FORMATTYPE_BINARY,
		formattype_names)
#ifdef __cplusplus
}
#endif
