#include "stringview.h"

/* ============================================================
 * Initialization
 * ============================================================ */

/* Initialize string_t with external buffer */
bool stringview_init(stringview_t *s, uint8_t *buffer, size_t capacity) {
    if (s == NULL || buffer == NULL || capacity == 0)
        return false;

    s->data     = buffer;
    s->length   = 0;
    s->capacity = capacity;

    if (capacity > 0){
    	s->data[0] = '\0';
    }

    return true;
}

/* Initialize from C-string (NULL-terminated ASCII) */
bool stringview_init_from_cstr(stringview_t *s,
                           uint8_t *buffer,
                           size_t   capacity,
                           const char *cstr)
{
    if (!stringview_init(s, buffer, capacity))
        return false;

    if (cstr == NULL)
        return true;

    size_t src_len = strlen(cstr);
    if (src_len >= capacity)
        src_len = capacity - 1; /* leave space for '\0' */

    memcpy(s->data, cstr, src_len);
    s->data[src_len] = '\0';
    s->length = src_len;

    return true;
}

/* Clone from another string into external buffer */
bool stringview_clone(const stringview_t *src,
		stringview_t *dst,
                  uint8_t *buffer,
                  size_t capacity)
{
    if (src == NULL || dst == NULL || buffer == NULL || capacity == 0)
        return false;

    size_t copy_len = src->length;
    if (copy_len >= capacity)
        copy_len = capacity - 1;

    memcpy(buffer, src->data, copy_len);
    buffer[copy_len] = '\0';

    dst->data     = buffer;
    dst->length   = copy_len;
    dst->capacity = capacity;

    return true;
}

/* Clear content but keep capacity */
void stringview_clear(stringview_t *s)
{
    if (s == NULL || s->data == NULL)
        return;

    memset(s->data, 0, s->capacity);
    s->length = 0;
}

/* Free internal state (but not buffer!) */
void stringview_free(stringview_t *s){
    if (s == NULL)
        return;

    s->data     = NULL;
    s->length   = 0;
    s->capacity = 0;
}

#include <stdlib.h>
#include <string.h>
#include "stringview.h"

/*
 * Create a new stringview_t that allocates its own buffer
 * and copies the given data into it.
 *
 * Returns true on success.
 */
bool stringview_new_copy(stringview_t *out,  const uint8_t *src_data, size_t src_len){
    if (out == NULL) {
        return false;
    }

    /* Allocate buffer: +1 for null terminator */
    uint8_t *buf = malloc(src_len + 1);
    if (!buf) {
        out->data = NULL;
        out->length = 0;
        out->capacity = 0;
        return false;
    }

    if (src_data && src_len > 0) {
        memcpy(buf, src_data, src_len);
    }

    buf[src_len] = '\0';

    out->data     = buf;
    out->length   = src_len;
    out->capacity = src_len + 1;  /* exact capacity */

    return true;
}
void stringview_delete(stringview_t *s) {
    if (!s || !s->data) return;
    free(s->data);
    s->data = NULL;
    s->length = 0;
    s->capacity = 0;
}

bool stringview_substring(const stringview_t *src,
                      size_t from,
                      size_t length,
                      stringview_t *dst)
{
    if (!src || !dst || src->data == NULL || dst->data == NULL)
        return false;

    if (from >= src->length) {
        /* empty result */
        dst->length = 0;
        dst->data[0] = '\0';
        return true;
    }

    /* Clamp range */
    if (from + length > src->length)
        length = src->length - from;

    if (length >= dst->capacity)
        length = dst->capacity - 1;  /* leave room for '\0' */

    memcpy(dst->data, src->data + from, length);
    dst->data[length] = '\0';
    dst->length = length;

    return true;
}

