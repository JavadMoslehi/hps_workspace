#ifndef CFJ_INTERFACE_H
#define CFJ_INTERFACE_H

#include <newapp/sdk/cfj/cfj_config/cfj_compiler.h>

/*
 * cfj_interface.h
 *
 * Compile-time interface binding checks for C vtables.
 *
 * This is a helper for checking that an implementation function matches
 * a function-pointer member in an interface/vtable struct.
 */

#ifdef __cplusplus
extern "C" {
#endif

#if (CFJ_COMPILER_GCC || CFJ_COMPILER_CLANG) && !defined(__cplusplus)

#define CFJ_INTERFACE_TYPECHECK(interface_member_expr, function_expr, tag) \
	typedef char cfj_interface_typecheck_##tag[ \
		__builtin_types_compatible_p(__typeof__(interface_member_expr), __typeof__(function_expr)) ? 1 : -1 \
	]

#else

#define CFJ_INTERFACE_TYPECHECK(interface_member_expr, function_expr, tag) \
	typedef char cfj_interface_typecheck_##tag[1]

#endif

#define CFJ_INTERFACE_BIND(interface_type, member_name, implementation_function) \
	CFJ_INTERFACE_TYPECHECK( \
		((interface_type*)0)->member_name, \
		&(implementation_function), \
		interface_type##_##member_name##_##implementation_function)

#define CFJ_OVERRIDE(interface_type, member_name, implementation_function) \
	CFJ_INTERFACE_BIND(interface_type, member_name, implementation_function)

#ifdef __cplusplus
}
#endif

#endif /* CFJ_INTERFACE_H */
