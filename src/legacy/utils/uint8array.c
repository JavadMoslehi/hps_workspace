#include "uint8array.h"
//==============================================================================new=====================================================================================================



// ماکروهای فرمت printf بدون نیاز به <inttypes.h>
#define PRIu8   "hhu"
#define PRIu16  "hu"
#define PRIu32  "u"
#define PRIu64  "llu"

#define PRIx8   "02hhX"
#define PRIx16  "04hX"
#define PRIx32  "08X"
#define PRIx64  "016llX"


// تابع عمومی چاپ هگز — کاملاً مستقل
void print_hex_array(FILE *file, const char *title, const void *data, size_t count, size_t element_size)
{
    if (title) fprintf(stdout, "%s[%zu] = {", title, count);
    else       fprintf(stdout, "Array[%zu] = {", count);

    const unsigned char *p = (const unsigned char *)data;

    for (size_t i = 0; i < count; ++i) {
        if (element_size == 1)
            fprintf(file, "0x%02X", *(uint8_t*)p);
        else if (element_size == 2)
            fprintf(file, "0x%04X", *(uint16_t*)p);
        else if (element_size == 4)
            fprintf(file, "0x%08X", *(uint32_t*)p);
        else if (element_size == 8)
            fprintf(file, "0x%016llX", *(uint64_t*)p);
        else
            fprintf(file, "0x??");

        p += element_size;
        if (i < count - 1) fprintf(file, ", ");
    }
    fprintf(file, "};\n");
}

// تابع عمومی چاپ دسیمال (شامل bool و float)
void print_dec_array(FILE *file, const char *title, const void *data, size_t count, size_t element_size){
    if (title) {
    	fprintf(stdout, "%s[%zu] = {", title, count);
    } else {
    	fprintf(stdout, "Array[%zu] = {", count);
    }

    const unsigned char *p = (const unsigned char *)data;

    for (size_t i = 0; i < count; ++i) {
        if (element_size == 1 && sizeof(bool) == 1) {
            // فرض: bool به صورت 0/1 ذخیره شده
            fprintf(file, "%s", (*(bool*)p) ? "true" : "false");
        }
        else if (element_size == 1)
            fprintf(file, "%u", *(uint8_t*)p);
        else if (element_size == 2)
            fprintf(file, "%u", *(uint16_t*)p);
        else if (element_size == 4 && sizeof(float) == 4) {
            fprintf(file, "%.9g", *(float*)p);
        } else if (element_size == 4) {
        	fprintf(file, "%u", *(uint32_t*)p);
        } else if (element_size == 8 && sizeof(double) == 8) {
        	fprintf(file, "%.17g", *(double*)p);
        } else if (element_size == 8) {
        	fprintf(file, "%llu", *(uint64_t*)p);
        } else {
        	fprintf(file, "???");
        }

        p += element_size;
        if (i < count - 1){
        	fprintf(file, ", ");
        }
    }
    fprintf(file, "};\n");
}

















/* ===================================================================
 * Capacity helper
 * =================================================================== */

bool uint8array_has_capacity(size_t total_capacity,
                             size_t used_length,
                             size_t needed)
{
    /* اگر قبلاً خودش مشکل دارد */
    if (used_length > total_capacity)
        return false;
    /* آیا جایی برای needed وجود دارد؟ */
    return needed <= (total_capacity - used_length);
}

/* ===================================================================
 * Fill & validation
 * =================================================================== */

size_t uint8array_fill(uint8_t *buffer,
                       size_t buffer_capacity,
                       uint8_t byte,
                       size_t count)
{
    if (buffer == NULL || buffer_capacity == 0 || count == 0) {
        return 0;
    }

    if (count > buffer_capacity)
        count = buffer_capacity;

    memset(buffer, byte, count);
    return count;
}

bool uint8array_is_hex(const uint8_t *buffer,
                       size_t length)
{
    if (buffer == NULL || length == 0)
        return false;

    for (size_t i = 0; i < length; ++i) {
        if (!byte_is_hex_char(buffer[i]))
            return false;
    }
    return true;
}

