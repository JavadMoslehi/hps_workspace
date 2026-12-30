#pragma once
#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>
#define optional_ref(type) \
    struct { type *ptr; }

#define optional_ref_none(type) ({ NULL; })
#define optional_ref_some(type, p) {({ (p); })}

#define optional_ref_has(o)   ((o).ptr != NULL)
#define optional_ref_get(o)   (*(o).ptr)
#define optional_ref_get_or(o, fallback) ((o).ptr ? *(o).ptr : (fallback))
#define optional_ref_set_none(o) do { (o).ptr = NULL; } while(0)
#define optional_ref_set_some(o,p) do { (o).ptr = (p); } while(0)

#ifdef __cplusplus
}
#endif
