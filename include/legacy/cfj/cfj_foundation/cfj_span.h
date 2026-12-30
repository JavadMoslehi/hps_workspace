#ifndef CFJ_SPAN_H
#define CFJ_SPAN_H

#include <newapp/sdk/cfj/cfj_core/cfj_core.h>

/*
 * cfj_span.h
 *
 * Non-owning contiguous memory views.
 */

/* ========================================================================== */
/* Generic span macros                                                        */
/* ========================================================================== */

#define CFJ_SPAN(type_) \
	struct { type_ *data; size_t size; }

#define CFJ_CSPAN(type_) \
	struct { const type_ *data; size_t size; }

/* ========================================================================== */
/* Byte spans                                                                 */
/* ========================================================================== */

typedef struct {
	uint8_t *data;
	size_t size;
} cfj_byte_span_t;

typedef struct {
	const uint8_t *data;
	size_t size;
} cfj_byte_cspan_t;

#endif /* CFJ_SPAN_H */
