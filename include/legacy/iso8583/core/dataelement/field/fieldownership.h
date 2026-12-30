#pragma once
#ifdef __cplusplus
extern "C" {
#endif
typedef enum {
    FIELDOWNERSHIP_BORROWED = 0,   /* Borrowed view */
	FIELDOWNERSHIP_OWNED = 1    /* Allocated by library */
} fieldownership_t;
#ifdef __cplusplus
}
#endif
