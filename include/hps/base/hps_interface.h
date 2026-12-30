#ifndef HPS_BASE_HPS_INTERFACE_H
#define HPS_BASE_HPS_INTERFACE_H

/**
 * @file base/hps_interface.h
 * @brief Compile-time checks that an implementation matches an interface
 *        (vtable) function-pointer member.
 */

#include "hps/base/features/hps_compiler.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Works in both C and C++ when the builtin is available; otherwise the
 * check degrades to a harmless declaration. */
#if HPS_HAS_BUILTIN_TYPES_COMPATIBLE_P
# define HPS_INTERFACE_TYPECHECK(interface_member_expr, function_expr, tag) \
    typedef char hps_interface_typecheck_##tag[ \
        __builtin_types_compatible_p(__typeof__(interface_member_expr), \
                                     __typeof__(function_expr)) ? 1 : -1]
#else
# define HPS_INTERFACE_TYPECHECK(interface_member_expr, function_expr, tag) \
    typedef char hps_interface_typecheck_##tag[1]
#endif

#define HPS_INTERFACE_BIND(interface_type, member_name, implementation_function) \
    HPS_INTERFACE_TYPECHECK( \
        ((interface_type *)0)->member_name, \
        &(implementation_function), \
        interface_type##_##member_name##_##implementation_function)

#define HPS_OVERRIDE(interface_type, member_name, implementation_function) \
    HPS_INTERFACE_BIND(interface_type, member_name, implementation_function)

#ifdef __cplusplus
}
#endif

#endif /* HPS_BASE_HPS_INTERFACE_H */
