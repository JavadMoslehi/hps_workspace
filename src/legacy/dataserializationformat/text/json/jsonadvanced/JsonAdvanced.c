#include "../include/dataserializationformat/text/json/jsonadvanced/JsonAdvanced.h"



#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdarg.h>

//=======================================================================================================================================================================================================
// Key Features:
//      Dynamic memory allocation for scalability.
//      Support for all JSON types.
//      Recursive handling of nested objects and arrays.
//=======================================================================================================================================================================================================
//=======================================================================================================================================================================================================
//=======================================================================================================================================================================================================
//=======================================================================================================================================================================================================
//=======================================================================================================================================================================================================
// Utility functions
static void trim_whitespace(char **str) {
    char *end;
    while (isspace((unsigned char)**str)) {
        (*str)++;
    }
    if (**str == '\0') {
        return;
    }
    end = *str + strlen(*str) - 1;
    while (end > *str && isspace((unsigned char)*end)) {
        end--;
    }
    if (*end && strlen(end) > 0) {
            *(end + 1) = '\0';
    }
}

static char *duplicate_string(const char *src) {
    size_t len = strlen(src);
    char *dest = malloc(len + 1);
    if (!dest) return NULL;
    strcpy(dest, src);
    return dest;
}
// Parsing functions
static JsonValue *parse_value(const char **json_str);
static JsonValue *parse_null(const char **json_str) {
    if (strncmp(*json_str, "null", 4) == 0) {
        *json_str += 4;
        JsonValue *value = malloc(sizeof(JsonValue));
        if (value) value->type = JSON_NULL;
        return value;
    }
    return NULL;
}
static JsonValue *parse_bool(const char **json_str) {
    if (strncmp(*json_str, "true", 4) == 0) {
        *json_str += 4;
        JsonValue *value = malloc(sizeof(JsonValue));
        if (value) {
            value->type = JSON_BOOL;
            value->bool_value = true;
        }
        return value;
    } else if (strncmp(*json_str, "false", 5) == 0) {
        *json_str += 5;
        JsonValue *value = malloc(sizeof(JsonValue));
        if (value) {
            value->type = JSON_BOOL;
            value->bool_value = false;
        }
        return value;
    }
    return NULL;
}
static JsonValue *parse_number(const char **json_str) {
    char *end;
    double num = strtod(*json_str, &end);
    if (end == *json_str) return NULL;
    *json_str = end;

    JsonValue *value = malloc(sizeof(JsonValue));
    if (value) {
        value->type = JSON_NUMBER;
        value->number_value = num;
    }
    return value;
}
static JsonValue *parse_string(const char **json_str) {
    if (**json_str != '"') return NULL;
    (*json_str)++;

    const char *start = *json_str;
    while (**json_str && **json_str != '"') (*json_str)++;
    if (**json_str != '"') return NULL;

    size_t len = *json_str - start;
    char *str = malloc(len + 1);
    if (!str) return NULL;
    strncpy(str, start, len);
    str[len] = '\0';

    (*json_str)++;
    JsonValue *value = malloc(sizeof(JsonValue));
    if (value) {
        value->type = JSON_STRING;
        value->string_value = str;
    } else {
        free(str);
    }
    return value;
}
static JsonValue *parse_array(const char **json_str) {
    if (**json_str != '[') return NULL;
    (*json_str)++;

    JsonArray array = {0, NULL};
    while (**json_str) {
        if (**json_str == ']') {
            (*json_str)++;
            JsonValue *value = malloc(sizeof(JsonValue));
            if (value) {
                value->type = JSON_ARRAY;
                value->array_value = array;
            }
            return value;
        }

        JsonValue *element = parse_value(json_str);
        if (!element) {
            free(array.elements);
            return NULL;
        }

        JsonValue **new_elements = realloc(array.elements, (array.count + 1) * sizeof(JsonValue *));
        if (!new_elements) {
            free(array.elements);
            free(element);
            return NULL;
        }
        array.elements = new_elements;
        array.elements[array.count++] = element;

        if (**json_str == ',') (*json_str)++;
    }

    free(array.elements);
    return NULL;
}
static JsonValue *parse_object(const char **json_str) {
    if (**json_str != '{') return NULL;
    (*json_str)++;

    JsonObject object = {0, NULL};
    while (**json_str) {
        if (**json_str == '}') {
            (*json_str)++;
            JsonValue *value = malloc(sizeof(JsonValue));
            if (value) {
                value->type = JSON_OBJECT;
                value->object_value = object;
            }
            return value;
        }

        JsonValue *key = parse_string(json_str);
        if (!key || key->type != JSON_STRING) {
            free(object.pairs);
            return NULL;
        }

        if (**json_str != ':') {
            jsonAdvanced_free(key);
            free(object.pairs);
            return NULL;
        }
        (*json_str)++;

        JsonValue *value = parse_value(json_str);
        if (!value) {
            jsonAdvanced_free(key);
            free(object.pairs);
            return NULL;
        }

        JsonAdvancedPair *new_pairs = realloc(object.pairs, (object.count + 1) * sizeof(JsonAdvancedPair));
        if (!new_pairs) {
            jsonAdvanced_free(key);
            jsonAdvanced_free(value);
            free(object.pairs);
            return NULL;
        }
        object.pairs = new_pairs;

        object.pairs[object.count].key = key->string_value;
        object.pairs[object.count].value = value;
        object.count++;

        free(key);

        if (**json_str == ',') {
            (*json_str)++;
        }
    }

    free(object.pairs);
    return NULL;
}
static JsonValue *parse_value(const char **json_str) {
    trim_whitespace((char **)json_str);
    if (**json_str == '{') return parse_object(json_str);
    if (**json_str == '[') return parse_array(json_str);
    if (**json_str == '"') return parse_string(json_str);
    if (isdigit((unsigned char)**json_str) || **json_str == '-') return parse_number(json_str);
    if (strncmp(*json_str, "null", 4) == 0) return parse_null(json_str);
    if (strncmp(*json_str, "true", 4) == 0 || strncmp(*json_str, "false", 5) == 0) return parse_bool(json_str);
    return NULL;
}
JsonValue *jsonAdvanced_parse(const char *json_str) {
    return parse_value(&json_str);
}
//=======================================================================================================================================================================================================
//=======================================================================================================================================================================================================
//=======================================================================================================================================================================================================
//=======================================================================================================================================================================================================
//=======================================================================================================================================================================================================
void jsonAdvanced_free(JsonValue *value) {
    if (!value) return;
    switch (value->type) {
        case JSON_STRING:
            free(value->string_value);
            break;
        case JSON_OBJECT:
            for (size_t i = 0; i < value->object_value.count; i++) {
                free(value->object_value.pairs[i].key);
                jsonAdvanced_free(value->object_value.pairs[i].value);
            }
            free(value->object_value.pairs);
            break;
        case JSON_ARRAY:
            for (size_t i = 0; i < value->array_value.count; i++) {
                jsonAdvanced_free(value->array_value.elements[i]);
            }
            free(value->array_value.elements);
            break;
        default:
            break;
    }
    free(value);
}
//=======================================================================================================================================================================================================
//=======================================================================================================================================================================================================
//=======================================================================================================================================================================================================
//=======================================================================================================================================================================================================
//=======================================================================================================================================================================================================