bool stringview_copy(const stringview_t *src, stringview_t *dst){
    if (!src || !dst || src->data == NULL || dst->data == NULL)
        return false;

    size_t len = src->length;

    if (len >= dst->capacity)
        len = dst->capacity - 1;

    memcpy(dst->data, src->data, len);
    dst->data[len] = '\0';
    dst->length = len;

    return true;
}
bool stringview_delete_range(stringview_t *s, size_t from, size_t length){
    if (!s || !s->data || s->length == 0)
        return false;

    if (from >= s->length)
        return true; /* nothing to delete */

    /* clamp length */
    if (from + length > s->length)
        length = s->length - from;

    size_t tail = s->length - (from + length);

    memmove(s->data + from,
            s->data + from + length,
            tail);

    s->length -= length;
    s->data[s->length] = '\0'; /* terminate */

    return true;
}
bool stringview_delete_at(stringview_t *s, size_t index){
    return stringview_delete_range(s, index, 1);
}
bool stringview_insert(stringview_t *s,
                   size_t index,
                   const uint8_t *src,
                   size_t src_len)
{
    if (!s || !s->data || !src || src_len == 0)
        return false;

    if (index > s->length)
        index = s->length; /* append */

    /* clamp src_len based on capacity */
    size_t free_cap = s->capacity - 1 - s->length;
    if (free_cap == 0)
        return false;

    if (src_len > free_cap)
        src_len = free_cap;

    size_t tail = s->length - index;

    /* shift right */
    memmove(s->data + index + src_len,
            s->data + index,
            tail);

    memcpy(s->data + index, src, src_len);

    s->length += src_len;
    s->data[s->length] = '\0';

    return true;
}
bool stringview_insert_char(stringview_t *s, size_t index, uint8_t c){
    return stringview_insert(s, index, &c, 1);
}
bool stringview_replace_range(stringview_t *s, size_t from, size_t length, const uint8_t *src, size_t src_len) {
    if (!s || !src)
        return false;

    if (!stringview_delete_range(s, from, length))
        return false;

    return stringview_insert(s, from, src, src_len);
}
bool stringview_trim_left(stringview_t *s, uint8_t ch)
{
    if (!s || !s->data || s->length == 0)
        return false;

    size_t idx = 0;
    while (idx < s->length && s->data[idx] == ch) {
        idx++;
    }

    if (idx == 0)
        return true; /* nothing to trim */

    size_t new_len = s->length - idx;

    memmove(s->data, s->data + idx, new_len);
    s->data[new_len] = '\0';
    s->length = new_len;

    return true;
}
bool stringview_trim_right(stringview_t *s, uint8_t ch){
    if (!s || !s->data || s->length == 0)
        return false;

    size_t idx = s->length;
    while (idx > 0 && s->data[idx - 1] == ch) {
        idx--;
    }

    if (idx == s->length)
        return true; /* nothing */

    s->data[idx] = '\0';
    s->length = idx;

    return true;
}
bool stringview_trim(stringview_t *s, uint8_t ch){
    if (!s || !s->data)
        return false;

    stringview_trim_left(s, ch);
    stringview_trim_right(s, ch);
    return true;
}

bool stringview_left(const stringview_t *src, size_t count, stringview_t *dst)
{
    if (!src || !dst || !src->data || !dst->data)
        return false;

    if (count > src->length)
        count = src->length;

    if (count >= dst->capacity)
        count = dst->capacity - 1;

    memcpy(dst->data, src->data, count);
    dst->data[count] = '\0';
    dst->length = count;

    return true;
}
bool stringview_right(const stringview_t *src, size_t count, stringview_t *dst)
{
    if (!src || !dst || !src->data || !dst->data)
        return false;

    if (count > src->length)
        count = src->length;

    if (count >= dst->capacity)
        count = dst->capacity - 1;

    size_t start = src->length - count;

    memcpy(dst->data, src->data + start, count);
    dst->data[count] = '\0';
    dst->length = count;

    return true;
}
bool stringview_pad_left(stringview_t *s, size_t target_len, uint8_t pad_char)
{
    if (!s || !s->data)
        return false;

    if (target_len <= s->length)
        return true; /* already long enough */

    size_t needed = target_len - s->length;
    if (target_len >= s->capacity)
        return false; /* no capacity */

    /* move data right */
    memmove(s->data + needed, s->data, s->length);

    /* fill padding */
    memset(s->data, pad_char, needed);

    s->length = target_len;
    s->data[target_len] = '\0';

    return true;
}
bool stringview_pad_right(stringview_t *s, size_t target_len, uint8_t pad_char) {
    if (!s || !s->data)
        return false;

    if (target_len <= s->length)
        return true;

    if (target_len >= s->capacity)
        return false;

    size_t needed = target_len - s->length;

    memset(s->data + s->length, pad_char, needed);
    s->length = target_len;
    s->data[target_len] = '\0';

    return true;
}

