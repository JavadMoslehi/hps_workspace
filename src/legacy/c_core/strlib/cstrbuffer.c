#include <string.h>
#include <strlib/borrow_ownership/cstrbuffer.h>

void cstrbuffer_init(cstrbuffer_t* b, uint8_t* memory, size_t capacity) {
    b->buf = memory;
    b->capacity = capacity;
    b->len = 0;
    if (b->capacity > 0) b->buf[0] = 0;
}

void cstrbuffer_clear(cstrbuffer_t* b) {
    b->len = 0;
    if (b->capacity > 0) b->buf[0] = 0;
}

bool cstrbuffer_append_cstrview(cstrbuffer_t* b, cstrview_t v) {
    if (b->len + v.len >= b->capacity) return false;
    memcpy(b->buf + b->len, v.data, v.len);
    b->len += v.len;
    b->buf[b->len] = 0;
    return true;
}

bool cstrbuffer_append_cstr(cstrbuffer_t* b, const uint8_t* s) {
    size_t n = strlen((const char *)(s));
    if (b->len + n >= b->capacity) return false;
    memcpy(b->buf + b->len, s, n);
    b->len += n;
    b->buf[b->len] = 0;
    return true;
}

bool cstrbuffer_append_char(cstrbuffer_t* b, uint8_t c) {
    if (b->len + 1 >= b->capacity) return false;
    b->buf[b->len++] = (uint8_t)c;
    b->buf[b->len] = 0;
    return true;
}

const uint8_t* cstrbuffer_cstr(const cstrbuffer_t* b) {
    return (const uint8_t*)b->buf;
}

size_t cstrbuffer_available(const cstrbuffer_t* b) {
    return b->capacity - b->len - 1;
}
