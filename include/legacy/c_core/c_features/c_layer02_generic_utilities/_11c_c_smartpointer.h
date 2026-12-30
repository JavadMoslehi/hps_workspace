#ifndef _11C_C_SMARTPOINTER_H_
#define _11C_C_SMARTPOINTER_H_

#include "_11b_c_memory_utils.h"
#include <stdlib.h>

/*──────────────────────────────────────────*/
/* cleanup function                         */
/*──────────────────────────────────────────*/

static inline void smartpointer__cleanup(void* ptr_to_ptr)
{
    void** pp = (void**)ptr_to_ptr;

    if (pp && *pp) {
        free(*pp);
        *pp = NULL;
    }
}

/*──────────────────────────────────────────*/
/* GCC / Clang auto cleanup                 */
/*──────────────────────────────────────────*/

#if defined(__GNUC__) || defined(__clang__)

#define SMARTPOINTER(type) \
    type* __attribute__((cleanup(smartpointer__cleanup)))

#else

#warning "SMARTPOINTER fallback mode — manual cleanup required."

#define SMARTPOINTER(type) type*

#define SMARTPOINTER_CLEANUP(var) \
    smartpointer__cleanup(&(var))

#endif

/*──────────────────────────────────────────*/
/* helpers                                  */
/*──────────────────────────────────────────*/

#define smartpointer_new(type) \
    ((type*)memory_alloc(1, sizeof(type)))

#define smartpointer_new_array(type, count) \
    ((type*)memory_alloc((count), sizeof(type)))

#define smartpointer_reset(ptr) \
    smartpointer__cleanup(&(ptr))

#endif /* _11C_C_SMARTPOINTER_H_ */
