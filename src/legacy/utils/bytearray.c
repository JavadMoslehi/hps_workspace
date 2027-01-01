#include "bytearray.h"

static inline void bytearray_set_length(bytearray_t *ba, size_t length) {
	if (ba)ba->size = length;
}
static inline void bytearray_set_capacity(bytearray_t *ba, size_t capacity) {
	if (ba)ba->capacity = capacity;
}
static inline bytearray_t* bytearray_new(size_t initial_capacity) {
	//-----------------------------------------------------------------------------
	initial_capacity = (initial_capacity == 0) ? 16 : initial_capacity;
	//-----------------------------------------------------------------------------
	bytearray_t *ba = NULL;
	if (!(ba = memory_new(bytearray_t, 1)))
		return NULL;
	//-----------------------------------------------------------------------------
	ba->data = NULL;
	if (!(ba->data = memory_new(uint8_t, initial_capacity))) {
		memory_delete(ba);
		return NULL;
	}
	bytearray_set_length(ba, 0);
	bytearray_set_capacity(ba, initial_capacity);
//	ba->size = 0;
//	ba->capacity = initial_capacity;

//-----------------------------------------------------------------------------
	return ba;
}

bytearray_t* bytearray_new_with_capacity(size_t capacity) {
	return bytearray_new(capacity);
}
bytearray_t* bytearray_new_with_data(const uint8_t data[], size_t len) {
	bytearray_t *ba = bytearray_new(len);
	if (ba && data && len > 0) {
		//memmove(ba->data, data, len);
		memory_set(uint8_t, ba->data, data, len);
		ba->size = len;
	}
	return ba;
}
bytearray_t* bytearray_new_with_string(const uint8_t*string) {
	return bytearray_new_with_data(string, string_length(string));
}
/* ===================================================================
 * Capacity management
 * =================================================================== */
static inline bool bytearray_renew(bytearray_t *ba, size_t min_capacity) {
	if (!ba || ba->capacity >= min_capacity)
		return false;
	size_t new_cap = ba->capacity * 2;
	if (new_cap < min_capacity)
		new_cap = min_capacity;
	if (new_cap < 16)
		new_cap = 16;

	uint8_t *new_data = NULL;
	;
	//if (!(new_data = (uint8_t*) realloc(ba->data, new_cap))) return; // Fail silently (or handle error)
	if (!(new_data = memory_resize(uint8_t, ba->data, ba->capacity, new_cap)))
		return false; // Fail silently (or handle error)
	ba->data = new_data;
	ba->capacity = new_cap;
	return true;
}
static inline bool bytearray_need_to_be_renew(bytearray_t *ba, size_t length) {
	return ba ? (ba->size + length > ba->capacity) : false;
}




size_t bytearray_get_data(bytearray_t *ba, uint8_t output_array[],
		size_t output_array_total_capacity) {
	size_t output_array_real_length = 0;
	if (ba && (output_array && output_array_total_capacity > 0)
			&& (ba->size <= output_array_total_capacity)) {
		memory_set(uint8_t, output_array, ba->data, ba->size);
		output_array_real_length = ba->size;
	}
	return output_array_real_length;
}
size_t bytearray_get_length(bytearray_t *ba) {
	return ba ? ba->size : 0;
}
size_t bytearray_get_capacity(bytearray_t *ba) {
	return ba ? ba->capacity : 0;
}
bool bytearray_has_capacity(bytearray_t *ba) {
	return ba ? (ba->capacity > ba->size) : false;

}
bool bytearray_is_empty(bytearray_t *ba) {
	return ba ? (ba->size == 0) : true;
}


void bytearray_delete(bytearray_t *ba) {
	if (!ba)return;
	//bytearray_clear(ba, true);
	memory_delete(ba->data);
	memory_delete(ba);
}



void bytearray_clear(bytearray_t *ba, bool secure) {
	if(!ba) {
		return;
	}
	ba->size = 0;
	if(secure) {
		////Optional: zero memory for security
		memset(ba->data, 0, ba->capacity);
	}
}

/* ===================================================================
 * Appending data
 * =================================================================== */

bool bytearray_append_uint8array(bytearray_t *ba, const uint8_t *data,
		size_t len) {
	if (!ba || !data || len == 0)
		return false;

	if (bytearray_need_to_be_renew(ba, len)) {
		if(!bytearray_renew(ba, ba->size + len)) {
			return false;
		}
		if (bytearray_need_to_be_renew(ba, len)){
			return false; // Out of memory
		}
	}
	memmove(ba->data + ba->size, data, len);
	ba->size += len;
	return true;
}
bool bytearray_append_string(bytearray_t *ba, const uint8_t *string) {
	return bytearray_append_uint8array(ba, string, (size_t) string_length(string));
}
bool bytearray_append_string_n(bytearray_t *ba, const uint8_t *s, size_t n) {
	return s ? bytearray_append_uint8array(ba, s, n) : false;
}
bool bytearray_append_byte(bytearray_t *ba, uint8_t byte) {
	return bytearray_append_uint8array(ba, &byte, 1);
}

