#pragma once
#ifdef __cplusplus
extern "C" {
#endif
typedef enum {
    FIELDCONTENT_NUMERIC,        /* N */
    FIELDCONTENT_TEXT,           /* Text (AN / ANS merged) */
    FIELDCONTENT_BINARY,         /* B */
    FIELDCONTENT_TRACK,          /* Z (Track 2 / 3) */
    FIELDCONTENT_AMOUNT,         /* x+n (signed numeric) */
    FIELDCONTENT_DATETIME,      /* MMDDhhmmss, YYMM, etc */
    FIELDCONTENT_CODE,            /* Enumerated / response codes */
	FIELDCONTENT_BITMAP,
	FIELDCONTENT_PRIVATE,
} fieldcontent_t;
#ifdef __cplusplus
}
#endif
