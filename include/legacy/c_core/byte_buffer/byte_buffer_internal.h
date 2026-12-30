#pragma once
//==========================================================================================================================

#ifdef __cplusplus
extern "C" {
#endif

	//==========================================================================================================================

#include <stddef.h>
#include <stdint.h>



#ifndef BYTE_BUFFER_MIN
#define BYTE_BUFFER_MIN(a,b) ((a)<(b)?(a):(b))
#endif

#ifndef BYTE_BUFFER_MAX
#define BYTE_BUFFER_MAX(a,b) ((a)>(b)?(a):(b))
#endif

    typedef struct {
        const uint8_t* ptr;
        size_t index;
        size_t length;
    } byte_buffer_iterator_t;

    typedef struct {
        const uint8_t* ptr;
        size_t length;
    } byte_buffer_slice_t;


//==========================================================================================================================

#ifdef __cplusplus
}
#endif

//==========================================================================================================================