// How jsonAdvanced_pack Works
// 1.   Dynamic Buffer Management:
//      The buffer size is dynamically resized if necessary to accommodate serialized data.
// 2.   Recursive Serialization:
//      The function traverses JsonValue recursively, handling nested objects and arrays.
// 3.   Helper Functions:
//      append_to_buffer ensures that strings are added to the buffer safely.
//      append_format_to_buffer handles formatted appends, such as numbers and strings.




// Forward declaration for recursive packing
static void pack_value(const JsonValue *value, char **buffer, size_t *size, size_t *offset);
// Helper function: Append a string to the buffer
static void append_to_buffer(const char *str, char **buffer, size_t *size, size_t *offset) {
    size_t len = strlen(str);
    if (*offset + len >= *size) {
        *size *= 2;
        *buffer = realloc(*buffer, *size);
    }
    strcpy(*buffer + *offset, str);
    *offset += len;
}
// Helper function: Append a formatted string to the buffer
static void append_format_to_buffer(char **buffer, size_t *size, size_t *offset, const char *format, ...) {
    va_list args;
    va_start(args, format);

    char temp[256];
    int written = vsnprintf(temp, sizeof(temp), format, args);
    if (written > 0) {
        append_to_buffer(temp, buffer, size, offset);
    }

    va_end(args);
}
// Serialize an object
static void pack_object(const JsonObject *object, char **buffer, size_t *size, size_t *offset) {
    append_to_buffer("{", buffer, size, offset);

    for (size_t i = 0; i < object->count; i++) {
        const JsonAdvancedPair *pair = &object->pairs[i];
        append_format_to_buffer(buffer, size, offset, "\"%s\":", pair->key);
        pack_value(pair->value, buffer, size, offset);
        if (i < object->count - 1){
             append_to_buffer(",", buffer, size, offset);
        }
    }

    append_to_buffer("}", buffer, size, offset);
}
// Serialize an array
static void pack_array(const JsonArray *array, char **buffer, size_t *size, size_t *offset) {
    append_to_buffer("[", buffer, size, offset);

    for (size_t i = 0; i < array->count; i++) {
        pack_value(array->elements[i], buffer, size, offset);
        if (i < array->count - 1) append_to_buffer(",", buffer, size, offset);
    }
    append_to_buffer("]", buffer, size, offset);
}
// Serialize a value
static void pack_value(const JsonValue *value, char **buffer, size_t *size, size_t *offset) {
    switch (value->type) {
        case JSON_NULL:
            append_to_buffer("null", buffer, size, offset);
            break;
        case JSON_BOOL:
            append_to_buffer(value->bool_value ? "true" : "false", buffer, size, offset);
            break;
        case JSON_NUMBER:
            append_format_to_buffer(buffer, size, offset, "%g", value->number_value);
            break;
        case JSON_STRING:
            append_format_to_buffer(buffer, size, offset, "\"%s\"", value->string_value);
            break;
        case JSON_OBJECT:
            pack_object(&value->object_value, buffer, size, offset);
            break;
        case JSON_ARRAY:
            pack_array(&value->array_value, buffer, size, offset);
            break;
    }
}
// Public function to pack a JSON value into a string
char *jsonAdvanced_pack(const JsonValue *value) {
    if (!value) return NULL;

    size_t buffer_size = 256;
    size_t offset = 0;
    char *buffer = malloc(buffer_size);
    if (!buffer) return NULL;

    pack_value(value, &buffer, &buffer_size, &offset);
    buffer[offset] = '\0';

    return buffer;
}
