#pragma once
#ifdef __cplusplus
extern "C" {
#endif

#include <string.h>
#include "c_core/types/null_object.h"

/*===============================================
  پایه: optional برای هر نوع داده
===============================================*/
#define optional(type) 	struct { char has_value; type value; }

/* initializer macros */
#define optional_none(type)     { 0 }
#define optional_some(type, v)  { 1, (v) }

/* assignment helpers */
#define optional_set_none(o)  do { (o).has_value = 0; } while(0)
#define optional_set_some(o,v) do { (o).has_value = 1; (o).value = (v); } while(0)

/* accessors */
#define optional_has(o)    ((o).has_value)
#define optional_get(o)    ((o).value)
#define optional_get_or(o,fallback) ((o).has_value ? (o).value : (fallback))

/* monadic helpers */
#define optional_or(o1,o2)  ((o1).has_value ? (o1) : (o2))
#define optional_map(o, type, fn) ((o).has_value ? (optional(type)){1, fn((o).value)} : (optional(type)){0})

#ifdef __cplusplus
}
#endif
