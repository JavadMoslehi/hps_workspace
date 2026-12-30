#ifndef CFJ_BOOL_H
#define CFJ_BOOL_H

#include <newapp/sdk/cfj/cfj_config/cfj_config.h>
#include <newapp/sdk/cfj/cfj_core/cfj_stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

	/*
	 * cfj_bool.h
	 *
	 * Portable bool support for C89/C90 through C23.
	 *
	 * - In C++, bool/true/false are built-in language keywords.
	 * - In C23, bool/true/false are language keywords.
	 * - In C99/C11/C17, <stdbool.h> provides bool/true/false.
	 * - In C89/C90 or old embedded compilers, this file provides a fallback.
	 */

#if defined(__cplusplus)

	 /* C++ has built-in bool, true and false. Do nothing. */

#elif defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 202311L)

	 /* C23 has built-in bool, true and false. Do nothing. */

#elif defined(__STDC_VERSION__) && (__STDC_VERSION__ >= 199901L)

	 /* C99/C11/C17 */
#include <stdbool.h>

#else

	 /*
	  * C89/C90 fallback.
	  *
	  * Use macros instead of typedef enum to stay close to <stdbool.h> behavior.
	  * unsigned char is small, portable and enough for 0/1 boolean storage.
	  */
#ifndef bool
#define bool unsigned char
#endif

#ifndef true
#define true 1
#endif

#ifndef false
#define false 0
#endif

#ifndef __bool_true_false_are_defined
#define __bool_true_false_are_defined 1
#endif

#endif

	  /* ========================================================================== */
	  /* bool -> other types                                                        */
	  /* ========================================================================== */

	  /*
	   * Converts a bool value to a constant C string.
	   *
	   * Returns:
	   * - "true"  when value is true
	   * - "false" when value is false
	   */
	cfj_static_inline const char* cfj_bool_to_cstr(bool value)
	{
		return value ? "true" : "false";
	}

	/*
	 * Converts a bool value to a numeric character.
	 *
	 * Returns:
	 * - '1' when value is true
	 * - '0' when value is false
	 */
	cfj_static_inline char cfj_bool_to_char(bool value)
	{
		return value ? '1' : '0';
	}

	/*
	 * Converts a bool value to uint8_t.
	 *
	 * Returns:
	 * - 1u when value is true
	 * - 0u when value is false
	 */
	cfj_static_inline uint8_t cfj_bool_to_u8(bool value)
	{
		return value ? 1u : 0u;
	}

	/*
	 * Converts a bool value to int32_t.
	 *
	 * Returns:
	 * - 1 when value is true
	 * - 0 when value is false
	 */
	cfj_static_inline int32_t cfj_bool_to_i32(bool value)
	{
		return value ? 1 : 0;
	}

	/* ========================================================================== */
	/* other types -> bool                                                        */
	/* ========================================================================== */

	/*
	 * Converts uint8_t to bool.
	 *
	 * Rule:
	 * - zero     => false
	 * - non-zero => true
	 */
	cfj_static_inline bool cfj_bool_from_u8(uint8_t value)
	{
		return value != 0u;
	}

	/*
	 * Converts int32_t to bool.
	 *
	 * Rule:
	 * - zero     => false
	 * - non-zero => true
	 */
	cfj_static_inline bool cfj_bool_from_i32(int32_t value)
	{
		return value != 0;
	}

	/*
	 * Checks whether a character is a valid numeric bool character.
	 *
	 * Valid values:
	 * - '0'
	 * - '1'
	 */
	cfj_static_inline bool cfj_bool_is_valid_char(char value)
	{
		return (value == '0') || (value == '1');
	}

	/*
	 * Converts a numeric character to bool.
	 *
	 * Rule:
	 * - '1' => true
	 * - any other character => false
	 *
	 * For strict validation, prefer cfj_bool_from_char_checked().
	 */
	cfj_static_inline bool cfj_bool_from_char(char value)
	{
		return value == '1';
	}

	/*
	 * Converts a numeric character to bool with validation.
	 *
	 * Returns:
	 * - true  when input is valid and output_value is set
	 * - false when input is invalid or output_value is NULL
	 */
	cfj_static_inline bool cfj_bool_from_char_checked(char value, bool* output_value)
	{
		if (output_value == 0) {
			return false;
		}

		if (!cfj_bool_is_valid_char(value)) {
			*output_value = false;
			return false;
		}

		*output_value = value == '1';

		return true;
	}



#ifdef __cplusplus
}
#endif

#endif /* CFJ_BOOL_H */