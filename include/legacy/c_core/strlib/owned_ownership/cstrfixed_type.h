#pragma once

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdarg.h>

#ifdef __cplusplus
extern "C" {
#endif


/* --- ماکرو برای declaration --- */

#define cstrfixed_t(name, cap, policy) \
typedef struct { \
    size_t  len; \
    char text[(cap) + 1]; \
} name##_t

/* پایان ماکرو: بدون ; عمداً */

#ifdef __cplusplus
}
#endif
