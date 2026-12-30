#ifndef CFJ_ASCII_CHAR_H
#define CFJ_ASCII_CHAR_H



#include <newapp/sdk/cfj/cfj_core/cfj_core.h>
#include <newapp/sdk/cfj/cfj_config/cfj_config.h>

/*
 * cfj_ascii_char.h
 *
 * Fast, safe, locale-independent ASCII character classification
 * and conversion helpers.
 *
 * This module intentionally does not use <ctype.h> because:
 * - it is locale-independent;
 * - it avoids signed-char undefined/implementation-defined issues;
 * - it is suitable for embedded/POS/real-time systems.
 */

#ifdef __cplusplus
extern "C" {
#endif

	/* ========================================================================== */
	/* ASCII classification                                                       */
	/* ========================================================================== */

	cfj_static_inline bool cfj_ascii_is_nul(char ch)
	{
		return ch == '\0';
	}

	cfj_static_inline bool cfj_ascii_is_ascii(char ch)
	{
		return ((uint8_t)ch) <= 0x7Fu;
	}

	cfj_static_inline bool cfj_ascii_is_bin_digit(char ch)
	{
		return (ch == '0') || (ch == '1');
	}

	cfj_static_inline bool cfj_ascii_is_oct_digit(char ch)
	{
		return (ch >= '0') && (ch <= '7');
	}

	cfj_static_inline bool cfj_ascii_is_digit(char ch)
	{
		return (ch >= '0') && (ch <= '9');
	}

	cfj_static_inline bool cfj_ascii_is_lower(char ch)
	{
		return (ch >= 'a') && (ch <= 'z');
	}

	cfj_static_inline bool cfj_ascii_is_upper(char ch)
	{
		return (ch >= 'A') && (ch <= 'Z');
	}

	cfj_static_inline bool cfj_ascii_is_alpha(char ch)
	{
		return cfj_ascii_is_lower(ch) || cfj_ascii_is_upper(ch);
	}

	cfj_static_inline bool cfj_ascii_is_alnum(char ch)
	{
		return cfj_ascii_is_alpha(ch) || cfj_ascii_is_digit(ch);
	}

	cfj_static_inline bool cfj_ascii_is_xdigit_lower(char ch)
	{
		return (ch >= 'a') && (ch <= 'f');
	}

	cfj_static_inline bool cfj_ascii_is_xdigit_upper(char ch)
	{
		return (ch >= 'A') && (ch <= 'F');
	}

	cfj_static_inline bool cfj_ascii_is_xdigit(char ch)
	{
		return cfj_ascii_is_digit(ch) ||
			cfj_ascii_is_xdigit_lower(ch) ||
			cfj_ascii_is_xdigit_upper(ch);
	}

	cfj_static_inline bool cfj_ascii_is_blank(char ch)
	{
		return (ch == ' ') || (ch == '\t');
	}

	cfj_static_inline bool cfj_ascii_is_space(char ch)
	{
		return (ch == ' ') ||
			(ch == '\t') ||
			(ch == '\n') ||
			(ch == '\r') ||
			(ch == '\f') ||
			(ch == '\v');
	}

	cfj_static_inline bool cfj_ascii_is_line_ending(char ch)
	{
		return (ch == '\n') || (ch == '\r');
	}

	cfj_static_inline bool cfj_ascii_is_print(char ch)
	{
		return (((uint8_t)ch) >= 32u) && (((uint8_t)ch) <= 126u);
	}

	cfj_static_inline bool cfj_ascii_is_graph(char ch)
	{
		return (((uint8_t)ch) >= 33u) && (((uint8_t)ch) <= 126u);
	}

	cfj_static_inline bool cfj_ascii_is_control(char ch)
	{
		return (((uint8_t)ch) < 32u) || (((uint8_t)ch) == 127u);
	}

	cfj_static_inline bool cfj_ascii_is_punct(char ch)
	{
		return cfj_ascii_is_graph(ch) && !cfj_ascii_is_alnum(ch);
	}

	/* ========================================================================== */
	/* Common delimiter / symbol helpers                                          */
	/* ========================================================================== */

	cfj_static_inline bool cfj_ascii_is_sign(char ch)
	{
		return (ch == '+') || (ch == '-');
	}

	cfj_static_inline bool cfj_ascii_is_dot(char ch)
	{
		return ch == '.';
	}

	cfj_static_inline bool cfj_ascii_is_colon(char ch)
	{
		return ch == ':';
	}

	cfj_static_inline bool cfj_ascii_is_comma(char ch)
	{
		return ch == ',';
	}

	cfj_static_inline bool cfj_ascii_is_semicolon(char ch)
	{
		return ch == ';';
	}

	cfj_static_inline bool cfj_ascii_is_slash(char ch)
	{
		return ch == '/';
	}

	cfj_static_inline bool cfj_ascii_is_backslash(char ch)
	{
		return ch == '\\';
	}

	cfj_static_inline bool cfj_ascii_is_path_separator(char ch)
	{
		return cfj_ascii_is_slash(ch) || cfj_ascii_is_backslash(ch);
	}

	cfj_static_inline bool cfj_ascii_is_single_quote(char ch)
	{
		return ch == '\'';
	}

	cfj_static_inline bool cfj_ascii_is_double_quote(char ch)
	{
		return ch == '"';
	}

	cfj_static_inline bool cfj_ascii_is_quote(char ch)
	{
		return cfj_ascii_is_single_quote(ch) || cfj_ascii_is_double_quote(ch);
	}

	cfj_static_inline bool cfj_ascii_is_underscore(char ch)
	{
		return ch == '_';
	}

	cfj_static_inline bool cfj_ascii_is_hyphen(char ch)
	{
		return ch == '-';
	}

	cfj_static_inline bool cfj_ascii_is_identifier_start(char ch)
	{
		return cfj_ascii_is_alpha(ch) || cfj_ascii_is_underscore(ch);
	}

	cfj_static_inline bool cfj_ascii_is_identifier_part(char ch)
	{
		return cfj_ascii_is_alnum(ch) || cfj_ascii_is_underscore(ch);
	}

	/* ========================================================================== */
	/* ASCII conversion                                                           */
	/* ========================================================================== */

	cfj_static_inline char cfj_ascii_to_lower(char ch)
	{
		return cfj_ascii_is_upper(ch) ? (char)(ch + ('a' - 'A')) : ch;
	}

	cfj_static_inline char cfj_ascii_to_upper(char ch)
	{
		return cfj_ascii_is_lower(ch) ? (char)(ch - ('a' - 'A')) : ch;
	}

	cfj_static_inline int cfj_ascii_digit_to_value(char ch)
	{
		if (cfj_ascii_is_digit(ch)) {
			return ch - '0';
		}

		return -1;
	}

	cfj_static_inline int cfj_ascii_hex_to_value(char ch)
	{
		if (cfj_ascii_is_digit(ch)) {
			return ch - '0';
		}

		if (cfj_ascii_is_xdigit_lower(ch)) {
			return ch - 'a' + 10;
		}

		if (cfj_ascii_is_xdigit_upper(ch)) {
			return ch - 'A' + 10;
		}

		return -1;
	}

	cfj_static_inline bool cfj_ascii_digit_to_u8(char ch, uint8_t* value)
	{
		int result;

		if (value == NULL) {
			return false;
		}

		result = cfj_ascii_digit_to_value(ch);

		if (result < 0) {
			*value = 0u;
			return false;
		}

		*value = (uint8_t)result;

		return true;
	}

	cfj_static_inline bool cfj_ascii_hex_to_u8(char ch, uint8_t* value)
	{
		int result;

		if (value == NULL) {
			return false;
		}

		result = cfj_ascii_hex_to_value(ch);

		if (result < 0) {
			*value = 0u;
			return false;
		}

		*value = (uint8_t)result;

		return true;
	}

	cfj_static_inline char cfj_ascii_nibble_to_hex_lower(uint8_t value)
	{
		return "0123456789abcdef"[value & 0x0Fu];
	}

	cfj_static_inline char cfj_ascii_nibble_to_hex_upper(uint8_t value)
	{
		return "0123456789ABCDEF"[value & 0x0Fu];
	}


#ifndef ascii_is_digit
#define ascii_is_digit                 cfj_ascii_is_digit
#endif

#ifndef ascii_is_xdigit
#define ascii_is_xdigit                cfj_ascii_is_xdigit
#endif

#ifndef ascii_hex_to_value
#define ascii_hex_to_value             cfj_ascii_hex_to_value
#endif

#ifndef ascii_hex_to_u8
#define ascii_hex_to_u8                cfj_ascii_hex_to_u8
#endif

#ifndef ascii_nibble_to_hex_lower
#define ascii_nibble_to_hex_lower      cfj_ascii_nibble_to_hex_lower
#endif

#ifndef ascii_nibble_to_hex_upper
#define ascii_nibble_to_hex_upper      cfj_ascii_nibble_to_hex_upper
#endif


#ifdef __cplusplus
}
#endif

#endif /* CFJ_ASCII_CHAR_H */



