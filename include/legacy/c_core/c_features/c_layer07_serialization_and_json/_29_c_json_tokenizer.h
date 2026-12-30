#ifndef _29_C_JSON_TOKENIZER_H_
#define _29_C_JSON_TOKENIZER_H_

#include "_26_c_serialize_base.h"
#include "_14_c_error_handling.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

/*──────────────────────────────────────────────────────────────────────────────*/
/* Token kinds                                                                 */
/*──────────────────────────────────────────────────────────────────────────────*/

typedef enum json_token_kind_t {
    JSON_TOKEN_NONE = 0,
    JSON_TOKEN_LBRACE,    /* { */
    JSON_TOKEN_RBRACE,    /* } */
    JSON_TOKEN_LBRACKET,  /* [ */
    JSON_TOKEN_RBRACKET,  /* ] */
    JSON_TOKEN_COMMA,     /* , */
    JSON_TOKEN_COLON,     /* : */

    JSON_TOKEN_STRING,
    JSON_TOKEN_NUMBER,
    JSON_TOKEN_TRUE,
    JSON_TOKEN_FALSE,
    JSON_TOKEN_NULL,
    JSON_TOKEN_EOF,
    JSON_TOKEN_INVALID
} json_token_kind_t;


/*──────────────────────────────────────────────────────────────────────────────*/
/* Token structure                                                              */
/*──────────────────────────────────────────────────────────────────────────────*/

typedef struct json_token_t {
    json_token_kind_t kind;
    const char* start;
    size_t      length;

    size_t      line;
    size_t      column;
} json_token_t;


/*──────────────────────────────────────────────────────────────────────────────*/
/* Tokenizer structure                                                          */
/*──────────────────────────────────────────────────────────────────────────────*/

typedef struct json_tokenizer_t {
    const char* input;
    size_t      length;
    size_t      pos;

    size_t      line;
    size_t      column;

    int         allow_comments;
    int         allow_trailing_commas;
} json_tokenizer_t;


/*──────────────────────────────────────────────────────────────────────────────*/
/* internal helpers                                                             */
/*──────────────────────────────────────────────────────────────────────────────*/

static inline int _jt_peek(const json_tokenizer_t* t)
{
    if (t->pos >= t->length)
        return EOF;
    return (unsigned char)t->input[t->pos];
}

static inline int _jt_advance(json_tokenizer_t* t)
{
    if (t->pos >= t->length)
        return EOF;

    unsigned char c = (unsigned char)t->input[t->pos++];
    if (c == '\n') {
        t->line++;
        t->column = 1;
    } else {
        t->column++;
    }

    return c;
}

static inline void _jt_skip_ws(json_tokenizer_t* t)
{
    while (t->pos < t->length)
    {
        unsigned char c = (unsigned char)t->input[t->pos];

        if (isspace(c)) {
            _jt_advance(t);
            continue;
        }

        /* skip comments if allowed */
        if (t->allow_comments && c == '/')
        {
            if (t->pos + 1 < t->length && t->input[t->pos + 1] == '/')
            {
                t->pos += 2;
                while (t->pos < t->length && t->input[t->pos] != '\n')
                    t->pos++;
                continue;
            }
            if (t->pos + 1 < t->length && t->input[t->pos + 1] == '*')
            {
                t->pos += 2;
                while (t->pos + 1 < t->length &&
                       !(t->input[t->pos] == '*' &&
                         t->input[t->pos + 1] == '/'))
                    _jt_advance(t);
                if (t->pos + 1 < t->length)
                    t->pos += 2;
                continue;
            }
        }

        break; /* stop */
    }
}


/*──────────────────────────────────────────────────────────────────────────────*/
/* string parsing                                                               */
/*──────────────────────────────────────────────────────────────────────────────*/

static error_t _jt_parse_string(json_tokenizer_t* t, json_token_t* tok)
{
    size_t start_pos = t->pos;
    size_t start_col = t->column;

    _jt_advance(t); /* skip '"' */

    size_t str_start = t->pos;

    while (t->pos < t->length)
    {
        unsigned char c = (unsigned char)_jt_advance(t);

        if (c == '"') {
            tok->kind = JSON_TOKEN_STRING;
            tok->start = t->input + str_start;
            tok->length = (t->pos - 1) - str_start;
            tok->line = t->line;
            tok->column = start_col;
            return ERROR_OK;
        }
        if (c == '\\')
        {
            /* escape sequence */
            int esc = _jt_peek(t);
            if (esc == EOF)
                return ERROR_SERIALIZE_UNTERMINATED_STRING;
            _jt_advance(t);

            if (esc == 'u')
            {
                for (int i = 0; i < 4; ++i)
                {
                    if (!isxdigit(_jt_peek(t)))
                        return ERROR_SERIALIZE_INVALID_ESCAPE;
                    _jt_advance(t);
                }
            }
        }
        else if (c < 0x20)
        {
            return ERROR_SERIALIZE_INVALID_CHAR;
        }
    }

    return ERROR_SERIALIZE_UNTERMINATED_STRING;
}