bool stringview_repeat_char(stringview_t *dst, uint8_t ch, size_t count)
{
    if (!dst || !dst->data)
        return false;

    if (count >= dst->capacity)
        count = dst->capacity - 1;

    memset(dst->data, ch, count);
    dst->data[count] = '\0';
    dst->length = count;

    return true;
}
bool stringview_remove_spaces(stringview_t *s)
{
    if (!s || !s->data)
        return false;

    size_t w = 0;
    for (size_t r = 0; r < s->length; r++) {
        if (s->data[r] != ' ')
            s->data[w++] = s->data[r];
    }

    s->data[w] = '\0';
    s->length = w;

    return true;
}
bool stringview_remove_non_printable(stringview_t *s)
{
    if (!s || !s->data)
        return false;

    size_t w = 0;
    for (size_t r = 0; r < s->length; r++) {
        uint8_t c = s->data[r];
        if (c >= 32 && c <= 126) {
            s->data[w++] = c;
        }
    }
    s->data[w] = '\0';
    s->length = w;

    return true;
}
int64_t stringview_index_of_char_from(const stringview_t *s, uint8_t ch, size_t from_index){
    if (!s || !s->data)
        return -1;

    if (from_index >= s->length)
        return -1;

    int64_t idx = uint8array_index_of_range(
        s->data,
        s->length,
        from_index,
        s->length - from_index,
        ch
    );

    return idx;
}
int64_t stringview_index_of_char(const stringview_t *s, uint8_t ch){
    return stringview_index_of_char_from(s, ch, 0);
}
int64_t stringview_last_index_of_char_from(const stringview_t *s,
                                       uint8_t ch,
                                       size_t from_index)
{
    if (!s || !s->data)
        return -1;

    if (from_index >= s->length)
        return -1;

    int64_t idx = uint8array_last_index_of_range(
        s->data,
        s->length,
        from_index,
        s->length - from_index,
        ch
    );

    return idx;
}
int64_t stringview_last_index_of_char(const stringview_t *s, uint8_t ch)
{
    return stringview_last_index_of_char_from(s, ch, 0);
}
int64_t stringview_index_of_from(const stringview_t *s, const stringview_t *pattern, size_t from_index){
    if (!s || !pattern || !s->data || !pattern->data)
        return -1;

    if (pattern->length == 0)
        return (from_index <= s->length) ? (int64_t)from_index : -1;

    if (from_index >= s->length)
        return -1;

    size_t max_len = s->length - from_index;

    if (pattern->length > max_len)
        return -1;

    int64_t idx = uint8array_find_subarray(
        s->data + from_index,
        max_len,
        pattern->data,
        pattern->length
    );

    if (idx < 0)
        return -1;

    return (int64_t)from_index + idx;
}
int64_t stringview_index_of(const stringview_t *s, const stringview_t *pattern){
    return stringview_index_of_from(s, pattern, 0);
}

