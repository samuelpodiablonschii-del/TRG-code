#include "trg_frontend.h"

#include <ctype.h>
#include <string.h>

typedef struct lexer_state {
    const char *source;
    size_t length, offset, line, column;
    trg_token *tokens;
    size_t capacity, count;
    const char *source_name;
    trg_diagnostic *diagnostic;
} lexer_state;

static char peek(const lexer_state *s, size_t ahead) {
    return ahead < s->length - s->offset ? s->source[s->offset + ahead] : '\0';
}
static char advance(lexer_state *s) {
    char c = peek(s, 0);
    if (s->offset < s->length) s->offset++;
    if (c == '\n') { s->line++; s->column = 1; }
    else s->column++;
    return c;
}
static bool emit(lexer_state *s, trg_token_kind kind, size_t start,
                 size_t line, size_t column) {
    if (s->count >= s->capacity) {
        trg_diagnostic_set(s->diagnostic, TRG_ERROR_OVERFLOW, s->source_name,
                           line, column, "token buffer capacity exceeded");
        return false;
    }
    s->tokens[s->count++] = (trg_token){kind, start, s->offset - start, line, column};
    return true;
}
static bool fail(lexer_state *s, size_t line, size_t column, const char *message) {
    trg_diagnostic_set(s->diagnostic, TRG_ERROR_SYNTAX, s->source_name,
                       line, column, message);
    return false;
}
static bool identifier_start(unsigned char c) {
    return isalpha(c) || c == '_' || c >= 0x80;
}
static bool identifier_part(unsigned char c) {
    return isalnum(c) || c == '_' || c >= 0x80;
}
static bool lex_string(lexer_state *s, size_t start, size_t line, size_t column) {
    char quote = s->source[start];
    advance(s);
    while (s->offset < s->length) {
        char c = advance(s);
        if (c == quote) return emit(s, TRG_TOKEN_STRING, start, line, column);
        if (c == '\\' && s->offset < s->length) {
            advance(s);
        } else if (c == '\n' && quote == '\'') {
            return fail(s, line, column, "newline in single-quoted string");
        }
    }
    return fail(s, line, column, "unterminated string literal");
}

