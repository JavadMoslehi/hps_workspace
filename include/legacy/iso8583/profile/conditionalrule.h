#pragma once
#ifdef __cplusplus
extern "C" {
#endif

#include "iso8583.h"
#include "profile/fieldpresence.h"
typedef bool (*conditionalrule_t)(const iso8583_t *msg,void *user_ctx);

#ifdef __cplusplus
}
#endif
