#ifndef CFJ_VERSION_H
#define CFJ_VERSION_H

#include <newapp/sdk/cfj/cfj_config/cfj_c_lang.h>

/*
 * cfj_version.h
 *
 * Framework version and detected C standard string.
 */

#define CFJ_VERSION_MAJOR 1
#define CFJ_VERSION_MINOR 0
#define CFJ_VERSION_PATCH 0

#define CFJ_VERSION_STRING "1.0.0"

#if CFJ_C_LANG_23
#   define CFJ_C_STANDARD_NAME "C23"
#elif CFJ_C_LANG_17
#   define CFJ_C_STANDARD_NAME "C17/C18"
#elif CFJ_C_LANG_11
#   define CFJ_C_STANDARD_NAME "C11"
#elif CFJ_C_LANG_99
#   define CFJ_C_STANDARD_NAME "C99"
#elif CFJ_C_LANG_95
#   define CFJ_C_STANDARD_NAME "C95"
#elif CFJ_C_LANG_90
#   define CFJ_C_STANDARD_NAME "C89/C90"
#else
#   define CFJ_C_STANDARD_NAME "Unknown"
#endif

#endif /* CFJ_VERSION_H */
