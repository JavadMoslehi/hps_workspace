#ifndef CFJ_OPTIONAL_H
#define CFJ_OPTIONAL_H

#include <newapp/sdk/cfj/cfj_core/cfj_stdbool.h>

/*
 * cfj_optional.h
 *
 * C89-friendly optional value macros.
 *
 * Rules:
 * - cfj_optional(type) stores the value by value.
 * - Use cfj_optional_ref(type) from cfj_optional_ref.h for pointer/reference-style optional values.
 * - Do not use unnamed optional structs in public ABI structs unless both sides include the same macro definition.
 */

/* ========================================================================== */
/* Optional value type                                                        */
/* ========================================================================== */

#define cfj_optional(type) \
	struct { bool has_value; type value; }

/* ========================================================================== */
/* Initializer macros                                                         */
/* ========================================================================== */

#define cfj_optional_none(type) \
	{ false }

#define cfj_optional_some(type, value_) \
	{ true, (value_) }

/* ========================================================================== */
/* Assignment helpers                                                         */
/* ========================================================================== */

#define cfj_optional_set_none(opt) \
	do { (opt).has_value = false; } while (0)

#define cfj_optional_set_some(opt, value_) \
	do { (opt).has_value = true; (opt).value = (value_); } while (0)

/* ========================================================================== */
/* Accessors                                                                  */
/* ========================================================================== */

#define cfj_optional_has(opt) \
	((opt).has_value)

#define cfj_optional_is_some(opt) \
	((opt).has_value)

#define cfj_optional_is_none(opt) \
	(!(opt).has_value)

#define cfj_optional_get(opt) \
	((opt).value)

#define cfj_optional_get_or(opt, fallback) \
	((opt).has_value ? (opt).value : (fallback))

#define cfj_optional_unwrap_or(opt, fallback) \
	cfj_optional_get_or((opt), (fallback))

/* ========================================================================== */
/* Selection helper                                                           */
/* ========================================================================== */

#define cfj_optional_or(opt1, opt2) \
	((opt1).has_value ? (opt1) : (opt2))

#endif /* CFJ_OPTIONAL_H */
