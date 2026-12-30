#pragma once
#ifdef __cplusplus
extern "C" {
#endif




#include <stdbool.h>

typedef bool (*cstr_char_validator_t)(char);

static inline bool cstr_validate(const char *s, cstr_char_validator_t fn) {
    if (!s)  return false;

    while (*s)  {
        if (!fn(*s)) return false;
        s++;
    }
    return true;
}



#ifdef __cplusplus
}
#endif
