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
//  String Builder (no heap, arena-based)
// ---------------------------------------------------------



typedef struct {
    uint8_t *buf;
    size_t capacity;
    size_t len;
    int32_t indent;
    bool at_line_start;
} cstrbuilder_t;



void cstrbuilder_init(cstrbuilder_t* b, uint8_t* memory, size_t capacity);
void cstrbuilder_clear(cstrbuilder_t* b);
bool builder_append_raw(cstrbuilder_t* b, const uint8_t* s, size_t n);
bool cstrbuilder_indent(cstrbuilder_t* b);
bool cstrbuilder_append(cstrbuilder_t* b, const uint8_t* s);
bool cstrbuilder_append_format(cstrbuilder_t* b, const uint8_t* fmt, ...);
bool cstrbuilder_newline(cstrbuilder_t* b);
bool cstrbuilder_append_line(cstrbuilder_t* b, const uint8_t* s);
const uint8_t* cstrbuilder_cstr(const cstrbuilder_t* b);


#ifdef __cplusplus
}
#endif
