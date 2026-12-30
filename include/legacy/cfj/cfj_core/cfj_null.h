#ifndef CFJ_NULL_H
#define CFJ_NULL_H

#include <string.h>
#include <newapp/sdk/cfj/cfj_core/cfj_stddef.h>

/*
 * cfj_null.h
 *
 * Small null-pointer and fallback-value helper macros.
 *
 * This header intentionally keeps only null/reference helpers.
 * Standard types such as size_t and NULL come from cfj_stddef.h.
 */

/* ========================================================================== */
/* Null checks                                                                */
/* ========================================================================== */

#define cfj_is_null(ptr)        ((ptr) == NULL)
#define cfj_not_null(ptr)       ((ptr) != NULL)

/* ========================================================================== */
/* Pointer fallback helpers                                                   */
/* ========================================================================== */

#define cfj_ref_or(ptr, fallback)       ((ptr) != NULL ? (ptr) : (fallback))
#define cfj_deref_or(ptr, fallback)     ((ptr) != NULL ? (*(ptr)) : (fallback))

/* ========================================================================== */
/* Typed null references                                                      */
/* ========================================================================== */

#define cfj_null_ref(type)              ((type *)0)
#define cfj_null_const_ref(type)        ((const type *)0)

/* ========================================================================== */
/* Common null objects                                                        */
/* ========================================================================== */

#define cfj_null                        NULL
#define cfj_nullptr                    ((void *)0)
#define cfj_nullfunc               cfj_nullptr
#define cfj_nullobj               cfj_nullptr
#define cfj_emptycstr                  ""

/* ========================================================================== */
/* Zero initialization                                                        */
/* ========================================================================== */

/*
 * Assigns all-zero object representation to obj.
 *
 * This is intended for plain-old-data C structs used by this framework.
 * Do not use it for objects that require custom initialization.
 */
#define cfj_object_zero_init(obj)              do { memset(&(obj), 0, sizeof(obj)); } while (0)

#endif /* CFJ_NULL_H */