/* ===================================================================
 * Hex conversion
 * =================================================================== */

size_t uint8array_convert_binaryhexarray_to_asciihexarray(
    uint8_t       *output_asciihexarray,
    size_t         output_asciihexarray_total_capacity,
    const uint8_t *input_binaryhexarray,
    size_t         input_binaryhexarray_length)
{
    if (output_asciihexarray == NULL ||
        output_asciihexarray_total_capacity == 0 ||
        input_binaryhexarray == NULL ||
        input_binaryhexarray_length == 0)
    {
        return 0;
    }

    memset(output_asciihexarray, 0, output_asciihexarray_total_capacity);

    size_t out_index = 0;
    size_t produced  = 0;

    for (size_t i = 0; i < input_binaryhexarray_length; ++i) {
        if (out_index + 2 > output_asciihexarray_total_capacity) {
            break; // دیگر جا نیست
        }

        uint8_t left  = byte_get_left_nibble(input_binaryhexarray[i]);
        uint8_t right = byte_get_right_nibble(input_binaryhexarray[i]);

        if (!byte_is_nibble(left) || !byte_is_nibble(right)) {
            break;
        }

        uint8_t lc = byte_nibble_to_hex_char(left, true);
        uint8_t rc = byte_nibble_to_hex_char(right, true);

        if (lc == '\0' || rc == '\0')
            break;

        output_asciihexarray[out_index++] = lc;
        output_asciihexarray[out_index++] = rc;
        produced += 2;
    }

    return produced;
}

size_t uint8array_to_hexstring(
    uint8_t       *output_hexstring,
    size_t         output_hexstring_total_capacity,
    const uint8_t *inputarray,
    size_t         inputarray_length)
{
    if (output_hexstring == NULL || output_hexstring_total_capacity == 0) {
        return 0;
    }

    /* یک بایت برای '\0' کنار می‌گذاریم */
    const size_t usable_capacity = output_hexstring_total_capacity - 1;

    size_t realLen = uint8array_convert_binaryhexarray_to_asciihexarray(
        output_hexstring,
        usable_capacity,
        inputarray,
        inputarray_length);

    output_hexstring[realLen] = '\0';
    return realLen;
}

size_t uint8array_from_asciihexarray_with_lastnibble_padding(
    uint8_t       *output_uint8array,
    size_t         output_uint8array_total_capacity,
    const uint8_t *input,
    size_t         input_length,
    uint8_t        padRightNibble)
{
    if (output_uint8array == NULL ||
        output_uint8array_total_capacity == 0 ||
        input == NULL ||
        input_length == 0)
    {
        return 0;
    }

    memset(output_uint8array, 0, output_uint8array_total_capacity);

    size_t produced = 0;
    size_t pairs    = input_length / 2;

    /* زوج‌ها */
    for (size_t i = 0; i < pairs; ++i) {
        if (produced >= output_uint8array_total_capacity)
            break;

        uint8_t c1 = input[i * 2 + 0];
        uint8_t c2 = input[i * 2 + 1];

        if (!byte_is_hex_char(c1) || !byte_is_hex_char(c2))
            break;

        uint8_t left  = char_hex_to_nibble(c1);
        uint8_t right = char_hex_to_nibble(c2);

        output_uint8array[produced++] = (uint8_t)((left << 4) | (right & 0x0F));
    }

    /* اگر طول فرد است، nibble آخر + padRightNibble */
    if ((input_length & 1u) != 0 &&
        produced < output_uint8array_total_capacity)
    {
        uint8_t c = input[input_length - 1];
        if (byte_is_hex_char(c)) {
            uint8_t left = char_hex_to_nibble(c);
            output_uint8array[produced++] =
                (uint8_t)((left << 4) | (padRightNibble & 0x0F));
        }
    }

    return produced;
}

/* ===================================================================
 * Copy / Move
 * =================================================================== */

