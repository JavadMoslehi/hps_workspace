#include "stringbuilder.h"

#include "mem.h"
/*
 * string_builder.c
 *
 * Simple StringBuilder-like utility for C (similar to C++ std::string behavior).
 *
 * Features:
 *  - Auto-growing contiguous buffer (uint8_t *)
 *  - Always null-terminated
 *  - Append bytes, C-strings, single chars, formatted text
 *  - Reserve / clear / shrink_to_fit style operations
 */



/* ============================================
 * Internal helpers
 * ============================================ */

static inline size_t stringbuilder_max_size(size_t a, size_t b) {
    return (a > b) ? a : b;
}

/* Ensure that sb->capacity >= min_capacity.
 * Returns true on success, false on allocation failure.
 * On failure, sb is unchanged.
 */
static bool stringbuilder_reserve(stringbuilder_t *sb, size_t min_capacity) {
    if (!sb)
        return false;

    if (min_capacity <= sb->capacity)
        return true;

    size_t new_cap = sb->capacity ? sb->capacity : 16;
    while (new_cap < min_capacity) {
        new_cap *= 2;
        /* Optional: guard overflow */
        if (new_cap < sb->capacity) {
            return false;
        }
    }

    uint8_t *new_data = (uint8_t*)realloc(sb->data, new_cap);
    if (!new_data)
        return false;

    sb->data = new_data;
    sb->capacity = new_cap;

    if (sb->length == 0) {
        sb->data[0] = '\0';
    }

    return true;
}

/* Ensure there is enough room for extra bytes + '\0'. */
static bool stringbuilder_ensure_extra(stringbuilder_t *sb, size_t extra) {
    if (!sb)
        return false;

    size_t needed = sb->length + extra + 1; /* +1 for '\0' */
    return stringbuilder_reserve(sb, needed);
}

/* ============================================
 * Public API
 * ============================================ */

/* Initialize an empty builder (no allocation yet). */
void stringbuilder_init(stringbuilder_t *sb) {
    if (!sb) return;
    sb->data = NULL;
    sb->length = 0;
    sb->capacity = 0;
}

/* Initialize with a specific initial capacity. Returns false on alloc failure. */
bool stringbuilder_init_with_capacity(stringbuilder_t *sb, size_t initial_capacity) {
    if (!sb) return false;
    sb->data = NULL;
    sb->length = 0;
    sb->capacity = 0;

    if (initial_capacity == 0)
        initial_capacity = 16;

    uint8_t *buf = (uint8_t*)malloc(initial_capacity);
    if (!buf)
        return false;

    sb->data = buf;
    sb->capacity = initial_capacity;
    sb->length = 0;
    sb->data[0] = '\0';
    return true;
}

/* Free builder buffer and reset. */
void stringbuilder_free(stringbuilder_t *sb) {
    if (!sb) return;
    free(sb->data);
    sb->data = NULL;
    sb->length = 0;
    sb->capacity = 0;
}

/* Clear contents but keep capacity. */
void stringbuilder_clear(stringbuilder_t *sb) {
    if (!sb || !sb->data) return;
    sb->length = 0;
    sb->data[0] = '\0';
}

/* Shrink capacity to fit current length (+1 for '\0'). */
bool stringbuilder_shrink_to_fit(stringbuilder_t *sb) {
    if (!sb)
        return false;

    if (!sb->data || sb->length + 1 == sb->capacity)
        return true;

    size_t new_cap = sb->length + 1;
    uint8_t *new_data = (uint8_t*)realloc(sb->data, new_cap);
    if (!new_data)
        return false;

    sb->data = new_data;
    sb->capacity = new_cap;
    sb->data[sb->length] = '\0';
    return true;
}

/* Accessors */
const uint8_t* stringbuilder_data(const stringbuilder_t *sb) {
    return sb ? sb->data : NULL;
}

size_t stringbuilder_length(const stringbuilder_t *sb) {
    return sb ? sb->length : 0;
}

size_t stringbuilder_capacity(const stringbuilder_t *sb) {
    return sb ? sb->capacity : 0;
}

/* Append raw bytes (no encoding, no extra '\0' except final builder). */
bool stringbuilder_append_bytes(stringbuilder_t *sb, const uint8_t *bytes, size_t len) {
    if (!sb || !bytes || len == 0)
        return true; /* nothing to do, treat as success */

    if (!sb->data && !stringbuilder_reserve(sb, stringbuilder_max_size(len + 1, 16)))
        return false;

    if (!stringbuilder_ensure_extra(sb, len))
        return false;

    memcpy(sb->data + sb->length, bytes, len);
    sb->length += len;
    sb->data[sb->length] = '\0';
    return true;
}

/* Append a single character. */
bool stringbuilder_append_char(stringbuilder_t *sb, uint8_t c) {
    return stringbuilder_append_bytes(sb, &c, 1);
}

