#ifndef CFJ_RESULT_H
#define CFJ_RESULT_H

#include <newapp/sdk/cfj/cfj_core/cfj_stdbool.h>

/*
 * cfj_result.h
 *
 * C89-friendly Result<T, E> macros.
 *
 * Rules:
 * - cfj_result(value_type, error_type) stores both fields by value.
 * - Use assignment macros for maximum C89 compatibility.
 * - Initializer macros are intentionally simple and best suited for scalar
 *   value/error types.
 */

/* ========================================================================== */
/* Result type                                                                */
/* ========================================================================== */

#define cfj_result(value_type, error_type) \
	struct { bool is_ok; value_type value; error_type error; }

/* ========================================================================== */
/* Initializer macros                                                         */
/* ========================================================================== */

#define cfj_result_ok(value_type, error_type, value_) \
	{ true, (value_), 0 }

#define cfj_result_err(value_type, error_type, error_) \
	{ false, 0, (error_) }

/* ========================================================================== */
/* Assignment helpers                                                         */
/* ========================================================================== */

#define cfj_result_set_ok(result_, value_) \
	do { (result_).is_ok = true; (result_).value = (value_); } while (0)

#define cfj_result_set_err(result_, error_) \
	do { (result_).is_ok = false; (result_).error = (error_); } while (0)

/* ========================================================================== */
/* Accessors                                                                  */
/* ========================================================================== */

#define cfj_result_is_ok(result_) \
	((result_).is_ok)

#define cfj_result_is_err(result_) \
	(!(result_).is_ok)

#define cfj_result_unwrap(result_) \
	((result_).value)

#define cfj_result_error(result_) \
	((result_).error)

#define cfj_result_unwrap_or(result_, fallback) \
	((result_).is_ok ? (result_).value : (fallback))

#endif /* CFJ_RESULT_H */