size_t uint8array_copy_range(
    uint8_t       *outputarray,
    size_t         outputarray_total_capacity,
    const uint8_t *inputarray,
    size_t         inputarray_length,
    size_t         from_index,
    size_t         length)
{
    if (outputarray == NULL ||
        outputarray_total_capacity == 0 ||
        inputarray == NULL ||
        inputarray_length == 0)
    {
        return 0;
    }

    if (from_index >= inputarray_length)
        return 0;

    /* clamp length به محدودهٔ ورودی */
    size_t max_len = inputarray_length - from_index;
    if (length > max_len)
        length = max_len;

    /* clamp به ظرفیت خروجی */
    if (length > outputarray_total_capacity)
        length = outputarray_total_capacity;

    if (length == 0)
        return 0;

    memcpy(outputarray, inputarray + from_index, length);
    return length;
}

size_t uint8array_move_range(
    uint8_t       *outputarray,
    size_t         outputarray_total_capacity,
    const uint8_t *src,
    size_t         src_len,
    size_t         from,
    size_t         length)
{
    if (outputarray == NULL ||
        outputarray_total_capacity == 0 ||
        src == NULL ||
        src_len == 0)
    {
        return 0;
    }

    if (from >= src_len)
        return 0;

    size_t max_len = src_len - from;
    if (length > max_len)
        length = max_len;

    if (length > outputarray_total_capacity)
        length = outputarray_total_capacity;

    if (length == 0)
        return 0;

    uint8_t       *d = outputarray;
    const uint8_t *s = src + from;

    /*
     * اگر src و dst روی هم بیفتند، memmove رفتار درست دارد.
     * ولی این تابع دقیقاً خروجی را از ابتدای outputarray می‌نویسد.
     */
    memmove(d, s, length);

    return length;
}

size_t uint8array_copy(
    uint8_t       *outputarray,
    size_t         outputarray_total_capacity,
    const uint8_t *inputarray,
    size_t         inputarray_length)
{
    return uint8array_copy_range(
        outputarray,
        outputarray_total_capacity,
        inputarray,
        inputarray_length,
        0,
        inputarray_length);
}

/* ===================================================================
 * Reverse
 * =================================================================== */

size_t uint8array_reverse_range(
    uint8_t       *outputarray,
    size_t         outputarray_total_capacity,
    const uint8_t *inputarray,
    size_t         inputarray_length,
    size_t         from_index,
    size_t         length)
{
    if (outputarray == NULL ||
        outputarray_total_capacity == 0 ||
        inputarray == NULL ||
        inputarray_length == 0)
    {
        return 0;
    }

    /* ابتدا کل آرایه را کپی کن */
    size_t copied = uint8array_copy(
        outputarray,
        outputarray_total_capacity,
        inputarray,
        inputarray_length);

    if (copied == 0)
        return 0;

    if (from_index >= copied || length == 0)
        return copied;

    /* end را در محدودهٔ copied نگه می‌داریم */
    size_t end = from_index + length;
    if (end > copied)
        end = copied;

    if (end <= from_index + 1)
        return copied;

    size_t i = from_index;
    size_t j = end - 1;
    while (i < j) {
        uint8_t tmp      = outputarray[i];
        outputarray[i]   = outputarray[j];
        outputarray[j]   = tmp;
        ++i;
        --j;
    }

    return copied;
}

size_t uint8array_reverse(
    uint8_t       *outputarray,
    size_t         outputarray_total_capacity,
    const uint8_t *inputarray,
    size_t         inputarray_length)
{
    return uint8array_reverse_range(
        outputarray,
        outputarray_total_capacity,
        inputarray,
        inputarray_length,
        0,
        inputarray_length);
}

/* ===================================================================
 * Search
 * =================================================================== */