int64_t stringview_last_index_of_from(const stringview_t *s,const stringview_t *pattern, size_t from_index){
    if (!s || !pattern || !s->data || !pattern->data)
        return -1;

    if (pattern->length == 0) {
        if (from_index >= s->length)
            return (s->length == 0) ? -1 : (int64_t)(s->length - 1);
        return (int64_t)from_index;
    }

    if (from_index >= s->length)
        return -1;

    size_t max_len = s->length - from_index;
    if (pattern->length > max_len)
        return -1;

    int64_t idx = uint8array_find_last_subarray(
        s->data + from_index,
        max_len,
        pattern->data,
        pattern->length
    );

    if (idx < 0)
        return -1;

    return (int64_t)from_index + idx;
}

int64_t stringview_last_index_of(const stringview_t *s, const stringview_t *pattern) {
    return stringview_last_index_of_from(s, pattern, 0);
}
bool stringview_contains_char(const stringview_t *s, uint8_t ch)
{
    return (stringview_index_of_char(s, ch) >= 0);
}

bool stringview_contains(const stringview_t *s, const stringview_t *pattern)
{
    return (stringview_index_of(s, pattern) >= 0);
}
bool stringview_starts_with(const stringview_t *s, const stringview_t *prefix){
    if (!s || !prefix || !s->data || !prefix->data)
        return false;

    if (prefix->length == 0)
        return true;

    if (prefix->length > s->length)
        return false;

    return (memcmp(s->data, prefix->data, prefix->length) == 0);
}
bool stringview_ends_with(const stringview_t *s, const stringview_t *suffix){
    if (!s || !suffix || !s->data || !suffix->data)
        return false;

    if (suffix->length == 0)
        return true;

    if (suffix->length > s->length)
        return false;

    size_t offset = s->length - suffix->length;
    return (memcmp(s->data + offset, suffix->data, suffix->length) == 0);
}
bool stringview_replace_char(stringview_t *s,
                         uint8_t old_ch,
                         uint8_t new_ch)
{
    if (!s || !s->data || s->length == 0)
        return false;

    for (size_t i = 0; i < s->length; ++i) {
        if (s->data[i] == old_ch) {
            s->data[i] = new_ch;
            return true;
        }
    }
    return false;
}
size_t stringview_replace_char_all(stringview_t *s,uint8_t old_ch,uint8_t new_ch) {
    if (!s || !s->data || s->length == 0)
        return 0;

    size_t count = 0;
    for (size_t i = 0; i < s->length; ++i) {
        if (s->data[i] == old_ch) {
            s->data[i] = new_ch;
            ++count;
        }
    }
    return count;
}
bool stringview_replace_first(stringview_t*s, const stringview_t *pattern, const stringview_t *replacement) {
    if (!s || !pattern || !replacement ||
        !s->data || !pattern->data || !replacement->data)
    {
        return false;
    }

    if (pattern->length == 0)
        return false;

    int64_t idx = stringview_index_of(s, pattern);
    if (idx < 0)
        return false;

    size_t pos         = (size_t)idx;
    size_t pat_len     = pattern->length;
    size_t repl_len    = replacement->length;

    if (pat_len == repl_len) {
        /* فقط overwrite */
        memcpy(s->data + pos, replacement->data, repl_len);
        return true;
    }

    if (repl_len > pat_len) {
        size_t delta = repl_len - pat_len;
        /* ظرفیت کافی؟ */
        if (s->length + delta >= s->capacity)
            return false;

        /* tail را به راست شیفت کن */
        size_t tail_len = s->length - (pos + pat_len);
        memmove(s->data + pos + repl_len,
                s->data + pos + pat_len,
                tail_len);

        /* overwrite بخش pattern با replacement */
        memcpy(s->data + pos, replacement->data, repl_len);

        s->length += delta;
        s->data[s->length] = '\0';
    } else {
        size_t delta    = pat_len - repl_len;
        size_t tail_from = pos + pat_len;
        size_t tail_len  = s->length - tail_from;

        /* اول overwrite قسمت replacement */
        memcpy(s->data + pos, replacement->data, repl_len);

        /* بعد tail را به چپ شیفت کن */
        memmove(s->data + pos + repl_len,
                s->data + tail_from,
                tail_len);

        s->length -= delta;
        s->data[s->length] = '\0';
    }

    return true;
}
size_t stringview_replace_all(stringview_t*s,const stringview_t *pattern, const stringview_t *replacement){
    if (!s || !pattern || !replacement || !s->data || !pattern->data || !replacement->data) {
        return 0;
    }

    if (pattern->length == 0)
        return 0;

    size_t count     = 0;
    size_t search_from = 0;

    while (search_from < s->length) {
        /* جستجو از search_from */
        int64_t idx = stringview_index_of_from(s, pattern, search_from);
        if (idx < 0)
            break;

        size_t pos  = (size_t)idx;
        size_t old_len = s->length;

        if (!stringview_replace_first(s, pattern, replacement)) {
            /* اگر replace شکست خورد (مثلاً به خاطر capacity)، loop را متوقف کن */
            break;
        }

        ++count;

        size_t new_len = s->length;
        /* محل شروع سرچ بعدی = pos + طول replacement (حالا در string جدید) */
        size_t shift = (new_len > old_len)
                            ? (replacement->length)
                            : (replacement->length);
        search_from = pos + shift;
    }

    return count;
}
size_t stringview_split_char(const stringview_t *s, uint8_t delimiter, stringview_t *out_list, size_t out_capacity,bool keep_empty){
    if (!s || !out_list || out_capacity == 0)
        return 0;

    size_t count = 0;
    size_t start = 0;

    for (size_t i = 0; i <= s->length; ++i) {

        bool is_delim = (i < s->length && s->data[i] == delimiter);
        bool at_end   = (i == s->length);

        if (is_delim || at_end) {

            size_t segment_len = i - start;

            if (segment_len > 0 || keep_empty) {
                if (count < out_capacity) {
                    /* allocate and copy */
                    stringview_t seg;
                    if (stringview_new_copy(&seg, s->data + start, segment_len)) {
                        out_list[count++] = seg;
                    }
                }
            }

            start = i + 1;
        }
    }

    return count;
}
size_t stringview_split_str(const stringview_t *s,const stringview_t *delimiter, stringview_t *out_list, size_t out_capacity, bool keep_empty){
    if (!s || !delimiter || delimiter->length == 0)
        return 0;

    size_t count = 0;
    size_t pos   = 0;

    while (pos <= s->length) {
        int64_t idx = stringview_index_of_from(s, delimiter, pos);

        if (idx < 0) {
            /* last segment */
            size_t segment_len = s->length - pos;

            if (segment_len > 0 || keep_empty) {
                if (count < out_capacity) {
                    stringview_t seg;
                    if (stringview_new_copy(&seg, s->data + pos, segment_len)) {
                        out_list[count++] = seg;
                    }
                }
            }
            break;
        }

        /* found delimiter */

        size_t segment_len = (size_t)idx - pos;

        if (segment_len > 0 || keep_empty) {
            if (count < out_capacity) {
                stringview_t seg;
                if (stringview_new_copy(&seg, s->data + pos, segment_len)) {
                    out_list[count++] = seg;
                }
            }
        }

        pos = (size_t)idx + delimiter->length;
    }

    return count;
}
bool stringview_join_char(stringview_t*out, stringview_t const *list,size_t count, uint8_t delimiter) {
    if (!out || !out->data)
    	return false;
    size_t required = 0;
    for (size_t i = 0; i < count; ++i) {
        required += list[i].length;
        if (i + 1 < count)
            required += 1;
    }
    if (required + 1 > out->capacity)
        return false;
    size_t pos = 0;
    for (size_t i = 0; i < count; ++i) {
        memcpy(out->data + pos, list[i].data, list[i].length);
        pos += list[i].length;
        if (i + 1 < count) {
            out->data[pos++] = delimiter;
        }
    }
    out->length = pos;
    out->data[pos] = '\0';

    return true;
}


