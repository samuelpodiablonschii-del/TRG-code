#include "trg_parser.h"
#include <string.h>
#include <ctype.h>

static const trg_token *current(const trg_parser *p) {
    return p->current < p->token_count ? &p->tokens[p->current] : NULL;
}
static bool match(trg_parser *p, trg_token_kind kind) {
    const trg_token *t=current(p);
    if (!t || t->kind!=kind) return false;
    p->current++; return true;
}
static bool parser_error(trg_parser *p,const char *message) {
    const trg_token *t=current(p);
    trg_diagnostic_set(p->diagnostic,TRG_ERROR_SYNTAX,p->source_name,
        t?t->line:1,t?t->column:1,message);
    return false;
}
bool trg_parser_init(trg_parser *p,const char *source,const trg_token *tokens,
                     size_t token_count,trg_arena *arena,const char *source_name,
                     trg_diagnostic *diagnostic) {
    if (!p || !source || !tokens || !token_count || !arena) return false;
    p->source=source;p->tokens=tokens;p->token_count=token_count;p->current=0;
    p->arena=arena;p->source_name=source_name;p->diagnostic=diagnostic;
    return true;
}
static trg_expr *new_expr(trg_parser *p,trg_expr_kind kind,const trg_token *token) {
    trg_expr *n=(trg_expr *)trg_arena_alloc(p->arena,sizeof(*n),_Alignof(trg_expr));
    if(!n){trg_diagnostic_set(p->diagnostic,TRG_ERROR_OUT_OF_MEMORY,p->source_name,
        token?token->line:1,token?token->column:1,"unable to allocate expression node");return NULL;}
    memset(n,0,sizeof(*n));n->kind=kind;n->operation=TRG_TOKEN_EOF;
    if(token)n->token=*token;else n->token=(trg_token){TRG_TOKEN_EOF,0,0,1,1};
    return n;
}
static bool token_word_ci(const trg_parser *p,const trg_token *t,const char *word){
    if(!p||!t||t->kind!=TRG_TOKEN_IDENTIFIER||!word)return false;
    size_t n=strlen(word);if(t->length!=n)return false;
    for(size_t i=0;i<n;i++)
        if(tolower((unsigned char)p->source[t->offset+i])!=tolower((unsigned char)word[i]))return false;
    return true;
}
static trg_token_kind operator_kind(const trg_parser *p,const trg_token *t) {
    if(!t)return TRG_TOKEN_EOF;
    if(token_word_ci(p,t,"and"))return TRG_TOKEN_AND;
    if(token_word_ci(p,t,"or"))return TRG_TOKEN_OR;
    if(token_word_ci(p,t,"not"))return TRG_TOKEN_BANG;
    return t->kind;
}
static int precedence(trg_token_kind k) {
    switch(k){
    case TRG_TOKEN_OR:return 1; case TRG_TOKEN_AND:return 2;
    case TRG_TOKEN_EQUAL:case TRG_TOKEN_EQUAL_EQUAL:case TRG_TOKEN_BANG_EQUAL:
    case TRG_TOKEN_LESS:case TRG_TOKEN_LESS_EQUAL:case TRG_TOKEN_GREATER:
    case TRG_TOKEN_GREATER_EQUAL:return 3;
    case TRG_TOKEN_PLUS:case TRG_TOKEN_MINUS:return 4;
    case TRG_TOKEN_STAR:case TRG_TOKEN_SLASH:case TRG_TOKEN_PERCENT:return 5;
    case TRG_TOKEN_CARET:return 6; default:return 0;
    }
}
static bool parse_precedence(trg_parser *,int,trg_expr **);
static bool parse_primary(trg_parser *p,trg_expr **out) {
    const trg_token *t=current(p);
    if(!t)return parser_error(p,"unexpected end of token stream");
    if(match(p,TRG_TOKEN_MINUS)||match(p,TRG_TOKEN_BANG)||
       (token_word_ci(p,t,"not")&&(p->current++,true))){
        trg_token op=p->tokens[p->current-1];
        if(token_word_ci(p,&op,"not"))op.kind=TRG_TOKEN_BANG;
        trg_expr *right=NULL;if(!parse_precedence(p,7,&right))return false;
        *out=new_expr(p,TRG_EXPR_UNARY,&op);if(!*out)return false;
        (*out)->operation=op.kind;(*out)->right=right;return true;
    }
    if(t->kind==TRG_TOKEN_NUMBER||t->kind==TRG_TOKEN_STRING||t->kind==TRG_TOKEN_IDENTIFIER){
        p->current++;*out=new_expr(p,t->kind==TRG_TOKEN_NUMBER?TRG_EXPR_NUMBER:
            t->kind==TRG_TOKEN_STRING?TRG_EXPR_STRING:TRG_EXPR_IDENTIFIER,t);
        return *out!=NULL;
    }
    if(match(p,TRG_TOKEN_LEFT_PAREN)){
        trg_expr *inside=NULL;if(!parse_precedence(p,1,&inside))return false;
        if(!match(p,TRG_TOKEN_RIGHT_PAREN))return parser_error(p,"expected ')' after grouped expression");
        *out=new_expr(p,TRG_EXPR_GROUP,t);if(!*out)return false;(*out)->left=inside;return true;
    }
    return parser_error(p,"expected expression");
}
static bool parse_postfix(trg_parser *p,trg_expr **value) {
    for(;;){
        if(match(p,TRG_TOKEN_DOT)){
            const trg_token *member=current(p);
            if(!member||member->kind!=TRG_TOKEN_IDENTIFIER)return parser_error(p,"expected member name after '.'");
            p->current++;trg_expr *m=new_expr(p,TRG_EXPR_MEMBER,member);if(!m)return false;
            m->left=*value;*value=m;continue;
        }
        if(match(p,TRG_TOKEN_LEFT_PAREN)){
            trg_expr *call=new_expr(p,TRG_EXPR_CALL,&(*value)->token);if(!call)return false;
            call->left=*value;
            size_t cap=0;
            if(!match(p,TRG_TOKEN_RIGHT_PAREN)){
                do{
                    trg_expr *arg=NULL;if(!parse_precedence(p,1,&arg))return false;
                    if(call->argument_count==cap){
                        size_t next=cap?cap*2:4,bytes;
                        if(next<cap||!trg_size_multiply(next,sizeof(trg_expr *),&bytes))
                            return parser_error(p,"too many function arguments");
                        trg_expr **a=(trg_expr **)trg_arena_alloc(p->arena,bytes,_Alignof(trg_expr *));
                        if(!a)return parser_error(p,"out of memory growing argument list");
                        if(call->argument_count)memcpy(a,call->arguments,call->argument_count*sizeof(trg_expr *));
                        call->arguments=a;cap=next;
                    }
                    call->arguments[call->argument_count++]=arg;
                }while(match(p,TRG_TOKEN_COMMA));
                if(!match(p,TRG_TOKEN_RIGHT_PAREN))return parser_error(p,"expected ')' after function arguments");
            }
            *value=call;continue;
        }
        break;
    }
    return true;
}
static bool parse_precedence(trg_parser *p,int minimum,trg_expr **out) {
    trg_expr *left=NULL;if(!parse_primary(p,&left)||!parse_postfix(p,&left))return false;
    for(;;){
        const trg_token *op=current(p);trg_token_kind k=operator_kind(p,op);
        int prec=precedence(k);if(prec<minimum)break;
        trg_token operation=*op;operation.kind=k;p->current++;
        trg_expr *right=NULL;
        if(!parse_precedence(p,prec+(k==TRG_TOKEN_CARET?0:1),&right))return false;
        trg_expr *combined=new_expr(p,TRG_EXPR_BINARY,&operation);if(!combined)return false;
        combined->operation=k;combined->left=left;combined->right=right;left=combined;
    }
    *out=left;return true;
}
bool trg_parse_expression(trg_parser *p,trg_expr **expression){
    if(!p||!expression)return false;*expression=NULL;return parse_precedence(p,1,expression);
}
static bool word_at(const trg_parser *p,const trg_token *t,const char *word){
    return token_word_ci(p,t,word);
}
static trg_stmt_kind classify(const trg_parser *p,size_t first,size_t count){
    const trg_token *t=&p->tokens[first];
    if(word_at(p,t,"var")||word_at(p,t,"word")||word_at(p,t,"num")||
       word_at(p,t,"toggle")||word_at(p,t,"boolean")||word_at(p,t,"color")||
       word_at(p,t,"code")||word_at(p,t,"map")||word_at(p,t,"const")||word_at(p,t,"list")||word_at(p,t,"dictionary")||
       word_at(p,t,"stack")||word_at(p,t,"queue")||word_at(p,t,"set")||
       word_at(p,t,"function"))return TRG_STMT_DECLARATION;
    if(word_at(p,t,"if")||(word_at(p,t,"else")&&count>1&&word_at(p,&p->tokens[first+1],"if")))return TRG_STMT_IF;
    if(word_at(p,t,"while")||word_at(p,t,"for")||word_at(p,t,"repeat")||
       word_at(p,t,"loop"))return TRG_STMT_LOOP;
    if(word_at(p,t,"define")||word_at(p,t,"lambda"))return TRG_STMT_FUNCTION;
    if(word_at(p,t,"return"))return TRG_STMT_RETURN;
    if(word_at(p,t,"import")||word_at(p,t,"add"))return TRG_STMT_IMPORT;
    if(word_at(p,t,"try"))return TRG_STMT_TRY;
    if(word_at(p,t,"catch"))return TRG_STMT_CATCH;
    if(word_at(p,t,"else"))return TRG_STMT_BLOCK;
    if(word_at(p,t,"say")||word_at(p,t,"ask")||word_at(p,t,"style")||word_at(p,t,"increase")||
       word_at(p,t,"decrease")||word_at(p,t,"assert")||word_at(p,t,"assert_equal")||
       word_at(p,t,"test"))return TRG_STMT_COMMAND;
    for(size_t i=0;i<count;i++)if(p->tokens[first+i].kind==TRG_TOKEN_EQUAL)
        return TRG_STMT_ASSIGNMENT;
    return TRG_STMT_GENERIC;
}
static trg_stmt *new_stmt(trg_parser *p,size_t first,size_t count,trg_stmt_kind kind){
    trg_stmt *s=(trg_stmt *)trg_arena_alloc(p->arena,sizeof(*s),_Alignof(trg_stmt));
    if(!s){trg_diagnostic_set(p->diagnostic,TRG_ERROR_OUT_OF_MEMORY,p->source_name,
        p->tokens[first].line,p->tokens[first].column,"unable to allocate statement node");return NULL;}
    memset(s,0,sizeof(*s));s->kind=kind;s->first_token=first;s->token_count=count;
    s->keyword=p->tokens[first];return s;
}
static bool parse_expression_range(trg_parser *p,trg_stmt *statement,size_t begin,size_t end){
    if(begin>=end)return true;
    size_t count=end-begin,token_count,bytes;
    if(!trg_size_add(count,1,&token_count)||!trg_size_multiply(token_count,sizeof(trg_token),&bytes))return parser_error(p,"expression token range is too large");
    trg_token *slice=(trg_token *)trg_arena_alloc(p->arena,bytes,_Alignof(trg_token));
    if(!slice)return parser_error(p,"out of memory preparing statement expression");
    memcpy(slice,p->tokens+begin,count*sizeof(trg_token));
    const trg_token *last=&p->tokens[end-1];
    slice[count]=(trg_token){TRG_TOKEN_EOF,last->offset+last->length,0,last->line,last->column+last->length};
    trg_parser expression_parser;
    if(!trg_parser_init(&expression_parser,p->source,slice,token_count,p->arena,p->source_name,p->diagnostic))return false;
    if(!trg_parse_expression(&expression_parser,&statement->expression))return false;
    if(!current(&expression_parser)||current(&expression_parser)->kind!=TRG_TOKEN_EOF)
        return parser_error(p,"unexpected token after statement expression");
    return true;
}
static bool parse_expression_sequence(trg_parser *p,trg_stmt *statement,size_t begin,size_t end){
    size_t starts[128],ends[128],items=0,start=begin;int depth=0;
    for(size_t i=begin;i<end;i++){
        if(p->tokens[i].kind==TRG_TOKEN_LEFT_PAREN)depth++;
        else if(p->tokens[i].kind==TRG_TOKEN_RIGHT_PAREN)depth--;
        else if(p->tokens[i].kind==TRG_TOKEN_COMMA&&depth==0){
            if(items>=127)return parser_error(p,"list initializer has too many elements");
            if(start==i)return parser_error(p,"list initializer contains an empty element");
            starts[items]=start;ends[items++]=i;start=i+1;
        }
    }
    if(items==0)return parse_expression_range(p,statement,begin,end);
    if(start==end)return parser_error(p,"list initializer contains an empty final element");
    starts[items]=start;ends[items++]=end;
    trg_expr *sequence=new_expr(p,TRG_EXPR_SEQUENCE,&p->tokens[begin]);
    if(!sequence)return false;
    size_t bytes;
    if(!trg_size_multiply(items,sizeof(trg_expr *),&bytes))return parser_error(p,"list initializer is too large");
    sequence->arguments=(trg_expr **)trg_arena_alloc(p->arena,bytes,_Alignof(trg_expr *));
    if(!sequence->arguments)return parser_error(p,"out of memory building list initializer");
    sequence->argument_count=items;
    for(size_t i=0;i<items;i++){
        trg_stmt temporary=*statement;temporary.expression=NULL;
        if(!parse_expression_range(p,&temporary,starts[i],ends[i]))return false;
        sequence->arguments[i]=temporary.expression;
    }
    statement->expression=sequence;return true;
}
static bool validate_statement_header(trg_parser *p,trg_stmt *s){
    size_t first=s->first_token,end=first+s->token_count;
    if((s->kind==TRG_STMT_IF||s->kind==TRG_STMT_LOOP)&&
       (s->kind==TRG_STMT_IF||word_at(p,&p->tokens[first],"while")||
        word_at(p,&p->tokens[first],"repeat"))){
        size_t condition_start=first+1;
        if(word_at(p,&p->tokens[first],"else"))condition_start++;
        if(condition_start>=end)return parser_error(p,"control statement requires a condition");
        return parse_expression_range(p,s,condition_start,end);
    }
    if(s->kind==TRG_STMT_RETURN){
        if(s->token_count>1)return parse_expression_range(p,s,first+1,end);
        return true;
    }
    if(s->kind==TRG_STMT_DECLARATION){
        if(s->token_count<2)return parser_error(p,"declaration requires a name");
        for(size_t i=first+1;i<end;i++)if(p->tokens[i].kind==TRG_TOKEN_EQUAL){
            if(i+1>=end)return parser_error(p,"declaration initializer is missing an expression");
            if(word_at(p,&p->tokens[first],"code"))return true;
            return word_at(p,&p->tokens[first],"list") ? parse_expression_sequence(p,s,i+1,end) : parse_expression_range(p,s,i+1,end);
        }
    }
    if(s->kind==TRG_STMT_ASSIGNMENT){
        for(size_t i=first;i<end;i++)if(p->tokens[i].kind==TRG_TOKEN_EQUAL){
            if(i+1>=end)return parser_error(p,"assignment is missing a value");
            return parse_expression_range(p,s,i+1,end);
        }
        return parser_error(p,"assignment is missing '='");
    }
    if(s->kind==TRG_STMT_FUNCTION&&s->token_count<2)
        return parser_error(p,"function declaration requires a name");
    if(s->kind==TRG_STMT_IMPORT&&s->token_count<2)
        return parser_error(p,"import requires a module or path");
    return true;
}
static bool parse_statement_list(trg_parser *p,trg_stmt **out,bool in_block);
static bool parse_one_statement(trg_parser *p,trg_stmt **out){
    while(match(p,TRG_TOKEN_NEWLINE)){}
    const trg_token *t=current(p);if(!t||t->kind==TRG_TOKEN_EOF||t->kind==TRG_TOKEN_RIGHT_PAREN){*out=NULL;return true;}
    if(t->kind!=TRG_TOKEN_IDENTIFIER)return parser_error(p,"a statement must begin with a TRG keyword or identifier");
    size_t first=p->current, end=first;int parens=0;
    while((t=current(p))&&t->kind!=TRG_TOKEN_EOF&&t->kind!=TRG_TOKEN_NEWLINE){
        if(t->kind==TRG_TOKEN_LEFT_PAREN)parens++;
        else if(t->kind==TRG_TOKEN_RIGHT_PAREN){if(parens==0)break;parens--;}
        end=p->current;p->current++;
    }
    size_t count=end-first+1;
    bool opens_block=count>0&&p->tokens[end].kind==TRG_TOKEN_LEFT_PAREN;
    if(opens_block)count--;
    trg_stmt_kind kind=classify(p,first,count);
    trg_stmt *s=new_stmt(p,first,count,kind);if(!s)return false;
    if(!validate_statement_header(p,s))return false;
    bool separate_block=false;
    if(!opens_block){
        size_t look=p->current;
        while(look<p->token_count&&p->tokens[look].kind==TRG_TOKEN_NEWLINE)look++;
        separate_block=look<p->token_count&&p->tokens[look].kind==TRG_TOKEN_LEFT_PAREN;
    }
    if((kind==TRG_STMT_IF||kind==TRG_STMT_LOOP||kind==TRG_STMT_FUNCTION||
        kind==TRG_STMT_TRY||kind==TRG_STMT_CATCH||word_at(p,&p->tokens[first],"else"))&&
        !opens_block&&!separate_block)
        return parser_error(p,"this TRG statement requires a parenthesized code block");
    if(opens_block){
        s->has_body=true;
        if(!parse_statement_list(p,&s->body,true))return false;
        if(!match(p,TRG_TOKEN_RIGHT_PAREN))return parser_error(p,"expected ')' to close statement block");
    }
    if(match(p,TRG_TOKEN_NEWLINE)){}
    *out=s;return true;
}
static bool parse_statement_list(trg_parser *p,trg_stmt **out,bool in_block){
    trg_stmt *head=NULL,**tail=&head;
    for(;;){
        while(match(p,TRG_TOKEN_NEWLINE)){}
        const trg_token *t=current(p);
        if(!t){if(in_block)return parser_error(p,"unexpected end of file inside block");break;}
        if(t->kind==TRG_TOKEN_EOF){if(in_block)return parser_error(p,"missing ')' before end of file");break;}
        if(t->kind==TRG_TOKEN_RIGHT_PAREN){if(!in_block)return parser_error(p,"unexpected ')' outside a block");break;}
        if(t->kind==TRG_TOKEN_LEFT_PAREN){
            if(!head)return parser_error(p,"a standalone block opener must follow a statement");
            trg_stmt *last=head;while(last->next)last=last->next;
            while(last->alternate)last=last->alternate;
            if(last->has_body)return parser_error(p,"statement already has a code block");
            p->current++;last->has_body=true;
            if(!parse_statement_list(p,&last->body,true))return false;
            if(!match(p,TRG_TOKEN_RIGHT_PAREN))return parser_error(p,"expected ')' to close statement block");
            continue;
        }
        trg_stmt *s=NULL;if(!parse_one_statement(p,&s))return false;if(!s)break;
        if((s->kind==TRG_STMT_BLOCK||s->kind==TRG_STMT_CATCH||
            (s->kind==TRG_STMT_IF&&word_at(p,&s->keyword,"else")))&&head){
            trg_stmt *last=head;while(last->next)last=last->next;
            if(last->kind==TRG_STMT_IF&&
               ((s->kind==TRG_STMT_IF&&word_at(p,&s->keyword,"else"))||s->kind==TRG_STMT_BLOCK)){
                trg_stmt *target=last;
                while(target->alternate&&target->alternate->kind==TRG_STMT_IF)
                    target=target->alternate;
                if(target->alternate)return parser_error(p,"duplicate else clause");
                target->alternate=s;continue;
            }
            if(last->kind==TRG_STMT_TRY&&s->kind==TRG_STMT_CATCH){
                if(last->alternate)return parser_error(p,"duplicate catch clause");
                last->alternate=s;continue;
            }
        }
        *tail=s;tail=&s->next;
    }
    *out=head;return true;
}
static void append_recovered_statement(trg_parser *p,trg_stmt **head,
                                          trg_stmt ***tail,trg_stmt *statement){
    if((*head)&&statement){
        trg_stmt *last=*head;while(last->next)last=last->next;
        if(last->kind==TRG_STMT_IF&&
           ((statement->kind==TRG_STMT_IF&&word_at(p,&statement->keyword,"else"))||
            statement->kind==TRG_STMT_BLOCK)){
            trg_stmt *target=last;
            while(target->alternate&&target->alternate->kind==TRG_STMT_IF)
                target=target->alternate;
            if(!target->alternate){target->alternate=statement;return;}
        }
        if(last->kind==TRG_STMT_TRY&&statement->kind==TRG_STMT_CATCH){
            if(!last->alternate){last->alternate=statement;return;}
        }
    }
    **tail=statement;*tail=&statement->next;
}
static void record_recovery_error(trg_parser *p,trg_diagnostic *diagnostics,
                                  size_t capacity,size_t *count){
    if(*count<capacity)diagnostics[*count]=*p->diagnostic;
    if(*count<SIZE_MAX)(*count)++;
}
static void skip_recovered_region(trg_parser *p,size_t start){
    size_t depth=0;
    for(size_t i=start;i<p->current&&i<p->token_count;i++){
        if(p->tokens[i].kind==TRG_TOKEN_LEFT_PAREN)depth++;
        else if(p->tokens[i].kind==TRG_TOKEN_RIGHT_PAREN&&depth)depth--;
    }
    while(p->current<p->token_count){
        trg_token_kind kind=p->tokens[p->current].kind;
        if(kind==TRG_TOKEN_LEFT_PAREN){depth++;p->current++;continue;}
        if(kind==TRG_TOKEN_RIGHT_PAREN){
            if(depth==0)break;
            depth--;p->current++;
            if(depth==0){while(match(p,TRG_TOKEN_NEWLINE)){}break;}
            continue;
        }
        if(kind==TRG_TOKEN_NEWLINE&&depth==0){p->current++;break;}
        p->current++;
    }
}
bool trg_parse_program_recover(trg_parser *p,trg_stmt **statements,
                               trg_diagnostic *diagnostics,size_t capacity,
                               size_t *diagnostic_count){
    if(!p||!p->diagnostic||!statements||!diagnostic_count||(capacity&&!diagnostics))return false;
    *statements=NULL;*diagnostic_count=0;p->current=0;trg_diagnostic_clear(p->diagnostic);
    trg_stmt **tail=statements;
    for(;;){
        while(match(p,TRG_TOKEN_NEWLINE)){}
        const trg_token *t=current(p);
        if(!t||t->kind==TRG_TOKEN_EOF)break;
        if(t->kind==TRG_TOKEN_RIGHT_PAREN){
            trg_diagnostic_set(p->diagnostic,TRG_ERROR_SYNTAX,p->source_name,
                t->line,t->column,"unexpected ')' outside a code block");
            record_recovery_error(p,diagnostics,capacity,diagnostic_count);
            p->current++;continue;
        }
        if(t->kind==TRG_TOKEN_LEFT_PAREN){
            trg_stmt *target=*statements;
            if(target){while(target->next)target=target->next;while(target->alternate)target=target->alternate;}
            size_t opener=p->current;
            if(!target||target->has_body){
                trg_diagnostic_set(p->diagnostic,TRG_ERROR_SYNTAX,p->source_name,
                    t->line,t->column,target?"statement already has a code block":"standalone block has no preceding statement");
                record_recovery_error(p,diagnostics,capacity,diagnostic_count);
                p->current++;skip_recovered_region(p,opener);continue;
            }
            p->current++;target->has_body=true;
            if(parse_statement_list(p,&target->body,true)){
                if(match(p,TRG_TOKEN_RIGHT_PAREN)){
                    while(match(p,TRG_TOKEN_NEWLINE)){}
                    continue;
                }
                parser_error(p,"expected ')' to close statement block");
            }
            record_recovery_error(p,diagnostics,capacity,diagnostic_count);
            skip_recovered_region(p,opener);continue;
        }
        size_t start=p->current;
        trg_stmt *statement=NULL;
        if(parse_one_statement(p,&statement)){
            if(statement)append_recovered_statement(p,statements,&tail,statement);
            continue;
        }
        record_recovery_error(p,diagnostics,capacity,diagnostic_count);
        skip_recovered_region(p,start);
    }
    trg_diagnostic_clear(p->diagnostic);
    return true;
}
bool trg_parse_program(trg_parser *p,trg_stmt **statements){
    if(!p||!statements)return false;*statements=NULL;p->current=0;
    trg_diagnostic_clear(p->diagnostic);
    if(!parse_statement_list(p,statements,false))return false;
    if(!current(p)||current(p)->kind!=TRG_TOKEN_EOF)return parser_error(p,"unexpected trailing tokens");
    return true;
}
const char *trg_expr_kind_name(trg_expr_kind k){
    static const char *n[]={"number","string","identifier","unary","binary","group","call","member","sequence"};
    return (unsigned)k<sizeof(n)/sizeof(n[0])?n[k]:"invalid";
}
const char *trg_stmt_kind_name(trg_stmt_kind k){
    static const char *n[]={"generic","declaration","assignment","command","if","loop","function","return","import","try","catch","block"};
    return (unsigned)k<sizeof(n)/sizeof(n[0])?n[k]:"invalid";
}
const char *trg_stmt_keyword(const trg_parser *p,const trg_stmt *s,char *buffer,size_t size){
    if(!p||!s||!buffer||!size)return NULL;
    size_t n=s->keyword.length;if(n>=size)n=size-1;
    memcpy(buffer,p->source+s->keyword.offset,n);buffer[n]='\0';return buffer;
}
