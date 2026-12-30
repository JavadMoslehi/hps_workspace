#ifndef _08_C_BOOL_TYPE_H_
#define _08_C_BOOL_TYPE_H_

#include "_01_c_std_detect.h"

/*
 * Portable bool support.
 *
 * For C99 and newer, re-export <stdbool.h>.
 * For older C, define bool / true / false if not already defined.
 */

#if C_HAS_C99

#  include <stdbool.h>

#else

#  if !defined(__bool_true_false_are_defined)
typedef unsigned char bool;
#    define true 1
#    define false 0
#    define __bool_true_false_are_defined 1
#  endif

#endif

#endif /* _08_C_BOOL_TYPE_H_ */

