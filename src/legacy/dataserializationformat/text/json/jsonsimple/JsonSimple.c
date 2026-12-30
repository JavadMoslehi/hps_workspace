#include "../include/dataserializationformat/text/json/jsonsimple/JsonSimple.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

static void trim_whitespace(char *str) {
    char *end;

    // Trim leading space
    while (isspace((unsigned char)*str)) str++;

    if (*str == 0) return;

    // Trim trailing space
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;

    *(end + 1) = '\0';
}

bool jsonSimple_parse(const char *json_str, JsonSimple *json_obj) {
    if (!json_str || !json_obj) return false;

    json_obj->pairsLength = 0;
    char buffer[MAX_JSON_SIZE];
    strncpy(buffer, json_str, MAX_JSON_SIZE - 1);
    buffer[MAX_JSON_SIZE - 1] = '\0';

    trim_whitespace(buffer);
    if (buffer[0] != '{' || buffer[strlen(buffer) - 1] != '}') return false;

    // Remove outer braces
    buffer[strlen(buffer) - 1] = '\0';
    char *entry = strtok(buffer + 1, ",");
    while (entry) {
        char *colon = strchr(entry, ':');
        if (!colon) return false;

        *colon = '\0';
        char *key = entry;
        char *value = colon + 1;

        trim_whitespace(key);
        trim_whitespace(value);

        // Remove quotes
        if (key[0] != '"' || key[strlen(key) - 1] != '"' ||
            value[0] != '"' || value[strlen(value) - 1] != '"') {
            return false;
        }
        key[strlen(key) - 1] = '\0';
        value[strlen(value) - 1] = '\0';

        if (json_obj->pairsLength >= MAX_PAIRS) return false;

        strncpy(json_obj->pairs[json_obj->pairsLength].key, key + 1, MAX_KEY_LENGTH - 1);
        strncpy(json_obj->pairs[json_obj->pairsLength].value, value + 1, MAX_VALUE_LENGTH - 1);

        json_obj->pairs[json_obj->pairsLength].key[MAX_KEY_LENGTH - 1] = '\0';
        json_obj->pairs[json_obj->pairsLength].value[MAX_VALUE_LENGTH - 1] = '\0';

        json_obj->pairsLength++;
        entry = strtok(NULL, ",");
    }

    return true;
}

bool jsonSimple_pack(const JsonSimple *json_obj, char *json_str, size_t buffer_size) {
    if (!json_obj || !json_str) return false;

    size_t offset = 0;
    int written = snprintf(json_str + offset, buffer_size - offset, "{");
    if (written < 0 || (size_t)written >= buffer_size - offset) return false;
    offset += written;

    for (size_t i = 0; i < json_obj->pairsLength; i++) {
        const JsonSimplePair *pair = &json_obj->pairs[i];
        written = snprintf(json_str + offset, buffer_size - offset,
                           "\"%s\":\"%s\"%s",
                           pair->key,
                           pair->value,
                           (i < json_obj->pairsLength - 1) ? "," : "");
        if (written < 0 || (size_t)written >= buffer_size - offset) return false;
        offset += written;
    }

    written = snprintf(json_str + offset, buffer_size - offset, "}");
    if (written < 0 || (size_t)written >= buffer_size - offset) return false;

    return true;
}
