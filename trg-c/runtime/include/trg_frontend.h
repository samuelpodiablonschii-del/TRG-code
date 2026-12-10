#ifndef TRG_FRONTEND_H
#define TRG_FRONTEND_H

#include "trg_runtime.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum trg_token_kind {
    TRG_TOKEN_EOF = 0,
    TRG_TOKEN_NEWLINE,
    TRG_TOKEN_IDENTIFIER,
    TRG_TOKEN_NUMBER,
    TRG_TOKEN_STRING,
    TRG_TOKEN_LEFT_PAREN, TRG_TOKEN_RIGHT_PAREN,
    TRG_TOKEN_COMMA, TRG_TOKEN_DOT, TRG_TOKEN_COLON, TRG_TOKEN_SEMICOLON,
    TRG_TOKEN_PLUS, TRG_TOKEN_MINUS, TRG_TOKEN_STAR,
    TRG_TOKEN_SLASH, TRG_TOKEN_PERCENT, TRG_TOKEN_CARET,
    TRG_TOKEN_EQUAL, TRG_TOKEN_EQUAL_EQUAL, TRG_TOKEN_BANG,
    TRG_TOKEN_BANG_EQUAL, TRG_TOKEN_LESS, TRG_TOKEN_LESS_EQUAL,
    TRG_TOKEN_GREATER, TRG_TOKEN_GREATER_EQUAL,
    TRG_TOKEN_AND, TRG_TOKEN_OR, TRG_TOKEN_ARROW
} trg_token_kind;

typedef struct trg_token {
    trg_token_kind kind;
    size_t offset;
    size_t length;
    size_t line;
    size_t column;
} trg_token;

/*
 * Lexes a UTF-8 source buffer without copying token text. Tokens refer to
 * byte ranges in UTF-8 source (line/column positions count bytes). Newlines are retained; comments beginning with //
 * are skipped. The caller supplies token storage and capacity. On success,
 * token_count includes the final EOF token. On failure, diagnostic is set.
 */
bool trg_lex(const char *source, size_t source_length,
             trg_token *tokens, size_t token_capacity, size_t *token_count,
             const char *source_name, trg_diagnostic *diagnostic);

const char *trg_token_kind_name(trg_token_kind kind);
bool trg_token_text_equals(const char *source, const trg_token *token,
                           const char *text);

#ifdef __cplusplus
}
#endif

#endif
