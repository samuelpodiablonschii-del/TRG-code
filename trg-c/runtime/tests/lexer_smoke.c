#include "trg_frontend.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void) {
    const char source[] =
        "var score = 12.5e+2 // comment\n"
        "word name = \"Ada > Grace\"\n"
        "if score >= 10 && !false (\n"
        "  say name / score\n"
        ")\n";
    trg_token tokens[128];
    size_t count = 0;
    trg_diagnostic diagnostic;
    assert(trg_lex(source, strlen(source), tokens, 128, &count,
                   "lexer-smoke.trg", &diagnostic));
    assert(count > 20);
    assert(tokens[count - 1].kind == TRG_TOKEN_EOF);
    assert(tokens[0].kind == TRG_TOKEN_IDENTIFIER);
    assert(trg_token_text_equals(source, &tokens[0], "var"));

    {
        const char bad[] = "say \"unfinished";
        assert(!trg_lex(bad, strlen(bad), tokens, 128, &count,
                        "bad.trg", &diagnostic));
        assert(diagnostic.code == TRG_ERROR_SYNTAX);
        assert(diagnostic.line == 1);
    }
    {
        const char small[] = "a b c";
        assert(!trg_lex(small, strlen(small), tokens, 2, &count,
                        "capacity.trg", &diagnostic));
        assert(diagnostic.code == TRG_ERROR_OVERFLOW);
    }
    puts("TRG C lexer tests passed.");
    return 0;
}