bool bytearray_append_le16(bytearray_t *ba, uint16_t v) {
	uint8_t buf[2] = { (uint8_t) v, (uint8_t) (v >> 8) };
	return bytearray_append_uint8array(ba, buf, 2);
}

bool bytearray_append_be16(bytearray_t *ba, uint16_t v) {
	uint8_t buf[2] = { (uint8_t) (v >> (8 * 1)), (uint8_t) v };
	return bytearray_append_uint8array(ba, buf, 2);
}

bool bytearray_append_le32(bytearray_t *ba, uint32_t v) {
	uint8_t buf[4] = { v, v >> 8, v >> 16, v >> 24 };
	return bytearray_append_uint8array(ba, buf, 4);
}

bool bytearray_append_be32(bytearray_t *ba, uint32_t v) {
	uint8_t buf[4] = { v >> 24, v >> 16, v >> 8, v };
	return bytearray_append_uint8array(ba, buf, 4);
}

bool bytearray_append_le64(bytearray_t *ba, uint64_t v) {
	uint8_t buf[8] = { (uint8_t) v, (uint8_t) (v >> 8), (uint8_t) (v >> 16),
			(uint8_t) (v >> 24), (uint8_t) (v >> 32), (uint8_t) (v >> 40),
			(uint8_t) (v >> 48), (uint8_t) (v >> 56) };
	return bytearray_append_uint8array(ba, buf, 8);
}

bool bytearray_append_be64(bytearray_t *ba, uint64_t v) {
	uint8_t buf[8] = { (uint8_t) (v >> 56), (uint8_t) (v >> 48), (uint8_t) (v
			>> 40), (uint8_t) (v >> 32), (uint8_t) (v >> 24),
			(uint8_t) (v >> 16), (uint8_t) (v >> 8), (uint8_t) v };
	return bytearray_append_uint8array(ba, buf, 8);
}

/* float & double — با memcpy (سریع‌ترین و امن‌ترین روش) */
bool bytearray_append_float_le(bytearray_t *ba, float f) {
	uint32_t v;
	memcpy(&v, &f, 4);
	return bytearray_append_le32(ba, v);
}

bool bytearray_append_float_be(bytearray_t *ba, float f) {
	uint32_t v;
	memcpy(&v, &f, 4);
	return bytearray_append_be32(ba, v);
}

bool bytearray_append_double_le(bytearray_t *ba, double d) {
	uint64_t v;
	memcpy(&v, &d, 8);
	return bytearray_append_le64(ba, v);
}

bool bytearray_append_double_be(bytearray_t *ba, double d) {
	uint64_t v;
	memcpy(&v, &d, 8);
	return bytearray_append_be64(ba, v);
}

/* ===================================================================
 * Accessors
 * =================================================================== */

/* ===================================================================
 * Utilities
 * =================================================================== */

void bytearray_print_hex(FILE *f, const uint8_t *title, bytearray_t *ba) {
	if (!f || !ba || ba->size == 0)
		return;
	if (title)
		fprintf(f, "%s", title);
	fprintf(f, " [%zu bytes] ", ba->size);
	for (size_t i = 0; i < ba->size; ++i) {
		fprintf(f, "%02X ", ba->data[i]);
		if ((i + 1) % 16 == 0)
			fprintf(f, "\n    ");
	}
	fprintf(f, "\n");
}





























/* ===================================================================
 * خواندن امن با چک مرز (مهم‌ترین بخش!)
 * همه توابع:
 *   - اگر داده کافی نباشه → false برمی‌گردونن
 *   - اگر موفق باشن → مقدار خونده‌شده رو برمی‌گردونن و pos رو جلو می‌برن
 * =================================================================== */

bool bytearray_read_le16(bytearray_t* ba, size_t* pos, uint16_t* out)
{
    if (!ba || !pos || !out) return false;
    if (*pos + 2 > ba->size) return false;

    const uint8_t* p = ba->data + *pos;
    *out = (uint16_t)p[0] | ((uint16_t)p[1] << 8);
    *pos += 2;
    return true;
}

bool bytearray_read_be16(bytearray_t* ba, size_t* pos, uint16_t* out)
{
    if (!ba || !pos || !out) return false;
    if (*pos + 2 > ba->size) return false;

    const uint8_t* p = ba->data + *pos;
    *out = ((uint16_t)p[0] << 8) | (uint16_t)p[1];
    *pos += 2;
    return true;
}

bool bytearray_read_le32(bytearray_t* ba, size_t* pos, uint32_t* out)
{
    if (!ba || !pos || !out) return false;
    if (*pos + 4 > ba->size) return false;

    const uint8_t* p = ba->data + *pos;
    *out = (uint32_t)p[0]       |
           (uint32_t)p[1] << 8  |
           (uint32_t)p[2] << 16 |
           (uint32_t)p[3] << 24;
    *pos += 4;
    return true;
}

