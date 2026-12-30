#pragma once
//======================================================================================================================
#ifdef __cplusplus
extern "C" {
#endif
//======================================================================================================================

#if defined(__STDC_VERSION__)

#if __STDC_VERSION__ >= 202311L
#define C_LANG_23 1
#else
#define C_LANG_23 0
#endif

#if __STDC_VERSION__ >= 201710L
#define C_LANG_17 1
#else
#define C_LANG_17 0
#endif

#if __STDC_VERSION__ >= 201112L
#define C_LANG_11 1
#else
#define C_LANG_11 0
#endif

#if __STDC_VERSION__ >= 199901L
#define C_LANG_99 1
#else
#define C_LANG_99 0
#endif

#else

#define C_LANG_23 0
#define C_LANG_17 0
#define C_LANG_11 0
#define C_LANG_99 0

#endif


//======================================================================================================================
#ifdef __cplusplus
}
#endif
//======================================================================================================================
