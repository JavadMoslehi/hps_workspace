#ifndef CFJ_MACRO_H
#define CFJ_MACRO_H

#include <newapp/sdk/cfj/cfj_core/cfj_core.h>

/*
 * cfj_macro.h
 *
 * Generic framework macros.
 *
 * Notes:
 * - All public macros are prefixed with CFJ_ to avoid name conflicts.
 * - CFJ_MIN/CFJ_MAX evaluate their arguments more than once.
 */

/* ========================================================================== */
/* Token helpers                                                              */
/* ========================================================================== */

#define CFJ_STRINGIFY_IMPL(x) #x
#define CFJ_STRINGIFY(x) CFJ_STRINGIFY_IMPL(x)

#define CFJ_CONCAT_IMPL(a, b) a##b
#define CFJ_CONCAT(a, b) CFJ_CONCAT_IMPL(a, b)

/* ========================================================================== */
/* Array helpers                                                              */
/* ========================================================================== */

#define CFJ_ARRAY_COUNT(array_) \
	((size_t)(sizeof(array_) / sizeof((array_)[0])))

#define CFJ_ARRAY_SIZE(array_)   CFJ_ARRAY_COUNT(array_)
#define CFJ_ARRAY_LENGTH(array_) CFJ_ARRAY_COUNT(array_)

/* ========================================================================== */
/* container_of                                                               */
/* ========================================================================== */

#define CFJ_CONTAINER_OF(ptr_, type_, member_) \
	((type_ *)((char *)(ptr_) - offsetof(type_, member_)))

/* ========================================================================== */
/* Min / Max                                                                  */
/* ========================================================================== */

#define CFJ_MIN(a_, b_) (((a_) < (b_)) ? (a_) : (b_))
#define CFJ_MAX(a_, b_) (((a_) > (b_)) ? (a_) : (b_))

/* ========================================================================== */
/* Bit helpers                                                                */
/* ========================================================================== */

#define CFJ_BIT_U32(bit_)        ((uint32_t)1u << (bit_))
#define CFJ_SET_BIT(value_, bit_)   do { (value_) = (uint32_t)((value_) | CFJ_BIT_U32(bit_)); } while (0)
#define CFJ_CLEAR_BIT(value_, bit_) do { (value_) = (uint32_t)((value_) & ~CFJ_BIT_U32(bit_)); } while (0)
#define CFJ_TEST_BIT(value_, bit_)  ((((uint32_t)(value_)) >> (bit_)) & 1u)

#endif /* CFJ_MACRO_H */
