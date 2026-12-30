#include "../include/dataserializationformat/text/json/jsonadvanced/JsonAdvancedTest.h"

#include <stdlib.h>
#include <stdio.h>

void jsonAdvanced_parse_demo1() {
        const char *json_input = "{\"name\":\"John\",\"age\":30,\"isStudent\":false,\"grades\":[90,85,88]}";

    JsonValue *parsed = jsonAdvanced_parse(json_input);
    if (parsed) {
        printf("JSON parsed successfully.\n");
        jsonAdvanced_free(parsed);
    } else {
        printf("Failed to parse JSON.\n");
    }
}
void jsonAdvanced_pack_demo1() {
    const char *json_input = "{\"name\":\"John\",\"age\":30,\"isStudent\":false,\"grades\":[90,85,88]}";

    JsonValue *parsed = jsonAdvanced_parse(json_input);
    if (parsed) {
        printf("JSON parsed successfully.\n");

        char *packed_json = jsonAdvanced_pack(parsed);
        if (packed_json) {
            printf("Packed JSON: %s\n", packed_json);
            free(packed_json);
        }

        jsonAdvanced_free(parsed);
    } else {
        printf("Failed to parse JSON.\n");
    }
}
