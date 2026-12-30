#ifndef _15_C_OBJECT_BASE_H_
#define _15_C_OBJECT_BASE_H_

#include <stdint.h>
#include <stddef.h>
#include "_08_c_bool_type.h"

/*──────────────────────────────────────────*/
/* Magic constant for runtime validation     */
/*──────────────────────────────────────────*/

#define OBJECT_MAGIC 0x4F424A54u  /* 'OBJT' */

/*──────────────────────────────────────────*/
/* Basic type identifiers                    */
/*──────────────────────────────────────────*/

typedef uint32_t object_type_id_t;

typedef enum object_flags_t {
    OBJECT_FLAG_NONE       = 0u,
    OBJECT_FLAG_STATIC     = 1u << 0,  /* statically allocated, no free */
    OBJECT_FLAG_CONST      = 1u << 1,  /* immutable object */
    OBJECT_FLAG_NO_RC      = 1u << 2   /* disable refcounting */
} object_flags_t;

/* forward declaration for vtable */
struct object_vtable_t;

/*──────────────────────────────────────────*/
/* Base object structure                     */
/*──────────────────────────────────────────*/

typedef struct object_t {
    uint32_t magic;                       /* magic for validation */
    object_type_id_t type_id;             /* numeric type id */
    uint32_t flags;                       /* behavior flags */
    uint32_t ref_count;                   /* intrusive refcount */
    const struct object_vtable_t* vtable; /* polymorphic behavior */
} object_t;

/*──────────────────────────────────────────*/
/* Validation helpers                        */
/*──────────────────────────────────────────*/

static inline bool_t object_is_valid(const object_t* obj)
{
    return (obj && obj->magic == OBJECT_MAGIC);
}

#endif /* _15_C_OBJECT_BASE_H_ */
