#ifndef CFJ_TYPES_H
#define CFJ_TYPES_H

#include <newapp/sdk/cfj/cfj_core/cfj_stddef.h>
#include <newapp/sdk/cfj/cfj_core/cfj_stdint.h>
#include <newapp/sdk/cfj/cfj_core/cfj_stdbool.h>

/*
 * cfj_types.h
 *
 * Small framework-level type aliases.
 *
 * Keep this header intentionally minimal. Fixed-width integers come from
 * cfj_stdint.h; this file only adds CFJ-specific semantic aliases.
 */

#ifdef __cplusplus
extern "C" {
#endif

typedef uint8_t cfj_byte_t;
typedef char* cfj_cstr_t;
typedef uint8_t* cfj_byte_buffer_t;


/*
 * Short aliases are optional convenience aliases.
 * Prefer standard uint32_t/uint64_t in public APIs when possible.
 */
typedef uint8_t  cfj_u8_t;
typedef int8_t   cfj_i8_t;
typedef uint16_t cfj_u16_t;
typedef int16_t  cfj_i16_t;
typedef uint32_t cfj_u32_t;
typedef int32_t  cfj_i32_t;
typedef uint64_t cfj_u64_t;
typedef int64_t  cfj_i64_t;

#ifdef __cplusplus
}
#endif

#endif /* CFJ_TYPES_H */