/*──────────────────────────────────────────────────────────────────────────────*/
/* number parsing                                                               */
/*──────────────────────────────────────────────────────────────────────────────*/

static error_t _jt_parse_number(json_tokenizer_t* t, json_token_t* tok)
{
    size_t start = t->pos;
    size_t start_col = t->column;

    if (_jt_peek(t) == '-')
        _jt_advance(t);

    while (isdigit(_jt_peek(t)))
        _jt_advance(t);

    if (_jt_peek(t) == '.')
    {
        _jt_advance(t);
        while (isdigit(_jt_peek(t)))
            _jt_advance(t);
    }

    if (_jt_peek(t) == 'e' || _jt_peek(t) == 'E')
    {
        _jt_advance(t);
        if (_jt_peek(t) == '+' || _jt_peek(t) == '-')
            _jt_advance(t);
        if (!isdigit(_jt_peek(t)))
            return ERROR_SERIALIZE_INVALID_NUMBER;
        while (isdigit(_jt_peek(t)))
            _jt_advance(t);
    }

    tok->kind = JSON_TOKEN_NUMBER;
    tok->start = t->input + start;
    tok->length = t->pos - start;
    tok->line = t->line;
    tok->column = start_col;
    return ERROR_OK;
}


/*──────────────────────────────────────────────────────────────────────────────*/
/* keyword parsing                                                              */
/*──────────────────────────────────────────────────────────────────────────────*/

static int _jt_match_keyword(json_tokenizer_t* t,
                             const char* word,
                             json_token_kind_t kind)
{
    size_t wlen = strlen(word);
    if (t->pos + wlen > t->length)
        return 0;
    if (strncmp(t->input + t->pos, word, wlen) != 0)
        return 0;
    t->pos += wlen;
    t->column += wlen;
    return (int)kind;
}


/*──────────────────────────────────────────────────────────────────────────────*/
/* main next()                                                                  */
/*──────────────────────────────────────────────────────────────────────────────*/

static error_t json_tokenizer_next(json_tokenizer_t* t, json_token_t* tok)
{
    _jt_skip_ws(t);

    tok->kind = JSON_TOKEN_NONE;
    tok->start = NULL;
    tok->length = 0;
    tok->line = t->line;
    tok->column = t->column;

    int c = _jt_peek(t);

    if (c == EOF)
    {
        tok->kind = JSON_TOKEN_EOF;
        return ERROR_OK;
    }

    switch (c)
    {
        case '{': _jt_advance(t); tok->kind = JSON_TOKEN_LBRACE; break;
        case '}': _jt_advance(t); tok->kind = JSON_TOKEN_RBRACE; break;
        case '[': _jt_advance(t); tok->kind = JSON_TOKEN_LBRACKET; break;
        case ']': _jt_advance(t); tok->kind = JSON_TOKEN_RBRACKET; break;
        case ',': _jt_advance(t); tok->kind = JSON_TOKEN_COMMA; break;
        case ':': _jt_advance(t); tok->kind = JSON_TOKEN_COLON; break;

        case '"':
            return _jt_parse_string(t, tok);

        case '-':
        case '0': case '1': case '2': case '3':
        case '4': case '5': case '6': case '7':
        case '8': case '9':
            return _jt_parse_number(t, tok);

        default:
        {
            int kw = 0;
            if ((kw = _jt_match_keyword(t, "true", JSON_TOKEN_TRUE)))
                tok->kind = (json_token_kind_t)kw;
            else if ((kw = _jt_match_keyword(t, "false", JSON_TOKEN_FALSE)))
                tok->kind = (json_token_kind_t)kw;
            else if ((kw = _jt_match_keyword(t, "null", JSON_TOKEN_NULL)))
                tok->kind = (json_token_kind_t)kw;
            else
            {
                tok->kind = JSON_TOKEN_INVALID;
                tok->start = t->input + t->pos;
                tok->length = 1;
                return ERROR_SERIALIZE_INVALID_TOKEN;
            }
        }
    }

    tok->start = t->input + (t->pos - 1);
    tok->length = 1;
    tok->line = t->line;
    tok->column = t->column;

    return ERROR_OK;
}


/*──────────────────────────────────────────────────────────────────────────────*/
/* init()                                                                       */
/*──────────────────────────────────────────────────────────────────────────────*/

static inline void json_tokenizer_init(json_tokenizer_t* t,
                                       const char* input,
                                       size_t len,
                                       const serialize_options_t* opt)
{
    t->input  = input;
    t->length = len;
    t->pos    = 0;
    t->line   = 1;
    t->column = 1;

    t->allow_comments       = opt ? opt->allow_comments : 0;
    t->allow_trailing_commas = opt ? opt->allow_trailing_commas : 0;
}

#ifdef __cplusplus
}
#endif

#endif
