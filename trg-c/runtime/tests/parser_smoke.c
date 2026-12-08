#include "trg_parser.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static bool parse_source(const char *source, trg_stmt **program,
                         trg_arena *arena, trg_token *tokens,
                         size_t capacity, trg_diagnostic *diagnostic,
                         trg_parser *parser) {
    size_t count=0;
    if(!trg_lex(source,strlen(source),tokens,capacity,&count,"parser-smoke.trg",diagnostic))return false;
    if(!trg_arena_init(arena,8192,NULL))return false;
    if(!trg_parser_init(parser,source,tokens,count,arena,"parser-smoke.trg",diagnostic))return false;
    return trg_parse_program(parser,program);
}
int main(void) {
    const char *source =
      "var score = 10\n"
      "word player = \"Sam\"\n"
      "list values = 1, 2, 3\n"
      "code script = say \"lebleb\"\n"
      "ask answer / Type a value:\n"
      "add (all)\n"
      "score = score + 5\n"
      "say \"score=\" score\n"
      "if (score + 1) > 10 (\n"
      "  say player\n"
      ")\n"
      "else if score = 15 (\n"
      "  say \"second branch\"\n"
      ")\n"
      "else (\n"
      "  say \"fallback\"\n"
      ")\n"
      "DEFINE add_bonus amount (\n"
      "  NUM local = 2\n"
      "  RETURN amount + local\n"
      ")\n"
      "for each item in values (\n"
      "  increase score item\n"
      ")\n"
      "try (\n"
      "  call_something\n"
      ")\n"
      "catch problem (\n"
      "  say problem\n"
      ")\n"
      "import \"module.trg\" as math\n"
      "style my-style\n"
      "(\n"
      "  label \"hello\"\n"
      "  x 7\n"
      ")\n"
      "if true\n"
      "(\n"
      "  say \"multiline opener\"\n"
      ")\n";
    trg_token tokens[512];trg_diagnostic d;trg_arena arena;trg_parser parser;trg_stmt *program=NULL;
    assert(parse_source(source,&program,&arena,tokens,512,&d,&parser));
    assert(program && program->kind==TRG_STMT_DECLARATION);
    assert(program->next && program->next->kind==TRG_STMT_DECLARATION);
    assert(program->next->next && program->next->next->kind==TRG_STMT_DECLARATION);
    assert(program->next->next->expression);
    assert(program->next->next->expression->kind==TRG_EXPR_SEQUENCE);
    assert(program->next->next->expression->argument_count==3);

    {
        trg_stmt *conditional=program;
        while(conditional && conditional->kind!=TRG_STMT_IF)conditional=conditional->next;
        assert(conditional && conditional->expression && conditional->body);
        assert(conditional->alternate && conditional->alternate->kind==TRG_STMT_IF);
        assert(conditional->alternate->alternate &&
               conditional->alternate->alternate->kind==TRG_STMT_BLOCK);
    }
    {
        const char bad[]="if true (\n say \"missing close\"\n";
        trg_token bad_tokens[64];trg_diagnostic bad_d;trg_arena bad_arena;trg_parser bad_parser;trg_stmt *bad_program=NULL;
        assert(!parse_source(bad,&bad_program,&bad_arena,bad_tokens,64,&bad_d,&bad_parser));
        assert(bad_d.code==TRG_ERROR_SYNTAX);
        trg_arena_destroy(&bad_arena);
    }
    {
        const char bad[]="if (\n say \"missing condition\"\n)\n";
        trg_token bad_tokens[64];trg_diagnostic bad_d;trg_arena bad_arena;trg_parser bad_parser;trg_stmt *bad_program=NULL;
        assert(!parse_source(bad,&bad_program,&bad_arena,bad_tokens,64,&bad_d,&bad_parser));
        assert(bad_d.code==TRG_ERROR_SYNTAX);
        trg_arena_destroy(&bad_arena);
    }
    {
        const char expr_source[]="math.multiply(3, 4) + 2 * 3 ^ 2 ^ 2\n";
        trg_token expr_tokens[64];size_t count=0;trg_diagnostic expr_d;trg_arena expr_arena;trg_parser expr_parser;trg_expr *expr=NULL;
        assert(trg_lex(expr_source,strlen(expr_source),expr_tokens,64,&count,"expr.trg",&expr_d));
        assert(trg_arena_init(&expr_arena,2048,NULL));
        assert(trg_parser_init(&expr_parser,expr_source,expr_tokens,count,&expr_arena,"expr.trg",&expr_d));
        assert(trg_parse_expression(&expr_parser,&expr));
        assert(expr->kind==TRG_EXPR_BINARY && expr->operation==TRG_TOKEN_PLUS);
        assert(expr->left->kind==TRG_EXPR_CALL);
        assert(expr->left->left->kind==TRG_EXPR_MEMBER);
        assert(expr->right->kind==TRG_EXPR_BINARY && expr->right->operation==TRG_TOKEN_STAR);
        assert(expr->right->right->kind==TRG_EXPR_BINARY && expr->right->right->operation==TRG_TOKEN_CARET);
        assert(expr->right->right->right->kind==TRG_EXPR_BINARY);
        trg_arena_destroy(&expr_arena);
    }
    {
        const char logical_source[]="NOT false AND true OR false\\n";
        trg_token logical_tokens[32];size_t count=0;trg_diagnostic logical_d;trg_arena logical_arena;trg_parser logical_parser;trg_expr *logical=NULL;
        assert(trg_lex(logical_source,strlen(logical_source),logical_tokens,32,&count,"logical.trg",&logical_d));
        assert(trg_arena_init(&logical_arena,1024,NULL));
        assert(trg_parser_init(&logical_parser,logical_source,logical_tokens,count,&logical_arena,"logical.trg",&logical_d));
        assert(trg_parse_expression(&logical_parser,&logical));
        assert(logical->kind==TRG_EXPR_BINARY&&logical->operation==TRG_TOKEN_OR);
        assert(logical->left->kind==TRG_EXPR_BINARY&&logical->left->operation==TRG_TOKEN_AND);
        assert(logical->left->left->kind==TRG_EXPR_UNARY&&logical->left->left->operation==TRG_TOKEN_BANG);
        trg_arena_destroy(&logical_arena);
    }
    {
        const char recover_source[]=
          "num broken =\n"
          "num good = 5\n"
          "if true\n"
          "(\n"
          "  num also_broken =\n"
          ")\n"
          "say \"recovered\"\n";
        trg_token recover_tokens[128];trg_diagnostic primary,recovered[8];
        trg_arena recover_arena;trg_parser recover_parser;trg_stmt *recovered_program=NULL;
        size_t recovered_count=0,count=0;
        assert(trg_lex(recover_source,strlen(recover_source),recover_tokens,128,&count,"recover.trg",&primary));
        assert(trg_arena_init(&recover_arena,4096,NULL));
        assert(trg_parser_init(&recover_parser,recover_source,recover_tokens,count,&recover_arena,"recover.trg",&primary));
        assert(trg_parse_program_recover(&recover_parser,&recovered_program,recovered,8,&recovered_count));
        assert(recovered_count==2);
        assert(recovered_program&&recovered_program->kind==TRG_STMT_DECLARATION);
        assert(recovered_program->next&&recovered_program->next->kind==TRG_STMT_IF);
        assert(recovered_program->next->next&&recovered_program->next->next->kind==TRG_STMT_COMMAND);
        trg_arena_destroy(&recover_arena);
    }
    trg_arena_destroy(&arena);
    puts("TRG C statement and expression parser tests passed.");
    return 0;
}
