//#pragma once
//
//#ifdef __cplusplus
//extern "C" {
//#endif
//
//#include <string.h>     /* memset for C89 */
//#include "null_object.h"
//
///*
//-----------------------------------------------------------------------------
//    optional(type)
//    - کوچک، ساده، سازگار با C89
//-----------------------------------------------------------------------------
//*/
//#define optional(type)				struct { char has_value; type value; }
//
//
///*
//-----------------------------------------------------------------------------
//    optional_none(type)
//    - فقط برای initializer
//-----------------------------------------------------------------------------
//*/
//#define optional_none(type)			{ 0 }
//
//
///*
//-----------------------------------------------------------------------------
//    optional_some(type, v)
//    - فقط برای initializer
//-----------------------------------------------------------------------------
//*/
//#define optional_some(type, v)		{ 1, (v) }
//
//
///*
//-----------------------------------------------------------------------------
//    assignment-safe helpers
//-----------------------------------------------------------------------------
//*/
//#define optional_set_none(opt)		do { (opt).has_value = 0; } while(0)
//
//#define optional_set_some(opt, v)	do { (opt).has_value = 1; (opt).value = (v); } while(0)
//
//
///*
//-----------------------------------------------------------------------------
//    accessors
//-----------------------------------------------------------------------------
//*/
//#define optional_has(opt)   				((opt).has_value)
//#define optional_get(opt)   				((opt).value)
//
///* safer version (returns fallback if empty) */
//#define optional_get_or(opt, fallback)		((opt).has_value ? (opt).value : (fallback))
//
//
///*
//-----------------------------------------------------------------------------
//    unwrap (safe)
//    - برای embedded: بهتر از assert / abort
//-----------------------------------------------------------------------------
//*/
//#define optional_unwrap_or(opt, fallback)	optional_get_or(opt, fallback)
//
//
///*
//-----------------------------------------------------------------------------
//    match(optional, on_none, on_some(value))
//-----------------------------------------------------------------------------
//*/
//#define optional_match(opt, on_none_block, on_some_block) \
//    do { \
//        if ((opt).has_value) { \
//            on_some_block((opt).value); \
//        } else { \
//            on_none_block(); \
//        } \
//    } while(0)
//
//
///*
//-----------------------------------------------------------------------------
//    Monadic: optional_map(opt, type, expr)
//    - اگر opt مقدار داشته باشد → expr(value)
//    - اگر نداشت → none
//-----------------------------------------------------------------------------
//*/
//#define optional_map(opt, type, expr) \
//    ((opt).has_value ? \
//        (optional(type)){1, (expr)((opt).value)} : \
//        (optional(type)){0})
//
//
///*
//-----------------------------------------------------------------------------
//    Monadic: optional_or(opt1, opt2)
//    - opt1 اگر دارای مقدار بود → همان را برگردان
//    - وگرنه opt2
//-----------------------------------------------------------------------------
//*/
//#define optional_or(opt1, opt2) \
//    ((opt1).has_value ? (opt1) : (opt2))
//
//
//#ifdef __cplusplus
//}
//#endif
//
//
//