int64_t uint8array_index_of_range(
    const uint8_t *inputarray,
    size_t         inputarray_length,
    size_t         from_index,
    size_t         length,
    uint8_t        value)
{
    if (inputarray == NULL || inputarray_length == 0)
        return -1;

    if (from_index >= inputarray_length || length == 0)
        return -1;

    /* طول بازه را محدود می‌کنیم */
    if (length > inputarray_length - from_index)
        length = inputarray_length - from_index;

    size_t end = from_index + length;

    for (size_t i = from_index; i < end; ++i) {
        if (inputarray[i] == value)
            return (int64_t)i;
    }

    return -1;
}

int64_t uint8array_last_index_of_range(
    const uint8_t *inputarray,
    size_t         inputarray_length,
    size_t         from_index,
    size_t         length,
    uint8_t        value)
{
    if (inputarray == NULL || inputarray_length == 0)
        return -1;

    if (from_index >= inputarray_length || length == 0)
        return -1;

    if (length > inputarray_length - from_index)
        length = inputarray_length - from_index;

    size_t start = from_index;
    size_t end   = from_index + length;

    /* i از end-1 تا start */
    for (size_t i = end; i-- > start; ) {
        if (inputarray[i] == value)
            return (int64_t)i;
    }

    return -1;
}

/* ===================================================================
 * Make space & Insert
 * =================================================================== */

size_t uint8array_make_space_range(
    uint8_t *inputarray,
    size_t   inputarray_total_capacity,
    size_t   inputarray_length,
    size_t   from_index,
    size_t   space_length,
    uint8_t  fill_value)
{
    if (inputarray == NULL)
        return inputarray_length;

    /* اگر طول فعلی > ظرفیت، کلاً وضعیت خراب است؛ دست نمی‌زنیم */
    if (inputarray_length > inputarray_total_capacity)
        return inputarray_length;

    /* from_index می‌تواند == length باشد (insert at end) ولی نه بزرگ‌تر */
    if (from_index > inputarray_length)
        return inputarray_length;

    if (space_length == 0)
        return inputarray_length;

    /* آیا ظرفیت کافی هست؟ */
    if (!uint8array_has_capacity(inputarray_total_capacity,
                                 inputarray_length,
                                 space_length))
    {
        return inputarray_length;
    }

    size_t tail_length = inputarray_length - from_index;

    /* شیفت به راست (memmove برای overlap امن است) */
    memmove(inputarray + from_index + space_length,
            inputarray + from_index,
            tail_length);

    /* پر کردن فضای جدید */
    memset(inputarray + from_index, fill_value, space_length);

    return inputarray_length + space_length;
}

size_t uint8array_insert_range(
    uint8_t       *inputarray,
    size_t         inputarray_total_capacity,
    size_t         inputarray_length,
    size_t         insert_index,
    const uint8_t *source,
    size_t         source_length,
    uint8_t        fill_value)
{
    if (inputarray == NULL)
        return inputarray_length;

    if (source == NULL || source_length == 0)
        return inputarray_length;

    if (insert_index > inputarray_length)
        return inputarray_length;

    /* clamp طول منبع به ظرفیت باقی‌مانده */
    size_t free_space =
        (inputarray_total_capacity > inputarray_length)
            ? (inputarray_total_capacity - inputarray_length)
            : 0;

    if (free_space == 0)
        return inputarray_length;

    if (source_length > free_space)
        source_length = free_space;

    /* ایجاد فضا */
    size_t new_length = uint8array_make_space_range(
        inputarray,
        inputarray_total_capacity,
        inputarray_length,
        insert_index,
        source_length,
        fill_value);

    if (new_length == inputarray_length)
        return inputarray_length;

    /* کپی دیتا */
    memcpy(inputarray + insert_index, source, source_length);

    return new_length;
}

size_t uint8array_insert(
    uint8_t       *inputarray,
    size_t         inputarray_total_capacity,
    size_t         inputarray_length,
    size_t         insert_index,
    const uint8_t *source,
    size_t         source_length)
{
    return uint8array_insert_range(
        inputarray,
        inputarray_total_capacity,
        inputarray_length,
        insert_index,
        source,
        source_length,
        0x00);
}

