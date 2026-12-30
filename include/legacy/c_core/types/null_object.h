#pragma once
#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "c_core/features/features.h"


/* ============================================================
   Basic helpers
   ============================================================*/
#define is_null(ptr)    ((ptr) == NULL)
#define not_null(ptr)   ((ptr) != NULL)

#define ref_or(ptr, fallback)    ((ptr) ? (ptr) : (fallback))
#define deref_or(ptr, fallback)  ((ptr) ? (*(ptr)) : (fallback))

/* ============================================================
   null_reference / null_const_reference
   Type-safe null pointers
   ============================================================*/
#define null_reference(type)       ((type*)0)
#define null_const_reference(type) ((const type*)0)

/* ============================================================
   null_value(type)
   C99 compound literal fallback for C89
   ============================================================*/
#if C_HAS_COMPOUND_LITERAL
    /* C99+: safe, no UB */
    #define null_value(type) ((type){0})
#else
    /* C89 fallback using helper macro definition */
    #define null_value(type) _null_value_impl_##type()
    #define DEFINE_NULL_VALUE(type)              \
        static type _null_value_impl_##type(void) { type tmp; memset(&tmp, 0, sizeof(type)); return tmp; }
#endif

/* ============================================================
   value_or_zero(ptr, type)
   C89-safe pointer dereference with zero fallback
   ============================================================*/
#define value_or_zero(ptr, type) ((ptr) ? (*(ptr)) : null_value(type))

/* ============================================================
   init_zero(type, obj)
   Safe zero initialization
   ============================================================*/
#if C_HAS_COMPOUND_LITERAL
    #define init_zero(type, obj) do { (obj) = (type){0}; } while(0)
#else
    #define init_zero(type, obj) memset(&(obj), 0, sizeof(type))
#endif

/* ============================================================
   Null object convenience macros
   ============================================================*/
#define nullobj      NULL
#define nullfunc     nullobj
#define nullstr      ((uint8_t*)nullobj)
#define null_ptr     ((void*)nullobj)
#define STRING_EMPTY ((uint8_t*)"")

#ifdef __cplusplus
}
#endif



