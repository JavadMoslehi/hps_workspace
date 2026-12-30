#include "../include/dataserializationformat/text/json/jsonsimple/JsonSimpleTest.h"

#include<stdio.h>

void jsonSimple_demo1() {
        const char *json_input = "{\"name\":\"John\",\"age\":\"30\",\"city\":\"New York\"}";
    JsonSimple json_obj;

    // Parse JSON string
    if (jsonSimple_parse(json_input, &json_obj)) {
        printf("Parsed JSON:\n");
        for (size_t i = 0; i < json_obj.pairsLength; i++) {
            printf("Key: %s, Value: %s\n", json_obj.pairs[i].key, json_obj.pairs[i].value);
        }
    } else {
        printf("Failed to parse JSON.\n");
    }

    // Pack JSON object back into string
    char packed_json[MAX_JSON_SIZE];
    if (jsonSimple_pack(&json_obj, packed_json, MAX_JSON_SIZE)) {
        printf("Packed JSON: %s\n", packed_json);
    } else {
        printf("Failed to pack JSON.\n");
    }
}
