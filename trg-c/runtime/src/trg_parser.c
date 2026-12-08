#include "trg_parser.h"
#include <stdlib.h>

static const trg_token *current(const trg_parser *p) {
    return p->current < p->token_count ? &p->tokens[p->current] : NULL;
}
static bool match(trg_parser *p, trg_token_kind kind) {
    const trg_token *t = current(p);
    if (!t || t->kind != kind) return false;
    p->current++;
    return true;
}
static bool parser_error(trg_parser *p, const char *message) {
    const trg_token *t = current(p);
    trg_diagnostic_set(p->diagnostic, TRG_ERROR_SYNTAX, p->source_name,
                       t ? t->line : 1, t ? t->column : 1, message);
    return false;
}
bool trg_parser_init(trg_parser *p, const char *source,
                     const trg_token *tokens, size_t token_count,
                     trg_arena *arena, const char *source_name,
                     trg_diagnostic *diagnostic) {
    if (!p || !source || !tokens || !token_count || !arena)
        return false;
    p->source=source; p->tokens=tokens; p->token_count=token_count;
    p->current=0; p->arena=arena; p->source_name=source_name;
    p->diagnostic=diagnostic;
    return true;
}
static trg_expr *node(trg_parser *p, trg_expr_kind kind, const trg_token *token) {
    trg_expr *n=(trg_expr *)trg_arena_alloc(p->arena,sizeof(*n),_Alignof(trg_expr));
    if (!n) { trg_diagnostic_set(p->diagnostic,TRG_ERROR_OUT_OF_MEMORY,
        p->source_name,token?token->line:1,token?token->column:1,
        "unable to allocate expression node"); return NULL; }
    n->kind=kind; n->operation=TRG_TOKEN_EOF;
    n->token=token?*token:(trg_token){TRG_TOKEN_EOF,0,0,1,1};
    n->left=NULL; n->right=NULL; return n;
}
static trg_token_kind operator_kind(const trg_parser *p, const trg_token *t) {
    if (!t) return TRG_TOKEN_EOF;
    if (t->kind==TRG_TOKEN_IDENTIFIER && trg_token_text_equals(p->source,t,"and")) return TRG_TOKEN_AND;
    if (t->kind==TRG_TOKEN_IDENTIFIER && trg_token_text_equals(p->source,t,"or")) return TRG_TOKEN_OR;
    if (t->kind==TRG_TOKEN_IDENTIFIER && trg_token_text_equals(p->source,t,"not")) return TRG_TOKEN_BANG;
    return t->kind;
}
static int precedence(trg_token_kind k) {
    switch(k) {
        case TRG_TOKEN_OR: return 1;
        case TRG_TOKEN_AND: return 2;
        case TRG_TOKEN_EQUAL: case TRG_TOKEN_EQUAL_EQUAL:
        case TRG_TOKEN_BANG_EQUAL: case TRG_TOKEN_LESS:
        case TRG_TOKEN_LESS_EQUAL: case TRG_TOKEN_GREATER:
        case TRG_TOKEN_GREATER_EQUAL: return 3;
        case TRG_TOKEN_PLUS: case TRG_TOKEN_MINUS: return 4;
        case TRG_TOKEN_STAR: case TRG_TOKEN_SLASH: case TRG_TOKEN_PERCENT: return 5;
        case TRG_TOKEN_CARET: return 6;
        default: return 0;
    }
}
static bool parse_precedence(trg_parser *p, int minimum, trg_expr **out);
static bool parse_primary(trg_parser *p, trg_expr **out) {
    const trg_token *t=current(p);
    if (!t) return parser_error(p,"unexpected end of token stream");
    if (t->kind==TRG_TOKEN_NUMBER || t->kind==TRG_TOKEN_STRING ||
        t->kind==TRG_TOKEN_IDENTIFIER) {
        p->current++;
        *out=node(p,t->kind==TRG_TOKEN_NUMBER?TRG_EXPR_NUMBER:
            t->kind==TRG_TOKEN_STRING?TRG_EXPR_STRING:TRG_EXPR_IDENTIFIER,t);
        return *out!=NULL;
    }
    if (match(p,TRG_TOKEN_MINUS) || match(p,TRG_TOKEN_BANG) ||
        (t->kind==TRG_TOKEN_IDENTIFIER && trg_token_text_equals(p->source,t,"not") && (p->current++,true))) {
        trg_token op=p->tokens[p->current-1];
        if (trg_token_text_equals(p->source,&op,"not")) op.kind=TRG_TOKEN_BANG;
        trg_expr *right=NULL;
        if (!parse_precedence(p,7,&right)) return false;
        *out=node(p,TRG_EXPR_UNARY,&op);
        if (!*out) return false;
        (*out)->operation=op.kind; (*out)->right=right; return true;
    }
    if (match(p,TRG_TOKEN_LEFT_PAREN)) {
        if (!parse_precedence(p,1,out)) return false;
        if (!match(p,TRG_TOKEN_RIGHT_PAREN))
            return parser_error(p,"expected ')' after grouped expression");
        return true;
    }
    return parser_error(p,"expected expression");
}
static bool parse_precedence(trg_parser *p, int minimum, trg_expr **out) {
    trg_expr *left=NULL;
    if (!parse_primary(p,&left)) return false;
    for (;;) {
        const trg_token *op=current(p);
        trg_token_kind op_kind=operator_kind(p,op);
        int prec=precedence(op_kind);
        if (prec<minimum) break;
        trg_token operation=*op; operation.kind=op_kind; p->current++;
        trg_expr *right=NULL;
        /* Exponentiation is right-associative; other binary operators are left-associative. */
        if (!parse_precedence(p,prec+(operation.kind==TRG_TOKEN_CARET?0:1),&right))
            return false;
        trg_expr *combined=node(p,TRG_EXPR_BINARY,&operation);
        if (!combined) return false;
        combined->operation=operation.kind;
        combined->left=left; combined->right=right; left=combined;
    }
    *out=left; return true;
}
bool trg_parse_expression(trg_parser *p, trg_expr **expression) {
    if (!p || !expression) return false;
    *expression=NULL;
    return parse_precedence(p,1,expression);
}
const char *trg_expr_kind_name(trg_expr_kind kind) {
    static const char *names[]={"number","string","identifier","unary","binary"};
    return (unsigned)kind<sizeof(names)/sizeof(names[0])?names[kind]:"invalid";
}
