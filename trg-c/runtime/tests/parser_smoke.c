#include "trg_parser.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void) {
    const char source[]="2 + 3 * (4 - 1) ^ 2\n";
    trg_token tokens[64]; size_t count=0;
    trg_diagnostic diagnostic; trg_arena arena; trg_parser parser;
    assert(trg_lex(source,strlen(source),tokens,64,&count,"expr.trg",&diagnostic));
    assert(trg_arena_init(&arena,1024,NULL));
    assert(trg_parser_init(&parser,source,tokens,count,&arena,"expr.trg",&diagnostic));
    trg_expr *expr=NULL;
    assert(trg_parse_expression(&parser,&expr));
    assert(expr && expr->kind==TRG_EXPR_BINARY && expr->operation==TRG_TOKEN_PLUS);
    assert(expr->right->kind==TRG_EXPR_BINARY && expr->right->operation==TRG_TOKEN_STAR);
    assert(expr->right->right->kind==TRG_EXPR_BINARY &&
           expr->right->right->operation==TRG_TOKEN_CARET);
    trg_arena_destroy(&arena);
    {
        const char bad[]="1 + * 2";
        assert(trg_lex(bad,strlen(bad),tokens,64,&count,"bad-expr.trg",&diagnostic));
        assert(trg_arena_init(&arena,256,NULL));
        assert(trg_parser_init(&parser,bad,tokens,count,&arena,"bad-expr.trg",&diagnostic));
        assert(!trg_parse_expression(&parser,&expr));
        assert(diagnostic.code==TRG_ERROR_SYNTAX);
        trg_arena_destroy(&arena);
    }
    {
        const char logical[]="not false and true or false";
        assert(trg_lex(logical,strlen(logical),tokens,64,&count,"logical.trg",&diagnostic));
        assert(trg_arena_init(&arena,512,NULL));
        assert(trg_parser_init(&parser,logical,tokens,count,&arena,"logical.trg",&diagnostic));
        assert(trg_parse_expression(&parser,&expr));
        assert(expr->kind==TRG_EXPR_BINARY && expr->operation==TRG_TOKEN_OR);
        assert(expr->left->kind==TRG_EXPR_BINARY && expr->left->operation==TRG_TOKEN_AND);
        assert(expr->left->left->kind==TRG_EXPR_UNARY &&
               expr->left->left->operation==TRG_TOKEN_BANG);
        trg_arena_destroy(&arena);
    }
    puts("TRG C expression parser tests passed.");
    return 0;
}
