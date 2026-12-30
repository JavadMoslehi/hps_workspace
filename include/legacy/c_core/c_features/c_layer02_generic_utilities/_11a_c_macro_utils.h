#ifndef _11A_C_MACRO_UTILS_H_
#define _11A_C_MACRO_UTILS_H_

#include <stddef.h>

/*──────────────────────────────────────────*/
/* container_of                             */
/*──────────────────────────────────────────*/

#define container_of(ptr, type, member) \
    ((type*)((char*)(ptr) - offsetof(type, member)))

/*──────────────────────────────────────────*/
/* array size helpers                       */
/*──────────────────────────────────────────*/

#define count_of(arr) (sizeof(arr) / sizeof((arr)[0]))
#define array_size(arr) count_of(arr)
#define array_length(arr) count_of(arr)

/*──────────────────────────────────────────*/
/* min / max                                */
/*──────────────────────────────────────────*/

#define min(a, b) (( (a) < (b) ) ? (a) : (b))
#define max(a, b) (( (a) > (b) ) ? (a) : (b))

/*──────────────────────────────────────────*/
/* bit helpers                              */
/*──────────────────────────────────────────*/

#define bit(n) (1ULL << (n))

#define set_bit(value, n)   ((value) |= bit(n))
#define clear_bit(value, n) ((value) &= ~bit(n))
#define test_bit(value, n)  (((value) >> (n)) & 1ULL)

/*──────────────────────────────────────────*/
/* type wrappers                            */
/*──────────────────────────────────────────*/

#define val(type)        type
#define cval(type)       const type
#define ref(type)        type*
#define cref(type)       const type*
#define refc(type)       type* const
#define crefc(type)      const type* const

#endif /* _11A_C_MACRO_UTILS_H_ */
