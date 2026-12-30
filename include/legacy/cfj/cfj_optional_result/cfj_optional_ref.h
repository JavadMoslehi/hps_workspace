#ifndef CFJ_OPTIONAL_REF_H
#define CFJ_OPTIONAL_REF_H

#include <newapp/sdk/cfj/cfj_core/cfj_stddef.h>

/*
 * cfj_optional_ref.h
 *
 * Optional reference/pointer helpers.
 *
 * This header does not use GNU statement expressions and is safe for C89+.
 */

/* ========================================================================== */
/* Optional const reference                                                    */
/* ========================================================================== */

#define cfj_optional_ref(type) \
	struct { const type *ptr; }

/* ========================================================================== */
/* Optional mutable reference                                                  */
/* ========================================================================== */

#define cfj_optional_mut_ref(type) \
	struct { type *ptr; }

/* ========================================================================== */
/* Initializer macros                                                         */
/* ========================================================================== */

#define cfj_optional_ref_none(type) \
	{ NULL }

#define cfj_optional_ref_some(type, ptr_) \
	{ (ptr_) }

#define cfj_optional_mut_ref_none(type) \
	{ NULL }

#define cfj_optional_mut_ref_some(type, ptr_) \
	{ (ptr_) }

/* ========================================================================== */
/* Accessors                                                                  */
/* ========================================================================== */

#define cfj_optional_ref_has(opt) \
	((opt).ptr != NULL)

#define cfj_optional_ref_is_some(opt) \
	((opt).ptr != NULL)

#define cfj_optional_ref_is_none(opt) \
	((opt).ptr == NULL)

#define cfj_optional_ref_get(opt) \
	(*(opt).ptr)

#define cfj_optional_ref_get_ptr(opt) \
	((opt).ptr)

#define cfj_optional_ref_get_or(opt, fallback) \
	((opt).ptr != NULL ? (*(opt).ptr) : (fallback))

/* ========================================================================== */
/* Assignment helpers                                                         */
/* ========================================================================== */

#define cfj_optional_ref_set_none(opt) \
	do { (opt).ptr = NULL; } while (0)

#define cfj_optional_ref_set_some(opt, ptr_) \
	do { (opt).ptr = (ptr_); } while (0)

#endif /* CFJ_OPTIONAL_REF_H */
