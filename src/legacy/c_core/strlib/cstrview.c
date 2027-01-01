#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include <strlib/borrow_ownership/cstrview.h>


cstrview_t cstrview_from_cstr(const uint8_t* s) {
    cstrview_t v = { (const uint8_t*)s, strlen((const char *)(s)) };
    return v;
}
uint8_t* cstrview_to_cstr(cstrview_t* s, uint8_t* output_str, size_t output_str_capacity) {
	if (!s || !output_str || (output_str_capacity - 1 < s->len)) {
		return output_str ? output_str : NULL;
	}
	memset(output_str, 0, output_str_capacity);
	memcpy(output_str, s->data, s->len);
    return output_str;
}

cstrview_t cstrview_slice(cstrview_t v, size_t start, size_t len) {
    if (start > v.len) start = v.len;
    if (start + len > v.len) len = v.len - start;
    cstrview_t r = { v.data + start, len };
    return r;
}

bool cstrview_equals(cstrview_t a, cstrview_t b) {
    if (a.len != b.len) return false;
    return (memcmp(a.data, b.data, a.len) == 0);
}

int64_t cstrview_find(cstrview_t v, uint8_t c) {
    for (size_t i = 0; i < v.len; ++i) {
        if (v.data[i] == (uint8_t)c) {
        	return (int64_t)i;
        }
    }
    return -1;
}

bool cstrview_starts_with(cstrview_t v, cstrview_t prefix) {
    if (prefix.len > v.len) return false;
    return (memcmp(v.data, prefix.data, prefix.len) == 0);
}

bool cstrview_ends_with(cstrview_t v, cstrview_t suffix) {
    if (suffix.len > v.len) return false;
    size_t start = v.len - suffix.len;
    return (memcmp(v.data + start, suffix.data, suffix.len) == 0);
}

void cstrview_print(cstrview_t v) {
    fwrite(v.data, 1, v.len, stdout);
}



void cstrview_tokenizer_init(cstrview_tokenizer_t* t, cstrview_t input, const uint8_t* delim) {
    t->input = input;
    t->pos = 0;
    t->delims = cstrview_from_cstr(delim);
}

int cstrview_tokenizer_next(cstrview_tokenizer_t* t, cstrview_t* out) {
    if (t->pos > t->input.len)
        return 0;

    const uint8_t* data = t->input.data;
    size_t len = t->input.len;
    size_t start = t->pos;

    if (start >= len)
        return 0;

    // Find next delimiter occurrence
    size_t i = start;
    while (i + t->delims.len <= len) {
        if (memcmp(data + i, t->delims.data, t->delims.len) == 0)
            break;
        i++;
    }

    // Slice token
    *out = cstrview_slice(t->input, start, i - start);

    // Advance pos
    if (i + t->delims.len <= len)
        t->pos = i + t->delims.len;
    else
        t->pos = len + 1;

    return 1;
}



static bool is_delim(uint8_t c, cstrview_t delims) {
    for (size_t i = 0; i < delims.len; i++)
        if (delims.data[i] == c)
            return true;
    return false;
}

void cstrview_tokenizer_init_adv(
    cstrview_tokenizer_t* t,
    cstrview_t input,
    const uint8_t* delims,
    size_t trim_spaces,
	size_t allow_quotes,
	size_t allow_escape
) {
    t->input = input;
    t->pos = 0;
    t->delims = cstrview_from_cstr(delims);
    t->trim_spaces = trim_spaces;
    t->allow_quotes = allow_quotes;
    t->allow_escape = allow_escape;
}

bool cstrview_tokenizer_next_adv(cstrview_tokenizer_t* t, cstrview_t* out) {
    const uint8_t* d = t->input.data;
    size_t n = t->input.len;

    if (t->pos >= n)
        return false;

    size_t i = t->pos;
    int in_quotes = 0;
    uint8_t quote_char = 0;

    // Skip initial delimiters
    while (i < n && is_delim(d[i], t->delims))
        i++;

    if (i >= n)
    	return false;

    size_t start = i;

    while (i < n) {
        uint8_t c = d[i];

        if (t->allow_escape && c == '\\') {
            i += 2; // skip escape + next char
            continue;
        }

        // Handle quotes
        if (t->allow_quotes && (c == '"' || c == '\'')) {
            if (!in_quotes) {
                in_quotes = 1;
                quote_char = c;
                i++;
                continue;
            } else if (c == quote_char) {
                in_quotes = 0;
                i++;
                continue;
            }
        }

        // If delimiter outside quotes → end
        if (!in_quotes && is_delim(c, t->delims))
            break;

        i++;
    }

    size_t end = i;

    // Advance tokenizer position
    while (i < n && is_delim(d[i], t->delims))
        i++;

    t->pos = i;

    // Trim whitespace?
    if (t->trim_spaces) {
        while (start < end && isspace(d[start]))
            start++;
        while (end > start && isspace(d[end - 1]))
            end--;
    }

    *out = cstrview_slice(t->input, start, end - start);
    return true;
}