bool bytearray_read_be32(bytearray_t* ba, size_t* pos, uint32_t* out)
{
    if (!ba || !pos || !out) return false;
    if (*pos + 4 > ba->size) return false;

    const uint8_t* p = ba->data + *pos;
    *out = (uint32_t)p[0] << 24 |
           (uint32_t)p[1] << 16 |
           (uint32_t)p[2] << 8  |
           (uint32_t)p[3];
    *pos += 4;
    return true;
}

 bool bytearray_read_le64(bytearray_t* ba, size_t* pos, uint64_t* out)
{
    if (!ba || !pos || !out) return false;
    if (*pos + 8 > ba->size) return false;

    const uint8_t* p = ba->data + *pos;
    *out = (uint64_t)p[0]       |
           (uint64_t)p[1] << 8  |
           (uint64_t)p[2] << 16 |
           (uint64_t)p[3] << 24 |
           (uint64_t)p[4] << 32 |
           (uint64_t)p[5] << 40 |
           (uint64_t)p[6] << 48 |
           (uint64_t)p[7] << 56;
    *pos += 8;
    return true;
}

 bool bytearray_read_be64(bytearray_t* ba, size_t* pos, uint64_t* out)
{
    if (!ba || !pos || !out) return false;
    if (*pos + 8 > ba->size) return false;

    const uint8_t* p = ba->data + *pos;
    *out = (uint64_t)p[0] << 56 |
           (uint64_t)p[1] << 48 |
           (uint64_t)p[2] << 40 |
           (uint64_t)p[3] << 32 |
           (uint64_t)p[4] << 24 |
           (uint64_t)p[5] << 16 |
           (uint64_t)p[6] << 8  |
           (uint64_t)p[7];
    *pos += 8;
    return true;
}

/* float & double */
 bool bytearray_read_float_le(bytearray_t* ba, size_t* pos, float* out)
{
    uint32_t v;
    if (!bytearray_read_le32(ba, pos, &v)) return false;
    memcpy(out, &v, 4);
    return true;
}

 bool bytearray_read_float_be(bytearray_t* ba, size_t* pos, float* out)
{
    uint32_t v;
    if (!bytearray_read_be32(ba, pos, &v)) return false;
    memcpy(out, &v, 4);
    return true;
}

 bool bytearray_read_double_le(bytearray_t* ba, size_t* pos, double* out)
{
    uint64_t v;
    if (!bytearray_read_le64(ba, pos, &v)) return false;
    memcpy(out, &v, 8);
    return true;
}

bool bytearray_read_double_be(bytearray_t* ba, size_t* pos, double* out)
{
    uint64_t v;
    if (!bytearray_read_be64(ba, pos, &v)) return false;
    memcpy(out, &v, 8);
    return true;
}

/* ===================================================================
 * متدهای کمکی خیلی مهم (در همه پروتکل‌ها استفاده میشه)
 * =================================================================== */

// خواندن n بایت خام
 bool bytearray_read_bytes(bytearray_t* ba, size_t* pos, uint8_t* out, size_t len)
{
    if (!ba || !pos || !out) return false;
    if (*pos + len > ba->size) return false;
    memcpy(out, ba->data + *pos, len);
    *pos += len;
    return true;
}

// خواندن رشته با طول مشخص (مثل Pascal string)
 bool bytearray_read_string(bytearray_t* ba, size_t* pos, char* out, size_t max_len)
{
    if (!ba || !pos || !out || max_len == 0) return false;
    size_t avail = ba->size - *pos;
    size_t len = avail < max_len ? avail : max_len - 1;
    memcpy(out, ba->data + *pos, len);
    out[len] = '\0';
    *pos += len;
    return true;
}

// خواندن تا پایان بافر یا تا null terminator
const uint8_t* bytearray_read_cstr(bytearray_t* ba, size_t* pos)
{
    if (!ba || !pos || *pos >= ba->size) return NULL;
    const char* start = (const char*)(ba->data + *pos);
    const char* null_pos = memchr(start, '\0', ba->size - *pos);
    if (!null_pos) return NULL;
    size_t len = null_pos - start;
    *pos += len + 1;
    return (const uint8_t *)(start);
}

// پرش و چک
bool bytearray_skip(bytearray_t* ba, size_t* pos, size_t n)
{
    if (!ba || !pos) return false;
    if (*pos + n > ba->size) return false;
    *pos += n;
    return true;
}

//bool bytearray_remaining(bytearray_t* ba, size_t pos)
//{
//    return ba ? (ba->size - pos) : 0;
//}

bool bytearray_eof(bytearray_t* ba, size_t pos)
{
    return !ba || pos >= ba->size;
}

