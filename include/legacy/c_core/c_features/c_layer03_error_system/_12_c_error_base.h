#ifndef _12_C_ERROR_BASE_H_
#define _12_C_ERROR_BASE_H_

#include "_09_c_compiler_attributes.h"
#include "_08_c_bool_type.h"
#include <stdint.h>

/*
 * Error base definitions.
 * Provides:
 *   - error_t type
 *   - error_category_t enumeration
 *   - macros and helpers
 */

/*──────────────────────────────────────────*/
/* Base types                                */
/*──────────────────────────────────────────*/

typedef int32_t error_t;

/* Categories help classify errors into sets */
typedef enum error_category_t {
    ERROR_CATEGORY_NONE = 0,
    ERROR_CATEGORY_SYSTEM,
    ERROR_CATEGORY_MEMORY,
    ERROR_CATEGORY_IO,
    ERROR_CATEGORY_LOGIC,
    ERROR_CATEGORY_NETWORK,
    ERROR_CATEGORY_USER,
    ERROR_CATEGORY_UNKNOWN = 999
} error_category_t;

/*──────────────────────────────────────────*/
/* Generic codes                             */
/*──────────────────────────────────────────*/

#define ERROR_OK            ((error_t)0)
#define ERROR_FAIL          ((error_t)-1)
#define ERROR_INVALIDARG    ((error_t)-2)
#define ERROR_OUTOFMEMORY   ((error_t)-3)
#define ERROR_OVERFLOW      ((error_t)-4)
#define ERROR_UNDERFLOW     ((error_t)-5)
#define ERROR_TIMEOUT       ((error_t)-6)
#define ERROR_IOFAIL        ((error_t)-7)
#define ERROR_ASSERTFAIL    ((error_t)-8)
#define ERROR_UNSUPPORTED   ((error_t)-9)
#define ERROR_NOTFOUND      ((error_t)-10)

/*──────────────────────────────────────────*/
/* Category lookup                           */
/*──────────────────────────────────────────*/

static inline error_category_t error_category(error_t err)
{
    if (err >= 0)
        return ERROR_CATEGORY_NONE;

    switch (err) {
        case ERROR_OUTOFMEMORY:
            return ERROR_CATEGORY_MEMORY;
        case ERROR_IOFAIL:
        case ERROR_TIMEOUT:
        case ERROR_NOTFOUND:
            return ERROR_CATEGORY_IO;
        case ERROR_ASSERTFAIL:
        case ERROR_INVALIDARG:
        case ERROR_OVERFLOW:
        case ERROR_UNDERFLOW:
            return ERROR_CATEGORY_LOGIC;
        default:
            return ERROR_CATEGORY_SYSTEM;
    }
}

/*──────────────────────────────────────────*/
/* Check helpers                             */
/*──────────────────────────────────────────*/

static inline bool_t error_is_ok(error_t err)
{
    return (err == ERROR_OK);
}

static inline bool_t error_is_fail(error_t err)
{
    return (err != ERROR_OK);
}

#endif /* _12_C_ERROR_BASE_H_ */
