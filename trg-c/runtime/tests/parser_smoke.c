#include "trg_parser.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static void parse_ok(const char *source){
    trg_token tokens[512];size_t count=0;trg_diagnostic d;trg_arena a;trg_parser p;trg_stmt *program=NULL;
    assert(trg_lex(source,strlen(source),tokens,512,&count,"program.trg",&d));
    assert(trg_arena_init(&a,4096,NULL));
    assert(trg_parser_init(&p,source,tokens,count,&a,"program.trg",&d));
    if(!trg_parse_program(&p,&program)){fprintf(stderr,"parse error %zu:%zu %s\n",d.line,d.column,d.message);}
    assert(program!=NULL);trg_arena_destroy(&a);
}
int main(void){
    const char *program=
      "var score = 10\n"
      "word player = \"Sam\"\n"
      "score = score + 5\n"
      "say \"score=\" score\n"
      "if (score + 1) > 10 (\n"
      "  say player\n"
      ")\n"
      "else (\n"
      "  say \"no\"\n"
      ")\n"
      "define add_bonus amount (\n"
      "  num local = 2\n"
      "  return amount + local\n"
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
      "if false (\n say \"first\"\n)\n"
      "else if true (\n say \"second\"\n)\n"
      "else (\n say \"third\"\n)\n"
      "style my-style\n(\n label \"hello\"\n x 7\n)\n"
      "DEFINE mixed_case (\n NUM local_value = 41\n RETURN local_value\n)\n"\n      "if true\n(\n say \"multiline opener\"\n)\n";
    parse_ok(program);
    {
      const char bad[]="if true (\n say \"missing close\"\n";
      trg_token tokens[64];size_t count=0;trg_diagnostic d;trg_arena a;trg_parser p;trg_stmt *s=NULL;
      assert(trg_lex(bad,strlen(bad),tokens,64,&count,"bad.trg",&d));
      assert(trg_arena_init(&a,512,NULL));assert(trg_parser_init(&p,bad,tokens,count,&a,"bad.trg",&d));
      assert(!trg_parse_program(&p,&s));assert(d.code==TRG_ERROR_SYNTAX);trg_arena_destroy(&a);
    }
    {
      const char source[]="num total = 2 + 3 * 4\nif total >= 14 and not false (\n say total\n)\n";
      trg_token tokens[128];size_t count=0;trg_diagnostic d;trg_arena a;trg_parser p;trg_stmt *stmts=NULL;
      assert(trg_lex(source,strlen(source),tokens,128,&count,"expr-stmt.trg",&d));
      assert(trg_arena_init(&a,2048,NULL));assert(trg_parser_init(&p,source,tokens,count,&a,"expr-stmt.trg",&d));
      assert(trg_parse_program(&p,&stmts));assert(stmts&&stmts->kind==TRG_STMT_DECLARATION);
      assert(stmts->expression&&stmts->expression->kind==TRG_EXPR_BINARY);
      assert(stmts->next&&stmts->next->kind==TRG_STMT_IF&&stmts->next->expression);
      assert(stmts->next->body&&stmts->next->body->kind==TRG_STMT_COMMAND);
      trg_arena_destroy(&a);
    }
    {
      const char bad[]="if (\n say \"missing condition\"\n)\n";
      trg_token tokens[64];size_t count=0;trg_diagnostic d;trg_arena a;trg_parser p;trg_stmt *stmts=NULL;
      assert(trg_lex(bad,strlen(bad),tokens,64,&count,"bad-condition.trg",&d));
      assert(trg_arena_init(&a,512,NULL));assert(trg_parser_init(&p,bad,tokens,count,&a,"bad-condition.trg",&d));
      assert(!trg_parse_program(&p,&stmts));assert(d.code==TRG_ERROR_SYNTAX);trg_arena_destroy(&a);
    }
    puts("TRG C statement parser tests passed.");return 0;
}
