#ifndef _13_C_ERROR_ENUM_H_
#define _13_C_ERROR_ENUM_H_

#include "_12_c_error_base.h"

/*
 * Enumerations for extended error codes.
 *
 * These define module-specific errors while reusing error_t type.
 * Each enum range stays negative (for easy checking).
 */

typedef enum error_memory_t {
    ERROR_MEMORY_OK = ERROR_OK,
    ERROR_MEMORY_ALLOC_FAIL = -100,
    ERROR_MEMORY_RESIZE_FAIL,
    ERROR_MEMORY_NULLPTR,
    ERROR_MEMORY_CORRUPT
} error_memory_t;

typedef enum error_io_t {
    ERROR_IO_OK = ERROR_OK,
    ERROR_IO_READ_FAIL = -200,
    ERROR_IO_WRITE_FAIL,
    ERROR_IO_EOF,
    ERROR_IO_PERMISSION,
    ERROR_IO_CONNECT_FAIL
} error_io_t;

typedef enum error_network_t {
    ERROR_NET_OK = ERROR_OK,
    ERROR_NET_TIMEOUT = -300,
    ERROR_NET_UNREACHABLE,
    ERROR_NET_PROTOCOL,
    ERROR_NET_DISCONNECTED
} error_network_t;

typedef enum error_logic_t {
    ERROR_LOGIC_OK = ERROR_OK,
    ERROR_LOGIC_ASSERT_FAIL = -400,
    ERROR_LOGIC_NULLARG,
    ERROR_LOGIC_INDEX_INVALID,
    ERROR_LOGIC_STATE_INVALID
} error_logic_t;

#endif /* _13_C_ERROR_ENUM_H_ */
