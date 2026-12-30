#pragma once
//======================================================================================================================
#ifdef __cplusplus
extern "C" {
#endif
//======================================================================================================================
#include "_02_c_feature_check.h"

#define C_VERSION_MAJOR 1
#define C_VERSION_MINOR 0
#define C_VERSION_PATCH 0

#define C_VERSION_STRING "1.0.0"


#if C_LANG_23
#define C_STANDARD "C23"
#elif C_LANG_17
#define C_STANDARD "C17"
#elif C_LANG_11
#define C_STANDARD "C11"
#elif C_LANG_99
#define C_STANDARD "C99"
#else
#define C_STANDARD "C90"
#endif


//======================================================================================================================
#ifdef __cplusplus
}
#endif
//======================================================================================================================
