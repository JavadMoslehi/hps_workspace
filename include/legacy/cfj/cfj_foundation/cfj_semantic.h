#ifndef CFJ_SEMANTIC_H
#define CFJ_SEMANTIC_H

/*
 * cfj_semantic.h
 *
 * Lightweight parameter annotation macros for C APIs.
 *
 * These macros are intended for function signatures only.
 * Function bodies should use normal C declarations.
 *
 * Naming:
 * - CFJ_IN(type)       : non-null read-only pointer to type
 * - CFJ_OUT(type)      : non-null output pointer to type
 * - CFJ_INOUT(type)    : non-null read/write pointer to type
 * - CFJ_OPT_IN(type)   : nullable read-only pointer to type
 * - CFJ_OPT_OUT(type)  : nullable output pointer to type
 * - CFJ_BORROW(type)   : borrowed read-only pointer
 * - CFJ_OWN(type)      : ownership-transfer pointer
 *
 * Important:
 * - Do not pass pointer types to CFJ_OUT(type).
 *   Use a typedef/span type instead.
 * - For buffers, prefer cfj_byte_span_t/cfj_byte_cspan_t from cfj_span.h.
 */

/* ========================================================================== */
/* Core parameter semantics                                                   */
/* ========================================================================== */

#define CFJ_IN(type_)       const type_ *
#define CFJ_OUT(type_)      type_ *
#define CFJ_INOUT(type_)    type_ *

/* ========================================================================== */
/* Optional / nullable parameter semantics                                    */
/* ========================================================================== */

#define CFJ_OPT_IN(type_)   const type_ *
#define CFJ_OPT_OUT(type_)  type_ *

/* ========================================================================== */
/* Ownership semantics                                                        */
/* ========================================================================== */

#define CFJ_BORROW(type_)   const type_ *
#define CFJ_OWN(type_)      type_ *

#endif /* CFJ_SEMANTIC_H */