/* ===================================================================
 * Membership
 * =================================================================== */

bool uint8array_is_consist_of(
    const uint8_t *inputarray,
    size_t         inputarray_length,
    const uint8_t *allowed,
    size_t         allowed_len)
{
    if (inputarray == NULL || allowed == NULL)
        return false;

    if (inputarray_length == 0 || allowed_len == 0)
        return false;

    for (size_t i = 0; i < inputarray_length; ++i) {
        if (uint8array_index_of_range(allowed,
                                      allowed_len,
                                      0,
                                      allowed_len,
                                      inputarray[i]) == -1)
        {
            return false;
        }
    }

    return true;
}


/**
 * Delete (remove) a range of bytes from a uint8_t array.
 *
 * Parameters:
 *   array            - pointer to the uint8_t buffer
 *   total_capacity   - total allocated capacity of array
 *   current_length   - number of valid bytes currently used
 *   from_index       - starting index of deletion
 *   delete_length    - number of bytes to delete
 *
 * Returns:
 *   new length of the array after deletion.
 *
 * Behavior:
 *   - If array is NULL or capacity is zero → returns current_length
 *   - If from_index >= current_length → nothing to delete
 *   - delete_length is clamped to available bytes
 *   - Uses memmove() to shift tail bytes left
 *   - Zeroes out the freed bytes at the end
 */
size_t uint8array_delete_from_index_to_length(uint8_t array[], size_t total_capacity, size_t current_length,size_t from_index, size_t delete_length){
    if (array == NULL || total_capacity == 0)
        return current_length;

    if (current_length == 0)
        return 0;

    if (from_index >= current_length)
        return current_length;

    /* Clamp delete_length to valid range */
    size_t max_deletable = current_length - from_index;
    if (delete_length > max_deletable)
        delete_length = max_deletable;

    if (delete_length == 0)
        return current_length;

    size_t new_length = current_length - delete_length;

    /* Shift tail to the left */
    memmove(&array[from_index],
            &array[from_index + delete_length],
            max_deletable - delete_length);

    /* Optional: clear freed bytes for safety */
    memset(&array[new_length], 0x00, delete_length);

    return new_length;
}

/**
 * Delete bytes from [start, end) range.
 *
 * Example:
 *   array = [00 11 22 33 44 55]
 *   delete_range(array, len, 2, 5)
 *   result = [00 11 55]
 */
size_t uint8array_delete_range(uint8_t array[],size_t total_capacity,size_t current_length, size_t start, size_t end){
    if (array == NULL || total_capacity == 0){
    	return current_length;
    }
    if (current_length == 0){
    	return 0;
    }

    if (start >= current_length){
    	return current_length;
    }

    if (end > current_length){
    	end = current_length;
    }

    if (end <= start){
    	return current_length;
    }

    size_t delete_length = end - start;
    size_t new_length    = current_length - delete_length;
    /* Move tail left */
    memmove(&array[start], &array[end], current_length - end);
    /* Clear tail */
    memset(&array[new_length], 0x00, delete_length);
    return new_length;
}

/**
 * Delete a single byte at the specified index.
 */
size_t uint8array_delete_at( uint8_t array[],size_t total_capacity, size_t current_length, size_t index){
    return uint8array_delete_from_index_to_length( array,total_capacity,current_length,index,1);
}

/**
 * Delete the first occurrence of a specific byte.
 */
size_t uint8array_delete_value( uint8_t array[], size_t total_capacity, size_t current_length, uint8_t value){
    if (array == NULL || current_length == 0){
    	return current_length;
    }

    for (size_t i = 0; i < current_length; ++i) {
        if (array[i] == value) {
            return uint8array_delete_at(array, total_capacity, current_length, i);
        }
    }
    return current_length; /* not found */
}

/**
 * Delete all occurrences of a specific byte.
 */
