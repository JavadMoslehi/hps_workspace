#ifndef _18_C_OBJECT_RUNTIME_H_
#define _18_C_OBJECT_RUNTIME_H_

#include "_15_c_object_base.h"
#include "_16_c_object_vtable.h"
#include "_17_c_refcount.h"
#include "_12_c_error_base.h"
#include <string.h>

/*
 * High-level runtime API for strong typing and introspection.
 */

/*──────────────────────────────────────────*/
/* object initialization                      */
/*──────────────────────────────────────────*/

static inline void object_init(object_t* obj,
                               object_type_t type_id,
                               const object_vtable_t* vtable,
                               object_flags_t flags)
{
    FOUNDATION_ASSERT(obj != NULL);
    obj->magic = OBJECT_MAGIC;
    obj->type_id = type_id;
    obj->flags = flags;
    obj->vtable = vtable;
    obj->ref_count = (flags & OBJECT_FLAG_NOREF) ? 0 : 1;
}

/*──────────────────────────────────────────*/
/* destroy                                   */
/*──────────────────────────────────────────*/

static inline void object_invalidate(object_t* obj)
{
    if (!obj) return;
    obj->magic = 0;
    obj->type_id = 0;
    obj->vtable = NULL;
    obj->ref_count = 0;
}

/*──────────────────────────────────────────*/
/* type check                                */
/*──────────────────────────────────────────*/

static inline bool_t object_instanceof(const object_t* obj,
                                       object_type_t expected_type)
{
    return (object_is_valid(obj) && obj->type_id == expected_type);
}

/*──────────────────────────────────────────*/
/* equality                                  */
/*──────────────────────────────────────────*/

static inline bool_t object_equals(const object_t* lhs, const object_t* rhs)
{
    if (!object_is_valid(lhs) || !object_is_valid(rhs))
        return false;

    if (lhs == rhs)
        return true;

    if (lhs->type_id != rhs->type_id)
        return false;

    if (lhs->vtable && lhs->vtable->compare)
        return lhs->vtable->compare(lhs, rhs) == 0;

    return false;
}

#endif /* _18_C_OBJECT_RUNTIME_H_ */
