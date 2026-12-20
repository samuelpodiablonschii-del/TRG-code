#include "trg_safety.h"
#include <string.h>

enum { SAFE_INVALID=-1, SAFE_UNKNOWN=0, SAFE_NUMBER, SAFE_WORD, SAFE_BOOL };
typedef struct safe_symbol { const char *name; size_t length; int type; size_t depth; } safe_symbol;
#define SAFE_MAX_SYMBOLS 2048u
#define SAFE_MAX_DEPTH 128u

static bool eq(const char *s,const trg_token *t,const char *v){
    return t&&t->kind==TRG_TOKEN_IDENTIFIER&&trg_token_text_equals(s,t,v);
}
static int lookup(const char *s,const safe_symbol *symbols,size_t count,const trg_token *name,size_t depth){
    for(size_t i=count;i>0;i--)if(symbols[i-1].depth<=depth&&symbols[i-1].length==name->length&&!memcmp(symbols[i-1].name,s+name->offset,name->length))return symbols[i-1].type;
    return SAFE_UNKNOWN;
}
static bool add_symbol(const char *s,safe_symbol *symbols,size_t *count,const trg_token *name,int type,size_t depth,const char *source_name,trg_diagnostic *d){
    for(size_t i=*count;i>0;i--){if(symbols[i-1].depth<depth)break;if(symbols[i-1].depth==depth&&symbols[i-1].length==name->length&&!memcmp(symbols[i-1].name,s+name->offset,name->length)){
        trg_diagnostic_set(d,TRG_ERROR_TYPE,source_name,name->line,name->column,"strict safety: duplicate declaration in the same scope");return false;}}
    if(*count>=SAFE_MAX_SYMBOLS){trg_diagnostic_set(d,TRG_ERROR_OVERFLOW,source_name,name->line,name->column,"strict safety: symbol limit exceeded");return false;}
    symbols[(*count)++]=(safe_symbol){s+name->offset,name->length,type,depth};return true;
}
static int declared_type(const char *s,const trg_token *t){
    if(eq(s,t,"num"))return SAFE_NUMBER;
    if(eq(s,t,"word"))return SAFE_WORD;
    if(eq(s,t,"toggle")||eq(s,t,"boolean")||eq(s,t,"bool"))return SAFE_BOOL;
    return SAFE_UNKNOWN;
}
static int atom_type(const char *s,const trg_token *t,const safe_symbol *symbols,size_t count,size_t depth){
    if(!t)return SAFE_UNKNOWN;
    if(t->kind==TRG_TOKEN_NUMBER)return SAFE_NUMBER;
    if(t->kind==TRG_TOKEN_STRING)return SAFE_WORD;
    if(eq(s,t,"true")||eq(s,t,"false"))return SAFE_BOOL;
    if(t->kind==TRG_TOKEN_IDENTIFIER)return lookup(s,symbols,count,t,depth);
    return SAFE_UNKNOWN;
}
static bool is_compare_operator(trg_token_kind kind){
    return kind==TRG_TOKEN_EQUAL_EQUAL||kind==TRG_TOKEN_BANG_EQUAL||
           kind==TRG_TOKEN_LESS||kind==TRG_TOKEN_LESS_EQUAL||
           kind==TRG_TOKEN_GREATER||kind==TRG_TOKEN_GREATER_EQUAL;
}
static bool is_arithmetic_operator(trg_token_kind kind){
    return kind==TRG_TOKEN_PLUS||kind==TRG_TOKEN_MINUS||
           kind==TRG_TOKEN_STAR||kind==TRG_TOKEN_SLASH||
           kind==TRG_TOKEN_PERCENT||kind==TRG_TOKEN_CARET;
}
static int expression_type(const char *s,const trg_token *t,size_t end,const safe_symbol *symbols,size_t count,size_t depth){
    if(!t||t>=end)return SAFE_UNKNOWN;
    if(t->kind==TRG_TOKEN_BANG||eq(s,t,"not"))return SAFE_BOOL;
    if(t->kind==TRG_TOKEN_MINUS||t->kind==TRG_TOKEN_PLUS)t++;
    if(t>=end)return SAFE_UNKNOWN;
    int type=atom_type(s,t,symbols,count,depth);
    if(type==SAFE_UNKNOWN)return SAFE_UNKNOWN;
    for(const trg_token *p=t+1;p<end;p++){
        bool comparison=is_compare_operator(p->kind);
        bool arithmetic=is_arithmetic_operator(p->kind);
        bool logical=p->kind==TRG_TOKEN_AND||p->kind==TRG_TOKEN_OR||eq(s,p,"and")||eq(s,p,"or");
        if(!comparison&&!arithmetic&&!logical)continue;
        const trg_token *right=p+1;
        if(right<end&&(right->kind==TRG_TOKEN_PLUS||right->kind==TRG_TOKEN_MINUS))right++;
        if(right>=end)return SAFE_UNKNOWN;
        int right_type=atom_type(s,right,symbols,count,depth);
        if(right_type==SAFE_UNKNOWN)return SAFE_UNKNOWN;
        if(comparison){
            if(type!=right_type)return SAFE_INVALID;
            type=SAFE_BOOL;
        }else if(logical){
            if(type!=SAFE_BOOL||right_type!=SAFE_BOOL)return SAFE_INVALID;
            type=SAFE_BOOL;
        }else if(p->kind==TRG_TOKEN_PLUS&&type==SAFE_WORD&&right_type==SAFE_WORD){
            type=SAFE_WORD;
        }else if(type==SAFE_NUMBER&&right_type==SAFE_NUMBER){
            type=SAFE_NUMBER;
        }else{
            return SAFE_INVALID;
        }
        p=right;
    }
    return type;
}
bool trg_safety_check(const char *source,const trg_token *tokens,size_t token_count,const char *source_name,trg_diagnostic *d){
    if(!source||!tokens||!token_count||!d)return false;
    bool strict=false;size_t first=0;
    while(first<token_count&&tokens[first].kind==TRG_TOKEN_NEWLINE)first++;
    if(first+1<token_count&&eq(source,&tokens[first],"safety")&&eq(source,&tokens[first+1],"strict"))strict=true;
    for(size_t i=first;i+1<token_count;i++){
        if(tokens[i].kind==TRG_TOKEN_NEWLINE)continue;
        if(eq(source,&tokens[i],"safety")&&i!=first&&(i==0||tokens[i-1].kind==TRG_TOKEN_NEWLINE)){
            trg_diagnostic_set(d,TRG_ERROR_TYPE,source_name,tokens[i].line,tokens[i].column,"strict safety: the safety directive must be the first non-empty statement");
            return false;
        }
    }
    if(!strict)return true;
    safe_symbol symbols[SAFE_MAX_SYMBOLS];size_t symbol_count=0,depth=0;
    for(size_t i=0;i<token_count;){
        if(tokens[i].kind==TRG_TOKEN_EOF)break;
        if(tokens[i].kind==TRG_TOKEN_NEWLINE){i++;continue;}
        size_t end=i;while(end<token_count&&tokens[end].kind!=TRG_TOKEN_NEWLINE&&tokens[end].kind!=TRG_TOKEN_EOF)end++;
        if(i==0&&eq(source,&tokens[i],"safety")){i=end+1;continue;}
        if(tokens[i].kind==TRG_TOKEN_RIGHT_PAREN&&end==i+1){
            if(depth){depth--;while(symbol_count&&symbols[symbol_count-1].depth>depth)symbol_count--;}
            i=end+1;continue;
        }
        if(eq(source,&tokens[i],"define")||eq(source,&tokens[i],"lambda")){
            for(size_t p=i+1;p+1<end;p++){
                int parameter_type=declared_type(source,&tokens[p]);
                if(parameter_type!=SAFE_UNKNOWN&&tokens[p+1].kind==TRG_TOKEN_IDENTIFIER){
                    if(!add_symbol(source,symbols,&symbol_count,&tokens[p+1],parameter_type,depth+1,source_name,d))return false;
                    p++;
                }
            }
        }
        int type=declared_type(source,&tokens[i]);
        if(type!=SAFE_UNKNOWN&&i+1<end&&tokens[i+1].kind==TRG_TOKEN_IDENTIFIER){
            const trg_token *name=&tokens[i+1];
            if(!add_symbol(source,symbols,&symbol_count,name,type,depth,source_name,d))return false;
            if(i+2<end&&tokens[i+2].kind==TRG_TOKEN_EQUAL){
                int actual=expression_type(source,&tokens[i+3],tokens+end,symbols,symbol_count,depth);
                if(actual==SAFE_INVALID){trg_diagnostic_set(d,TRG_ERROR_TYPE,source_name,name->line,name->column,"strict safety: expression combines incompatible operand types");return false;}
                if(actual!=SAFE_UNKNOWN&&actual!=type){trg_diagnostic_set(d,TRG_ERROR_TYPE,source_name,name->line,name->column,"strict safety: initializer type does not match declared variable type");return false;}
            }
        }else if(tokens[i].kind==TRG_TOKEN_IDENTIFIER&&i+1<end&&tokens[i+1].kind==TRG_TOKEN_EQUAL){
            int expected=lookup(source,symbols,symbol_count,&tokens[i],depth);
            int actual=expression_type(source,&tokens[i+2],tokens+end,symbols,symbol_count,depth);
            if(actual==SAFE_INVALID){trg_diagnostic_set(d,TRG_ERROR_TYPE,source_name,tokens[i].line,tokens[i].column,"strict safety: expression combines incompatible operand types");return false;}
            if(expected!=SAFE_UNKNOWN&&actual!=SAFE_UNKNOWN&&expected!=actual){trg_diagnostic_set(d,TRG_ERROR_TYPE,source_name,tokens[i].line,tokens[i].column,"strict safety: assignment changes a variable's declared type");return false;}
        }
        if(end>i&&tokens[end-1].kind==TRG_TOKEN_LEFT_PAREN){if(depth+1>=SAFE_MAX_DEPTH){trg_diagnostic_set(d,TRG_ERROR_OVERFLOW,source_name,tokens[end-1].line,tokens[end-1].column,"strict safety: scope nesting limit exceeded");return false;}depth++;}
        i=end+1;
    }
    return true;
}