/* Append a C-string (null-terminated). */
bool stringbuilder_append_cstr(stringbuilder_t *sb, const char *str) {
    if (!sb || !str)
        return false;
    size_t len = strlen(str);
    return stringbuilder_append_bytes(sb, (const uint8_t*)str, len);
}

/* Append a uint8_t* as string (null-terminated). */
bool stringbuilder_append_u8str(stringbuilder_t *sb, const uint8_t *str) {
    if (!sb || !str)
        return false;
    size_t len = strlen((const char*)str);
    return stringbuilder_append_bytes(sb, str, len);
}

/* Append formatted text using printf-style format (va_list variant). */
bool stringbuilder_append_vformat(stringbuilder_t *sb, const char *fmt, va_list args) {
    if (!sb || !fmt)
        return false;

    if (!sb->data && !stringbuilder_reserve(sb, 64))
        return false;

    /* Copy args for size calculation */
    va_list args_copy;
    va_copy(args_copy, args);
    int needed = vsnprintf(NULL, 0, fmt, args_copy);
    va_end(args_copy);

    if (needed < 0)
        return false;

    if (!stringbuilder_ensure_extra(sb, (size_t)needed))
        return false;

    int written = vsnprintf((char*)sb->data + sb->length,
                            sb->capacity - sb->length,
                            fmt,
                            args);
    if (written < 0)
        return false;

    sb->length += (size_t)written;
    sb->data[sb->length] = '\0';
    return true;
}

/* Append formatted text using printf-style format. */
bool stringbuilder_append_format(stringbuilder_t *sb, const char *fmt, ...) {
    if (!sb || !fmt)
        return false;

    va_list args;
    va_start(args, fmt);
    bool ok = stringbuilder_append_vformat(sb, fmt, args);
    va_end(args);
    return ok;
}

/* ============================================================
 * Examples of higher-level helpers (optional)
 * ============================================================ */

/* Append integer types. */
bool stringbuilder_append_int32(stringbuilder_t *sb, int32_t value) {
    return stringbuilder_append_format(sb, "%d", value);
}

bool stringbuilder_append_uint32(stringbuilder_t *sb, uint32_t value) {
    return stringbuilder_append_format(sb, "%u", value);
}

bool stringbuilder_append_int64(stringbuilder_t *sb, int64_t value) {
    return stringbuilder_append_format(sb, "%lld", (long long)value);
}

bool stringbuilder_append_uint64(stringbuilder_t *sb, uint64_t value) {
    return stringbuilder_append_format(sb, "%llu", (unsigned long long)value);
}

/* Append double. */
bool stringbuilder_append_double(stringbuilder_t *sb, double value) {
    return stringbuilder_append_format(sb, "%f", value);
}

/* Append bool as "true"/"false". */
bool stringbuilder_append_bool(stringbuilder_t *sb, bool value) {
    return stringbuilder_append_cstr(sb, value ? "true" : "false");
}

/* Append with quotes around string: `"value"` */
bool stringbuilder_append_quoted(stringbuilder_t *sb, const char *str) {
    if (!sb || !str)
        return false;
    if (!stringbuilder_append_char(sb, '"'))
        return false;
    if (!stringbuilder_append_cstr(sb, str))
        return false;
    if (!stringbuilder_append_char(sb, '"'))
        return false;
    return true;
}

/* Example: append JSON-escaped string content (without surrounding quotes). */
bool stringbuilder_append_json_escaped(stringbuilder_t *sb, const uint8_t *input) {
    if (!sb || !input)
        return false;

    while (*input) {
        uint8_t c = *input++;
        switch (c) {
        case '\"': if (!stringbuilder_append_cstr(sb, "\\\"")) return false; break;
        case '\\': if (!stringbuilder_append_cstr(sb, "\\\\")) return false; break;
        case '\b': if (!stringbuilder_append_cstr(sb, "\\b"))  return false; break;
        case '\f': if (!stringbuilder_append_cstr(sb, "\\f"))  return false; break;
        case '\n': if (!stringbuilder_append_cstr(sb, "\\n"))  return false; break;
        case '\r': if (!stringbuilder_append_cstr(sb, "\\r"))  return false; break;
        case '\t': if (!stringbuilder_append_cstr(sb, "\\t"))  return false; break;
        default:
            if (c < 0x20) {
                /* control char -> \u00XX form */
                if (!stringbuilder_append_format(sb, "\\u%04X", (unsigned int)c))
                    return false;
            } else {
                if (!stringbuilder_append_char(sb, c))
                    return false;
            }
            break;
        }
    }
    return true;
}

/* Convenience: get C-string (same as stringbuilder_data) */
const char* stringbuilder_cstr(const stringbuilder_t *sb) {
    return sb && sb->data ? (const char*)sb->data : "";
}

/* ============================================================
 * End of string_builder.c
 * ============================================================ */