size_t uint8array_delete_all_value(uint8_t array[], size_t total_capacity, size_t current_length, uint8_t value){
    if (array == NULL || current_length == 0){
    	return current_length;
    }
    size_t write = 0;
    for (size_t read = 0; read < current_length; ++read) {
        if (array[read] != value){
        	array[write++] = array[read];
        }
    }
    /* Clear removed tail */
    memset(&array[write], 0x00, current_length - write);
    return write;
}

/**
 * Insert a single byte at index.
 * Returns new length. If no space or invalid, returns old length.
 */
size_t uint8array_insert_at( uint8_t array[], size_t  total_capacity, size_t  current_length, size_t  index, uint8_t value){
    if (array == NULL || total_capacity == 0){
    	return current_length;
    }
    if (index > current_length){
    	return current_length;
    }

    /* create space of 1 byte (filled with 0x00, we overwrite it) */
    size_t new_len = uint8array_make_space_range(array, total_capacity, current_length, index, 1, 0x00);

    if (new_len == current_length){
    	return current_length; /* no space */
    }
    array[index] = value;
    return new_len;
}

/**
 * Insert a block of bytes at index.
 * Returns new length (may be < current_length + source_length if not enough capacity).
 */
size_t uint8array_insert_bytes(uint8_t array[], size_t total_capacity, size_t current_length, size_t index, const uint8_t src[], size_t src_len) {
    return uint8array_insert(array, total_capacity, current_length, index, src,src_len);
}

/**
 * Replace [from, from+length) with given source bytes.
 * If source_len != length, the total length may change.
 * Returns new length.
 */
size_t uint8array_replace_range(uint8_t array[], size_t total_capacity, size_t current_length, size_t from,size_t length, const uint8_t source[], size_t source_len){
    if (array == NULL || total_capacity == 0) {
    	return current_length;
    }
    if (from > current_length){
    	return current_length;
    }
    if (length == 0 && source_len == 0){
    	return current_length;
    }

    /* 1) delete old range */
    size_t after_delete = uint8array_delete_from_index_to_length(array,total_capacity,current_length,from,length);
    /* 2) insert new bytes */
    size_t after_insert = uint8array_insert(array,total_capacity,after_delete,from, source, source_len);

    return after_insert;
}

/**
 * Overwrite [from, from+src_len) with src.
 * Does not change length. Clamps at current_length.
 */
size_t uint8array_overwrite_range(uint8_t array[], size_t total_capacity, size_t current_length, size_t from, const uint8_t src[],size_t src_len){
    if (array == NULL || src == NULL){
    	return current_length;
    }

    if (from >= current_length || src_len == 0){
    	return current_length;
    }

    size_t maxLen = current_length - from;
    if (src_len > maxLen){
    	src_len = maxLen;
    }

    memcpy(array + from, src, src_len);
    return current_length;
}

/**
 * Trim all leading bytes equal to 'value'.
 * Returns new length after trimming.
 */
size_t uint8array_trim_left( uint8_t array[], size_t total_capacity, size_t current_length, uint8_t value) {
    (void)total_capacity; /* not needed, but kept for uniform signature */

    if (array == NULL || current_length == 0) {
    	return 0;
    }

    size_t first = 0;
    while (first < current_length && array[first] == value) {
    	++first;
    }

    if (first == 0) {
    	return current_length; /* nothing to trim */
    }

    size_t new_length = current_length - first;

    memmove(array, array + first, new_length);
    memset(array + new_length, 0x00, current_length - new_length);

    return new_length;
}

/**
 * Trim all trailing bytes equal to 'value'.
 * Returns new length after trimming.
 */
size_t uint8array_trim_right( uint8_t array[], size_t total_capacity, size_t current_length, uint8_t value){
    (void)total_capacity;
    if (array == NULL || current_length == 0){
    	return 0;
    }

    size_t last = current_length;
    while (last > 0 && array[last - 1] == value){
    	--last;
    }

    if (last == current_length){
    	return current_length; /* nothing to trim */
    }

    memset(array + last, 0x00, current_length - last);
    return last;
}

