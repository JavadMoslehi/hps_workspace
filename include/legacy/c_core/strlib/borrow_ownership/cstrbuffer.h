#pragma once
#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include "c_core/strlib/borrow_ownership/cstrview.h"

// ---------------------------------------------------------
// C String Buffer (arena-based, no heap)
// ---------------------------------------------------------

typedef struct {
    uint8_t* buf;
    size_t capacity;  // total buffer capacity (excluding null)
    size_t len;       // current string length
} cstrbuffer_t;


void cstrbuffer_init(cstrbuffer_t* b, uint8_t* memory, size_t capacity);
void cstrbuffer_clear(cstrbuffer_t* b);
bool cstrbuffer_append_cstrview(cstrbuffer_t* b, cstrview_t v);
bool cstrbuffer_append_cstr(cstrbuffer_t* b, const uint8_t* s);
bool cstrbuffer_append_char(cstrbuffer_t* b, uint8_t c);
const uint8_t* cstrbuffer_cstr(const cstrbuffer_t* b);
size_t cstrbuffer_available(const cstrbuffer_t* b);

#ifdef __cplusplus
}
#endif
