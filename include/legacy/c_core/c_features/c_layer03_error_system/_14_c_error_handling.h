#ifndef _14_C_ERROR_HANDLING_H_
#define _14_C_ERROR_HANDLING_H_

#include "_12_c_error_base.h"
#include "_10_c_runtime_debug.h"
#include <stdio.h>

/*
 * Error handling helpers.
 * Provides:
 *   - error_message()
 *   - error_to_string()
 *   - error_report()
 *   - panic_on_error()
 */

/*──────────────────────────────────────────*/
/* string message for known errors           */
/*──────────────────────────────────────────*/

static inline const char* error_message(error_t err)
{
    switch (err) {
        case ERROR_OK:            return "OK";
        case ERROR_FAIL:          return "General failure";
        case ERROR_INVALIDARG:    return "Invalid argument";
        case ERROR_OUTOFMEMORY:   return "Out of memory";
        case ERROR_OVERFLOW:      return "Overflow";
        case ERROR_UNDERFLOW:     return "Underflow";
        case ERROR_TIMEOUT:       return "Timeout";
        case ERROR_IOFAIL:        return "IO failure";
        case ERROR_ASSERTFAIL:    return "Assertion failed";
        case ERROR_UNSUPPORTED:   return "Unsupported operation";
        case ERROR_NOTFOUND:      return "Not found";

        /* Extended memory errors */
        case -100:                return "Memory allocation failed";
        case -101:                return "Memory resize failed";
        case -102:                return "Memory null pointer";
        case -103:                return "Memory corruption";

        /* IO errors */
        case -200:                return "I/O read failure";
        case -201:                return "I/O write failure";
        case -202:                return "End of file";
        case -203:                return "Permission denied";
        case -204:                return "Connection failed";

        /* Network */
        case -300:                return "Network timeout";
        case -301:                return "Network unreachable";
        case -302:                return "Bad protocol";
        case -303:                return "Disconnected";

        /* Logic */
        case -400:                return "Assertion failed (logic)";
        case -401:                return "Null argument";
        case -402:                return "Invalid index";
        case -403:                return "Invalid state";

        default:                  return "Unknown error";
    }
}

/*──────────────────────────────────────────*/
/* report helper                             */
/*──────────────────────────────────────────*/

static inline void error_report(error_t err,
                                const char* context)
{
    if (error_is_ok(err))
        return;

    fprintf(stderr,
        "[ERROR] (%s): %s [category=%d]\n",
        context ? context : "?", error_message(err),
        (int)error_category(err));

    fflush(stderr);
}

/*──────────────────────────────────────────*/
/* panic on fail                             */
/*──────────────────────────────────────────*/

static inline void panic_on_error(error_t err, const char* ctx)
{
    if (error_is_fail(err)) {
        char buf[128];
        snprintf(buf, sizeof(buf), "%s: %s", ctx, error_message(err));
        foundation_panic(buf);
    }
}

#endif /* _14_C_ERROR_HANDLING_H_ */
