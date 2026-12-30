#ifndef _17_C_REFCOUNT_H_
#define _17_C_REFCOUNT_H_

#include "_15_c_object_base.h"
#include "_10_c_runtime_debug.h"

/*
 * Reference counting and object lifecycle.
 */

/*──────────────────────────────────────────*/
/* retain/release                            */
/*──────────────────────────────────────────*/

static inline void* object_retain(void* obj)
{
    object_t* o = (object_t*)obj;

    if (!object_is_valid(o))
        return NULL;

    if (!(o->flags & OBJECT_FLAG_NOREF))
        ++o->ref_count;

    return obj;
}

static inline void object_release(void* obj)
{
    object_t* o = (object_t*)obj;

    if (!object_is_valid(o))
        return;

    if (o->flags & OBJECT_FLAG_NOREF)
        return;

    FOUNDATION_ASSERT(o->ref_count > 0 && "Object refcount underflow");
    if (--o->ref_count == 0)
        object_destroy(o);
}

/*──────────────────────────────────────────*/
/* query                                     */
/*──────────────────────────────────────────*/

static inline uint32_t object_refcount(const object_t* obj)
{
    return (object_is_valid(obj)) ? obj->ref_count : 0;
}

#endif /* _17_C_REFCOUNT_H_ */
