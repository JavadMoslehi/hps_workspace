#ifndef _JSONSIMPLE_H
#define _JSONSIMPLE_H

#include "bool.h"


#define MAX_JSON_SIZE 1024
#define MAX_KEY_LENGTH 64
#define MAX_VALUE_LENGTH 128
#define MAX_PAIRS 32

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} JsonSimplePair;

typedef struct {
    JsonSimplePair pairs[MAX_PAIRS];
    size_t pairsLength;
} JsonSimple;

bool jsonSimple_parse(const char *json_str, JsonSimple *json_obj);
bool jsonSimple_pack(const JsonSimple *json_obj, char *json_str, size_t buffer_size);

#endif
