#ifndef TRG_PARSER_H
#define TRG_PARSER_H
#include "trg_frontend.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef enum trg_expr_kind {
    TRG_EXPR_NUMBER, TRG_EXPR_STRING, TRG_EXPR_IDENTIFIER,
    TRG_EXPR_UNARY, TRG_EXPR_BINARY, TRG_EXPR_GROUP,
    TRG_EXPR_CALL, TRG_EXPR_MEMBER, TRG_EXPR_SEQUENCE
} trg_expr_kind;

typedef struct trg_expr trg_expr;
struct trg_expr {
    trg_expr_kind kind;
    trg_token_kind operation;
    trg_token token;
    trg_expr *left;
    trg_expr *right;
    trg_expr **arguments;
    size_t argument_count;
};

typedef enum trg_stmt_kind {
    TRG_STMT_GENERIC, TRG_STMT_DECLARATION, TRG_STMT_ASSIGNMENT,
    TRG_STMT_COMMAND, TRG_STMT_IF, TRG_STMT_LOOP, TRG_STMT_FUNCTION,
    TRG_STMT_RETURN, TRG_STMT_IMPORT, TRG_STMT_TRY, TRG_STMT_CATCH,
    TRG_STMT_BLOCK
} trg_stmt_kind;

typedef struct trg_stmt trg_stmt;
struct trg_stmt {
    trg_stmt_kind kind;
    size_t first_token;
    size_t token_count;
    trg_token keyword;
    trg_expr *expression; /* Parsed condition/value where the statement has one. */
    trg_stmt *body;
    trg_stmt *alternate;
    trg_stmt *next;
    bool has_body;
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

bool trg_parser_init(trg_parser *parser, const char *source,
                     const trg_token *tokens, size_t token_count,
                     trg_arena *arena, const char *source_name,
                     trg_diagnostic *diagnostic);
bool trg_parse_expression(trg_parser *parser, trg_expr **expression);
/* Parses all statements into arena-owned nodes. Header token spans are retained
   verbatim for generic commands; recognized declarations, assignments, returns,
   and control conditions also receive expression ASTs. Parenthesized blocks may
   open on the header line or the following line. Else-if/else and catch clauses
   attach to the preceding if/try node. */
bool trg_parse_program(trg_parser *parser, trg_stmt **statements);
/* Error-tolerant parse. Returns true when input was scanned to EOF;
   diagnostics receives recoverable syntax errors up to its capacity. Nested
   blocks are skipped as balanced units after a syntax error. diagnostic_count
   reports the total number of errors, which may exceed diagnostic_capacity. */
bool trg_parse_program_recover(trg_parser *parser, trg_stmt **statements,
                               trg_diagnostic *diagnostics,
                               size_t diagnostic_capacity,
                               size_t *diagnostic_count);
const char *trg_expr_kind_name(trg_expr_kind kind);
const char *trg_stmt_kind_name(trg_stmt_kind kind);
const char *trg_stmt_keyword(const trg_parser *parser, const trg_stmt *statement,
                             char *buffer, size_t buffer_size);
#ifdef __cplusplus
}
#endif
#endif