bool trg_lex(const char *source, size_t source_length,
             trg_token *tokens, size_t token_capacity, size_t *token_count,
             const char *source_name, trg_diagnostic *diagnostic) {
    if (token_count) *token_count = 0;
    if (!source || !tokens || !token_count || token_capacity == 0) {
        trg_diagnostic_set(diagnostic, TRG_ERROR_INVALID_ARGUMENT, source_name,
                           1, 1, "invalid lexer arguments");
        return false;
    }
    trg_diagnostic_clear(diagnostic);
    lexer_state s = {source, source_length, 0, 1, 1, tokens,
                     token_capacity, 0, source_name, diagnostic};
    while (s.offset < s.length) {
        unsigned char c = (unsigned char)peek(&s, 0);
        size_t start = s.offset, line = s.line, column = s.column;
        if (c == ' ' || c == '\t' || c == '\r' || c == '\f') { advance(&s); continue; }
        if (c == '\n') { advance(&s); if (!emit(&s, TRG_TOKEN_NEWLINE, start, line, column)) return false; continue; }
        if (c == '/' && peek(&s, 1) == '/') {
            while (s.offset < s.length && peek(&s, 0) != '\n') advance(&s);
            continue;
        }
        if (c == '#') {
            advance(&s);
            while (isxdigit((unsigned char)peek(&s, 0))) advance(&s);
            size_t color_length=s.offset-start;
            if(color_length!=7&&color_length!=9)return fail(&s,line,column,"color must use #RRGGBB or #RRGGBBAA");
            if(!emit(&s,TRG_TOKEN_STRING,start,line,column))return false;
            continue;
        }
        if (c == '"' || c == '\'') {
            if (!lex_string(&s, start, line, column)) return false;
            continue;
        }
        if (isdigit(c) || (c == '.' && isdigit((unsigned char)peek(&s, 1)))) {
            bool dot = false;
            if (c == '.') { dot = true; advance(&s); }
            while (isdigit((unsigned char)peek(&s, 0))) advance(&s);
            if (!dot && peek(&s, 0) == '.' && isdigit((unsigned char)peek(&s, 1))) {
                advance(&s); while (isdigit((unsigned char)peek(&s, 0))) advance(&s);
            }
            if (peek(&s, 0) == 'e' || peek(&s, 0) == 'E') {
                size_t save = s.offset, save_col = s.column;
                advance(&s); if (peek(&s, 0) == '+' || peek(&s, 0) == '-') advance(&s);
                if (!isdigit((unsigned char)peek(&s, 0))) {
                    s.offset = save; s.column = save_col;
                } else while (isdigit((unsigned char)peek(&s, 0))) advance(&s);
            }
            if (!emit(&s, TRG_TOKEN_NUMBER, start, line, column)) return false;
            continue;
        }
        if (identifier_start(c)) {
            advance(&s);
            while (identifier_part((unsigned char)peek(&s, 0))) advance(&s);
            if (!emit(&s, TRG_TOKEN_IDENTIFIER, start, line, column)) return false;
            continue;
        }
        advance(&s);
        trg_token_kind kind;
        switch (c) {
            case '(': kind=TRG_TOKEN_LEFT_PAREN; break;
            case ')': kind=TRG_TOKEN_RIGHT_PAREN; break;
            case ',': kind=TRG_TOKEN_COMMA; break;
            case '.': kind=TRG_TOKEN_DOT; break;
            case ':': kind=TRG_TOKEN_COLON; break;
            case ';': kind=TRG_TOKEN_SEMICOLON; break;
            case '+': kind=TRG_TOKEN_PLUS; break;
            case '-': kind=peek(&s,0)=='>' ? (advance(&s),TRG_TOKEN_ARROW) : TRG_TOKEN_MINUS; break;
            case '*': kind=TRG_TOKEN_STAR; break;
            case '/': kind=TRG_TOKEN_SLASH; break;
            case '%': kind=TRG_TOKEN_PERCENT; break;
            case '^': kind=TRG_TOKEN_CARET; break;
            case '=': kind=peek(&s,0)=='=' ? (advance(&s),TRG_TOKEN_EQUAL_EQUAL) : TRG_TOKEN_EQUAL; break;
            case '!': kind=peek(&s,0)=='=' ? (advance(&s),TRG_TOKEN_BANG_EQUAL) : TRG_TOKEN_BANG; break;
            case '<': kind=peek(&s,0)=='=' ? (advance(&s),TRG_TOKEN_LESS_EQUAL) : TRG_TOKEN_LESS; break;
            case '>': kind=peek(&s,0)=='=' ? (advance(&s),TRG_TOKEN_GREATER_EQUAL) : TRG_TOKEN_GREATER; break;
            case '&': if (peek(&s,0)=='&') { advance(&s); kind=TRG_TOKEN_AND; } else return fail(&s,line,column,"unexpected '&'; use &&"); break;
            case '|': if (peek(&s,0)=='|') { advance(&s); kind=TRG_TOKEN_OR; } else return fail(&s,line,column,"unexpected '|'; use ||"); break;
            default: return fail(&s,line,column,"unrecognized character");
        }
        if (!emit(&s, kind, start, line, column)) return false;
    }
    if (!emit(&s, TRG_TOKEN_EOF, s.offset, s.line, s.column)) return false;
    *token_count = s.count;
    return true;
}

const char *trg_token_kind_name(trg_token_kind kind) {
    static const char *names[] = {
        "eof","newline","identifier","number","string","(",")",",",".",":",";",
        "+","-","*","/","%","^","=","==","!","!=","<","<=",">",">=","and","or","->"
    };
    return (unsigned)kind < sizeof(names)/sizeof(names[0]) ? names[kind] : "invalid";
}
bool trg_token_text_equals(const char *source, const trg_token *token,
                           const char *text) {
    size_t n;
    if (!source || !token || !text) return false;
    n = strlen(text);
    return token->length == n && memcmp(source + token->offset, text, n) == 0;
}
