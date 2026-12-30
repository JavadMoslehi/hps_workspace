#ifndef _JSONADVANCED_H
#define _JSONADVANCED_H

#include "bool.h"










typedef enum {
    JSON_NULL,
    JSON_BOOL,
    JSON_NUMBER,
    JSON_STRING,
    JSON_OBJECT,
    JSON_ARRAY
} JsonType;

typedef struct JsonValue JsonValue;

typedef struct {
    char *key;
    JsonValue *value;
} JsonAdvancedPair;

typedef struct {
    size_t count;
    JsonAdvancedPair *pairs;
} JsonObject;

typedef struct {
    size_t count;
    JsonValue **elements;
} JsonArray;

struct JsonValue {
    JsonType type;
    union {
        bool bool_value;
        double number_value;
        char *string_value;
        JsonObject object_value;
        JsonArray array_value;
    };
};

// Functions
JsonValue *jsonAdvanced_parse(const char *json_str);
char *jsonAdvanced_pack(const JsonValue *value);
void jsonAdvanced_free(JsonValue *value);

#endif
