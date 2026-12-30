#pragma once
#ifdef __cplusplus
extern "C" {
#endif

#include <string.h>

/* error codes معمولاً int یا enum هستند */
#define result(value_type, error_type) \
    struct { char is_ok; value_type value; error_type error; }

/* initializer */
#define result_ok(value_type, v)     { 1, (v), 0 }
#define result_err(error_type, e)    { 0, (error_type){(e)} }

/* assignment */
#define result_set_ok(r,v)  do { (r).is_ok = 1; (r).value = (v); } while(0)
#define result_set_err(r,e) do { (r).is_ok = 0; (r).error = (e); } while(0)

/* accessors */
#define result_is_ok(r)   ((r).is_ok)
#define result_is_err(r)  (!(r).is_ok)
#define result_unwrap(r)  ((r).value)
#define result_error(r)   ((r).error)

/* safe get with fallback */
#define result_unwrap_or(r, fallback) ((r).is_ok ? (r).value : (fallback))

#ifdef __cplusplus
}
#endif