/**
 * Trim leading and trailing bytes equal to 'value'.
 * Returns new length after trimming.
 */
size_t uint8array_trim(uint8_t array[],size_t total_capacity, size_t current_length, uint8_t value) {
    if (array == NULL) {
    	return 0;
    }

    size_t len = uint8array_trim_left(array, total_capacity, current_length, value);
    len       = uint8array_trim_right(array, total_capacity, len, value);
    return len;
}

/**
 * Check if value exists in the given range.
 */
bool uint8array_contains(const uint8_t array[],size_t length, uint8_t value) {
    return uint8array_index_of_range(array, length, 0, length, value) != -1;
}

/**
 * Returns true if [array] starts with prefix.
 */
bool uint8array_starts_with(const uint8_t array[], size_t length, const uint8_t prefix[], size_t prefix_len) {
    if (array == NULL || prefix == NULL) {
    	return false;
    }

    if (prefix_len == 0) {
    	return true;
    }

    if (prefix_len > length) {
    	return false;
    }
    return (memcmp(array, prefix, prefix_len) == 0);
}

/**
 * Returns true if [array] ends with suffix.
 */
bool uint8array_ends_with( const uint8_t array[], size_t length, const uint8_t suffix[], size_t suffix_len){
    if (array == NULL || suffix == NULL){
    	return false;
    }

    if (suffix_len == 0){
    	return true;
    }

    if (suffix_len > length){
    	return false;
    }
    return (memcmp(array + (length - suffix_len), suffix, suffix_len) == 0);
}

/**
 * Find first occurrence of [pattern] in [array].
 * Returns index or -1 if not found.
 */
int64_t uint8array_find_subarray(const uint8_t array[], size_t array_len,const uint8_t pattern[],size_t pattern_len){
    if (array == NULL || pattern == NULL){
    	return -1;
    }

    if (pattern_len == 0){
    	return 0; /* empty pattern => index 0 */
    }

    if (pattern_len > array_len){
    	return -1;
    }

    size_t limit = array_len - pattern_len + 1;

    for (size_t i = 0; i < limit; ++i) {
        if (array[i] == pattern[0]) {
            if (memcmp(array + i, pattern, pattern_len) == 0)
                return (int64_t)i;
        }
    }

    return -1;
}

/**
 * Find last occurrence of [pattern] in [array].
 * Returns index or -1 if not found.
 */
int64_t uint8array_find_last_subarray(const uint8_t array[], size_t array_len, const uint8_t pattern[], size_t pattern_len){
    if (array == NULL || pattern == NULL){
    	return -1;
    }
    if (pattern_len == 0){
        return (array_len == 0) ? -1 : (int64_t)(array_len - 1);
    }

    if (pattern_len > array_len){
    	return -1;
    }

    for (size_t i = array_len - pattern_len + 1; i-- > 0; ) {
        if (array[i] == pattern[0]) {
            if (memcmp(array + i, pattern, pattern_len) == 0)
                return (int64_t)i;
        }
        if (i == 0) {
        	break;//for preventing underflow in size_t
        }
    }

    return -1;
}

static bool uint8array_has_bit(size_t bit_index,size_t array_length) {
    size_t total_bits = array_length * 8;
    return bit_index < total_bits;
}

/**
 * Read a bit at absolute bit index (0-based).
 * Returns 0 or 1. If out-of-range, returns 0.
 */
uint8_t uint8array_bit_read(const uint8_t array[], size_t array_length, size_t bit_index) {
    if (array == NULL) {
    	return 0;
    }

    if (!uint8array_has_bit(bit_index, array_length)) {
    	return 0;
    }

    size_t byte_index = bit_index / 8;
    size_t bit_pos    = bit_index % 8; /* 0..7, LSB-first */

    uint8_t mask = (uint8_t)(1u << bit_pos);
    return (array[byte_index] & mask) ? 1u : 0u;
}

