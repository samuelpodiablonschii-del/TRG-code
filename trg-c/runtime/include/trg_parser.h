#ifndef TRG_PARSER_H
#define TRG_PARSER_H
#include "trg_frontend.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef enum trg_expr_kind {
    TRG_EXPR_NUMBER, TRG_EXPR_STRING, TRG_EXPR_IDENTIFIER,
    TRG_EXPR_UNARY, TRG_EXPR_BINARY
} trg_expr_kind;

typedef struct trg_expr trg_expr;
struct trg_expr {
    trg_expr_kind kind;
    trg_token_kind operation;
    trg_token token;
    trg_expr *left;
    trg_expr *right;
};

typedef struct trg_parser {
    const char *source;
    const trg_token *tokens;
    size_t token_count;
    size_t current;
    trg_arena *arena;
    const char *source_name;
    trg_diagnostic *diagnostic;
} trg_parser;

/* Initializes a parser over an existing token stream and caller-owned arena. */
bool trg_parser_init(trg_parser *parser, const char *source,
                     const trg_token *tokens, size_t token_count,
                     trg_arena *arena, const char *source_name,
                     trg_diagnostic *diagnostic);
/*
 * Parses one expression using precedence climbing. Stops before newline,
 * comma, right parenthesis, or EOF. AST nodes are owned by the supplied arena.
 */
bool trg_parse_expression(trg_parser *parser, trg_expr **expression);
const char *trg_expr_kind_name(trg_expr_kind kind);

#ifdef __cplusplus
}
#endif
#endif
