#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <strlib/borrow_ownership/cstrbuilder.h>

void cstrbuilder_init(cstrbuilder_t* b, uint8_t* memory, size_t capacity) {
    b->buf = memory;
    b->capacity = capacity;
    b->len = 0;
    b->indent = 0;
    b->at_line_start = 1;
    if (capacity > 0) b->buf[0] = 0;
}

void cstrbuilder_clear(cstrbuilder_t* b) {
    b->len = 0;
    b->indent = 0;
    b->at_line_start = 1;
    if (b->capacity > 0) b->buf[0] = 0;
}

bool builder_append_raw(cstrbuilder_t* b, const uint8_t* s, size_t n) {
    if (b->len + n >= b->capacity) return false;
    memcpy(b->buf + b->len, s, n);
    b->len += n;
    b->buf[b->len] = 0;
    return true;
}

bool cstrbuilder_indent(cstrbuilder_t* b) {
    for (size_t i = 0; i < b->indent; ++i)
        if (!builder_append_raw(b, (const uint8_t *)("    "), 4))
            return false;
    return true;
}

bool cstrbuilder_append(cstrbuilder_t* b, const uint8_t* s) {
    size_t n = strlen((const char *)(s));
    if (b->at_line_start) {
        if (!cstrbuilder_indent(b)) return false;
        b->at_line_start = 0;
    }
    return builder_append_raw(b, s, n);
}

bool cstrbuilder_append_format(cstrbuilder_t* b, const uint8_t* fmt, ...) {
	uint8_t tmp[512];
    va_list ap;
    va_start(ap, fmt);
    size_t n = vsnprintf((char *)(tmp), sizeof(tmp), (const char *)(fmt), ap);
    va_end(ap);
    if (n < 0) return false;
    if (b->len + (size_t)n >= b->capacity) return 0;
    return cstrbuilder_append(b, tmp);
}

bool cstrbuilder_newline(cstrbuilder_t* b) {
    if (!builder_append_raw(b, (const uint8_t *)("\n"), 1)) return false;
    b->at_line_start = 1;
    return true;
}

bool cstrbuilder_append_line(cstrbuilder_t* b, const uint8_t* s) {
    return cstrbuilder_append(b, s) && cstrbuilder_newline(b);
}

const uint8_t* cstrbuilder_cstr(const cstrbuilder_t* b) {
    return (const uint8_t*)b->buf;
}
