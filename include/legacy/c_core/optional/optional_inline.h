#pragma once
#ifdef __cplusplus
extern "C" {
#endif

#include "optional.h"

/* برای C99+ */
#if defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)
#define C_HAVE_INLINE 1
#else
#define C_HAVE_INLINE 0
#endif


#if C_HAVE_INLINE
/* تابع inline ایمن‌تر */
static inline char optional_has_value(const void *opt_has) {
    const char *b = (const char *)opt_has;
    return *b;
}
#else
/* fallback macro برای C89 */
#define optional_has_value(opt) ((opt).has_value)
#endif

#ifdef __cplusplus
}
#endif