/**
 * Set bit = 1 at given absolute bit index.
 * Returns false if out-of-range.
 */
bool uint8array_bit_set( uint8_t *array, size_t   array_length, size_t   bit_index) {
    if (array == NULL) {
    	return false;
    }

    if (!uint8array_has_bit(bit_index, array_length)) {
    	return false;
    }

    size_t byte_index = bit_index / 8;
    size_t bit_pos    = bit_index % 8;

    array[byte_index] |= (uint8_t)(1u << bit_pos);
    return true;
}

/**
 * Clear bit = 0 at given absolute bit index.
 */
bool uint8array_bit_clear(uint8_t array[],size_t array_length,size_t bit_index){
    if (array == NULL) {
    	return false;
    }
    if (!uint8array_has_bit(bit_index, array_length)) {
    	return false;
    }

    size_t byte_index = bit_index / 8;
    size_t bit_pos    = bit_index % 8;

    array[byte_index] &= (uint8_t)~(1u << bit_pos);
    return true;
}

/**
 * Toggle bit at given absolute bit index.
 */
bool uint8array_bit_toggle(uint8_t array[], size_t array_length, size_t bit_index){
    if (array == NULL) {
    	return false;
    }
    if (!uint8array_has_bit(bit_index, array_length)) {
    	return false;
    }

    size_t byte_index = bit_index / 8;
    size_t bit_pos    = bit_index % 8;

    array[byte_index] ^= (uint8_t)(1u << bit_pos);
    return true;
}





























































/* ============================================================
 * Missing Functions — Completed Implementations
 * ============================================================ */

/**
 * Copy [from_index .. end_index) from input array to output[0..].
 * Returns number of bytes copied.
 */
size_t uint8array_copy_from_index_to_index(
    uint8_t       *output,
    size_t         output_capacity,
    const uint8_t *input,
    size_t         input_len,
    size_t         from_index,
    size_t         end_index)
{
    if (!output || !input || output_capacity == 0 || input_len == 0)
        return 0;

    if (from_index >= input_len)
        return 0;

    if (end_index > input_len)
        end_index = input_len;

    if (end_index <= from_index)
        return 0;

    size_t length = end_index - from_index;

    if (length > output_capacity)
        length = output_capacity;

    memcpy(output, input + from_index, length);
    return length;
}

/**
 * Copy from index to end of input.
 */
size_t uint8array_copy_from_index(
    uint8_t       *output,
    size_t         output_capacity,
    const uint8_t *input,
    size_t         input_len,
    size_t         from_index)
{
    return uint8array_copy_from_index_to_index(
        output,
        output_capacity,
        input,
        input_len,
        from_index,
        input_len);
}

/**
 * Reverse [from_index .. end_index) inside output.
 * Output is full copy of input with that range reversed.
 */
size_t uint8array_reverse_from_index_to_index(
    uint8_t       *output,
    size_t         output_capacity,
    const uint8_t *input,
    size_t         input_len,
    size_t         from_index,
    size_t         end_index)
{
    if (!output || !input || output_capacity == 0)
        return 0;

    size_t copied = uint8array_copy(output, output_capacity, input, input_len);
    if (copied == 0)
        return 0;

    if (from_index >= copied)
        return copied;

    if (end_index > copied)
        end_index = copied;

    if (end_index <= from_index + 1)
        return copied;

    size_t i = from_index;
    size_t j = end_index - 1;

    while (i < j) {
        uint8_t t = output[i];
        output[i] = output[j];
        output[j] = t;
        i++;
        j--;
    }

    return copied;
}

/**
 * Reverse sub-array starting at index to the end.
 */
size_t uint8array_reverse_from_index(
    uint8_t       *output,
    size_t         output_capacity,
    const uint8_t *input,
    size_t         input_len,
    size_t         from_index)
{
    return uint8array_reverse_from_index_to_index(
        output,
        output_capacity,
        input,
        input_len,
        from_index,
        input_len);
}

