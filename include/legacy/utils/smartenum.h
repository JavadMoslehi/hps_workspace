#pragma once

#ifdef __cplusplus
extern "C" {
#endif

/*
 * smartenum.h - Header-only enum utilities (C99)
 *
 * Features per enum:
 *   prefix_to_name(enum_type v)                 -> const char*
 *   prefix_to_string(enum_type v, char*, size)  -> char* (formatted)
 *   prefix_from_string(const char*, enum_type*) -> bool
 *   prefix_is_valid(enum_type v)                -> bool
 *   prefix_count(void)                          -> int
 *   prefix_iterate(enum_type* list, int max)    -> int
 *   prefix_random(void)                         -> enum_type
 *
 * Usage pattern:
 *
 *   typedef enum {
 *       COLOR_RED = 0,
 *       COLOR_GREEN,
 *       COLOR_BLUE,
 *   } color_t;
 *
 *   #define COLOR_ENUM_ITEMS(X)         \
 *       X(COLOR_RED,   "RED")           \
 *       X(COLOR_GREEN, "GREEN")         \
 *       X(COLOR_BLUE,  "BLUE")
 *
 *   SMARTENUM_DEFINE(color_t,
 *                    color,
 *                    COLOR_RED,
 *                    COLOR_BLUE,
 *                    COLOR_ENUM_ITEMS);
 */

#include <stddef.h>  /* size_t   */
#include <stdint.h>  /* uint32_t */
#include <stdbool.h> /* bool     */
#include <stdlib.h>  /* rand     */
#include <string.h>  /* strcmp   */
#include <stdio.h>   /* snprintf */

/* ------------------------------------------------------------------
 * Internal helper macros (not for direct use)
 * ------------------------------------------------------------------ */

/* Used for switch(value) -> "STRING" */
#define SMARTENUM_CASE_NAME(enum_value, enum_string) case enum_value: return enum_string;


/* Optional: legacy helper to build name lists, if you like: */
#define smartenum_name(enum_value, enum_string) SMARTENUM_CASE_NAME(enum_value, enum_string)


/* Used for from_string: if (strcmp(name,"XXX")==0) { *out = ENUM; return true; } */
#define SMARTENUM_IF_FROM(enum_value, enum_string)         \
    if (strcmp(name, enum_string) == 0) {                  \
        *out = enum_value;                                 \
        return true;                                       \
    }

/* ------------------------------------------------------------------
 * SMARTENUM_DEFINE
 *
 * enum_type_t           : enum type name (e.g. color_t)
 * prefix                : function prefix (e.g. color)
 * first_val             : first valid enum value (inclusive)
 * last_val              : last valid enum value (inclusive)
 * ENUM_ITEMS_MACRO(X)   : X-macro that maps (enum_value, "NAME")
 *
 * Example:
 *   SMARTENUM_DEFINE(color_t, color, COLOR_RED, COLOR_BLUE, COLOR_ENUM_ITEMS)
 * ------------------------------------------------------------------ */
#define SMARTENUM_DEFINE(enum_type_t, prefix, first_val, last_val, ENUM_ITEMS_MACRO)       \
                                                                                            \
    /* Return constant name string for the enum value */                                    \
    static inline const char* prefix##_to_name(enum_type_t value) {                         \
        switch (value) {                                                                    \
            ENUM_ITEMS_MACRO(SMARTENUM_CASE_NAME)                                           \
            default: return "UNKNOWN";                                                      \
        }                                                                                   \
    }                                                                                       \
                                                                                            \
    /* Format enum to string: "[prefix: NAME]" */                                           \
    static inline char* prefix##_to_string(enum_type_t value,                               \
                                           char* buffer, size_t capacity) {                 \
        if (!buffer || capacity == 0) {                                                     \
            return buffer;                                                                  \
        }                                                                                   \
        const char* name = prefix##_to_name(value);                                         \
        (void)snprintf(buffer, capacity, "[%s: %s]", #prefix, name);                        \
        return buffer;                                                                      \
    }                                                                                       \
                                                                                            \
    /* Parse string to enum value (exact match, case-sensitive) */                          \
    static inline bool prefix##_from_string(const char* name, enum_type_t* out) {           \
        if (!name || !out) {                                                                \
            return false;                                                                   \
        }                                                                                   \
        ENUM_ITEMS_MACRO(SMARTENUM_IF_FROM)                                                 \
        return false;                                                                       \
    }                                                                                       \
                                                                                            \
    /* Check if value is inside [first_val, last_val] */                                    \
    static inline bool prefix##_is_valid(enum_type_t value) {                               \
        return (value >= (first_val)) && (value <= (last_val));                             \
    }                                                                                       \
                                                                                            \
    /* Number of enum values in [first_val, last_val] */                                    \
    static inline int prefix##_count(void) {                                                \
        return (int)((int)(last_val) - (int)(first_val) + 1);                               \
    }                                                                                       \
                                                                                            \
    /* Fill array with all enum values in [first_val, last_val]; return count filled */     \
    static inline int prefix##_iterate(enum_type_t* list, int max_items) {                  \
        if (!list || max_items <= 0) {                                                      \
            return 0;                                                                       \
        }                                                                                   \
        int count = 0;                                                                      \
        enum_type_t v;                                                                      \
        for (v = (first_val); v <= (last_val); ++v) {                                       \
            if (count >= max_items) {                                                       \
                break;                                                                      \
            }                                                                               \
            list[count++] = v;                                                              \
        }                                                                                   \
        return count;                                                                       \
    }                                                                                       \
                                                                                            \
    /* Random enum value in [first_val, last_val] using rand() */                           \
    static inline enum_type_t prefix##_random(void) {                                       \
        int c = prefix##_count();                                                           \
        if (c <= 0) {                                                                       \
            return (first_val);                                                             \
        }                                                                                   \
        int r = rand() % c;                                                                 \
        return (enum_type_t)((int)(first_val) + r);                                         \
    }


/* Optional: legacy helper to build name lists, if you like: */



#define smartenum_generate_methods(enum_type_t, prefix, first_val, last_val, ENUM_ITEMS_MACRO)\
	SMARTENUM_DEFINE(enum_type_t, prefix, first_val, last_val, ENUM_ITEMS_MACRO)


#ifdef __cplusplus
}
#endif
