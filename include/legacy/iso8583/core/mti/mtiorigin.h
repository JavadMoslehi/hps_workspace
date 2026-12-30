#pragma once
#ifdef __cplusplus
extern "C" {
#endif
typedef enum {
	MTIORIGIN_ACQUIRER= 0x0,
	MTIORIGIN_ACQUIRER_REPEAT= 0x1,
	MTIORIGIN_ISSUER= 0x2,
	MTIORIGIN_ISSUER_REPEAT= 0x3,
	MTIORIGIN_OTHER= 0x4,
	MTIORIGIN_5= 0x5,
	MTIORIGIN_6= 0x6,
	MTIORIGIN_7= 0x7,
} mtiorigin_t;
#ifdef __cplusplus
}
#endif
