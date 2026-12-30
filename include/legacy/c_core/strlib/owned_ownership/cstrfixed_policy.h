//#pragma once
//#ifdef __cplusplus
//extern "C" {
//#endif
//
//
//
//
//#define CSTR_POLICY_NONE(c)  (true)
//
//
//#define CSTR_POLICY_DECIMAL_NUMBER(c) 	((c) >= '0' && (c) <= '9')
//
//
//#define CSTR_POLICY_LOWERCASE_ALPHA(c) 	((c) >= 'a' && (c) <= 'z')
//#define CSTR_POLICY_UPPERCASE_ALPHA(c) 	((c) >= 'A' && (c) <= 'Z')
//#define CSTR_POLICY_ALPHA(c) 			(CSTR_POLICY_LOWERCASE_ALPHA(c) || CSTR_POLICY_UPPERCASE_ALPHA(c))
//
//#define CSTR_POLICY_ALNUM(c)			(CSTR_POLICY_ALPHA(c) || CSTR_POLICY_DECIMAL_NUMBER(c))
//
//#define CSTR_POLICY_PRINTABLE(c) 	((c) >= 32 && (c) <= 126)
//
//#define CSTR_POLICY_AMOUNT(c) 		(CSTR_POLICY_DECIMAL_NUMBER(c) || (c) == '.')
//#define CSTR_POLICY_AMOUNT_WITH_COMMA(c) 		(CSTR_POLICY_AMOUNT(c) || (c) == ',')
//
//
//
//
//
//#ifdef __cplusplus
//}
//#endif















#pragma once
#ifdef __cplusplus
extern "C" {
#endif


#define CSTR_POLICY_NONE(c)  (true)

/* Numeric */

#define CSTR_POLICY_DECIMAL_NUMBER(c)  ((c) >= '0' && (c) <= '9')
#define CSTR_POLICY_BINARY(c)          ((c) == '0' || (c) == '1')


/* Alphabet */

#define CSTR_POLICY_LOWERCASE_ALPHA(c) ((c) >= 'a' && (c) <= 'z')
#define CSTR_POLICY_UPPERCASE_ALPHA(c) ((c) >= 'A' && (c) <= 'Z')
#define CSTR_POLICY_ALPHA(c)           (CSTR_POLICY_LOWERCASE_ALPHA(c) || CSTR_POLICY_UPPERCASE_ALPHA(c))


/* Alphanumeric */

#define CSTR_POLICY_ALNUM(c)           (CSTR_POLICY_ALPHA(c) || CSTR_POLICY_DECIMAL_NUMBER(c))


/* Hexadecimal */

#define CSTR_POLICY_HEX(c) \
    (CSTR_POLICY_DECIMAL_NUMBER(c) || \
    ((c) >= 'A' && (c) <= 'F') || \
    ((c) >= 'a' && (c) <= 'f'))


/* Printable ASCII */

#define CSTR_POLICY_PRINTABLE(c)       ((c) >= 32 && (c) <= 126)


/* Amount */
#define CSTR_POLICY_AMOUNT(c)          CSTR_POLICY_DECIMAL_NUMBER(c)
#define CSTR_POLICY_AMOUNT_FLOATING(c)          (CSTR_POLICY_DECIMAL_NUMBER(c) || (c) == '.')
#define CSTR_POLICY_AMOUNT_FLOATING_WITH_COMMA(c) (CSTR_POLICY_AMOUNT(c) || (c) == ',')


/* Signed number */

#define CSTR_POLICY_SIGNED_NUMBER(c)   (CSTR_POLICY_DECIMAL_NUMBER(c) || (c) == '-' || (c) == '+')


/* Card related */

#define CSTR_POLICY_PAN(c)             (CSTR_POLICY_DECIMAL_NUMBER(c))

#define CSTR_POLICY_EXPIRY(c)          (CSTR_POLICY_DECIMAL_NUMBER(c))   /* YYMM */

#define CSTR_POLICY_CVV(c)             (CSTR_POLICY_DECIMAL_NUMBER(c))


/* Track data */

#define CSTR_POLICY_TRACK2(c) \
    (CSTR_POLICY_DECIMAL_NUMBER(c) || (c) == '=' || (c) == 'D')

#define CSTR_POLICY_TRACK1(c) \
    (CSTR_POLICY_PRINTABLE(c) && (c) != '?')  /* track1 sentinel handled elsewhere */


/* Cardholder name */

#define CSTR_POLICY_CARDHOLDER_NAME(c) \
    (CSTR_POLICY_UPPERCASE_ALPHA(c) || (c) == ' ' || (c) == '/')


/* Base64 */

#define CSTR_POLICY_BASE64(c) \
    (CSTR_POLICY_ALPHA(c) || CSTR_POLICY_DECIMAL_NUMBER(c) || \
    (c) == '+' || (c) == '/' || (c) == '=')


/* BCD */

#define CSTR_POLICY_BCD(c) (CSTR_POLICY_DECIMAL_NUMBER(c))


#ifdef __cplusplus
}
#endif
