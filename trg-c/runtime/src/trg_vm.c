#ifndef _WIN32
#define _XOPEN_SOURCE 700
#endif
#include "trg_vm.h"
#include <errno.h>
#include <float.h>
#include <ctype.h>
#include <math.h>
#include <limits.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <io.h>
#include <direct.h>
#else
#include <dirent.h>
#include <unistd.h>
#endif
#ifndef _WIN32
#ifndef S_IFMT
#define S_IFMT 0170000
#endif
#ifndef S_IFDIR
#define S_IFDIR 0040000
#endif
#endif

#define VM_MAX_TOKENS 65536u
#define VM_MAX_STACK 4096u
#define VM_MAX_VARS 1024u
#define VM_MAX_CONSTS 4096u

_Static_assert(sizeof(double)==8 && DBL_MANT_DIG==53 && DBL_MAX_EXP==1024, "TRG-C portable model files require IEEE-754 binary64 doubles");

typedef enum vm_op {
    BC_PUSH_NUM, BC_PUSH_STR, BC_PUSH_BOOL, BC_LOAD, BC_STORE, BC_POP,
    BC_ADD, BC_SUB, BC_MUL, BC_DIV, BC_MOD, BC_POW,
    BC_EQ, BC_NE, BC_LT, BC_LE, BC_GT, BC_GE, BC_AND, BC_OR,
    BC_NOT, BC_NEG, BC_SQRT, BC_SAY, BC_ASK, BC_JUMP, BC_JUMP_FALSE, BC_JUMP_FALSE_KEEP, BC_JUMP_TRUE_KEEP, BC_TO_BOOL, BC_CALL, BC_RETURN, BC_MAKE_LIST, BC_LIST_APPEND, BC_LIST_GET, BC_LIST_POP, BC_LENGTH, BC_LIST_REVERSE, BC_LIST_POP_FRONT, BC_LIST_INSERT, BC_LIST_SORT, BC_LIST_UNIQUE, BC_TRIM, BC_CONTAINS, BC_INDEX_OF, BC_SUBSTRING, BC_REPLACE, BC_SPLIT, BC_JOIN, BC_STARTS_WITH, BC_ENDS_WITH, BC_COUNT_TEXT, BC_ASSERT, BC_ASSERT_EQUAL, BC_THROW, BC_TRY_BEGIN, BC_TRY_END, BC_LOAD_ERROR_COUNT, BC_TYPE_OF, BC_FORMAT_NUMBER, BC_INTERPOLATE, BC_MATH, BC_MAKE_DATAFRAME, BC_DATA_LOAD, BC_DATA_ROWS, BC_DATA_COLUMNS, BC_DATA_MEAN, BC_DATA_MEDIAN, BC_DATA_STD, BC_DATA_SUM, BC_DATA_MIN, BC_DATA_MAX, BC_DATA_AGGREGATE, BC_DATA_PIVOT, BC_DATA_FILTER, BC_DATA_SORT, BC_DATA_HEAD, BC_DATA_DROP, BC_DATA_RENAME, BC_DATA_UNIQUE, BC_DATA_GROUP, BC_DATA_JOIN, BC_DATA_SHOW, BC_DATA_SAVE, BC_FILE_READ, BC_FILE_WRITE, BC_FILE_APPEND, BC_FILE_EXISTS, BC_FILE_DELETE, BC_FILE_COPY, BC_FILE_MOVE, BC_FILE_SIZE, BC_FILE_LIST, BC_FILE_IS_DIRECTORY, BC_FILE_MKDIR, BC_FILE_RMDIR, BC_EXEC_CODE, BC_IMPORT, BC_HOST_COMMAND, BC_TO_WORD, BC_TO_NUMBER, BC_SAY_LINE, BC_DEBUG, BC_ASK_STACK, BC_LIST_PEEK_BACK, BC_MAKE_DICT, BC_DICT_SET, BC_DICT_GET, BC_DICT_REMOVE, BC_DICT_HAS, BC_DICT_COUNT, BC_MAKE_SET, BC_SET_ADD, BC_SET_HAS, BC_SET_COUNT, BC_HALT
} vm_op;
typedef struct vm_ins { vm_op op; int a; double number; size_t line; int destination; } vm_ins;
typedef struct vm_var { char *name; int declared_type; int owner_function; } vm_var;
typedef struct vm_function { char *name; size_t entry; int *parameters; size_t parameter_count, parameter_capacity; int *locals; size_t local_count, local_capacity; bool defined; } vm_function;
typedef struct vm_const { char *text; size_t length; } vm_const;
typedef struct vm_alias { char *name; int function_index; } vm_alias;
typedef struct vm_struct_field { char *name; int declared_type; size_t expression_start,expression_end; } vm_struct_field;
typedef struct vm_struct_def { char *name; vm_struct_field *fields; size_t field_count,field_capacity; } vm_struct_def;
struct trg_vm_program {
    vm_ins *code; size_t code_count, code_capacity;
    vm_var *vars; size_t var_count, var_capacity;
    vm_const *strings; size_t string_count, string_capacity;
    vm_function *functions; size_t function_count, function_capacity;
    vm_alias *aliases; size_t alias_count, alias_capacity;
};
typedef struct compiler {
    const char *source; size_t source_length; const char *source_name;
    trg_token *tokens; size_t token_count, at;
    trg_vm_program *out; trg_diagnostic *diag;
    size_t loop_start[128], loop_breaks[128][256], loop_break_count[128], loop_depth;
    bool say_mode;
    size_t repeat_serial;
    int current_function;
    vm_struct_def *structs; size_t struct_count,struct_capacity;
} compiler;

typedef struct vm_value vm_value;
typedef struct vm_list { vm_value *items; size_t count, capacity, references; } vm_list;
typedef struct vm_dict vm_dict;
typedef struct vm_dataframe vm_dataframe;
struct vm_value { int type; double number; char *text; size_t length; int boolean; vm_list *list; vm_dict *dict; vm_dataframe *dataframe; };
typedef struct vm_dict_entry { char *key; vm_value value; } vm_dict_entry;
struct vm_dict { vm_dict_entry *entries; size_t count, capacity, references; };
struct vm_dataframe { char **columns; size_t column_count; char ***rows; size_t row_count, row_capacity, references; };
enum { V_NIL, V_NUMBER, V_STRING, V_BOOL, V_LIST, V_DICT, V_SET, V_DATAFRAME };
enum { DECL_DYNAMIC, DECL_NUMBER, DECL_WORD, DECL_BOOL, DECL_LIST, DECL_COLOR, DECL_DICT, DECL_SET, DECL_DATAFRAME, DECL_CODE };

static const trg_token *cur(compiler *c){ return c->at<c->token_count?&c->tokens[c->at]:NULL; }
static bool match(compiler *c,trg_token_kind k){ if(cur(c)&&cur(c)->kind==k){c->at++;return true;}return false; }
static bool isword(compiler *c,const char *s){return cur(c)&&cur(c)->kind==TRG_TOKEN_IDENTIFIER&&trg_token_text_equals(c->source,cur(c),s);}
static void skip_nl(compiler *c){while(match(c,TRG_TOKEN_NEWLINE)){} }
static bool fail(compiler *c,const char *message){const trg_token *t=cur(c);trg_diagnostic_set(c->diag,TRG_ERROR_UNSUPPORTED,c->source_name,t?t->line:1,t?t->column:1,message);return false;}
static char *slice(const char *s,size_t n){char *p=(char*)malloc(n+1);if(!p)return NULL;memcpy(p,s,n);p[n]=0;return p;}

#ifndef PATH_MAX
#define PATH_MAX 4096
#endif
static bool vm_path_is_relative_safe(const char *path){
    if(!path||!*path||path[0]=='/'||path[0]=='\\'||(isalpha((unsigned char)path[0])&&path[1]==':'))return false;
    const char *part=path;for(const char *p=path;;p++){if(*p=='/'||*p=='\\'||*p==0){size_t n=(size_t)(p-part);if(n==2&&part[0]=='.'&&part[1]=='.')return false;if(*p==0)break;part=p+1;}if(*p==':')return false;}
    return true;
}
static bool vm_path_inside_root(const char *root,const char *path){
    size_t n=strlen(root);
#ifdef _WIN32
    if(_strnicmp(root,path,n)!=0)return false;
#else
    if(strncmp(root,path,n)!=0)return false;
#endif
    if(path[n]==0)return true;if(n&&((root[n-1]=='/'||root[n-1]=='\\')))return true;return path[n]=='/'||path[n]=='\\';
}
static char *vm_project_path(const char *path){
    if(!vm_path_is_relative_safe(path))return NULL;
#ifdef _WIN32
    char cwd[PATH_MAX],root[PATH_MAX],joined[PATH_MAX],resolved[PATH_MAX];
    if(!_getcwd(cwd,sizeof(cwd))||!_fullpath(root,cwd,sizeof(root)))return NULL;
    int n=snprintf(joined,sizeof(joined),"%s\\%s",root,path);if(n<0||(size_t)n>=sizeof(joined)||!_fullpath(resolved,joined,sizeof(resolved)))return NULL;
    if(!vm_path_inside_root(root,resolved))return NULL;
    size_t root_length=strlen(root);for(size_t i=root_length;i<=strlen(resolved);i++)if(resolved[i]=='\\'||resolved[i]=='/'||resolved[i]==0){char saved=resolved[i];resolved[i]=0;DWORD attributes=GetFileAttributesA(resolved);resolved[i]=saved;if(attributes!=INVALID_FILE_ATTRIBUTES&&(attributes&FILE_ATTRIBUTE_REPARSE_POINT))return NULL;}
    return slice(resolved,strlen(resolved));
#else
    char *root=realpath(".",NULL);if(!root)return NULL;size_t root_n=strlen(root),path_n=strlen(path);
    if(root_n>SIZE_MAX-path_n-2){free(root);return NULL;}char *joined=(char*)malloc(root_n+path_n+2);if(!joined){free(root);return NULL;}memcpy(joined,root,root_n);joined[root_n]='/';memcpy(joined+root_n+1,path,path_n+1);
    char *resolved=realpath(joined,NULL);if(resolved)free(joined);
    if(!resolved){char *slash=strrchr(joined,'/');if(!slash||!slash[1]){free(joined);free(root);return NULL;}char *leaf=slice(slash+1,strlen(slash+1));*slash=0;char *parent=realpath(joined,NULL);free(joined);if(!leaf||!parent){free(leaf);free(parent);free(root);return NULL;}size_t parent_n=strlen(parent),leaf_n=strlen(leaf);resolved=(char*)malloc(parent_n+leaf_n+2);if(resolved){memcpy(resolved,parent,parent_n);resolved[parent_n]='/';memcpy(resolved+parent_n+1,leaf,leaf_n+1);}free(parent);free(leaf);}
    if(!resolved){free(root);return NULL;}bool inside=vm_path_inside_root(root,resolved);free(root);if(!inside){free(resolved);return NULL;}return resolved;
#endif
}

static bool grow(void **p,size_t *cap,size_t count,size_t item){if(count<*cap)return true;if(!item||count==SIZE_MAX)return false;size_t n=*cap?(*cap>SIZE_MAX/2?SIZE_MAX/item:*cap*2):16;if(n<=count)n=count+1;if(n>SIZE_MAX/item)return false;void *q=realloc(*p,n*item);if(!q)return false;*p=q;*cap=n;return true;}
static bool emit(compiler *c,vm_op op,int a,double number,size_t *index){trg_vm_program *p=c->out;if(!grow((void**)&p->code,&p->code_capacity,p->code_count,sizeof(*p->code)))return fail(c,"out of memory generating TRG bytecode");if(index)*index=p->code_count;p->code[p->code_count++]=(vm_ins){op,a,number,cur(c)?cur(c)->line:1,-1};return true;}
static int find_var(compiler *c,const char *name,size_t n){
    trg_vm_program *p=c->out;
    if(c->current_function>=0){
        vm_function *f=&p->functions[c->current_function];
        for(size_t i=0;i<f->local_count;i++){int id=f->locals[i];if(strlen(p->vars[id].name)==n&&!memcmp(p->vars[id].name,name,n))return id;}
        for(size_t i=0;i<p->var_count;i++)if(p->vars[i].owner_function<0&&strlen(p->vars[i].name)==n&&!memcmp(p->vars[i].name,name,n))return (int)i;
        return -1;
    }
    for(size_t i=0;i<p->var_count;i++)if(p->vars[i].owner_function<0&&strlen(p->vars[i].name)==n&&!memcmp(p->vars[i].name,name,n))return (int)i;
    return -1;
}
static int declare_var(compiler *c,const char *name,size_t n,int type){
    trg_vm_program *p=c->out;
    if(c->current_function>=0){
        vm_function *scope=&p->functions[c->current_function];
        for(size_t i=0;i<scope->local_count;i++){int id=scope->locals[i];if(strlen(p->vars[id].name)==n&&!memcmp(p->vars[id].name,name,n))return -1;}
    }else if(find_var(c,name,n)>=0)return -1;
    if(p->var_count>=VM_MAX_VARS||!grow((void**)&p->vars,&p->var_capacity,p->var_count,sizeof(*p->vars)))return -1;
    char *copy=slice(name,n);if(!copy)return -1;
    int id=(int)p->var_count;p->vars[p->var_count++]=(vm_var){copy,type,c->current_function};
    if(c->current_function>=0){vm_function *f=&p->functions[c->current_function];if(!grow((void**)&f->locals,&f->local_capacity,f->local_count,sizeof(*f->locals)))return -1;f->locals[f->local_count++]=id;}
    return id;
}
static int add_string(compiler *c,const char *s,size_t n){trg_vm_program *p=c->out;if(p->string_count>=VM_MAX_CONSTS||!grow((void**)&p->strings,&p->string_capacity,p->string_count,sizeof(*p->strings)))return -1;char *copy=slice(s,n);if(!copy)return -1;p->strings[p->string_count]=(vm_const){copy,n};return (int)p->string_count++;}
static bool expect(compiler *c,trg_token_kind k,const char *message){if(match(c,k))return true;return fail(c,message);}
static int precedence(trg_token_kind k){switch(k){case TRG_TOKEN_OR:return 1;case TRG_TOKEN_AND:return 2;case TRG_TOKEN_EQUAL_EQUAL:case TRG_TOKEN_BANG_EQUAL:case TRG_TOKEN_EQUAL:return 3;case TRG_TOKEN_LESS:case TRG_TOKEN_LESS_EQUAL:case TRG_TOKEN_GREATER:case TRG_TOKEN_GREATER_EQUAL:return 4;case TRG_TOKEN_PLUS:case TRG_TOKEN_MINUS:return 5;case TRG_TOKEN_STAR:case TRG_TOKEN_SLASH:case TRG_TOKEN_PERCENT:return 6;case TRG_TOKEN_CARET:return 7;default:return 0;}}
static trg_token_kind expression_operator(compiler *c){const trg_token *t=cur(c);if(t&&t->kind==TRG_TOKEN_IDENTIFIER){if(trg_token_text_equals(c->source,t,"and"))return TRG_TOKEN_AND;if(trg_token_text_equals(c->source,t,"or"))return TRG_TOKEN_OR;}return t?t->kind:TRG_TOKEN_EOF;}
static bool expression(compiler *c,int minp);
static bool primary(compiler *c){const trg_token *t=cur(c);if(!t)return fail(c,"expected expression");
    if(match(c,TRG_TOKEN_NUMBER)){char *v=slice(c->source+t->offset,t->length);if(!v)return fail(c,"out of memory");char *end=NULL;errno=0;double d=strtod(v,&end);bool ok=end&&*end==0&&errno!=ERANGE;free(v);if(!ok)return fail(c,"invalid numeric literal");return emit(c,BC_PUSH_NUM,0,d,NULL);}
    if(match(c,TRG_TOKEN_STRING)){
        if(t->length&&c->source[t->offset]=='#'){
            int id=add_string(c,c->source+t->offset,t->length);
            if(id<0)return fail(c,"too many string constants");
            return emit(c,BC_PUSH_STR,id,0,NULL);
        }
        if(t->length<2)return fail(c,"invalid string literal");
        char *decoded=(char*)malloc(t->length);if(!decoded)return fail(c,"out of memory");
        size_t n=0;for(size_t i=1;i+1<t->length;i++){char ch=c->source[t->offset+i];if(ch=='\\'&&i+2<t->length){char e=c->source[++i];switch(e){case 'n':ch='\n';break;case 't':ch='\t';break;case 'r':ch='\r';break;default:ch=e;break;}}decoded[n++]=ch;}
        int id=add_string(c,decoded,n);free(decoded);if(id<0)return fail(c,"too many string constants");return emit(c,BC_PUSH_STR,id,0,NULL)&&emit(c,BC_INTERPOLATE,0,0,NULL);
    }
    if(match(c,TRG_TOKEN_LEFT_PAREN)){bool old=c->say_mode;c->say_mode=false;bool ok=expression(c,1);c->say_mode=old;if(!ok||!expect(c,TRG_TOKEN_RIGHT_PAREN,"expected ')' after expression"))return false;return true;}
    if(match(c,TRG_TOKEN_MINUS)||match(c,TRG_TOKEN_BANG)||isword(c,"not")){trg_token_kind op=t->kind;if(t->kind==TRG_TOKEN_IDENTIFIER){c->at++;op=TRG_TOKEN_BANG;}if(!expression(c,7))return false;return emit(c,op==TRG_TOKEN_MINUS?BC_NEG:BC_NOT,0,0,NULL);}
    if(t->kind==TRG_TOKEN_IDENTIFIER){
        int function_index=-1;
        for(size_t i=0;i<c->out->function_count;i++)if(strlen(c->out->functions[i].name)==t->length&&!memcmp(c->out->functions[i].name,c->source+t->offset,t->length)){function_index=(int)i;break;}
        if(function_index<0)for(size_t i=0;i<c->out->alias_count;i++)if(strlen(c->out->aliases[i].name)==t->length&&!memcmp(c->out->aliases[i].name,c->source+t->offset,t->length)){function_index=c->out->aliases[i].function_index;break;}
        if(function_index>=0&&c->at+1<c->token_count&&c->tokens[c->at+1].kind==TRG_TOKEN_LEFT_PAREN){
            c->at+=2;size_t argc=0;
            if(cur(c)&&cur(c)->kind!=TRG_TOKEN_RIGHT_PAREN){
                do{if(!expression(c,1))return false;argc++;}while(match(c,TRG_TOKEN_COMMA));
            }
            if(!expect(c,TRG_TOKEN_RIGHT_PAREN,"expected ')' after function arguments"))return false;
            if(c->out->functions[function_index].defined&&argc!=c->out->functions[function_index].parameter_count)return fail(c,"function argument count does not match parameters");
            if(!emit(c,BC_CALL,function_index,(double)argc,NULL))return false;
            c->out->code[c->out->code_count-1].destination=-1;
            return true;
        }
    }
    if(t->kind==TRG_TOKEN_IDENTIFIER&&c->at+2<c->token_count&&c->tokens[c->at+1].kind==TRG_TOKEN_DOT&&c->tokens[c->at+2].kind==TRG_TOKEN_IDENTIFIER){
        int object=find_var(c,c->source+t->offset,t->length);if(object<0)return fail(c,"member access requires a declared object");
        const trg_token *field=&c->tokens[c->at+2];int key=add_string(c,c->source+field->offset,field->length);if(key<0)return fail(c,"unable to compile member key");
        char temp_name[64];snprintf(temp_name,sizeof(temp_name),"__trg_member_%zu",c->out->var_count);int temp=declare_var(c,temp_name,strlen(temp_name),DECL_DYNAMIC);if(temp<0)return fail(c,"unable to allocate member temporary");
        c->at+=3;if(!emit(c,BC_LOAD,object,0,NULL)||!emit(c,BC_PUSH_STR,key,0,NULL)||!emit(c,BC_DICT_GET,0,0,NULL))return false;c->out->code[c->out->code_count-1].destination=temp;return emit(c,BC_LOAD,temp,0,NULL);
    }
    if(t->kind==TRG_TOKEN_IDENTIFIER&&trg_token_text_equals(c->source,t,"error_count")){c->at++;return emit(c,BC_LOAD_ERROR_COUNT,0,0,NULL);}
    if(t->kind==TRG_TOKEN_IDENTIFIER){c->at++;if(trg_token_text_equals(c->source,t,"true"))return emit(c,BC_PUSH_BOOL,1,0,NULL);if(trg_token_text_equals(c->source,t,"false"))return emit(c,BC_PUSH_BOOL,0,0,NULL);if(trg_token_text_equals(c->source,t,"sqrt")){if(!expect(c,TRG_TOKEN_LEFT_PAREN,"expected '(' after sqrt")||!expression(c,1)||!expect(c,TRG_TOKEN_RIGHT_PAREN,"expected ')' after sqrt argument"))return false;return emit(c,BC_SQRT,0,0,NULL);}int id=find_var(c,c->source+t->offset,t->length);if(id<0)return fail(c,"variable used before declaration");return emit(c,BC_LOAD,id,0,NULL);}
    return fail(c,"expected number, word, variable, or grouped expression");
}
static bool expression(compiler *c,int minp){if(!primary(c))return false;for(;;){const trg_token *t=cur(c);if(!t)break;trg_token_kind op=expression_operator(c);int p=precedence(op);if((c->say_mode&&op==TRG_TOKEN_SLASH)||p<minp||p==0)break;c->at++;if(op==TRG_TOKEN_AND||op==TRG_TOKEN_OR){size_t branch;if(!emit(c,op==TRG_TOKEN_AND?BC_JUMP_FALSE_KEEP:BC_JUMP_TRUE_KEEP,0,0,&branch))return false;if(!expression(c,p+1)||!emit(c,BC_TO_BOOL,0,0,NULL))return false;c->out->code[branch].a=(int)c->out->code_count;continue;}if(!expression(c,p+(op==TRG_TOKEN_CARET?0:1)))return false;vm_op bc;switch(op){case TRG_TOKEN_PLUS:bc=BC_ADD;break;case TRG_TOKEN_MINUS:bc=BC_SUB;break;case TRG_TOKEN_STAR:bc=BC_MUL;break;case TRG_TOKEN_SLASH:bc=BC_DIV;break;case TRG_TOKEN_PERCENT:bc=BC_MOD;break;case TRG_TOKEN_CARET:bc=BC_POW;break;case TRG_TOKEN_EQUAL:case TRG_TOKEN_EQUAL_EQUAL:bc=BC_EQ;break;case TRG_TOKEN_BANG_EQUAL:bc=BC_NE;break;case TRG_TOKEN_LESS:bc=BC_LT;break;case TRG_TOKEN_LESS_EQUAL:bc=BC_LE;break;case TRG_TOKEN_GREATER:bc=BC_GT;break;case TRG_TOKEN_GREATER_EQUAL:bc=BC_GE;break;default:return fail(c,"unsupported expression operator");}if(!emit(c,bc,0,0,NULL))return false;}return true;}
static bool dictionary_key_expression(compiler *c){
    const trg_token *first=cur(c);
    if(first&&first->kind==TRG_TOKEN_IDENTIFIER&&c->at+2<c->token_count&&c->tokens[c->at+1].kind==TRG_TOKEN_DOT&&c->tokens[c->at+2].kind==TRG_TOKEN_IDENTIFIER){
        size_t begin=first->offset,end=first->offset+first->length,scan=c->at+1;
        while(scan+1<c->token_count&&c->tokens[scan].kind==TRG_TOKEN_DOT&&c->tokens[scan+1].kind==TRG_TOKEN_IDENTIFIER){end=c->tokens[scan+1].offset+c->tokens[scan+1].length;scan+=2;}
        int key=add_string(c,c->source+begin,end-begin);if(key<0||!emit(c,BC_PUSH_STR,key,0,NULL))return fail(c,"unable to compile dotted dictionary key");c->at=scan;return true;
    }
    return expression(c,1);
}
static bool block(compiler *c);
static bool statement(compiler *c){skip_nl(c);const trg_token *t=cur(c);if(!t||t->kind==TRG_TOKEN_EOF||t->kind==TRG_TOKEN_RIGHT_PAREN)return true;
    if(isword(c,"struct")){
        c->at++;const trg_token *type_name=cur(c);if(!type_name||type_name->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"struct requires a type name");
        for(size_t i=0;i<c->struct_count;i++)if(strlen(c->structs[i].name)==type_name->length&&!memcmp(c->structs[i].name,c->source+type_name->offset,type_name->length))return fail(c,"duplicate struct type");
        if(!grow((void**)&c->structs,&c->struct_capacity,c->struct_count,sizeof(*c->structs)))return fail(c,"out of memory allocating struct type");
        vm_struct_def *def=&c->structs[c->struct_count++];memset(def,0,sizeof(*def));def->name=slice(c->source+type_name->offset,type_name->length);if(!def->name)return fail(c,"out of memory storing struct name");c->at++;
        if(!expect(c,TRG_TOKEN_LEFT_PAREN,"expected '(' before struct fields"))return false;skip_nl(c);
        while(cur(c)&&cur(c)->kind!=TRG_TOKEN_RIGHT_PAREN&&cur(c)->kind!=TRG_TOKEN_EOF){
            int field_type=DECL_DYNAMIC;
            if(isword(c,"num"))field_type=DECL_NUMBER;else if(isword(c,"word"))field_type=DECL_WORD;else if(isword(c,"bool")||isword(c,"boolean")||isword(c,"toggle"))field_type=DECL_BOOL;else if(isword(c,"list"))field_type=DECL_LIST;else if(isword(c,"color"))field_type=DECL_COLOR;else if(!isword(c,"var"))return fail(c,"struct fields must begin with a supported type");
            c->at++;const trg_token *field=cur(c);if(!field||field->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"expected struct field name");
            for(size_t j=0;j<def->field_count;j++)if(strlen(def->fields[j].name)==field->length&&!memcmp(def->fields[j].name,c->source+field->offset,field->length))return fail(c,"duplicate struct field");
            if(!grow((void**)&def->fields,&def->field_capacity,def->field_count,sizeof(*def->fields)))return fail(c,"out of memory allocating struct field");
            vm_struct_field *entry=&def->fields[def->field_count++];memset(entry,0,sizeof(*entry));entry->name=slice(c->source+field->offset,field->length);entry->declared_type=field_type;if(!entry->name)return fail(c,"out of memory storing struct field");c->at++;
            if(match(c,TRG_TOKEN_EQUAL)){entry->expression_start=c->at;while(cur(c)&&cur(c)->kind!=TRG_TOKEN_NEWLINE&&cur(c)->kind!=TRG_TOKEN_RIGHT_PAREN&&cur(c)->kind!=TRG_TOKEN_EOF)c->at++;entry->expression_end=c->at;if(entry->expression_start==entry->expression_end)return fail(c,"struct field initializer cannot be empty");}
            skip_nl(c);
        }
        if(!expect(c,TRG_TOKEN_RIGHT_PAREN,"expected ')' after struct fields"))return false;return true;
    }
    if(isword(c,"new")){
        c->at++;const trg_token *type=cur(c);if(!type||type->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"new requires a struct type");vm_struct_def *def=NULL;
        for(size_t i=0;i<c->struct_count;i++)if(strlen(c->structs[i].name)==type->length&&!memcmp(c->structs[i].name,c->source+type->offset,type->length)){def=&c->structs[i];break;}
        if(!def)return fail(c,"unknown struct type");c->at++;const trg_token *name=cur(c);if(!name||name->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"new requires an instance variable name");
        int instance=declare_var(c,c->source+name->offset,name->length,DECL_DICT);if(instance<0)return fail(c,"duplicate struct instance variable");c->at++;
        if(!emit(c,BC_MAKE_DICT,0,0,NULL)||!emit(c,BC_STORE,instance,0,NULL))return false;
        for(size_t i=0;i<def->field_count;i++){vm_struct_field *field=&def->fields[i];if(!emit(c,BC_LOAD,instance,0,NULL))return false;int key=add_string(c,field->name,strlen(field->name));if(key<0||!emit(c,BC_PUSH_STR,key,0,NULL))return fail(c,"unable to compile struct field");
            if(field->expression_end>field->expression_start){size_t saved=c->at;c->at=field->expression_start;if(!expression(c,1)||c->at!=field->expression_end){c->at=saved;return fail(c,"invalid struct field initializer");}c->at=saved;}
            else if(field->declared_type==DECL_NUMBER){if(!emit(c,BC_PUSH_NUM,0,0,NULL))return false;}
            else if(field->declared_type==DECL_BOOL){if(!emit(c,BC_PUSH_BOOL,0,0,NULL))return false;}
            else if(field->declared_type==DECL_LIST){if(!emit(c,BC_MAKE_LIST,0,0,NULL))return false;}
            else if(field->declared_type==DECL_COLOR){int color=add_string(c,"#FFFFFFFF",9);if(color<0||!emit(c,BC_PUSH_STR,color,0,NULL))return false;}
            else {int empty=add_string(c,"",0);if(empty<0||!emit(c,BC_PUSH_STR,empty,0,NULL))return false;}
            if(!emit(c,BC_DICT_SET,0,0,NULL))return false;
        }
        while(cur(c)&&cur(c)->kind!=TRG_TOKEN_NEWLINE&&cur(c)->kind!=TRG_TOKEN_EOF)c->at++;return true;
    }
    if(isword(c,"add")||isword(c,"use")){c->at++;size_t begin=0,end=0;const trg_token *first=NULL,*last=NULL;if(match(c,TRG_TOKEN_LEFT_PAREN)){first=cur(c);if(!first||first->kind==TRG_TOKEN_RIGHT_PAREN)return fail(c,"module import requires a name");last=first;while(cur(c)&&cur(c)->kind!=TRG_TOKEN_RIGHT_PAREN&&cur(c)->kind!=TRG_TOKEN_EOF){last=cur(c);c->at++;}if(!expect(c,TRG_TOKEN_RIGHT_PAREN,"expected ')' after add module"))return false;begin=first->offset;end=last->offset+last->length;}else{first=cur(c);if(!first||first->kind==TRG_TOKEN_NEWLINE||first->kind==TRG_TOKEN_EOF)return fail(c,"module import requires a name");last=first;while(cur(c)&&cur(c)->kind!=TRG_TOKEN_NEWLINE&&cur(c)->kind!=TRG_TOKEN_EOF){last=cur(c);c->at++;}begin=first->offset;end=last->offset+last->length;}int module=-1;if(first==last&&first->kind==TRG_TOKEN_STRING){if(first->length<2)return fail(c,"invalid quoted module name");char *decoded=(char*)malloc(first->length);if(!decoded)return fail(c,"out of memory");size_t n=0;for(size_t i=1;i+1<first->length;i++){char ch=c->source[first->offset+i];if(ch=='\\'&&i+2<first->length){char e=c->source[first->offset+(++i)];switch(e){case 'n':ch='\n';break;case 't':ch='\t';break;case 'r':ch='\r';break;default:ch=e;break;}}decoded[n++]=ch;}module=add_string(c,decoded,n);free(decoded);}else module=add_string(c,c->source+begin,end-begin);if(module<0||!emit(c,BC_IMPORT,module,0,NULL))return fail(c,"unable to compile module import");while(cur(c)&&cur(c)->kind!=TRG_TOKEN_NEWLINE&&cur(c)->kind!=TRG_TOKEN_EOF)c->at++;return true;}
    if(isword(c,"register")){
        c->at++;const trg_token *name=cur(c);if(!name||name->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"register requires a variable name");c->at++;
        int declared=DECL_DYNAMIC;if(isword(c,"num"))declared=DECL_NUMBER;else if(isword(c,"word"))declared=DECL_WORD;else if(isword(c,"toggle")||isword(c,"bool"))declared=DECL_BOOL;else if(isword(c,"list"))declared=DECL_LIST;else if(isword(c,"color"))declared=DECL_COLOR;else if(!isword(c,"var"))return fail(c,"register requires a supported variable type");c->at++;
        int id=declare_var(c,c->source+name->offset,name->length,declared);if(id<0)return fail(c,"duplicate registered variable");
        if(declared==DECL_NUMBER){if(!emit(c,BC_PUSH_NUM,0,0,NULL))return false;}else if(declared==DECL_BOOL){if(!emit(c,BC_PUSH_BOOL,0,0,NULL))return false;}else if(declared==DECL_LIST){if(!emit(c,BC_MAKE_LIST,0,0,NULL))return false;}else if(declared==DECL_COLOR){int color=add_string(c,"#FFFFFFFF",9);if(color<0||!emit(c,BC_PUSH_STR,color,0,NULL))return false;}else{int empty=add_string(c,"",0);if(empty<0||!emit(c,BC_PUSH_STR,empty,0,NULL))return false;}
        if(!emit(c,BC_STORE,id,0,NULL))return false;while(cur(c)&&cur(c)->kind!=TRG_TOKEN_NEWLINE&&cur(c)->kind!=TRG_TOKEN_EOF)c->at++;return true;
    }
    if(isword(c,"register_add")){c->at++;const trg_token *name=cur(c);if(!name||name->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"register_add requires a registered variable");c->at++;int id=find_var(c,c->source+name->offset,name->length);if(id<0)return fail(c,"register_add target must be registered");if(!emit(c,BC_LOAD,id,0,NULL)||!expression(c,1)||!emit(c,BC_ADD,0,0,NULL)||!emit(c,BC_STORE,id,0,NULL))return false;while(cur(c)&&cur(c)->kind!=TRG_TOKEN_NEWLINE&&cur(c)->kind!=TRG_TOKEN_EOF)c->at++;return true;}
    if(isword(c,"var")||isword(c,"num")||isword(c,"word")||isword(c,"bool")||isword(c,"boolean")||isword(c,"toggle")||isword(c,"list")||isword(c,"color")||isword(c,"dataframe")||isword(c,"code")){int declared=isword(c,"num")?DECL_NUMBER:isword(c,"word")?DECL_WORD:(isword(c,"bool")||isword(c,"boolean")||isword(c,"toggle"))?DECL_BOOL:isword(c,"list")?DECL_LIST:isword(c,"color")?DECL_COLOR:isword(c,"dataframe")?DECL_DATAFRAME:isword(c,"code")?DECL_CODE:DECL_DYNAMIC;c->at++;const trg_token *name=cur(c);if(!name||name->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"expected variable name after declaration");c->at++;int id=declare_var(c,c->source+name->offset,name->length,declared);if(id<0)return fail(c,"duplicate variable declaration or variable limit exceeded");if(match(c,TRG_TOKEN_EQUAL)){
        const trg_token *value=cur(c);
        if(declared==DECL_CODE){
            size_t begin=value?value->offset:0,scan=c->at,end=begin;
            while(scan<c->token_count&&c->tokens[scan].kind!=TRG_TOKEN_NEWLINE&&c->tokens[scan].kind!=TRG_TOKEN_EOF&&c->tokens[scan].kind!=TRG_TOKEN_RIGHT_PAREN){end=c->tokens[scan].offset+c->tokens[scan].length;scan++;}
            while(end>begin&&(c->source[end-1]==' '||c->source[end-1]=='\\t'))end--;
            int code_id=add_string(c,c->source+begin,end-begin);if(code_id<0||!emit(c,BC_PUSH_STR,code_id,0,NULL))return fail(c,"unable to compile code initializer");c->at=scan;
        }else if(declared==DECL_LIST){
            size_t count=0;
            if(cur(c)&&cur(c)->kind!=TRG_TOKEN_NEWLINE&&cur(c)->kind!=TRG_TOKEN_EOF){
                do{if(!expression(c,1))return false;count++;}while(match(c,TRG_TOKEN_COMMA));
            }
            if(count>VM_MAX_STACK||!emit(c,BC_MAKE_LIST,(int)count,0,NULL))return fail(c,"list initializer is too large");
        }else if(declared==DECL_WORD&&value&&value->kind==TRG_TOKEN_IDENTIFIER&&
           find_var(c,c->source+value->offset,value->length)<0){
            size_t begin=value->offset,scan=c->at,end=begin;
            while(scan<c->token_count&&c->tokens[scan].kind!=TRG_TOKEN_NEWLINE&&
                  c->tokens[scan].kind!=TRG_TOKEN_EOF&&c->tokens[scan].kind!=TRG_TOKEN_RIGHT_PAREN){
                end=c->tokens[scan].offset+c->tokens[scan].length;scan++;
            }
            while(end>begin&&(c->source[end-1]==' '||c->source[end-1]=='\t'))end--;
            int text_id=add_string(c,c->source+begin,end-begin);
            if(text_id<0||!emit(c,BC_PUSH_STR,text_id,0,NULL))return fail(c,"unable to compile word initializer");
            c->at=scan;
        }else if(!expression(c,1))return false;
    }else if(declared==DECL_NUMBER){if(!emit(c,BC_PUSH_NUM,0,0,NULL))return false;}else if(declared==DECL_WORD||declared==DECL_CODE){int empty=add_string(c,"",0);if(empty<0||!emit(c,BC_PUSH_STR,empty,0,NULL))return false;}else if(declared==DECL_LIST){if(!emit(c,BC_MAKE_LIST,0,0,NULL))return false;}else if(declared==DECL_COLOR){int color=add_string(c,"#FFFFFFFF",9);if(color<0||!emit(c,BC_PUSH_STR,color,0,NULL))return false;}else if(declared==DECL_DATAFRAME){if(!emit(c,BC_MAKE_DATAFRAME,0,0,NULL))return false;}else if(!emit(c,BC_PUSH_BOOL,0,0,NULL))return false;if(!emit(c,BC_STORE,id,0,NULL))return false;while(cur(c)&&cur(c)->kind!=TRG_TOKEN_NEWLINE&&cur(c)->kind!=TRG_TOKEN_EOF)c->at++;return true;}
    if(isword(c,"function")){
        c->at++;const trg_token *alias_name=cur(c);if(!alias_name||alias_name->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"function alias needs a name");c->at++;
        if(!expect(c,TRG_TOKEN_EQUAL,"function alias needs '='"))return false;
        const trg_token *source_name=cur(c);if(!source_name||source_name->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"function alias needs an existing function");
        int function_index=-1;for(size_t i=0;i<c->out->function_count;i++)if(strlen(c->out->functions[i].name)==source_name->length&&!memcmp(c->out->functions[i].name,c->source+source_name->offset,source_name->length)){function_index=(int)i;break;}
        if(function_index<0)return fail(c,"function alias source is not declared");
        for(size_t i=0;i<c->out->alias_count;i++)if(strlen(c->out->aliases[i].name)==alias_name->length&&!memcmp(c->out->aliases[i].name,c->source+alias_name->offset,alias_name->length))return fail(c,"duplicate function alias");
        if(!grow((void**)&c->out->aliases,&c->out->alias_capacity,c->out->alias_count,sizeof(*c->out->aliases)))return fail(c,"out of memory allocating function alias");
        char *copy=slice(c->source+alias_name->offset,alias_name->length);if(!copy)return fail(c,"out of memory storing function alias");
        c->out->aliases[c->out->alias_count++]=(vm_alias){copy,function_index};c->at++;
        while(cur(c)&&cur(c)->kind!=TRG_TOKEN_NEWLINE&&cur(c)->kind!=TRG_TOKEN_EOF)c->at++;return true;
    }
    if(isword(c,"define")||isword(c,"lambda")){
        c->at++;
        const trg_token *name=cur(c);
        if(!name||name->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"function declaration needs a name");
        size_t fn=SIZE_MAX;
        for(size_t i=0;i<c->out->function_count;i++)if(strlen(c->out->functions[i].name)==name->length&&!memcmp(c->out->functions[i].name,c->source+name->offset,name->length)){if(c->out->functions[i].defined)return fail(c,"duplicate function declaration");fn=i;break;}
        if(fn==SIZE_MAX){
            if(!grow((void**)&c->out->functions,&c->out->function_capacity,c->out->function_count,sizeof(*c->out->functions)))return fail(c,"out of memory allocating function metadata");
            fn=c->out->function_count++;memset(&c->out->functions[fn],0,sizeof(*c->out->functions));c->out->functions[fn].name=slice(c->source+name->offset,name->length);
            if(!c->out->functions[fn].name)return fail(c,"out of memory storing function name");
        }
        vm_function *f=&c->out->functions[fn];f->defined=true;
        c->at++;
        size_t jump_over;
        if(!emit(c,BC_JUMP,0,0,&jump_over))return false;
        int previous=c->current_function;c->current_function=(int)fn;
        while(cur(c)&&cur(c)->kind==TRG_TOKEN_IDENTIFIER){
            const trg_token *param=cur(c);int parameter_type=DECL_DYNAMIC;
            if(trg_token_text_equals(c->source,param,"num")||
               trg_token_text_equals(c->source,param,"word")||
               trg_token_text_equals(c->source,param,"toggle")||
               trg_token_text_equals(c->source,param,"bool")||
               trg_token_text_equals(c->source,param,"var")||trg_token_text_equals(c->source,param,"list")){
                if(trg_token_text_equals(c->source,param,"num"))parameter_type=DECL_NUMBER;
                else if(trg_token_text_equals(c->source,param,"word"))parameter_type=DECL_WORD;
                else if(trg_token_text_equals(c->source,param,"toggle")||trg_token_text_equals(c->source,param,"bool"))parameter_type=DECL_BOOL;else if(trg_token_text_equals(c->source,param,"list"))parameter_type=DECL_LIST;else if(trg_token_text_equals(c->source,param,"color"))parameter_type=DECL_COLOR;else if(trg_token_text_equals(c->source,param,"dictionary"))parameter_type=DECL_DICT;else if(trg_token_text_equals(c->source,param,"set"))parameter_type=DECL_SET;
                c->at++;param=cur(c);
                if(!param||param->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"expected parameter name after parameter type");
            }
            int id=declare_var(c,c->source+param->offset,param->length,parameter_type);
            if(id<0)return fail(c,"duplicate function parameter");
            if(!grow((void**)&f->parameters,&f->parameter_capacity,f->parameter_count,sizeof(*f->parameters)))
                return fail(c,"out of memory allocating function parameters");
            f->parameters[f->parameter_count++]=id;c->at++;
        }
        if(!expect(c,TRG_TOKEN_LEFT_PAREN,"expected '(' before function body"))return false;
        f->entry=c->out->code_count;
        if(!block(c))return false;
        int empty=add_string(c,"",0);
        if(empty<0||!emit(c,BC_PUSH_STR,empty,0,NULL)||!emit(c,BC_RETURN,0,0,NULL))return false;
        c->out->code[jump_over].a=(int)c->out->code_count;
        c->current_function=previous;
        return true;
    }
    if(isword(c,"return")){
        if(c->current_function<0)return fail(c,"return is only valid inside a function");
        c->at++;
        if(!cur(c)||cur(c)->kind==TRG_TOKEN_NEWLINE||cur(c)->kind==TRG_TOKEN_EOF||cur(c)->kind==TRG_TOKEN_RIGHT_PAREN){
            int empty=add_string(c,"",0);
            if(empty<0||!emit(c,BC_PUSH_STR,empty,0,NULL))return fail(c,"unable to compile empty return");
        }else if(!expression(c,1))return false;
        if(!emit(c,BC_RETURN,0,0,NULL))return false;
        while(cur(c)&&cur(c)->kind!=TRG_TOKEN_NEWLINE&&cur(c)->kind!=TRG_TOKEN_EOF&&cur(c)->kind!=TRG_TOKEN_RIGHT_PAREN)c->at++;
        return true;
    }
    if(isword(c,"stack")||isword(c,"queue")){
        c->at++;const trg_token *name=cur(c);if(!name||name->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"stack/queue requires a variable name");
        int id=declare_var(c,c->source+name->offset,name->length,DECL_LIST);if(id<0)return fail(c,"duplicate stack/queue declaration");c->at++;
        return emit(c,BC_MAKE_LIST,0,0,NULL)&&emit(c,BC_STORE,id,0,NULL);
    }
    if(isword(c,"stack_push")||isword(c,"queue_enqueue")){
        c->at++;const trg_token *name=cur(c);if(!name||name->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"stack/queue insertion requires a variable name");c->at++;
        int id=find_var(c,c->source+name->offset,name->length);if(id<0)return fail(c,"stack/queue must be declared first");
        return emit(c,BC_LOAD,id,0,NULL)&&expression(c,1)&&emit(c,BC_LIST_APPEND,0,0,NULL);
    }
    if(isword(c,"stack_pop")||isword(c,"queue_dequeue")){
        bool queue=isword(c,"queue_dequeue");c->at++;const trg_token *name=cur(c);if(!name||name->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"stack/queue removal requires a variable name");c->at++;
        int id=find_var(c,c->source+name->offset,name->length);if(id<0)return fail(c,"stack/queue must be declared first");
        const trg_token *target=cur(c);if(!target||target->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"stack/queue removal requires a destination");int dest=find_var(c,c->source+target->offset,target->length);if(dest<0)dest=declare_var(c,c->source+target->offset,target->length,DECL_DYNAMIC);if(dest<0)return fail(c,"unable to allocate stack/queue destination");c->at++;
        if(!emit(c,BC_LOAD,id,0,NULL)||!emit(c,queue?BC_LIST_POP_FRONT:BC_LIST_POP,0,0,NULL))return false;c->out->code[c->out->code_count-1].destination=dest;
        while(cur(c)&&cur(c)->kind!=TRG_TOKEN_NEWLINE&&cur(c)->kind!=TRG_TOKEN_EOF)c->at++;return true;
    }
    if(isword(c,"stack_peek")||isword(c,"queue_peek")){
        bool queue=isword(c,"queue_peek");c->at++;const trg_token *name=cur(c);if(!name||name->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"stack/queue peek requires a variable name");c->at++;
        int id=find_var(c,c->source+name->offset,name->length);if(id<0)return fail(c,"stack/queue must be declared first");
        const trg_token *target=cur(c);if(!target||target->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"stack/queue peek requires a destination");int dest=find_var(c,c->source+target->offset,target->length);if(dest<0)dest=declare_var(c,c->source+target->offset,target->length,DECL_DYNAMIC);if(dest<0)return fail(c,"unable to allocate stack/queue destination");c->at++;
        if(!emit(c,BC_LOAD,id,0,NULL))return false;
        if(queue){if(!emit(c,BC_PUSH_NUM,0,0,NULL))return false;}
        else if(!emit(c,BC_LOAD,id,0,NULL)||!emit(c,BC_LENGTH,0,0,NULL)||!emit(c,BC_PUSH_NUM,0,1,NULL)||!emit(c,BC_SUB,0,0,NULL))return false;
        if(!emit(c,BC_LIST_GET,0,0,NULL))return false;c->out->code[c->out->code_count-1].destination=dest;
        while(cur(c)&&cur(c)->kind!=TRG_TOKEN_NEWLINE&&cur(c)->kind!=TRG_TOKEN_EOF)c->at++;return true;
    }
    if(isword(c,"dictionary")){
        c->at++;const trg_token *name=cur(c);if(!name||name->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"dictionary requires a variable name");
        int id=declare_var(c,c->source+name->offset,name->length,DECL_DICT);if(id<0)return fail(c,"duplicate dictionary declaration");c->at++;
        return emit(c,BC_MAKE_DICT,0,0,NULL)&&emit(c,BC_STORE,id,0,NULL);
    }
    if(isword(c,"set_create")){
        c->at++;const trg_token *name=cur(c);if(!name||name->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"set_create requires a variable name");
        int id=declare_var(c,c->source+name->offset,name->length,DECL_SET);if(id<0)return fail(c,"duplicate set declaration");c->at++;
        return emit(c,BC_MAKE_SET,0,0,NULL)&&emit(c,BC_STORE,id,0,NULL);
    }
    if(isword(c,"dict_set")){
        c->at++;const trg_token *name=cur(c);if(!name||name->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"dict_set requires a dictionary name");c->at++;
        int id=find_var(c,c->source+name->offset,name->length);if(id<0)return fail(c,"dictionary must be declared first");
        if(!emit(c,BC_LOAD,id,0,NULL)||!dictionary_key_expression(c)||!expression(c,1)||!emit(c,BC_DICT_SET,0,0,NULL))return false;
        while(cur(c)&&cur(c)->kind!=TRG_TOKEN_NEWLINE&&cur(c)->kind!=TRG_TOKEN_EOF)c->at++;return true;
    }
    if(isword(c,"dict_get")||isword(c,"dict_remove")||isword(c,"dict_has")||isword(c,"dict_count")){
        bool get=isword(c,"dict_get"),remove=isword(c,"dict_remove"),has=isword(c,"dict_has"),count=isword(c,"dict_count");
        c->at++;const trg_token *name=cur(c);if(!name||name->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"dictionary command requires a dictionary name");c->at++;
        int id=find_var(c,c->source+name->offset,name->length);if(id<0)return fail(c,"dictionary must be declared first");
        if(!emit(c,BC_LOAD,id,0,NULL))return false;
        if(!count&&!dictionary_key_expression(c))return false;
        if(remove){if(!emit(c,BC_DICT_REMOVE,0,0,NULL))return false;}
        else if(get||has){
            const trg_token *target=cur(c);if(!target||target->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"dictionary query requires a destination variable");
            int dest=find_var(c,c->source+target->offset,target->length);if(dest<0)dest=declare_var(c,c->source+target->offset,target->length,DECL_DYNAMIC);
            if(dest<0)return fail(c,"unable to allocate dictionary result variable");c->at++;
            if(!emit(c,get?BC_DICT_GET:BC_DICT_HAS,0,0,NULL))return false;c->out->code[c->out->code_count-1].destination=dest;
        }else{
            const trg_token *target=cur(c);if(!target||target->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"dict_count requires a destination variable");
            int dest=find_var(c,c->source+target->offset,target->length);if(dest<0)dest=declare_var(c,c->source+target->offset,target->length,DECL_DYNAMIC);
            if(dest<0)return fail(c,"unable to allocate dictionary count variable");c->at++;
            if(!emit(c,BC_DICT_COUNT,0,0,NULL)||!emit(c,BC_STORE,dest,0,NULL))return false;
        }
        while(cur(c)&&cur(c)->kind!=TRG_TOKEN_NEWLINE&&cur(c)->kind!=TRG_TOKEN_EOF)c->at++;return true;
    }
    if(isword(c,"set_add")||isword(c,"set_has")||isword(c,"set_count")){
        bool has=isword(c,"set_has"),count=isword(c,"set_count");c->at++;
        const trg_token *name=cur(c);if(!name||name->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"set command requires a set name");c->at++;
        int id=find_var(c,c->source+name->offset,name->length);if(id<0)return fail(c,"set must be declared first");
        if(!emit(c,BC_LOAD,id,0,NULL))return false;
        if(!count&&!expression(c,1))return false;
        if(!has&&!count){if(!emit(c,BC_SET_ADD,0,0,NULL))return false;}
        else{
            const trg_token *target=cur(c);if(!target||target->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"set query requires a destination variable");
            int dest=find_var(c,c->source+target->offset,target->length);if(dest<0)dest=declare_var(c,c->source+target->offset,target->length,DECL_DYNAMIC);
            if(dest<0)return fail(c,"unable to allocate set result variable");c->at++;
            if(!emit(c,has?BC_SET_HAS:BC_SET_COUNT,0,0,NULL)||!emit(c,BC_STORE,dest,0,NULL))return false;
        }
        while(cur(c)&&cur(c)->kind!=TRG_TOKEN_NEWLINE&&cur(c)->kind!=TRG_TOKEN_EOF)c->at++;return true;
    }
    if(isword(c,"assert")){
        c->at++;if(!expression(c,1))return false;return emit(c,BC_ASSERT,0,0,NULL);
    }
    if(isword(c,"assert_equal")){
        c->at++;if(!expression(c,1)||!expression(c,1))return false;return emit(c,BC_ASSERT_EQUAL,0,0,NULL);
    }
    if(isword(c,"try")){
        c->at++;if(!expect(c,TRG_TOKEN_LEFT_PAREN,"expected '(' after try"))return false;
        size_t begin;if(!emit(c,BC_TRY_BEGIN,0,0,&begin)||!block(c))return false;
        if(!emit(c,BC_TRY_END,0,0,NULL))return false;
        size_t done;if(!emit(c,BC_JUMP,0,0,&done))return false;
        skip_nl(c);
        if(!isword(c,"catch"))return fail(c,"try block must be followed by catch");
        c->at++;const trg_token *error_name=cur(c);if(!error_name||error_name->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"catch requires an error variable");
        int error_slot=find_var(c,c->source+error_name->offset,error_name->length);
        if(error_slot<0)error_slot=declare_var(c,c->source+error_name->offset,error_name->length,DECL_WORD);
        if(error_slot<0)return fail(c,"unable to allocate catch error variable");
        if(c->out->vars[error_slot].declared_type!=DECL_WORD&&c->out->vars[error_slot].declared_type!=DECL_DYNAMIC)return fail(c,"catch error variable must be word or var");c->at++;
        c->out->code[begin].a=(int)c->out->code_count;c->out->code[begin].destination=error_slot;
        if(!expect(c,TRG_TOKEN_LEFT_PAREN,"expected '(' after catch variable")||!block(c))return false;
        c->out->code[begin].number=(double)c->out->code_count;c->out->code[done].a=(int)c->out->code_count;return true;
    }
    if(isword(c,"throw")){
        c->at++;if(!expression(c,1))return false;return emit(c,BC_THROW,0,0,NULL);
    }
    if(isword(c,"exists")){
        c->at++;const trg_token *name=cur(c);if(!name||name->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"exists needs a variable name");int found=find_var(c,c->source+name->offset,name->length);c->at++;
        const trg_token *target=cur(c);if(!target||target->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"exists needs a destination variable");int dest=find_var(c,c->source+target->offset,target->length);if(dest<0)dest=declare_var(c,c->source+target->offset,target->length,DECL_DYNAMIC);if(dest<0)return fail(c,"unable to allocate exists destination");c->at++;
        return emit(c,BC_PUSH_BOOL,found>=0?1:0,0,NULL)&&emit(c,BC_STORE,dest,0,NULL);
    }
    if(isword(c,"test")){
        c->at++;
        if(isword(c,"begin")){c->at++;if(!expression(c,1)||!emit(c,BC_POP,0,0,NULL))return false;while(cur(c)&&cur(c)->kind!=TRG_TOKEN_NEWLINE&&cur(c)->kind!=TRG_TOKEN_EOF)c->at++;return true;}
        if(isword(c,"assert")){c->at++;if(!expression(c,1))return false;return emit(c,BC_ASSERT,0,0,NULL);}
        if(isword(c,"equal")){c->at++;if(!expression(c,1)||!expression(c,1))return false;return emit(c,BC_ASSERT_EQUAL,0,0,NULL);}
        if(isword(c,"summary")){c->at++;int id=add_string(c,"All tests passed",16);return id>=0&&emit(c,BC_PUSH_STR,id,0,NULL)&&emit(c,BC_SAY,0,0,NULL);}
        return fail(c,"unknown test command");
    }
    if(isword(c,"format")){
        c->at++;if(!expression(c,1))return false;
        const trg_token *target=cur(c);if(!target||target->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"format requires a destination variable");
        int dest=find_var(c,c->source+target->offset,target->length);if(dest<0)dest=declare_var(c,c->source+target->offset,target->length,DECL_DYNAMIC);if(dest<0)return fail(c,"unable to allocate format destination");c->at++;
        return emit(c,BC_INTERPOLATE,0,0,NULL)&&emit(c,BC_STORE,dest,0,NULL);
    }
    if(isword(c,"file")){
        c->at++;const trg_token *operation=cur(c);if(!operation||operation->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"file requires an operation");c->at++;
        if(trg_token_text_equals(c->source,operation,"read")||trg_token_text_equals(c->source,operation,"exists")||trg_token_text_equals(c->source,operation,"size")||trg_token_text_equals(c->source,operation,"list")||trg_token_text_equals(c->source,operation,"is_directory")){
            if(!expression(c,1))return false;const trg_token *target=cur(c);if(!target||target->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"file operation requires a destination variable");
            vm_op op=trg_token_text_equals(c->source,operation,"read")?BC_FILE_READ:trg_token_text_equals(c->source,operation,"exists")?BC_FILE_EXISTS:trg_token_text_equals(c->source,operation,"size")?BC_FILE_SIZE:trg_token_text_equals(c->source,operation,"list")?BC_FILE_LIST:BC_FILE_IS_DIRECTORY;int result_type=op==BC_FILE_READ?DECL_WORD:op==BC_FILE_SIZE?DECL_NUMBER:op==BC_FILE_LIST?DECL_LIST:DECL_BOOL;int dest=find_var(c,c->source+target->offset,target->length);if(dest<0)dest=declare_var(c,c->source+target->offset,target->length,result_type);if(dest<0)return fail(c,"unable to allocate file result variable");c->at++;
            return emit(c,op,0,0,NULL)&&((c->out->code[c->out->code_count-1].destination=dest),true);
        }
        if(trg_token_text_equals(c->source,operation,"write")||trg_token_text_equals(c->source,operation,"append")){
            if(!expression(c,1)||!expression(c,1))return false;
            return emit(c,trg_token_text_equals(c->source,operation,"write")?BC_FILE_WRITE:BC_FILE_APPEND,0,0,NULL);
        }
        if(trg_token_text_equals(c->source,operation,"mkdir")||trg_token_text_equals(c->source,operation,"rmdir")){
            if(!expression(c,1))return false;return emit(c,trg_token_text_equals(c->source,operation,"mkdir")?BC_FILE_MKDIR:BC_FILE_RMDIR,0,0,NULL);
        }
        if(trg_token_text_equals(c->source,operation,"delete")){
            if(!expression(c,1))return false;return emit(c,BC_FILE_DELETE,0,0,NULL);
        }
        if(trg_token_text_equals(c->source,operation,"copy")||trg_token_text_equals(c->source,operation,"move")){
            if(!expression(c,1)||!expression(c,1))return false;
            return emit(c,trg_token_text_equals(c->source,operation,"copy")?BC_FILE_COPY:BC_FILE_MOVE,0,0,NULL);
        }
        return fail(c,"unsupported file operation");
    }
    if(isword(c,"data")){
        c->at++;const trg_token *operation=cur(c);if(!operation||operation->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"data requires an operation");c->at++;
        if(trg_token_text_equals(c->source,operation,"load")){
            if(!expression(c,1))return false;const trg_token *target=cur(c);if(!target||target->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"data load requires a destination variable");
            int dest=find_var(c,c->source+target->offset,target->length);if(dest<0)dest=declare_var(c,c->source+target->offset,target->length,DECL_DYNAMIC);if(dest<0)return fail(c,"unable to allocate dataframe destination");c->at++;
            return emit(c,BC_DATA_LOAD,0,0,NULL)&&((c->out->code[c->out->code_count-1].destination=dest),true);
        }
        if(trg_token_text_equals(c->source,operation,"join")){
            const trg_token *left=cur(c);if(!left||left->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"data join requires a left dataframe");int left_id=find_var(c,c->source+left->offset,left->length);if(left_id<0)return fail(c,"left dataframe must be loaded first");c->at++;
            const trg_token *right=cur(c);if(!right||right->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"data join requires a right dataframe");int right_id=find_var(c,c->source+right->offset,right->length);if(right_id<0)return fail(c,"right dataframe must be loaded first");c->at++;
            const trg_token *left_key=cur(c);if(!left_key||left_key->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"data join requires a left key");int left_key_id=add_string(c,c->source+left_key->offset,left_key->length);c->at++;
            const trg_token *right_key=cur(c);if(!right_key||right_key->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"data join requires a right key");int right_key_id=add_string(c,c->source+right_key->offset,right_key->length);c->at++;
            const trg_token *target=cur(c);if(!target||target->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"data join requires a destination");int dest=find_var(c,c->source+target->offset,target->length);if(dest<0)dest=declare_var(c,c->source+target->offset,target->length,DECL_DYNAMIC);if(dest<0||left_key_id<0||right_key_id<0)return fail(c,"unable to allocate data join result");c->at++;
            return emit(c,BC_LOAD,left_id,0,NULL)&&emit(c,BC_LOAD,right_id,0,NULL)&&emit(c,BC_PUSH_STR,left_key_id,0,NULL)&&emit(c,BC_PUSH_STR,right_key_id,0,NULL)&&emit(c,BC_DATA_JOIN,0,0,NULL)&&emit(c,BC_STORE,dest,0,NULL);
        }
        const trg_token *source=cur(c);if(!source||source->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"data operation requires a dataframe variable");
        int source_id=find_var(c,c->source+source->offset,source->length);if(source_id<0)return fail(c,"dataframe must be loaded first");c->at++;
        if(trg_token_text_equals(c->source,operation,"head")){
            if(!emit(c,BC_LOAD,source_id,0,NULL)||!expression(c,1))return false;
            return emit(c,BC_DATA_HEAD,0,0,NULL);
        }
        if(trg_token_text_equals(c->source,operation,"drop")){
            const trg_token *column=cur(c);if(!column||column->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"data drop requires a column name");int key=add_string(c,c->source+column->offset,column->length);c->at++;
            return key>=0&&emit(c,BC_LOAD,source_id,0,NULL)&&emit(c,BC_PUSH_STR,key,0,NULL)&&emit(c,BC_DATA_DROP,0,0,NULL);
        }
        if(trg_token_text_equals(c->source,operation,"rename")){
            const trg_token *old_name=cur(c);if(!old_name||old_name->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"data rename requires an existing column");int old_key=add_string(c,c->source+old_name->offset,old_name->length);c->at++;
            const trg_token *new_name=cur(c);if(!new_name||new_name->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"data rename requires a new column name");int new_key=add_string(c,c->source+new_name->offset,new_name->length);c->at++;
            return old_key>=0&&new_key>=0&&emit(c,BC_LOAD,source_id,0,NULL)&&emit(c,BC_PUSH_STR,old_key,0,NULL)&&emit(c,BC_PUSH_STR,new_key,0,NULL)&&emit(c,BC_DATA_RENAME,0,0,NULL);
        }
        if(trg_token_text_equals(c->source,operation,"rows")||trg_token_text_equals(c->source,operation,"columns")){
            const trg_token *target=cur(c);if(!target||target->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"data rows/columns requires a destination");
            int dest=find_var(c,c->source+target->offset,target->length);if(dest<0)dest=declare_var(c,c->source+target->offset,target->length,DECL_DYNAMIC);if(dest<0)return fail(c,"unable to allocate dataframe count destination");c->at++;
            return emit(c,BC_LOAD,source_id,0,NULL)&&emit(c,trg_token_text_equals(c->source,operation,"rows")?BC_DATA_ROWS:BC_DATA_COLUMNS,0,0,NULL)&&emit(c,BC_STORE,dest,0,NULL);
        }
        if(trg_token_text_equals(c->source,operation,"mean")||trg_token_text_equals(c->source,operation,"median")||trg_token_text_equals(c->source,operation,"std")||trg_token_text_equals(c->source,operation,"sum")||trg_token_text_equals(c->source,operation,"min")||trg_token_text_equals(c->source,operation,"max")){
            const trg_token *column=cur(c);if(!column||column->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"data statistic requires a column name");
            int key=add_string(c,c->source+column->offset,column->length);c->at++;const trg_token *target=cur(c);if(!target||target->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"data statistic requires a destination");
            int dest=find_var(c,c->source+target->offset,target->length);if(dest<0)dest=declare_var(c,c->source+target->offset,target->length,DECL_DYNAMIC);if(dest<0||key<0)return fail(c,"unable to allocate data statistic destination");c->at++;
            vm_op op=trg_token_text_equals(c->source,operation,"mean")?BC_DATA_MEAN:trg_token_text_equals(c->source,operation,"median")?BC_DATA_MEDIAN:trg_token_text_equals(c->source,operation,"std")?BC_DATA_STD:trg_token_text_equals(c->source,operation,"sum")?BC_DATA_SUM:trg_token_text_equals(c->source,operation,"min")?BC_DATA_MIN:BC_DATA_MAX;
            return emit(c,BC_LOAD,source_id,0,NULL)&&emit(c,BC_PUSH_STR,key,0,NULL)&&emit(c,op,0,0,NULL)&&emit(c,BC_STORE,dest,0,NULL);
        }
        if(trg_token_text_equals(c->source,operation,"aggregate")){
            const trg_token *group_column=cur(c);if(!group_column||group_column->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"data aggregate requires a group column");int group_key=add_string(c,c->source+group_column->offset,group_column->length);c->at++;
            const trg_token *value_column=cur(c);if(!value_column||value_column->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"data aggregate requires a value column");int value_key=add_string(c,c->source+value_column->offset,value_column->length);c->at++;
            const trg_token *aggregation=cur(c);if(!aggregation||aggregation->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"data aggregate requires sum, mean, min, max or count");int aggregation_id=add_string(c,c->source+aggregation->offset,aggregation->length);bool supported=trg_token_text_equals(c->source,aggregation,"sum")||trg_token_text_equals(c->source,aggregation,"mean")||trg_token_text_equals(c->source,aggregation,"min")||trg_token_text_equals(c->source,aggregation,"max")||trg_token_text_equals(c->source,aggregation,"count");if(!supported)return fail(c,"unsupported dataframe aggregation");c->at++;
            const trg_token *target=cur(c);if(!target||target->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"data aggregate requires a destination");int dest=find_var(c,c->source+target->offset,target->length);if(dest<0)dest=declare_var(c,c->source+target->offset,target->length,DECL_DICT);if(dest<0||group_key<0||value_key<0||aggregation_id<0)return fail(c,"unable to allocate grouped aggregation destination");c->at++;
            return emit(c,BC_LOAD,source_id,0,NULL)&&emit(c,BC_PUSH_STR,group_key,0,NULL)&&emit(c,BC_PUSH_STR,value_key,0,NULL)&&emit(c,BC_PUSH_STR,aggregation_id,0,NULL)&&emit(c,BC_DATA_AGGREGATE,0,0,NULL)&&emit(c,BC_STORE,dest,0,NULL);
        }
        if(trg_token_text_equals(c->source,operation,"pivot")){
            const row_name=cur(c);if(!row_name||row_name->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"data pivot requires a row-group column");int row_key=add_string(c,c->source+row_name->offset,row_name->length);c->at++;
            const column_name=cur(c);if(!column_name||column_name->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"data pivot requires a column-group column");int column_key=add_string(c,c->source+column_name->offset,column_name->length);c->at++;
            const value_name=cur(c);if(!value_name||value_name->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"data pivot requires a numeric value column");int value_key=add_string(c,c->source+value_name->offset,value_name->length);c->at++;
            const target=cur(c);if(!target||target->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"data pivot requires a destination");int dest=find_var(c,c->source+target->offset,target->length);if(dest<0)dest=declare_var(c,c->source+target->offset,target->length,DECL_DATAFRAME);if(dest<0||row_key<0||column_key<0||value_key<0)return fail(c,"unable to allocate pivot destination");c->at++;
            return emit(c,BC_LOAD,source_id,0,NULL)&&emit(c,BC_PUSH_STR,row_key,0,NULL)&&emit(c,BC_PUSH_STR,column_key,0,NULL)&&emit(c,BC_PUSH_STR,value_key,0,NULL)&&emit(c,BC_DATA_PIVOT,0,0,NULL)&&emit(c,BC_STORE,dest,0,NULL);
        }
        if(trg_token_text_equals(c->source,operation,"filter")){
            const trg_token *column=cur(c);if(!column||column->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"data filter requires a column name");int key=add_string(c,c->source+column->offset,column->length);c->at++;
            const trg_token *comparison=cur(c);if(!comparison)return fail(c,"data filter requires a comparison operator");size_t comparison_length=comparison->length;char *comparison_text=slice(c->source+comparison->offset,comparison_length);if(!comparison_text)return fail(c,"unable to read data filter operator");bool valid_comparison=!strcmp(comparison_text,">")||!strcmp(comparison_text,">=")||!strcmp(comparison_text,"<")||!strcmp(comparison_text,"<=")||!strcmp(comparison_text,"=")||!strcmp(comparison_text,"==")||!strcmp(comparison_text,"!=")||!strcmp(comparison_text,"contains");int comparison_id=valid_comparison?add_string(c,comparison_text,comparison_length):-1;free(comparison_text);if(!valid_comparison)return fail(c,"unsupported data filter comparison operator");c->at++;
            if(!expression(c,1))return false;const trg_token *target=cur(c);if(!target||target->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"data filter requires a destination");
            int dest=find_var(c,c->source+target->offset,target->length);if(dest<0)dest=declare_var(c,c->source+target->offset,target->length,DECL_DATAFRAME);if(dest<0||key<0||comparison_id<0)return fail(c,"unable to allocate data filter destination");c->at++;
            return emit(c,BC_LOAD,source_id,0,NULL)&&emit(c,BC_PUSH_STR,key,0,NULL)&&emit(c,BC_PUSH_STR,comparison_id,0,NULL)&&emit(c,BC_DATA_FILTER,0,0,NULL)&&emit(c,BC_STORE,dest,0,NULL);
        }
        if(trg_token_text_equals(c->source,operation,"sort")){
            const trg_token *column=cur(c);if(!column||column->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"data sort requires a column");int key=add_string(c,c->source+column->offset,column->length);c->at++;
            const trg_token *direction=cur(c);if(!direction||direction->kind!=TRG_TOKEN_IDENTIFIER||(!trg_token_text_equals(c->source,direction,"asc")&&!trg_token_text_equals(c->source,direction,"ascending")&&!trg_token_text_equals(c->source,direction,"desc")&&!trg_token_text_equals(c->source,direction,"descending")))return fail(c,"data sort requires asc or desc");int dir=add_string(c,c->source+direction->offset,direction->length);c->at++;
            return key>=0&&dir>=0&&emit(c,BC_LOAD,source_id,0,NULL)&&emit(c,BC_PUSH_STR,key,0,NULL)&&emit(c,BC_PUSH_STR,dir,0,NULL)&&emit(c,BC_DATA_SORT,0,0,NULL);
        }
        if(trg_token_text_equals(c->source,operation,"unique")||trg_token_text_equals(c->source,operation,"group")){
            bool unique=trg_token_text_equals(c->source,operation,"unique");const trg_token *column=cur(c);if(!column||column->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"data unique/group requires a column");int key=add_string(c,c->source+column->offset,column->length);c->at++;
            const trg_token *target=cur(c);if(!target||target->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"data unique/group requires a destination");int dest=find_var(c,c->source+target->offset,target->length);if(dest<0)dest=declare_var(c,c->source+target->offset,target->length,unique?DECL_LIST:DECL_DICT);if(dest<0||key<0)return fail(c,"unable to allocate data result");c->at++;
            return emit(c,BC_LOAD,source_id,0,NULL)&&emit(c,BC_PUSH_STR,key,0,NULL)&&emit(c,unique?BC_DATA_UNIQUE:BC_DATA_GROUP,0,0,NULL)&&emit(c,BC_STORE,dest,0,NULL);
        }
        if(trg_token_text_equals(c->source,operation,"show"))return emit(c,BC_LOAD,source_id,0,NULL)&&emit(c,BC_DATA_SHOW,0,0,NULL);
        if(trg_token_text_equals(c->source,operation,"save")){
            if(!emit(c,BC_LOAD,source_id,0,NULL)||!expression(c,1))return false;return emit(c,BC_DATA_SAVE,0,0,NULL);
        }
        return fail(c,"unsupported data operation");
    }
    if(isword(c,"math")||isword(c,"add_numbers")||isword(c,"subtract_numbers")||isword(c,"multiply_numbers")||isword(c,"divide_numbers")||isword(c,"square_root")||isword(c,"round_number")||isword(c,"absolute_number")||isword(c,"minimum")||isword(c,"maximum")||isword(c,"distance_between")){
        bool math_prefix=isword(c,"math");const trg_token *operation=math_prefix?(c->at+1<c->token_count?&c->tokens[c->at+1]:NULL):cur(c);
        if(!operation||operation->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"math requires an operation name");
        int op=-1,count=0;
        if(trg_token_text_equals(c->source,operation,"sin")){op=0;count=1;}
        else if(trg_token_text_equals(c->source,operation,"cos")){op=1;count=1;}
        else if(trg_token_text_equals(c->source,operation,"tan")){op=2;count=1;}
        else if(trg_token_text_equals(c->source,operation,"sqrt")){op=3;count=1;}
        else if(trg_token_text_equals(c->source,operation,"round")){op=4;count=1;}
        else if(trg_token_text_equals(c->source,operation,"abs")){op=5;count=1;}
        else if(trg_token_text_equals(c->source,operation,"floor")){op=6;count=1;}
        else if(trg_token_text_equals(c->source,operation,"ceil")){op=7;count=1;}
        else if(trg_token_text_equals(c->source,operation,"min")){op=8;count=2;}
        else if(trg_token_text_equals(c->source,operation,"max")){op=9;count=2;}
        else if(trg_token_text_equals(c->source,operation,"clamp")){op=10;count=3;}
        else if(trg_token_text_equals(c->source,operation,"distance")){op=11;count=4;}
        else if(trg_token_text_equals(c->source,operation,"add")){op=12;count=2;}
        else if(trg_token_text_equals(c->source,operation,"subtract")){op=13;count=2;}
        else if(trg_token_text_equals(c->source,operation,"multiply")){op=14;count=2;}
        else if(trg_token_text_equals(c->source,operation,"divide")){op=15;count=2;}
        else if(trg_token_text_equals(c->source,operation,"add_numbers")){op=12;count=2;}
        else if(trg_token_text_equals(c->source,operation,"subtract_numbers")){op=13;count=2;}
        else if(trg_token_text_equals(c->source,operation,"multiply_numbers")){op=14;count=2;}
        else if(trg_token_text_equals(c->source,operation,"divide_numbers")){op=15;count=2;}
        else if(trg_token_text_equals(c->source,operation,"square_root")){op=3;count=1;}
        else if(trg_token_text_equals(c->source,operation,"round_number")){op=4;count=1;}
        else if(trg_token_text_equals(c->source,operation,"absolute_number")){op=5;count=1;}
        else if(trg_token_text_equals(c->source,operation,"minimum")){op=8;count=2;}
        else if(trg_token_text_equals(c->source,operation,"maximum")){op=9;count=2;}
        else if(trg_token_text_equals(c->source,operation,"distance_between")){op=11;count=4;}
        else return fail(c,"unknown math operation");
        c->at=math_prefix?c->at+2:c->at+1;for(int i=0;i<count;i++)if(!expression(c,1))return false;
        const trg_token *target=cur(c);if(!target||target->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"math operation requires a destination variable");
        int dest=find_var(c,c->source+target->offset,target->length);if(dest<0)dest=declare_var(c,c->source+target->offset,target->length,DECL_DYNAMIC);if(dest<0)return fail(c,"unable to allocate math result variable");c->at++;
        return emit(c,BC_MATH,op,(double)count,NULL)&&emit(c,BC_STORE,dest,0,NULL);
    }
    if(isword(c,"type_of")||isword(c,"format_number")){
        bool type_of=isword(c,"type_of");c->at++;int known_type=DECL_DYNAMIC;
        const trg_token *input=cur(c);if(type_of&&input&&input->kind==TRG_TOKEN_IDENTIFIER){int source_id=find_var(c,c->source+input->offset,input->length);if(source_id>=0)known_type=c->out->vars[source_id].declared_type;}
        if(!expression(c,1))return false;
        if(!type_of&&!expression(c,1))return false;
        const trg_token *target=cur(c);if(!target||target->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"value conversion requires a destination variable");
        int dest=find_var(c,c->source+target->offset,target->length);if(dest<0)dest=declare_var(c,c->source+target->offset,target->length,DECL_DYNAMIC);if(dest<0)return fail(c,"unable to allocate conversion destination");c->at++;
        return emit(c,type_of?BC_TYPE_OF:BC_FORMAT_NUMBER,known_type,0,NULL)&&emit(c,BC_STORE,dest,0,NULL);
    }
    if(isword(c,"trim")){
        c->at++;if(!expression(c,1))return false;const trg_token *target=cur(c);if(!target||target->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"trim requires a destination variable");
        int dest=find_var(c,c->source+target->offset,target->length);if(dest<0)dest=declare_var(c,c->source+target->offset,target->length,DECL_DYNAMIC);if(dest<0)return fail(c,"unable to allocate trim destination");c->at++;
        return emit(c,BC_TRIM,0,0,NULL)&&emit(c,BC_STORE,dest,0,NULL);
    }
    if(isword(c,"contains")||isword(c,"find")||isword(c,"index_of")||isword(c,"find_position")){
        bool contains=isword(c,"contains")||isword(c,"find");c->at++;if(!expression(c,1)||!expression(c,1))return false;
        const trg_token *target=cur(c);if(!target||target->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"string query requires a destination variable");
        int dest=find_var(c,c->source+target->offset,target->length);if(dest<0)dest=declare_var(c,c->source+target->offset,target->length,DECL_DYNAMIC);if(dest<0)return fail(c,"unable to allocate string query destination");c->at++;
        return emit(c,contains?BC_CONTAINS:BC_INDEX_OF,0,0,NULL)&&emit(c,BC_STORE,dest,0,NULL);
    }
    if(isword(c,"starts_with")||isword(c,"ends_with")||isword(c,"count_text")){
        bool starts=isword(c,"starts_with"),ends=isword(c,"ends_with");c->at++;
        if(!expression(c,1)||!expression(c,1))return false;
        const trg_token *target=cur(c);if(!target||target->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"text query requires a destination variable");
        int dest=find_var(c,c->source+target->offset,target->length);if(dest<0)dest=declare_var(c,c->source+target->offset,target->length,DECL_DYNAMIC);if(dest<0)return fail(c,"unable to allocate text query destination");c->at++;
        return emit(c,starts?BC_STARTS_WITH:ends?BC_ENDS_WITH:BC_COUNT_TEXT,0,0,NULL)&&emit(c,BC_STORE,dest,0,NULL);
    }
    if(isword(c,"substring")){
        c->at++;if(!expression(c,1)||!expression(c,1)||!expression(c,1))return false;
        const trg_token *target=cur(c);if(!target||target->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"substring requires a destination variable");
        int dest=find_var(c,c->source+target->offset,target->length);if(dest<0)dest=declare_var(c,c->source+target->offset,target->length,DECL_DYNAMIC);if(dest<0)return fail(c,"unable to allocate substring destination");c->at++;
        return emit(c,BC_SUBSTRING,0,0,NULL)&&emit(c,BC_STORE,dest,0,NULL);
    }
    if(isword(c,"split")){
        c->at++;if(!expression(c,1)||!expression(c,1))return false;
        const trg_token *target=cur(c);if(!target||target->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"split requires a destination variable");
        int dest=find_var(c,c->source+target->offset,target->length);if(dest<0)dest=declare_var(c,c->source+target->offset,target->length,DECL_DYNAMIC);if(dest<0)return fail(c,"unable to allocate split destination");c->at++;
        return emit(c,BC_SPLIT,0,0,NULL)&&((c->out->code[c->out->code_count-1].destination=dest),true);
    }
    if(isword(c,"join")){
        c->at++;if(!expression(c,1)||!expression(c,1))return false;
        const trg_token *target=cur(c);if(!target||target->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"join requires a destination variable");
        int dest=find_var(c,c->source+target->offset,target->length);if(dest<0)dest=declare_var(c,c->source+target->offset,target->length,DECL_DYNAMIC);if(dest<0)return fail(c,"unable to allocate join destination");c->at++;
        return emit(c,BC_JOIN,0,0,NULL)&&emit(c,BC_STORE,dest,0,NULL);
    }
    if(isword(c,"replace")||isword(c,"replace_text")){
        c->at++;if(!expression(c,1)||!expression(c,1)||!expression(c,1))return false;
        const trg_token *target=cur(c);if(!target||target->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"replace requires a destination variable");
        int dest=find_var(c,c->source+target->offset,target->length);if(dest<0)dest=declare_var(c,c->source+target->offset,target->length,DECL_DYNAMIC);if(dest<0)return fail(c,"unable to allocate replace destination");c->at++;
        return emit(c,BC_REPLACE,0,0,NULL)&&emit(c,BC_STORE,dest,0,NULL);
    }
    if(isword(c,"insert")){
        c->at++;const trg_token *name=cur(c);if(!name||name->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"insert requires a list name");c->at++;
        int id=find_var(c,c->source+name->offset,name->length);if(id<0)return fail(c,"insert list must be declared first");
        return emit(c,BC_LOAD,id,0,NULL)&&expression(c,1)&&expression(c,1)&&emit(c,BC_LIST_INSERT,0,0,NULL);
    }
    if(isword(c,"sort")||isword(c,"unique")){
        bool sort=isword(c,"sort");c->at++;const trg_token *name=cur(c);if(!name||name->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"list operation requires a list name");c->at++;
        int id=find_var(c,c->source+name->offset,name->length);if(id<0)return fail(c,"list must be declared first");
        int descending=0;if(sort){if(isword(c,"desc")){descending=1;c->at++;}else if(isword(c,"asc"))c->at++;}
        return emit(c,BC_LOAD,id,0,NULL)&&emit(c,sort?BC_LIST_SORT:BC_LIST_UNIQUE,descending,0,NULL)&&emit(c,BC_STORE,id,0,NULL);
    }
    if(isword(c,"append")){
        c->at++;const trg_token *name=cur(c);if(!name||name->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"append requires a list name");c->at++;int id=find_var(c,c->source+name->offset,name->length);if(id<0)return fail(c,"append list must be declared first");
        if(!emit(c,BC_LOAD,id,0,NULL)||!expression(c,1)||!emit(c,BC_LIST_APPEND,0,0,NULL))return false;
        while(cur(c)&&cur(c)->kind!=TRG_TOKEN_NEWLINE&&cur(c)->kind!=TRG_TOKEN_EOF)c->at++;return true;
    }
    if(isword(c,"get")){
        c->at++;const trg_token *name=cur(c);if(!name||name->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"get requires a list name");c->at++;int id=find_var(c,c->source+name->offset,name->length);if(id<0)return fail(c,"get list must be declared first");
        if(!emit(c,BC_LOAD,id,0,NULL)||!expression(c,1))return false;const trg_token *target=cur(c);if(!target||target->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"get requires a destination variable");int dest=find_var(c,c->source+target->offset,target->length);if(dest<0)dest=declare_var(c,c->source+target->offset,target->length,DECL_DYNAMIC);if(dest<0)return fail(c,"unable to allocate get destination");c->at++;if(!emit(c,BC_LIST_GET,0,0,NULL))return false;c->out->code[c->out->code_count-1].destination=dest;
        while(cur(c)&&cur(c)->kind!=TRG_TOKEN_NEWLINE&&cur(c)->kind!=TRG_TOKEN_EOF)c->at++;return true;
    }
    if(isword(c,"pop")){
        c->at++;const trg_token *name=cur(c);if(!name||name->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"pop requires a list name");c->at++;int id=find_var(c,c->source+name->offset,name->length);if(id<0)return fail(c,"pop list must be declared first");if(!emit(c,BC_LOAD,id,0,NULL))return false;
        const trg_token *target=cur(c);if(!target||target->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"pop requires a destination variable");int dest=find_var(c,c->source+target->offset,target->length);if(dest<0)dest=declare_var(c,c->source+target->offset,target->length,DECL_DYNAMIC);if(dest<0)return fail(c,"unable to allocate pop destination");c->at++;if(!emit(c,BC_LIST_POP,0,0,NULL))return false;c->out->code[c->out->code_count-1].destination=dest;
        while(cur(c)&&cur(c)->kind!=TRG_TOKEN_NEWLINE&&cur(c)->kind!=TRG_TOKEN_EOF)c->at++;return true;
    }
    if(isword(c,"length")){
        c->at++;if(!expression(c,1))return false;const trg_token *target=cur(c);if(!target||target->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"length requires a destination variable");int dest=find_var(c,c->source+target->offset,target->length);if(dest<0)dest=declare_var(c,c->source+target->offset,target->length,DECL_DYNAMIC);if(dest<0)return fail(c,"unable to allocate length destination");c->at++;if(!emit(c,BC_LENGTH,0,0,NULL)||!emit(c,BC_STORE,dest,0,NULL))return false;
        while(cur(c)&&cur(c)->kind!=TRG_TOKEN_NEWLINE&&cur(c)->kind!=TRG_TOKEN_EOF)c->at++;return true;
    }
    if(isword(c,"reverse")){
        c->at++;const trg_token *name=cur(c);if(!name||name->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"reverse requires a list name");c->at++;int id=find_var(c,c->source+name->offset,name->length);if(id<0)return fail(c,"reverse list must be declared first");return emit(c,BC_LOAD,id,0,NULL)&&emit(c,BC_LIST_REVERSE,0,0,NULL)&&emit(c,BC_STORE,id,0,NULL);
    }
    if(isword(c,"debug")){c->at++;const trg_token *name=cur(c);if(!name||name->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"debug requires a variable name");int id=find_var(c,c->source+name->offset,name->length);if(id<0)return fail(c,"debug variable must be declared first");c->at++;return emit(c,BC_DEBUG,id,0,NULL);}
    if(isword(c,"say")){
        c->at++;
        bool first=true;
        for(;;){
            const trg_token *next=cur(c);
            if(next&&next->kind==TRG_TOKEN_IDENTIFIER&&
               find_var(c,c->source+next->offset,next->length)<0&&
               !trg_token_text_equals(c->source,next,"true")&&
               !trg_token_text_equals(c->source,next,"false")&&
               !trg_token_text_equals(c->source,next,"sqrt")&&
               !trg_token_text_equals(c->source,next,"error_count")){
                size_t begin=next->offset, scan=c->at, end=begin;
                while(scan<c->token_count){
                    const trg_token *part=&c->tokens[scan];
                    if(part->kind==TRG_TOKEN_NEWLINE||part->kind==TRG_TOKEN_EOF||
                       part->kind==TRG_TOKEN_RIGHT_PAREN||part->kind==TRG_TOKEN_SLASH)break;
                    if(scan>c->at&&part->kind==TRG_TOKEN_IDENTIFIER&&
                       find_var(c,c->source+part->offset,part->length)>=0)break;
                    end=part->offset+part->length;
                    scan++;
                }
                while(end>begin&&(c->source[end-1]==' '||c->source[end-1]=='\t'))end--;
                if(end==begin)return fail(c,"say text is empty");
                int text_id=add_string(c,c->source+begin,end-begin);
                if(text_id<0||!emit(c,BC_PUSH_STR,text_id,0,NULL)||
                   !emit(c,BC_SAY,first?0:1,0,NULL))return fail(c,"unable to compile say text");
                c->at=scan;
            }else{
                c->say_mode=true;
                bool ok=expression(c,1);
                c->say_mode=false;
                if(!ok||!emit(c,BC_SAY,first?0:1,0,NULL))return false;
            }
            first=false;
            if(match(c,TRG_TOKEN_SLASH))continue;
            next=cur(c);
            if(next&&(next->kind==TRG_TOKEN_IDENTIFIER||next->kind==TRG_TOKEN_NUMBER||
                      next->kind==TRG_TOKEN_STRING||next->kind==TRG_TOKEN_LEFT_PAREN))continue;
            break;
        }
        while(cur(c)&&cur(c)->kind!=TRG_TOKEN_NEWLINE&&cur(c)->kind!=TRG_TOKEN_EOF)c->at++;
        return true;
    }
    if(isword(c,"if")){c->at++;if(!expression(c,1))return false;size_t jf;if(!emit(c,BC_JUMP_FALSE,0,0,&jf)||!expect(c,TRG_TOKEN_LEFT_PAREN,"expected '(' after if condition")||!block(c))return false;size_t endjump;if(!emit(c,BC_JUMP,0,0,&endjump))return false;c->out->code[jf].a=(int)c->out->code_count;skip_nl(c);if(isword(c,"else")){c->at++;skip_nl(c);if(isword(c,"if")){if(!statement(c))return false;}else if(expect(c,TRG_TOKEN_LEFT_PAREN,"expected '(' after else")&&block(c)){}else return false;}c->out->code[endjump].a=(int)c->out->code_count;return true;}
    if(isword(c,"loop")||isword(c,"while")){
        bool while_loop=isword(c,"while");
        c->at++;
        size_t start=c->out->code_count;
        if(!expression(c,1))return false;
        size_t jf;
        if(!emit(c,BC_JUMP_FALSE,0,0,&jf)||
           !expect(c,TRG_TOKEN_LEFT_PAREN,"expected '(' after loop condition"))return false;
        if(c->loop_depth>=128)return fail(c,"loop nesting limit exceeded");
        size_t depth=c->loop_depth++;
        c->loop_start[depth]=start;c->loop_break_count[depth]=0;
        if(!block(c)){c->loop_depth--;return false;}
        if(!emit(c,BC_JUMP,(int)start,0,NULL)){c->loop_depth--;return false;}
        c->out->code[jf].a=(int)c->out->code_count;
        for(size_t i=0;i<c->loop_break_count[depth];i++)
            c->out->code[c->loop_breaks[depth][i]].a=(int)c->out->code_count;
        c->loop_depth--;
        (void)while_loop;
        return true;
    }
    if(isword(c,"map")||isword(c,"filter")){
        bool filter=isword(c,"filter");c->at++;
        const trg_token *source=cur(c);if(!source||source->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"map/filter requires a source list");int source_id=find_var(c,c->source+source->offset,source->length);if(source_id<0)return fail(c,"map/filter source list must be declared first");c->at++;
        const trg_token *function=cur(c);if(!function||function->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"map/filter requires a function name");int fn=-1;
        for(size_t i=0;i<c->out->function_count;i++)if(strlen(c->out->functions[i].name)==function->length&&!memcmp(c->out->functions[i].name,c->source+function->offset,function->length)){fn=(int)i;break;}
        if(fn<0)for(size_t i=0;i<c->out->alias_count;i++)if(strlen(c->out->aliases[i].name)==function->length&&!memcmp(c->out->aliases[i].name,c->source+function->offset,function->length)){fn=c->out->aliases[i].function_index;break;}
        if(fn<0)return fail(c,"map/filter function must be declared first");if(c->out->functions[fn].parameter_count!=1)return fail(c,"map/filter function must take exactly one parameter");c->at++;
        const trg_token *target=cur(c);if(!target||target->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"map/filter requires a destination list");int target_id=declare_var(c,c->source+target->offset,target->length,DECL_LIST);if(target_id<0)return fail(c,"map/filter destination is already declared");c->at++;
        char index_name[64],length_name[64],item_name[64],result_name[64];size_t serial=c->out->var_count;
        snprintf(index_name,sizeof(index_name),"__trg_map_index_%zu",serial);snprintf(length_name,sizeof(length_name),"__trg_map_length_%zu",serial);snprintf(item_name,sizeof(item_name),"__trg_map_item_%zu",serial);snprintf(result_name,sizeof(result_name),"__trg_map_result_%zu",serial);
        int index=declare_var(c,index_name,strlen(index_name),DECL_NUMBER),length=declare_var(c,length_name,strlen(length_name),DECL_NUMBER),item=declare_var(c,item_name,strlen(item_name),DECL_DYNAMIC),result=declare_var(c,result_name,strlen(result_name),DECL_DYNAMIC);
        if(index<0||length<0||item<0||result<0)return fail(c,"unable to allocate map/filter temporaries");
        if(!emit(c,BC_MAKE_LIST,0,0,NULL)||!emit(c,BC_STORE,target_id,0,NULL)||
           !emit(c,BC_PUSH_NUM,0,0,NULL)||!emit(c,BC_STORE,index,0,NULL)||
           !emit(c,BC_LOAD,source_id,0,NULL)||!emit(c,BC_LENGTH,0,0,NULL)||!emit(c,BC_STORE,length,0,NULL))return false;
        size_t condition=c->out->code_count;
        if(!emit(c,BC_LOAD,index,0,NULL)||!emit(c,BC_LOAD,length,0,NULL)||!emit(c,BC_LT,0,0,NULL))return false;
        size_t done;if(!emit(c,BC_JUMP_FALSE,0,0,&done))return false;
        if(!emit(c,BC_LOAD,source_id,0,NULL)||!emit(c,BC_LOAD,index,0,NULL)||!emit(c,BC_LIST_GET,0,0,NULL))return false;c->out->code[c->out->code_count-1].destination=item;
        if(!emit(c,BC_LOAD,item,0,NULL)||!emit(c,BC_CALL,fn,1,NULL))return false;c->out->code[c->out->code_count-1].destination=result;
        size_t skip_append=SIZE_MAX;if(filter){if(!emit(c,BC_LOAD,result,0,NULL)||!emit(c,BC_JUMP_FALSE,0,0,&skip_append))return false;}
        if(!emit(c,BC_LOAD,target_id,0,NULL)||!emit(c,BC_LOAD,filter?item:result,0,NULL)||!emit(c,BC_LIST_APPEND,0,0,NULL))return false;
        if(filter)c->out->code[skip_append].a=(int)c->out->code_count;
        if(!emit(c,BC_LOAD,index,0,NULL)||!emit(c,BC_PUSH_NUM,0,1,NULL)||!emit(c,BC_ADD,0,0,NULL)||!emit(c,BC_STORE,index,0,NULL))return false;
        if(!emit(c,BC_JUMP,(int)condition,0,NULL))return false;c->out->code[done].a=(int)c->out->code_count;return true;
    }
    if(isword(c,"for")){
        c->at++;
        if(!isword(c,"each"))return fail(c,"for currently requires 'each'");
        c->at++;
        const trg_token *item=cur(c);
        if(!item||item->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"for each requires an iterator variable");
        int iterator=declare_var(c,c->source+item->offset,item->length,DECL_DYNAMIC);
        if(iterator<0)return fail(c,"duplicate for-each iterator");
        c->at++;
        if(!isword(c,"in"))return fail(c,"for each requires 'in'");
        c->at++;
        const trg_token *source=cur(c);
        if(!source||source->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"for each requires a list variable");
        int list_id=find_var(c,c->source+source->offset,source->length);
        if(list_id<0)return fail(c,"for-each source list must be declared first");
        c->at++;
        char hidden[64];int n=snprintf(hidden,sizeof(hidden),"__trg_foreach_%zu",c->out->var_count);
        if(n<0||(size_t)n>=sizeof(hidden))return fail(c,"for-each counter name overflow");
        int index=declare_var(c,hidden,(size_t)n,DECL_NUMBER);
        if(index<0)return fail(c,"unable to allocate for-each counter");
        if(!emit(c,BC_PUSH_NUM,0,-1,NULL)||!emit(c,BC_STORE,index,0,NULL))return false;
        size_t start=c->out->code_count;
        if(!emit(c,BC_LOAD,index,0,NULL)||!emit(c,BC_PUSH_NUM,0,1,NULL)||
           !emit(c,BC_ADD,0,0,NULL)||!emit(c,BC_STORE,index,0,NULL)||
           !emit(c,BC_LOAD,index,0,NULL)||!emit(c,BC_LOAD,list_id,0,NULL)||
           !emit(c,BC_LENGTH,0,0,NULL)||!emit(c,BC_LT,0,0,NULL))return false;
        size_t done;if(!emit(c,BC_JUMP_FALSE,0,0,&done))return false;
        if(!emit(c,BC_LOAD,list_id,0,NULL)||!emit(c,BC_LOAD,index,0,NULL)||
           !emit(c,BC_LIST_GET,0,0,NULL))return false;
        c->out->code[c->out->code_count-1].destination=iterator;
        if(c->loop_depth>=128)return fail(c,"loop nesting limit exceeded");
        size_t depth=c->loop_depth++;c->loop_start[depth]=start;c->loop_break_count[depth]=0;
        if(!expect(c,TRG_TOKEN_LEFT_PAREN,"expected '(' after for each header")||!block(c)){c->loop_depth--;return false;}
        if(!emit(c,BC_JUMP,(int)start,0,NULL)){c->loop_depth--;return false;}
        c->out->code[done].a=(int)c->out->code_count;
        for(size_t i=0;i<c->loop_break_count[depth];i++)c->out->code[c->loop_breaks[depth][i]].a=(int)c->out->code_count;
        c->loop_depth--;return true;
    }
    if(isword(c,"repeat")){
        c->at++;
        char hidden[64];
        int written=snprintf(hidden,sizeof(hidden),"__trg_repeat_%zu",c->repeat_serial++);
        if(written<0||(size_t)written>=sizeof(hidden))return fail(c,"repeat counter name overflow");
        int counter=declare_var(c,hidden,(size_t)written,DECL_NUMBER);
        if(counter<0)return fail(c,"unable to allocate repeat counter");
        if(!expression(c,1)||!emit(c,BC_STORE,counter,0,NULL))
            return fail(c,"unable to compile repeat count");
        size_t start=c->out->code_count;
        if(!emit(c,BC_LOAD,counter,0,NULL)||!emit(c,BC_PUSH_NUM,0,1,NULL)||
           !emit(c,BC_SUB,0,0,NULL)||!emit(c,BC_STORE,counter,0,NULL)||
           !emit(c,BC_LOAD,counter,0,NULL)||!emit(c,BC_PUSH_NUM,0,0,NULL)||
           !emit(c,BC_GE,0,0,NULL))return false;
        size_t jf;
        if(!emit(c,BC_JUMP_FALSE,0,0,&jf)||
           !expect(c,TRG_TOKEN_LEFT_PAREN,"expected '(' after repeat count"))return false;
        if(c->loop_depth>=128)return fail(c,"loop nesting limit exceeded");
        size_t depth=c->loop_depth++;
        c->loop_start[depth]=start;c->loop_break_count[depth]=0;
        if(!block(c)){c->loop_depth--;return false;}
        if(!emit(c,BC_JUMP,(int)start,0,NULL)){c->loop_depth--;return false;}
        c->out->code[jf].a=(int)c->out->code_count;
        for(size_t i=0;i<c->loop_break_count[depth];i++)
            c->out->code[c->loop_breaks[depth][i]].a=(int)c->out->code_count;
        c->loop_depth--;
        return true;
    }
    if(isword(c,"run")||isword(c,"execute")){
        c->at++;if(!expression(c,1))return false;return emit(c,BC_EXEC_CODE,0,0,NULL);
    }
    if(isword(c,"stop")||isword(c,"exit")){c->at++;return emit(c,BC_HALT,0,0,NULL);}
    if(isword(c,"set")){c->at++;const trg_token *name=cur(c);if(!name||name->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"set requires a declared variable name");c->at++;int id=find_var(c,c->source+name->offset,name->length);if(id<0)return fail(c,"set target must be declared first");match(c,TRG_TOKEN_EQUAL);if(!expression(c,1)||!emit(c,BC_STORE,id,0,NULL))return false;while(cur(c)&&cur(c)->kind!=TRG_TOKEN_NEWLINE&&cur(c)->kind!=TRG_TOKEN_EOF)c->at++;return true;}
    if(isword(c,"increase")||isword(c,"decrease")){bool increase=isword(c,"increase");c->at++;const trg_token *name=cur(c);if(!name||name->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"increase/decrease requires a numeric variable");c->at++;int id=find_var(c,c->source+name->offset,name->length);if(id<0)return fail(c,"increase/decrease target must be declared first");if(!emit(c,BC_LOAD,id,0,NULL))return false;if(!cur(c)||cur(c)->kind==TRG_TOKEN_NEWLINE||cur(c)->kind==TRG_TOKEN_EOF||cur(c)->kind==TRG_TOKEN_RIGHT_PAREN){if(!emit(c,BC_PUSH_NUM,0,1,NULL))return false;}else if(!expression(c,1))return false;if(!emit(c,increase?BC_ADD:BC_SUB,0,0,NULL)||!emit(c,BC_STORE,id,0,NULL))return false;while(cur(c)&&cur(c)->kind!=TRG_TOKEN_NEWLINE&&cur(c)->kind!=TRG_TOKEN_EOF)c->at++;return true;}
    if(isword(c,"break")){c->at++;if(!c->loop_depth)return fail(c,"break used outside loop");size_t j;if(!emit(c,BC_JUMP,0,0,&j))return false;if(c->loop_break_count[c->loop_depth-1]>=256)return fail(c,"too many break statements in loop");c->loop_breaks[c->loop_depth-1][c->loop_break_count[c->loop_depth-1]++]=j;return true;}
    if(isword(c,"continue")){c->at++;if(!c->loop_depth)return fail(c,"continue used outside loop");return emit(c,BC_JUMP,(int)c->loop_start[c->loop_depth-1],0,NULL);}
    if(isword(c,"ask")){c->at++;size_t start=t->offset+t->length;const trg_token *last=NULL;size_t scan=c->at;while(scan<c->token_count&&c->tokens[scan].kind!=TRG_TOKEN_NEWLINE&&c->tokens[scan].kind!=TRG_TOKEN_EOF){if(c->tokens[scan].kind==TRG_TOKEN_IDENTIFIER)last=&c->tokens[scan];scan++;}if(!last)return fail(c,"ask requires a destination variable as its final word");size_t prompt_end=last->offset;while(prompt_end>start&&(c->source[prompt_end-1]==' '||c->source[prompt_end-1]=='\t'||c->source[prompt_end-1]=='/'))prompt_end--;size_t prompt_start=start;while(prompt_start<prompt_end&&(c->source[prompt_start]==' '||c->source[prompt_start]=='\t'||c->source[prompt_start]=='/'))prompt_start++;int sid=add_string(c,c->source+prompt_start,prompt_end-prompt_start);int vid=find_var(c,c->source+last->offset,last->length);if(vid<0)vid=declare_var(c,c->source+last->offset,last->length,DECL_WORD);if(sid<0||vid<0)return fail(c,"unable to allocate ask prompt or variable");c->at=scan;return emit(c,BC_ASK,vid,(double)sid,NULL);}
    if(t->kind==TRG_TOKEN_IDENTIFIER){
        int fn=-1;
        for(size_t i=0;i<c->out->function_count;i++)
            if(strlen(c->out->functions[i].name)==t->length&&!memcmp(c->out->functions[i].name,c->source+t->offset,t->length)){fn=(int)i;break;}
        if(fn<0)for(size_t i=0;i<c->out->alias_count;i++)
            if(strlen(c->out->aliases[i].name)==t->length&&!memcmp(c->out->aliases[i].name,c->source+t->offset,t->length)){fn=c->out->aliases[i].function_index;break;}
        const trg_token *after_name=c->at+1<c->token_count?&c->tokens[c->at+1]:NULL;
        if(fn>=0&&(!after_name||after_name->kind!=TRG_TOKEN_EQUAL)){
            c->at++;size_t argc=0;
            while(cur(c)&&cur(c)->kind!=TRG_TOKEN_NEWLINE&&cur(c)->kind!=TRG_TOKEN_EOF&&cur(c)->kind!=TRG_TOKEN_ARROW){
                if(match(c,TRG_TOKEN_COMMA))continue;
                size_t before=c->at;
                if(!expression(c,1))return false;
                if(c->at==before)return fail(c,"invalid function argument");
                argc++;
            }
            if(c->out->functions[fn].defined&&argc!=c->out->functions[fn].parameter_count)return fail(c,"function argument count does not match parameters");
            int destination=-1;
            if(match(c,TRG_TOKEN_ARROW)){
                const trg_token *target=cur(c);
                if(!target||target->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"expected result variable after ->");
                destination=find_var(c,c->source+target->offset,target->length);
                if(destination<0)destination=declare_var(c,c->source+target->offset,target->length,DECL_DYNAMIC);
                if(destination<0)return fail(c,"unable to allocate function result variable");
                c->at++;
            }
            if(!emit(c,BC_CALL,fn,(double)argc,NULL))return false;
            c->out->code[c->out->code_count-1].destination=destination<0?-2:destination;
            while(cur(c)&&cur(c)->kind!=TRG_TOKEN_NEWLINE&&cur(c)->kind!=TRG_TOKEN_EOF)c->at++;
            return true;
        }
    }
    if(t->kind==TRG_TOKEN_IDENTIFIER&&c->at+3<c->token_count&&c->tokens[c->at+1].kind==TRG_TOKEN_DOT&&c->tokens[c->at+2].kind==TRG_TOKEN_IDENTIFIER&&c->tokens[c->at+3].kind==TRG_TOKEN_EQUAL){
        int object=find_var(c,c->source+t->offset,t->length);if(object<0)return fail(c,"member assignment requires a declared object");
        const trg_token *field=&c->tokens[c->at+2];int key=add_string(c,c->source+field->offset,field->length);if(key<0)return fail(c,"unable to compile member key");c->at+=4;
        if(!emit(c,BC_LOAD,object,0,NULL)||!emit(c,BC_PUSH_STR,key,0,NULL)||!expression(c,1)||!emit(c,BC_DICT_SET,0,0,NULL))return false;
        while(cur(c)&&cur(c)->kind!=TRG_TOKEN_NEWLINE&&cur(c)->kind!=TRG_TOKEN_EOF)c->at++;return true;
    }
    if(t->kind==TRG_TOKEN_IDENTIFIER&&c->at+1<c->token_count&&c->tokens[c->at+1].kind==TRG_TOKEN_EQUAL){c->at++;int id=find_var(c,c->source+t->offset,t->length);if(id<0)return fail(c,"assignment target must be declared first");if(!expect(c,TRG_TOKEN_EQUAL,"expected '=' in assignment"))return false;if(!expression(c,1)||!emit(c,BC_STORE,id,0,NULL))return false;while(cur(c)&&cur(c)->kind!=TRG_TOKEN_NEWLINE&&cur(c)->kind!=TRG_TOKEN_EOF)c->at++;return true;}
    if(isword(c,"row")||isword(c,"record")||isword(c,"table")||isword(c,"query")){
        const op=c->at+1<c->token_count?&c->tokens[c->at+1]:NULL;size_t scan=c->at;while(scan<c->token_count&&c->tokens[scan].kind!=TRG_TOKEN_NEWLINE&&c->tokens[scan].kind!=TRG_TOKEN_EOF&&c->tokens[scan].kind!=TRG_TOKEN_RIGHT_PAREN)scan++;
        if(op&&scan>c->at+2){const trg_token *dest=&c->tokens[scan-1];int type=DECL_DYNAMIC;if(trg_token_text_equals(c->source,op,"get"))type=DECL_WORD;else if(trg_token_text_equals(c->source,op,"count"))type=DECL_NUMBER;else if(trg_token_text_equals(c->source,c->at<c->token_count?&c->tokens[c->at]:op,"query"))type=DECL_WORD;
            if((trg_token_text_equals(c->source,op,"get")||trg_token_text_equals(c->source,op,"count"))&&dest->kind==TRG_TOKEN_IDENTIFIER&&find_var(c,c->source+dest->offset,dest->length)<0&&declare_var(c,c->source+dest->offset,dest->length,type)<0)return fail(c,"unable to declare database result variable");
            if(c->tokens[c->at].kind==TRG_TOKEN_IDENTIFIER&&trg_token_text_equals(c->source,&c->tokens[c->at],"query")){if(find_var(c,"query_count",11)<0&&declare_var(c,"query_count",11,DECL_NUMBER)<0)return fail(c,"unable to declare query_count");if(dest->kind==TRG_TOKEN_IDENTIFIER&&find_var(c,c->source+dest->offset,dest->length)<0&&declare_var(c,c->source+dest->offset,dest->length,DECL_WORD)<0)return fail(c,"unable to declare query result variable");}
        }
    }
    if(isword(c,"regex")){
        const trg_token *op=c->at+1<c->token_count?&c->tokens[c->at+1]:NULL;size_t scan=c->at;while(scan<c->token_count&&c->tokens[scan].kind!=TRG_TOKEN_NEWLINE&&c->tokens[scan].kind!=TRG_TOKEN_EOF&&c->tokens[scan].kind!=TRG_TOKEN_RIGHT_PAREN)scan++;
        if(op&&scan>c->at+2){const trg_token *dest=&c->tokens[scan-1];int type=trg_token_text_equals(c->source,op,"match")?DECL_BOOL:trg_token_text_equals(c->source,op,"search")?DECL_NUMBER:DECL_WORD;if(dest->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"regex command requires a destination variable");if(find_var(c,c->source+dest->offset,dest->length)<0&&declare_var(c,c->source+dest->offset,dest->length,type)<0)return fail(c,"unable to declare regex result variable");}
    }
    if(isword(c,"pixel_buffer")){
        size_t scan=c->at;const trg_token *op=scan+1<c->token_count?&c->tokens[scan+1]:NULL;
        bool returns=op&&(trg_token_text_equals(c->source,op,"address")||trg_token_text_equals(c->source,op,"row")||trg_token_text_equals(c->source,op,"read")||trg_token_text_equals(c->source,op,"get"));
        size_t endscan=scan;while(endscan<c->token_count&&c->tokens[endscan].kind!=TRG_TOKEN_NEWLINE&&c->tokens[endscan].kind!=TRG_TOKEN_EOF&&c->tokens[endscan].kind!=TRG_TOKEN_RIGHT_PAREN)endscan++;
        if(returns&&endscan>scan){const trg_token *dest=&c->tokens[endscan-1];if(dest->kind!=TRG_TOKEN_IDENTIFIER)return fail(c,"pixel_buffer query requires a destination variable");if(find_var(c,c->source+dest->offset,dest->length)<0&&declare_var(c,c->source+dest->offset,dest->length,DECL_NUMBER)<0)return fail(c,"unable to declare pixel_buffer result variable");}
    }
    if(t->kind==TRG_TOKEN_IDENTIFIER){
        int code_id=find_var(c,c->source+t->offset,t->length);
        if(code_id>=0&&c->out->vars[code_id].declared_type==DECL_CODE){
            c->at++;if(!emit(c,BC_LOAD,code_id,0,NULL)||!emit(c,BC_EXEC_CODE,0,0,NULL))return false;
            while(cur(c)&&cur(c)->kind!=TRG_TOKEN_NEWLINE&&cur(c)->kind!=TRG_TOKEN_EOF&&cur(c)->kind!=TRG_TOKEN_RIGHT_PAREN)c->at++;return true;
        }
    }
    if(t->kind==TRG_TOKEN_IDENTIFIER){size_t begin=t->offset,scan=c->at,end=begin;while(scan<c->token_count&&c->tokens[scan].kind!=TRG_TOKEN_NEWLINE&&c->tokens[scan].kind!=TRG_TOKEN_EOF&&c->tokens[scan].kind!=TRG_TOKEN_RIGHT_PAREN){end=c->tokens[scan].offset+c->tokens[scan].length;scan++;}if(end<=begin)return fail(c,"empty extension command");int command=add_string(c,c->source+begin,end-begin);if(command<0||!emit(c,BC_HOST_COMMAND,command,0,NULL))return fail(c,"unable to compile extension command");c->at=scan;return true;}
    return fail(c,"statement is not yet supported by the C VM");
}
static bool block(compiler *c){skip_nl(c);while(cur(c)&&cur(c)->kind!=TRG_TOKEN_RIGHT_PAREN&&cur(c)->kind!=TRG_TOKEN_EOF){size_t before=c->at;if(!statement(c))return false;if(c->at==before)return fail(c,"compiler made no progress");skip_nl(c);}return expect(c,TRG_TOKEN_RIGHT_PAREN,"expected ')' to close block");}

bool trg_vm_compile(const char *source,size_t length,const char *source_name,trg_vm_program **out,trg_diagnostic *d){if(!source||!out||!d){if(d)trg_diagnostic_set(d,TRG_ERROR_INVALID_ARGUMENT,source_name,1,1,"source, program output and diagnostic are required");return false;}*out=NULL;trg_diagnostic_clear(d);trg_vm_program *p=(trg_vm_program*)calloc(1,sizeof(*p));if(!p){trg_diagnostic_set(d,TRG_ERROR_OUT_OF_MEMORY,source_name,1,1,"out of memory allocating program");return false;}trg_token *tokens=(trg_token*)calloc(VM_MAX_TOKENS,sizeof(*tokens));if(!tokens){free(p);trg_diagnostic_set(d,TRG_ERROR_OUT_OF_MEMORY,source_name,1,1,"out of memory allocating token buffer");return false;}size_t count=0;if(!trg_lex(source,length,tokens,VM_MAX_TOKENS,&count,source_name,d)){free(tokens);free(p);return false;}compiler c={0};c.current_function=-1;c.source=source;c.source_length=length;c.source_name=source_name;c.tokens=tokens;c.token_count=count;c.out=p;c.diag=d;
    for(size_t scan=0;scan+1<count;scan++)if(tokens[scan].kind==TRG_TOKEN_IDENTIFIER&&(trg_token_text_equals(source,&tokens[scan],"define")||trg_token_text_equals(source,&tokens[scan],"lambda"))&&tokens[scan+1].kind==TRG_TOKEN_IDENTIFIER){
        const trg_token *name=&tokens[scan+1];bool exists=false;for(size_t f=0;f<p->function_count;f++)if(strlen(p->functions[f].name)==name->length&&!memcmp(p->functions[f].name,source+name->offset,name->length)){exists=true;break;}
        if(!exists){if(!grow((void**)&p->functions,&p->function_capacity,p->function_count,sizeof(*p->functions))){free(tokens);trg_vm_program_destroy(p);trg_diagnostic_set(d,TRG_ERROR_OUT_OF_MEMORY,source_name,name->line,name->column,"unable to predeclare function");return false;}vm_function *f=&p->functions[p->function_count++];memset(f,0,sizeof(*f));f->name=slice(source+name->offset,name->length);if(!f->name){free(tokens);trg_vm_program_destroy(p);trg_diagnostic_set(d,TRG_ERROR_OUT_OF_MEMORY,source_name,name->line,name->column,"unable to store forward function name");return false;}}
    }
    while(cur(&c)&&cur(&c)->kind!=TRG_TOKEN_EOF){size_t before=c.at;if(!statement(&c)){for(size_t si=0;si<c.struct_count;si++){free(c.structs[si].name);for(size_t fi=0;fi<c.structs[si].field_count;fi++)free(c.structs[si].fields[fi].name);free(c.structs[si].fields);}free(c.structs);free(tokens);trg_vm_program_destroy(p);return false;}if(c.at==before){for(size_t si=0;si<c.struct_count;si++){free(c.structs[si].name);for(size_t fi=0;fi<c.structs[si].field_count;fi++)free(c.structs[si].fields[fi].name);free(c.structs[si].fields);}free(c.structs);free(tokens);trg_vm_program_destroy(p);return false;}skip_nl(&c);}if(!emit(&c,BC_HALT,0,0,NULL)){for(size_t si=0;si<c.struct_count;si++){free(c.structs[si].name);for(size_t fi=0;fi<c.structs[si].field_count;fi++)free(c.structs[si].fields[fi].name);free(c.structs[si].fields);}free(c.structs);free(tokens);trg_vm_program_destroy(p);return false;}for(size_t si=0;si<c.struct_count;si++){free(c.structs[si].name);for(size_t fi=0;fi<c.structs[si].field_count;fi++)free(c.structs[si].fields[fi].name);free(c.structs[si].fields);}free(c.structs);free(tokens);*out=p;return true;}
void trg_vm_program_destroy(trg_vm_program *p){if(!p)return;if(p->vars)for(size_t i=0;i<p->var_count;i++)free(p->vars[i].name);if(p->strings)for(size_t i=0;i<p->string_count;i++)free(p->strings[i].text);if(p->functions)for(size_t i=0;i<p->function_count;i++){free(p->functions[i].name);free(p->functions[i].parameters);free(p->functions[i].locals);}if(p->aliases)for(size_t i=0;i<p->alias_count;i++)free(p->aliases[i].name);free(p->aliases);free(p->functions);free(p->vars);free(p->strings);free(p->code);free(p);}
size_t trg_vm_instruction_count(const trg_vm_program *p){return p?p->code_count:0;}

static bool vm_write_u32(FILE *file,uint32_t value){unsigned char b[4]={(unsigned char)value,(unsigned char)(value>>8),(unsigned char)(value>>16),(unsigned char)(value>>24)};return fwrite(b,1,4,file)==4;}
static bool vm_write_u64(FILE *file,uint64_t value){unsigned char b[8];for(unsigned i=0;i<8;i++)b[i]=(unsigned char)(value>>(i*8));return fwrite(b,1,8,file)==8;}
static bool vm_read_u32(FILE *file,uint32_t *value){unsigned char b[4];if(fread(b,1,4,file)!=4)return false;*value=(uint32_t)b[0]|((uint32_t)b[1]<<8)|((uint32_t)b[2]<<16)|((uint32_t)b[3]<<24);return true;}
static bool vm_read_u64(FILE *file,uint64_t *value){unsigned char b[8];if(fread(b,1,8,file)!=8)return false;*value=0;for(unsigned i=0;i<8;i++)*value|=(uint64_t)b[i]<<(i*8);return true;}
static bool vm_write_string(FILE *file,const char *text,size_t length){if(length>UINT32_MAX||!vm_write_u32(file,(uint32_t)length))return false;return !length||fwrite(text,1,length,file)==length;}
static bool vm_read_string(FILE *file,char **text,size_t *length){uint32_t n;if(!vm_read_u32(file,&n)||n>16u*1024u*1024u)return false;char *copy=(char*)malloc((size_t)n+1);if(!copy)return false;if(n&&fread(copy,1,n,file)!=n){free(copy);return false;}copy[n]=0;*text=copy;if(length)*length=n;return true;}
bool trg_vm_program_write(const trg_vm_program *p,const char *path,trg_diagnostic *d){
    if(!p||!path||!d){if(d)trg_diagnostic_set(d,TRG_ERROR_INVALID_ARGUMENT,path,1,1,"program, path and diagnostic are required");return false;}
    trg_diagnostic_clear(d);FILE *file=fopen(path,"wb");if(!file){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,path,1,1,"cannot open bytecode output file");return false;}
    const unsigned char magic[8]={'T','R','G','C','V','M','0','3'};bool ok=fwrite(magic,1,8,file)==8&&vm_write_u32(file,3)&&vm_write_u32(file,(uint32_t)p->code_count)&&vm_write_u32(file,(uint32_t)p->var_count)&&vm_write_u32(file,(uint32_t)p->string_count)&&vm_write_u32(file,(uint32_t)p->function_count)&&vm_write_u32(file,(uint32_t)p->alias_count);
    for(size_t i=0;ok&&i<p->var_count;i++)ok=vm_write_string(file,p->vars[i].name,strlen(p->vars[i].name))&&vm_write_u32(file,(uint32_t)p->vars[i].declared_type)&&vm_write_u32(file,(uint32_t)p->vars[i].owner_function);
    for(size_t i=0;ok&&i<p->string_count;i++)ok=vm_write_string(file,p->strings[i].text,p->strings[i].length);
    for(size_t i=0;ok&&i<p->function_count;i++){const vm_function *f=&p->functions[i];ok=vm_write_string(file,f->name,strlen(f->name))&&vm_write_u64(file,(uint64_t)f->entry)&&vm_write_u32(file,(uint32_t)f->parameter_count);for(size_t j=0;ok&&j<f->parameter_count;j++)ok=vm_write_u32(file,(uint32_t)f->parameters[j]);ok=ok&&vm_write_u32(file,(uint32_t)f->local_count);for(size_t j=0;ok&&j<f->local_count;j++)ok=vm_write_u32(file,(uint32_t)f->locals[j]);ok=ok&&vm_write_u32(file,f->defined?1u:0u);}
    for(size_t i=0;ok&&i<p->alias_count;i++)ok=vm_write_string(file,p->aliases[i].name,strlen(p->aliases[i].name))&&vm_write_u32(file,(uint32_t)p->aliases[i].function_index);
    for(size_t i=0;ok&&i<p->code_count;i++){uint64_t bits=0;memcpy(&bits,&p->code[i].number,sizeof(bits));ok=vm_write_u32(file,(uint32_t)p->code[i].op)&&vm_write_u32(file,(uint32_t)p->code[i].a)&&vm_write_u64(file,bits)&&vm_write_u64(file,(uint64_t)p->code[i].line)&&vm_write_u32(file,(uint32_t)p->code[i].destination);}
    if(fclose(file)!=0)ok=false;if(!ok){remove(path);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,path,1,1,"failed writing portable TRG-C bytecode");return false;}return true;
}
bool trg_vm_program_read(const char *path,trg_vm_program **out,trg_diagnostic *d){
    if(!path||!out||!d){if(d)trg_diagnostic_set(d,TRG_ERROR_INVALID_ARGUMENT,path,1,1,"path, program output and diagnostic are required");return false;}
    *out=NULL;trg_diagnostic_clear(d);FILE *file=fopen(path,"rb");if(!file){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,path,1,1,"cannot open bytecode input file");return false;}
    unsigned char magic[8];uint32_t version=0,code_count=0,var_count=0,string_count=0,function_count=0,alias_count=0;
    bool ok=fread(magic,1,8,file)==8&&memcmp(magic,"TRGCVM03",8)==0&&vm_read_u32(file,&version)&&version==3&&vm_read_u32(file,&code_count)&&vm_read_u32(file,&var_count)&&vm_read_u32(file,&string_count)&&vm_read_u32(file,&function_count)&&vm_read_u32(file,&alias_count);
    if(!ok||code_count>10000000u||var_count>VM_MAX_VARS||string_count>VM_MAX_CONSTS||function_count>VM_MAX_VARS||alias_count>VM_MAX_VARS){fclose(file);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,path,1,1,"invalid or unsupported TRG-C bytecode header");return false;}
    trg_vm_program *p=(trg_vm_program*)calloc(1,sizeof(*p));if(!p){fclose(file);trg_diagnostic_set(d,TRG_ERROR_OUT_OF_MEMORY,path,1,1,"out of memory loading bytecode");return false;}
    p->code_capacity=p->code_count=code_count;p->var_capacity=p->var_count=var_count;p->string_capacity=p->string_count=string_count;p->function_capacity=p->function_count=function_count;p->alias_capacity=p->alias_count=alias_count;
    p->vars=(vm_var*)calloc(var_count?var_count:1,sizeof(vm_var));p->strings=(vm_const*)calloc(string_count?string_count:1,sizeof(vm_const));p->functions=(vm_function*)calloc(function_count?function_count:1,sizeof(vm_function));p->aliases=(vm_alias*)calloc(alias_count?alias_count:1,sizeof(vm_alias));p->code=(vm_ins*)calloc(code_count?code_count:1,sizeof(vm_ins));
    if(!p->vars||!p->strings||!p->functions||!p->aliases||!p->code)ok=false;
    for(size_t i=0;ok&&i<var_count;i++){uint32_t type=0,owner=0;ok=vm_read_string(file,&p->vars[i].name,NULL)&&vm_read_u32(file,&type)&&vm_read_u32(file,&owner);if(ok&&(type>DECL_CODE||((int32_t)owner>=0&&(int32_t)owner>=(int32_t)function_count)))ok=false;p->vars[i].declared_type=(int)type;p->vars[i].owner_function=(int32_t)owner;}
    for(size_t i=0;ok&&i<string_count;i++)ok=vm_read_string(file,&p->strings[i].text,&p->strings[i].length);
    for(size_t i=0;ok&&i<function_count;i++){vm_function *f=&p->functions[i];uint64_t entry=0;uint32_t count=0;ok=vm_read_string(file,&f->name,NULL)&&vm_read_u64(file,&entry)&&entry<=code_count&&vm_read_u32(file,&count)&&count<=VM_MAX_VARS;if(!ok)break;f->entry=(size_t)entry;f->parameter_count=f->parameter_capacity=count;f->parameters=(int*)calloc(count?count:1,sizeof(int));if(!f->parameters){ok=false;break;}for(size_t j=0;ok&&j<count;j++){uint32_t slot=0;ok=vm_read_u32(file,&slot)&&slot<var_count;f->parameters[j]=(int)slot;}ok=ok&&vm_read_u32(file,&count)&&count<=VM_MAX_VARS;if(!ok)break;f->local_count=f->local_capacity=count;f->locals=(int*)calloc(count?count:1,sizeof(int));if(!f->locals){ok=false;break;}for(size_t j=0;ok&&j<count;j++){uint32_t slot=0;ok=vm_read_u32(file,&slot)&&slot<var_count;f->locals[j]=(int)slot;}uint32_t defined=0;ok=ok&&vm_read_u32(file,&defined)&&defined<=1;f->defined=defined!=0;}
    for(size_t i=0;ok&&i<alias_count;i++){uint32_t fn=0;ok=vm_read_string(file,&p->aliases[i].name,NULL)&&vm_read_u32(file,&fn)&&fn<function_count;p->aliases[i].function_index=(int)fn;}
    for(size_t i=0;ok&&i<code_count;i++){uint32_t op=0,a=0,destination=0;uint64_t bits=0,line=0;ok=vm_read_u32(file,&op)&&op<=(uint32_t)BC_HALT&&vm_read_u32(file,&a)&&vm_read_u64(file,&bits)&&vm_read_u64(file,&line)&&vm_read_u32(file,&destination);if(!ok)break;p->code[i]=(vm_ins){(vm_op)op,(int32_t)a,0,(size_t)line,(int32_t)destination};memcpy(&p->code[i].number,&bits,sizeof(bits));}
    if(ok&&fgetc(file)!=EOF)ok=false;fclose(file);
    if(ok){for(size_t i=0;i<code_count;i++){vm_ins in=p->code[i];if((in.op==BC_PUSH_STR||in.op==BC_IMPORT||in.op==BC_HOST_COMMAND)&&(in.a<0||(size_t)in.a>=string_count))ok=false;if((in.op==BC_LOAD||in.op==BC_STORE)&&(in.a<0||(size_t)in.a>=var_count))ok=false;if(in.op==BC_CALL&&(in.a<0||(size_t)in.a>=function_count||(in.destination>=0&&(size_t)in.destination>=var_count)||(in.destination<-2)))ok=false;
        if((in.op==BC_JUMP||in.op==BC_JUMP_FALSE||in.op==BC_JUMP_FALSE_KEEP||in.op==BC_JUMP_TRUE_KEEP)&&(in.a<0||(size_t)in.a>code_count))ok=false;
        if(in.op==BC_TRY_BEGIN&&(in.a<0||(size_t)in.a>code_count||!isfinite(in.number)||in.number<0||in.number>(double)code_count||floor(in.number)!=in.number||in.destination<0||(size_t)in.destination>=var_count))ok=false;
        if((in.op==BC_ASK)&&(in.a<0||(size_t)in.a>=var_count||in.number<0||in.number>=(double)string_count||floor(in.number)!=in.number))ok=false;
        if((in.op==BC_DATA_LOAD)&&(in.destination<0||(size_t)in.destination>=var_count))ok=false;
        if((in.op==BC_LIST_GET||in.op==BC_LIST_POP||in.op==BC_LIST_POP_FRONT||in.op==BC_SPLIT||in.op==BC_DICT_GET||in.op==BC_DICT_HAS||in.op==BC_FILE_READ||in.op==BC_FILE_EXISTS||in.op==BC_FILE_SIZE||in.op==BC_FILE_LIST||in.op==BC_FILE_IS_DIRECTORY)&&(in.destination<0||(size_t)in.destination>=var_count))ok=false;
        if(in.destination>=0&&(size_t)in.destination>=var_count)ok=false;}}
    if(!ok){trg_vm_program_destroy(p);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,path,1,1,"corrupt or incompatible TRG-C bytecode file");return false;}*out=p;return true;
}

static bool truth(vm_value v){if(v.type==V_BOOL)return v.boolean!=0;if(v.type==V_NUMBER)return v.number!=0;if(v.type==V_STRING)return v.length!=0&&strcmp(v.text?v.text:"","false")!=0&&strcmp(v.text?v.text:"","0")!=0;if(v.type==V_LIST)return v.list&&v.list->count!=0;if(v.type==V_DICT||v.type==V_SET)return v.dict&&v.dict->count!=0;if(v.type==V_DATAFRAME)return v.dataframe&&v.dataframe->row_count!=0;return false;}
static void value_free(vm_value *v){
    if(v->type==V_STRING)free(v->text);
    else if(v->type==V_LIST&&v->list&&--v->list->references==0){
        for(size_t i=0;i<v->list->count;i++)value_free(&v->list->items[i]);
        free(v->list->items);free(v->list);
    }else if((v->type==V_DICT||v->type==V_SET)&&v->dict&&--v->dict->references==0){
        for(size_t i=0;i<v->dict->count;i++){free(v->dict->entries[i].key);value_free(&v->dict->entries[i].value);}
        free(v->dict->entries);free(v->dict);
    }else if(v->type==V_DATAFRAME&&v->dataframe&&--v->dataframe->references==0){
        for(size_t i=0;i<v->dataframe->column_count;i++)free(v->dataframe->columns[i]);
        for(size_t i=0;i<v->dataframe->row_count;i++){for(size_t j=0;j<v->dataframe->column_count;j++)free(v->dataframe->rows[i][j]);free(v->dataframe->rows[i]);}
        free(v->dataframe->columns);free(v->dataframe->rows);free(v->dataframe);
    }
    memset(v,0,sizeof(*v));
}
static bool value_copy(vm_value *out,const vm_value *in){
    *out=*in;
    if(in->type==V_STRING){out->text=slice(in->text?in->text:"",in->length);if(!out->text){memset(out,0,sizeof(*out));return false;}}
    else if(in->type==V_LIST&&in->list)in->list->references++;
    else if((in->type==V_DICT||in->type==V_SET)&&in->dict)in->dict->references++;
    else if(in->type==V_DATAFRAME&&in->dataframe)in->dataframe->references++;
    return true;
}
typedef struct vm_frame {size_t return_pc;int function_index;int destination;vm_value *saved_locals;size_t call_line;} vm_frame;
typedef struct vm_try_frame {size_t handler_pc,end_pc,start_pc,stack_depth,frame_depth;int error_slot;} vm_try_frame;
static const char *vm_decl_type_name(int type){switch(type){case DECL_NUMBER:return "num";case DECL_WORD:return "word";case DECL_BOOL:return "bool";case DECL_LIST:return "list";case DECL_COLOR:return "color";case DECL_DATAFRAME:return "dataframe";case DECL_CODE:return "code";default:return "var";}}
typedef struct vm_host_context {const trg_vm_program *program;vm_value *vars;vm_frame *frames;size_t frame_count;} vm_host_context;
static int vm_host_find_variable(vm_host_context *context,const char *name,size_t length){
    if(context->frame_count){int fn=context->frames[context->frame_count-1].function_index;for(size_t i=0;i<context->program->var_count;i++)if(context->program->vars[i].owner_function==fn&&strlen(context->program->vars[i].name)==length&&!memcmp(context->program->vars[i].name,name,length))return (int)i;}
    for(size_t i=0;i<context->program->var_count;i++)if(context->program->vars[i].owner_function<0&&strlen(context->program->vars[i].name)==length&&!memcmp(context->program->vars[i].name,name,length))return (int)i;
    return -1;
}
static bool vm_host_get(void *opaque,const char *name,size_t length,trg_vm_host_value *out){
    vm_host_context *context=(vm_host_context*)opaque;if(!context||!name||!out)return false;int slot=vm_host_find_variable(context,name,length);if(slot<0)return false;vm_value *value=&context->vars[slot];memset(out,0,sizeof(*out));
    if(value->type==V_NUMBER){out->kind=TRG_VM_HOST_NUMBER;out->number=value->number;return true;}
    if(value->type==V_STRING){out->kind=TRG_VM_HOST_WORD;out->text=value->text;out->text_length=value->length;return true;}
    if(value->type==V_BOOL){out->kind=TRG_VM_HOST_BOOL;out->boolean=value->boolean!=0;return true;}
    if(value->type==V_NIL){out->kind=TRG_VM_HOST_NIL;return true;}
    return false;
}
static bool vm_host_set(void *opaque,const char *name,size_t length,const trg_vm_host_value *input){
    vm_host_context *context=(vm_host_context*)opaque;if(!context||!name||!input)return false;int slot=vm_host_find_variable(context,name,length);if(slot<0)return false;int declared=context->program->vars[slot].declared_type;vm_value value={0};
    if(input->kind==TRG_VM_HOST_NUMBER){if(!isfinite(input->number)||(declared!=DECL_DYNAMIC&&declared!=DECL_NUMBER))return false;value.type=V_NUMBER;value.number=input->number;}
    else if(input->kind==TRG_VM_HOST_WORD){if((declared!=DECL_DYNAMIC&&declared!=DECL_WORD&&declared!=DECL_COLOR&&declared!=DECL_CODE)||(!input->text&&input->text_length))return false;value.type=V_STRING;value.length=input->text_length;value.text=slice(input->text?input->text:"",input->text_length);if(!value.text)return false;}
    else if(input->kind==TRG_VM_HOST_BOOL){if(declared!=DECL_DYNAMIC&&declared!=DECL_BOOL)return false;value.type=V_BOOL;value.boolean=input->boolean?1:0;}
    else if(input->kind==TRG_VM_HOST_NIL){if(declared!=DECL_DYNAMIC)return false;value.type=V_NIL;}
    else return false;
    value_free(&context->vars[slot]);context->vars[slot]=value;return true;
}

static char *value_text(vm_value v,size_t *n){
    char buf[96];
    if(v.type==V_STRING){*n=v.length;return slice(v.text?v.text:"",v.length);}
    if(v.type==V_BOOL){const char *s=v.boolean?"true":"false";*n=strlen(s);return slice(s,*n);}
    if(v.type==V_NUMBER){int k=snprintf(buf,sizeof(buf),"%.15g",v.number);*n=k>0?(size_t)k:0;return slice(buf,*n);}
    if(v.type==V_LIST&&v.list){
        size_t total=0;char **parts=(char**)calloc(v.list->count?v.list->count:1,sizeof(char*));size_t *sizes=(size_t*)calloc(v.list->count?v.list->count:1,sizeof(size_t));
        if(!parts||!sizes){free(parts);free(sizes);return NULL;}
        for(size_t i=0;i<v.list->count;i++){parts[i]=value_text(v.list->items[i],&sizes[i]);if(!parts[i]||sizes[i]>SIZE_MAX-total||(i&&2>SIZE_MAX-total-sizes[i])){for(size_t j=0;j<=i;j++)free(parts[j]);free(parts);free(sizes);return NULL;}total+=sizes[i];if(i)total+=2;}
        if(total==SIZE_MAX){for(size_t i=0;i<v.list->count;i++)free(parts[i]);free(parts);free(sizes);return NULL;}char *out=(char*)malloc(total+1);if(!out){for(size_t i=0;i<v.list->count;i++)free(parts[i]);free(parts);free(sizes);return NULL;}
        size_t at=0;for(size_t i=0;i<v.list->count;i++){if(i){out[at++]=',';out[at++]=' ';}memcpy(out+at,parts[i],sizes[i]);at+=sizes[i];free(parts[i]);}
        out[at]=0;*n=at;free(parts);free(sizes);return out;
    }
    if(v.type==V_DICT){*n=12;return slice("[dictionary]",12);}
    if(v.type==V_SET){*n=5;return slice("[set]",5);}
    if(v.type==V_DATAFRAME){*n=11;return slice("[dataframe]",11);}
    *n=3;return slice("nil",3);
}
static bool append_text(char **buffer,size_t *length,size_t *capacity,const char *text,size_t count){
    if(*length==SIZE_MAX||count>SIZE_MAX-*length-1)return false;size_t needed=*length+count+1;
    if(needed>*capacity){size_t next=*capacity?*capacity:64;while(next<needed){if(next>SIZE_MAX/2){next=needed;break;}next*=2;}char *grown=(char*)realloc(*buffer,next);if(!grown)return false;*buffer=grown;*capacity=next;}
    if(count)memcpy(*buffer+*length,text,count);*length+=count;(*buffer)[*length]=0;return true;
}
static bool interpolate_text(const trg_vm_program *p,vm_value *vars,const char *source,size_t source_length,char **out,size_t *out_length){
    char *result=NULL;size_t length=0,capacity=0,at=0;
    while(at<source_length){
        if(at+2<source_length&&source[at]=='$'&&source[at+1]=='{'){
            size_t close=at+2;while(close<source_length&&source[close]!='}')close++;
            if(close<source_length&&close>at+2){
                int slot=-1;size_t name_length=close-(at+2);
                for(size_t i=0;i<p->var_count;i++)if(strlen(p->vars[i].name)==name_length&&!memcmp(p->vars[i].name,source+at+2,name_length)){slot=(int)i;break;}
                if(slot>=0){size_t value_length=0;char *value=value_text(vars[slot],&value_length);if(!value||!append_text(&result,&length,&capacity,value,value_length)){free(value);free(result);return false;}free(value);at=close+1;continue;}
            }
        }
        if(!append_text(&result,&length,&capacity,source+at,1)){free(result);return false;}at++;
    }
    if(!result){result=slice("",0);if(!result)return false;}
    *out=result;*out_length=length;return true;
}
static bool numeric(vm_value v,double *out){
    if(v.type==V_NUMBER){*out=v.number;return true;}
    if(v.type==V_BOOL){*out=v.boolean?1:0;return true;}
    if(v.type==V_STRING){char *s=slice(v.text,v.length);if(!s)return false;char *e=NULL;double d=strtod(s,&e);bool ok=e&&*e==0&&isfinite(d);free(s);if(ok)*out=d;return ok;}
    return false;
}
static int dict_find(const vm_dict *dict,const char *key){if(!dict)return -1;for(size_t i=0;i<dict->count;i++)if(strcmp(dict->entries[i].key,key)==0)return (int)i;return -1;}
static bool dict_store(vm_dict *dict,const char *key,vm_value *value){
    int found=dict_find(dict,key);
    if(found>=0){value_free(&dict->entries[found].value);dict->entries[found].value=*value;memset(value,0,sizeof(*value));return true;}
    if(!grow((void**)&dict->entries,&dict->capacity,dict->count,sizeof(*dict->entries)))return false;
    char *copy=slice(key,strlen(key));if(!copy)return false;
    dict->entries[dict->count++]=(vm_dict_entry){copy,*value};memset(value,0,sizeof(*value));return true;
}
static void dict_remove_at(vm_dict *dict,size_t index){
    free(dict->entries[index].key);value_free(&dict->entries[index].value);
    if(index+1<dict->count)memmove(&dict->entries[index],&dict->entries[index+1],(dict->count-index-1)*sizeof(*dict->entries));
    dict->count--;memset(&dict->entries[dict->count],0,sizeof(*dict->entries));
}
static bool value_equal(vm_value a,vm_value b){
    double x,y;
    if(numeric(a,&x)&&numeric(b,&y))return x==y;
    if(a.type!=b.type)return false;
    if(a.type==V_STRING)return a.length==b.length&&!memcmp(a.text,b.text,a.length);
    if(a.type==V_BOOL)return a.boolean==b.boolean;
    if(a.type==V_NIL)return true;
    if(a.type==V_LIST)return a.list==b.list;
    if(a.type==V_DICT||a.type==V_SET)return a.dict==b.dict;
    if(a.type==V_DATAFRAME)return a.dataframe==b.dataframe;
    return false;
}
static int value_compare(vm_value a,vm_value b){
    double x,y;
    if(numeric(a,&x)&&numeric(b,&y))return x<y?-1:x>y?1:0;
    size_t an=0,bn=0;char *as=value_text(a,&an),*bs=value_text(b,&bn);
    if(!as||!bs){free(as);free(bs);return 0;}
    int result=strcmp(as,bs);free(as);free(bs);return result<0?-1:result>0?1:0;
}
static void dataframe_destroy(vm_dataframe *table){
    if(!table)return;
    if(table->columns)for(size_t i=0;i<table->column_count;i++)free(table->columns[i]);
    if(table->rows)for(size_t i=0;i<table->row_count;i++){if(table->rows[i])for(size_t j=0;j<table->column_count;j++)free(table->rows[i][j]);free(table->rows[i]);}
    free(table->columns);free(table->rows);free(table);
}
static bool csv_parse_line(const char *line,size_t length,char ***out,size_t *count){
    char **fields=NULL;size_t field_count=0,field_capacity=0;
    char *field=NULL;size_t field_length=0,field_capacity_bytes=0;bool quoted=false;
    for(size_t i=0;i<length;i++){
        char ch=line[i];
        if(ch=='"'){
            if(quoted&&i+1<length&&line[i+1]=='"'){
                char quote='"';if(!append_text(&field,&field_length,&field_capacity_bytes,&quote,1))goto failed;i++;
            }else quoted=!quoted;
        }else if(ch==','&&!quoted){
            if(!grow((void**)&fields,&field_capacity,field_count,sizeof(char*)))goto failed;
            fields[field_count]=field?slice(field,field_length):slice("",0);
            if(!fields[field_count])goto failed;
            field_count++;field_length=0;if(field)field[0]=0;
        }else if(ch!='\r'&&ch!='\n'){
            if(!append_text(&field,&field_length,&field_capacity_bytes,&ch,1))goto failed;
        }
    }
    if(quoted)goto failed;
    if(!grow((void**)&fields,&field_capacity,field_count,sizeof(char*)))goto failed;
    fields[field_count]=field?slice(field,field_length):slice("",0);
    if(!fields[field_count])goto failed;
    field_count++;free(field);*out=fields;*count=field_count;return true;
failed:
    free(field);for(size_t i=0;i<field_count;i++)free(fields[i]);free(fields);return false;
}
static bool dataframe_load_csv(const char *path,vm_dataframe **out,char *error,size_t error_capacity){
    FILE *file=fopen(path,"rb");
    if(!file){snprintf(error,error_capacity,"cannot open CSV file: %s",path);return false;}
    vm_dataframe *table=(vm_dataframe*)calloc(1,sizeof(*table));
    if(!table){fclose(file);snprintf(error,error_capacity,"out of memory loading CSV");return false;}
    table->references=1;
    char line[1048576];
    if(!fgets(line,sizeof(line),file)){fclose(file);dataframe_destroy(table);snprintf(error,error_capacity,"CSV file is empty: %s",path);return false;}
    char **headers=NULL;size_t header_count=0;size_t line_length=strlen(line);
    if(line_length==sizeof(line)-1&&line[line_length-1]!='\n'&&!feof(file)){fclose(file);dataframe_destroy(table);snprintf(error,error_capacity,"CSV header exceeds line limit");return false;}
    if(!csv_parse_line(line,line_length,&headers,&header_count)){
        fclose(file);dataframe_destroy(table);snprintf(error,error_capacity,"invalid CSV header");return false;
    }
    if(header_count==0||header_count>10000){for(size_t i=0;i<header_count;i++)free(headers[i]);free(headers);fclose(file);dataframe_destroy(table);snprintf(error,error_capacity,"invalid CSV header");return false;}
    table->columns=headers;table->column_count=header_count;
    if(header_count&&strlen(headers[0])>=3&&(unsigned char)headers[0][0]==0xEF&&(unsigned char)headers[0][1]==0xBB&&(unsigned char)headers[0][2]==0xBF)
        memmove(headers[0],headers[0]+3,strlen(headers[0]+3)+1);
    while(fgets(line,sizeof(line),file)){
        line_length=strlen(line);
        if(line_length==sizeof(line)-1&&line[line_length-1]!='\n'&&!feof(file)){fclose(file);dataframe_destroy(table);snprintf(error,error_capacity,"CSV row exceeds line limit");return false;}
        char **fields=NULL;size_t field_count=0;
        if(!csv_parse_line(line,line_length,&fields,&field_count)){fclose(file);dataframe_destroy(table);snprintf(error,error_capacity,"invalid quoted CSV row");return false;}
        char **row=(char**)calloc(header_count,sizeof(char*));
        if(!row){for(size_t j=0;j<field_count;j++)free(fields[j]);free(fields);fclose(file);dataframe_destroy(table);snprintf(error,error_capacity,"out of memory loading CSV row");return false;}
        for(size_t j=0;j<header_count;j++){
            if(j<field_count){row[j]=fields[j];fields[j]=NULL;}else row[j]=slice("",0);
            if(!row[j]){for(size_t k=0;k<header_count;k++)free(row[k]);free(row);for(size_t k=0;k<field_count;k++)free(fields[k]);free(fields);fclose(file);dataframe_destroy(table);snprintf(error,error_capacity,"out of memory loading CSV field");return false;}
        }
        for(size_t j=0;j<field_count;j++)free(fields[j]);free(fields);
        if(!grow((void**)&table->rows,&table->row_capacity,table->row_count,sizeof(char**))){for(size_t j=0;j<header_count;j++)free(row[j]);free(row);fclose(file);dataframe_destroy(table);snprintf(error,error_capacity,"out of memory growing CSV rows");return false;}
        table->rows[table->row_count++]=row;
        if(table->row_count>1000000){fclose(file);dataframe_destroy(table);snprintf(error,error_capacity,"CSV row limit exceeded");return false;}
    }
    fclose(file);*out=table;return true;
}
static bool dataframe_save_csv(const vm_dataframe *table,const char *path){
    FILE *file=fopen(path,"wb");if(!file)return false;
    for(size_t row_index=0;row_index<=table->row_count;row_index++){
        for(size_t column=0;column<table->column_count;column++){
            if(column&&fputc(',',file)==EOF){fclose(file);return false;}
            const char *field=row_index==0?table->columns[column]:table->rows[row_index-1][column];
            bool quote=strpbrk(field,",\"\r\n")!=NULL;
            if(quote&&fputc('"',file)==EOF){fclose(file);return false;}
            for(const char *p=field;*p;p++){if(*p=='"'&&fputc('"',file)==EOF){fclose(file);return false;}if(fputc(*p,file)==EOF){fclose(file);return false;}}
            if(quote&&fputc('"',file)==EOF){fclose(file);return false;}
        }
        if(fputc('\n',file)==EOF){fclose(file);return false;}
    }
    bool ok=!ferror(file);fclose(file);return ok;
}
static int dataframe_column(const vm_dataframe *table,const char *name){
    for(size_t i=0;i<table->column_count;i++)if(strcmp(table->columns[i],name)==0)return (int)i;
    return -1;
}
static bool parse_data_number(const char *text,double *out){
    char *end=NULL;errno=0;double value=strtod(text,&end);
    if(!end||end==text||*end||errno==ERANGE||!isfinite(value))return false;
    *out=value;return true;
}
static vm_dataframe *dataframe_new_like(const vm_dataframe *source){
    vm_dataframe *table=(vm_dataframe*)calloc(1,sizeof(*table));if(!table)return NULL;
    table->references=1;table->column_count=source->column_count;
    table->columns=(char**)calloc(table->column_count,sizeof(char*));
    if(table->column_count&&!table->columns){free(table);return NULL;}
    for(size_t i=0;i<table->column_count;i++){
        table->columns[i]=slice(source->columns[i],strlen(source->columns[i]));
        if(!table->columns[i]){dataframe_destroy(table);return NULL;}
    }
    return table;
}
static bool dataframe_add_row(vm_dataframe *table,const char *const *values){
    if(table->row_count>=1000000||!grow((void**)&table->rows,&table->row_capacity,table->row_count,sizeof(char**)))return false;
    char **row=(char**)calloc(table->column_count,sizeof(char*));if(table->column_count&&!row)return false;
    for(size_t i=0;i<table->column_count;i++){
        const char *value=values[i]?values[i]:"";row[i]=slice(value,strlen(value));
        if(!row[i]){for(size_t j=0;j<i;j++)free(row[j]);free(row);return false;}
    }
    table->rows[table->row_count++]=row;return true;
}
static int compare_string_pointer(const void *left,const void *right){const char *a=*(char *const*)left,*b=*(char *const*)right;return strcmp(a,b);}
static int compare_double(const void *left,const void *right){double a=*(const double*)left,b=*(const double*)right;return a<b?-1:a>b?1:0;}
static bool push(vm_value *stack,size_t *sp,vm_value v){if(*sp>=VM_MAX_STACK)return false;stack[(*sp)++]=v;return true;}

typedef struct vm_ai_example { double *inputs; double expected; } vm_ai_example;
typedef struct vm_ai_model {
    char *name; size_t layer_count; size_t *sizes; double **weights; double **biases;
    vm_ai_example *examples; size_t example_count,example_capacity;
} vm_ai_model;
typedef struct vm_ai_registry { vm_ai_model *models; size_t count,capacity; bool loaded; } vm_ai_registry;
typedef struct vm_db_table {char *name;vm_dataframe *data;} vm_db_table;
typedef struct vm_database {vm_db_table *tables;size_t count,capacity;char *path;bool opened;} vm_database;
static void vm_db_destroy(vm_database *db){if(!db)return;for(size_t i=0;i<db->count;i++){free(db->tables[i].name);if(db->tables[i].data){vm_dataframe *d=db->tables[i].data;for(size_t j=0;j<d->column_count;j++)free(d->columns[j]);for(size_t j=0;j<d->row_count;j++){for(size_t k=0;k<d->column_count;k++)free(d->rows[j][k]);free(d->rows[j]);}free(d->columns);free(d->rows);free(d);}}free(db->tables);free(db->path);memset(db,0,sizeof(*db));}
static vm_db_table *vm_db_find(vm_database *db,const char *name){for(size_t i=0;i<db->count;i++)if(strcmp(db->tables[i].name,name)==0)return &db->tables[i];return NULL;}
static int vm_db_column(vm_dataframe *d,const char *name){for(size_t i=0;i<d->column_count;i++)if(strcmp(d->columns[i],name)==0)return (int)i;return -1;}
static bool vm_db_read_u32(FILE *f,uint32_t *v){unsigned char b[4];if(fread(b,1,4,f)!=4)return false;*v=(uint32_t)b[0]|((uint32_t)b[1]<<8)|((uint32_t)b[2]<<16)|((uint32_t)b[3]<<24);return true;}
static bool vm_db_write_u32(FILE *f,uint32_t v){unsigned char b[4]={(unsigned char)v,(unsigned char)(v>>8),(unsigned char)(v>>16),(unsigned char)(v>>24)};return fwrite(b,1,4,f)==4;}
static bool vm_db_read_text(FILE *f,char **out){uint32_t n;if(!vm_db_read_u32(f,&n)||n>16u*1024u*1024u)return false;char *s=(char*)malloc((size_t)n+1);if(!s)return false;if(n&&fread(s,1,n,f)!=n){free(s);return false;}s[n]=0;*out=s;return true;}
static bool vm_db_write_text(FILE *f,const char *s){size_t n=strlen(s);return n<=UINT32_MAX&&vm_db_write_u32(f,(uint32_t)n)&&(!n||fwrite(s,1,n,f)==n);}
static bool vm_db_load(vm_database *db,const char *path){
 FILE *f=fopen(path,"rb");if(!f)return errno==ENOENT;unsigned char magic[8];uint32_t count=0;bool ok=fread(magic,1,8,f)==8&&!memcmp(magic,"TRGDB001",8)&&vm_db_read_u32(f,&count)&&count<=64;
 for(uint32_t i=0;ok&&i<count;i++){char *name=NULL;uint32_t cols=0,rows=0;if(!vm_db_read_text(f,&name)||!vm_db_read_u32(f,&cols)||!vm_db_read_u32(f,&rows)||cols>128||rows>1000000u){free(name);ok=false;break;}
  if(!grow((void**)&db->tables,&db->capacity,db->count,sizeof(*db->tables))){free(name);ok=false;break;}vm_dataframe *d=(vm_dataframe*)calloc(1,sizeof(*d));if(!d){free(name);ok=false;break;}d->columns=(char**)calloc(cols?cols:1,sizeof(char*));d->column_count=cols;
  if(!d->columns){free(name);free(d);ok=false;break;}for(uint32_t j=0;ok&&j<cols;j++)ok=vm_db_read_text(f,&d->columns[j]);
  for(uint32_t j=0;ok&&j<rows;j++){if(!grow((void**)&d->rows,&d->row_capacity,d->row_count,sizeof(*d->rows))){ok=false;break;}char **row=(char**)calloc(cols?cols:1,sizeof(char*));if(!row){ok=false;break;}for(uint32_t k=0;ok&&k<cols;k++)ok=vm_db_read_text(f,&row[k]);if(ok)d->rows[d->row_count++]=row;else{for(uint32_t k=0;k<cols;k++)free(row[k]);free(row);}}
  if(ok)db->tables[db->count++]=(vm_db_table){name,d};else{free(name);for(size_t j=0;j<d->column_count;j++)free(d->columns[j]);for(size_t j=0;j<d->row_count;j++){for(size_t k=0;k<d->column_count;k++)free(d->rows[j][k]);free(d->rows[j]);}free(d->columns);free(d->rows);free(d);}
 }
 if(fgetc(f)!=EOF)ok=false;fclose(f);if(!ok){vm_db_destroy(db);return false;}return true;
}
static bool vm_db_save(vm_database *db){
 if(!db||!db->opened||!db->path)return false;size_t n=strlen(db->path);if(n>PATH_MAX-5)return false;char *tmp=(char*)malloc(n+5);if(!tmp)return false;memcpy(tmp,db->path,n);memcpy(tmp+n,".tmp",5);FILE *f=fopen(tmp,"wb");if(!f){free(tmp);return false;}
 bool ok=fwrite("TRGDB001",1,8,f)==8&&vm_db_write_u32(f,(uint32_t)db->count);
 for(size_t i=0;ok&&i<db->count;i++){vm_db_table *t=&db->tables[i];vm_dataframe *d=t->data;ok=vm_db_write_text(f,t->name)&&vm_db_write_u32(f,(uint32_t)d->column_count)&&vm_db_write_u32(f,(uint32_t)d->row_count);for(size_t j=0;ok&&j<d->column_count;j++)ok=vm_db_write_text(f,d->columns[j]);for(size_t j=0;ok&&j<d->row_count;j++)for(size_t k=0;ok&&k<d->column_count;k++)ok=vm_db_write_text(f,d->rows[j][k]?d->rows[j][k]:"");}
 if(fflush(f)!=0)ok=false;if(fclose(f)!=0)ok=false;if(ok){remove(db->path);if(rename(tmp,db->path)!=0)ok=false;}if(!ok)remove(tmp);free(tmp);return ok;
}
static bool vm_db_command(vm_database *db,const char *source,const trg_vm_host_api *host){
 (void)host;char *line=slice(source,strlen(source));if(!line)return false;char *cursor=line,*root=vm_regex_next(&cursor),*op=vm_regex_next(&cursor);bool ok=false;
 if(!root||strcmp(root,"database")||!op)goto done;
 if(strcmp(op,"open")==0){char *path=vm_regex_next(&cursor);if(!path)goto done;char *safe=vm_project_path(path);if(!safe){free(path);goto done;}vm_database fresh={0};fresh.path=safe;fresh.opened=true;if(!vm_db_load(&fresh,safe)){vm_db_destroy(&fresh);free(path);goto done;}vm_db_destroy(db);*db=fresh;free(path);ok=true;}
 else if(strcmp(op,"save")==0)ok=vm_db_save(db);
 else goto done;
done:free(root);free(op);free(line);return ok;
}
static bool vm_db_table_command(vm_database *db,const char *source,const trg_vm_host_api *host){
 char *line=slice(source,strlen(source));if(!line)return false;char *cursor=line,*root=vm_regex_next(&cursor),*op=vm_regex_next(&cursor),*name=vm_regex_next(&cursor);bool ok=false;
 if(!root||strcmp(root,"table")||!op||!name)goto done;
 if(strcmp(op,"create")==0&&db->opened&&!vm_db_find(db,name)&&db->count<64){
  vm_dataframe *d=(vm_dataframe*)calloc(1,sizeof(*d));if(!d)goto done;char *column;size_t cap=0;
  while((column=vm_regex_next(&cursor))!=NULL){if(d->column_count>=128||!grow((void**)&d->columns,&cap,d->column_count,sizeof(char*))){free(column);break;}d->columns[d->column_count++]=column;}
  if(d->column_count&&grow((void**)&db->tables,&db->capacity,db->count,sizeof(*db->tables))){char *copy=slice(name,strlen(name));if(copy){db->tables[db->count++]=(vm_db_table){copy,d};ok=true;}else{for(size_t i=0;i<d->column_count;i++)free(d->columns[i]);free(d->columns);free(d);}}
  else{for(size_t i=0;i<d->column_count;i++)free(d->columns[i]);free(d->columns);free(d);}
 }else if(strcmp(op,"count")==0){vm_db_table *t=vm_db_find(db,name);char *dest=vm_regex_next(&cursor);if(t&&dest){trg_vm_host_value v={0};v.kind=TRG_VM_HOST_NUMBER;v.number=(double)t->data->row_count;ok=host&&host->set&&host->set(host->context,dest,strlen(dest),&v);}free(dest);}
done:free(root);free(op);free(name);free(line);return ok;
}
static bool vm_db_row_command(vm_database *db,const char *source,const trg_vm_host_api *host){
 char *line=slice(source,strlen(source));if(!line)return false;char *cursor=line,*root=vm_regex_next(&cursor),*op=vm_regex_next(&cursor),*name=vm_regex_next(&cursor);bool ok=false;vm_db_table *t=name?vm_db_find(db,name):NULL;vm_dataframe *d=t?t->data:NULL;
 if(!root||(!strcmp(root,"row")&&(!op||!name)))goto done;
 if(strcmp(root,"row")&&strcmp(root,"record"))goto done;
 if(!strcmp(op,"add")){
  if(!d||!db->opened)goto done;char **row=(char**)calloc(d->column_count?d->column_count:1,sizeof(char*));if(!row)goto done;for(size_t i=0;i<d->column_count;i++){row[i]=slice("",0);if(!row[i])goto row_fail;}
  char *column;while((column=vm_regex_next(&cursor))!=NULL){char *value=vm_regex_next(&cursor);if(!value){free(column);goto row_fail;}int ci=vm_db_column(d,column);free(column);if(ci<0){free(value);goto row_fail;}free(row[ci]);row[ci]=value;}
  if(!grow((void**)&d->rows,&d->row_capacity,d->row_count,sizeof(*d->rows)))goto row_fail;d->rows[d->row_count++]=row;ok=true;goto done;
row_fail:for(size_t i=0;i<d->column_count;i++)free(row[i]);free(row);goto done;
 }else if(!strcmp(op,"get")){
  if(!d)goto done;char *index_text=vm_regex_next(&cursor),*column=vm_regex_next(&cursor),*dest=vm_regex_next(&cursor);long long index=0;int ci=column?vm_db_column(d,column):-1;
  if(index_text&&dest&&vm_pixel_number(index_text,&index)&&index>=0&&(uint64_t)index<d->row_count&&ci>=0){trg_vm_host_value v={0};v.kind=TRG_VM_HOST_WORD;v.text=d->rows[index][ci];v.text_length=strlen(v.text);ok=host&&host->set&&host->set(host->context,dest,strlen(dest),&v);}free(index_text);free(column);free(dest);
 }else if(!strcmp(op,"update")){
  if(!d)goto done;char *index_text=vm_regex_next(&cursor),*column=vm_regex_next(&cursor),*value=vm_regex_next(&cursor);long long index=0;int ci=column?vm_db_column(d,column):-1;
  if(index_text&&value&&vm_pixel_number(index_text,&index)&&index>=0&&(uint64_t)index<d->row_count&&ci>=0){free(d->rows[index][ci]);d->rows[index][ci]=value;value=NULL;ok=true;}free(index_text);free(column);free(value);
 }else if(!strcmp(op,"delete")){
  if(!d)goto done;char *index_text=vm_regex_next(&cursor);long long index=0;
  if(index_text&&vm_pixel_number(index_text,&index)&&index>=0&&(uint64_t)index<d->row_count){for(size_t i=0;i<d->column_count;i++)free(d->rows[index][i]);free(d->rows[index]);if((size_t)index+1<d->row_count)memmove(&d->rows[index],&d->rows[index+1],(d->row_count-(size_t)index-1)*sizeof(char**));d->row_count--;ok=true;}free(index_text);
 }
done:free(root);free(op);free(name);free(line);return ok;
}
static bool vm_db_query_command(vm_database *db,const char *source,const trg_vm_host_api *host){
 char *line=slice(source,strlen(source));if(!line)return false;char *cursor=line,*root=vm_regex_next(&cursor),*name=vm_regex_next(&cursor),*column=vm_regex_next(&cursor),*op=vm_regex_next(&cursor),*target=vm_regex_next(&cursor),*dest=vm_regex_next(&cursor);bool ok=false;vm_db_table *t=name?vm_db_find(db,name):NULL;int ci=t&&column?vm_db_column(t->data,column):-1;
 if(root&&strcmp(root,"query")==0&&t&&ci>=0&&op&&target&&dest){
  size_t match_count=0,text_length=0,cap=1;char *indices=(char*)calloc(1,1);if(!indices)goto done;
  for(size_t i=0;i<t->data->row_count;i++){const char *cell=t->data->rows[i][ci];char *end1=NULL,*end2=NULL;double a=strtod(cell,&end1),b=strtod(target,&end2);int cmp;if(end1&&!*end1&&end2&&!*end2)cmp=a<b?-1:a>b?1:0;else cmp=strcmp(cell,target)<0?-1:strcmp(cell,target)>0?1:0;
   bool match=(!strcmp(op,">")&&cmp>0)||(!strcmp(op,">=")&&cmp>=0)||(!strcmp(op,"<")&&cmp<0)||(!strcmp(op,"<=")&&cmp<=0)||((!strcmp(op,"=")||!strcmp(op,"=="))&&cmp==0)||(!strcmp(op,"!=")&&cmp!=0);
   if(match){char num[32];int n=snprintf(num,sizeof(num),"%s%zu",match_count?",":"",i);if(n<0||!append_text(&indices,&text_length,&cap,num,(size_t)n)){free(indices);goto done;}match_count++;}
  }
  trg_vm_host_value total={0};total.kind=TRG_VM_HOST_NUMBER;total.number=(double)match_count;bool first=host&&host->set&&host->set(host->context,"query_count",11,&total);
  trg_vm_host_value list={0};list.kind=TRG_VM_HOST_WORD;list.text=indices;list.text_length=text_length;bool second=host&&host->set&&host->set(host->context,dest,strlen(dest),&list);free(indices);ok=first&&second;
 }
done:free(root);free(name);free(column);free(op);free(target);free(dest);free(line);return ok;
}
typedef struct vm_runtime_state { vm_ai_registry ai_registry; vm_pixel_registry pixel_registry; vm_database database; bool ui_loaded,manual_loaded,compression_loaded,binary_loaded,regex_loaded,database_loaded; } vm_runtime_state;
static void vm_ai_model_destroy(vm_ai_model *m){
    if(!m)return;free(m->name);if(m->weights)for(size_t i=1;i<m->layer_count;i++)free(m->weights[i]);if(m->biases)for(size_t i=1;i<m->layer_count;i++)free(m->biases[i]);for(size_t i=0;i<m->example_count;i++)free(m->examples[i].inputs);free(m->examples);free(m->weights);free(m->biases);free(m->sizes);memset(m,0,sizeof(*m));
}
static void vm_ai_registry_destroy(vm_ai_registry *r){if(!r)return;for(size_t i=0;i<r->count;i++)vm_ai_model_destroy(&r->models[i]);free(r->models);memset(r,0,sizeof(*r));}
static vm_ai_model *vm_ai_find(vm_ai_registry *r,const char *name){for(size_t i=0;i<r->count;i++)if(strcmp(r->models[i].name,name)==0)return &r->models[i];return NULL;}
static bool vm_ai_create(vm_ai_registry *r,const char *name,const size_t *sizes,size_t layers){
    if(!r||!name||!*name||layers<2||layers>6||r->count>=16||vm_ai_find(r,name))return false;
    for(size_t i=0;i<layers;i++)if(!sizes[i]||sizes[i]>64)return false;if(sizes[layers-1]!=1)return false;
    if(!grow((void**)&r->models,&r->capacity,r->count,sizeof(*r->models)))return false;
    vm_ai_model m={0};m.name=slice(name,strlen(name));m.layer_count=layers;m.sizes=(size_t*)calloc(layers,sizeof(size_t));m.weights=(double**)calloc(layers,sizeof(double*));m.biases=(double**)calloc(layers,sizeof(double*));
    if(!m.name||!m.sizes||!m.weights||!m.biases){vm_ai_model_destroy(&m);return false;}memcpy(m.sizes,sizes,layers*sizeof(size_t));
    for(size_t layer=1;layer<layers;layer++){
        size_t count=sizes[layer]*sizes[layer-1];if(count>SIZE_MAX/sizeof(double)){vm_ai_model_destroy(&m);return false;}
        m.weights[layer]=(double*)calloc(count,sizeof(double));m.biases[layer]=(double*)calloc(sizes[layer],sizeof(double));
        if(!m.weights[layer]||!m.biases[layer]){vm_ai_model_destroy(&m);return false;}
        for(size_t j=0;j<count;j++){double seed=(double)((j*37u+layer*19u+sizes[layer-1]*7u)%101u);m.weights[layer][j]=(seed/50.0-1.0)*0.12;}
    }
    r->models[r->count++]=m;return true;
}
static double vm_ai_sigmoid(double x){if(x>35.0)return 1.0;if(x< -35.0)return 0.0;return 1.0/(1.0+exp(-x));}
static bool vm_ai_predict(const vm_ai_model *m,const double *input,double *output,double ***saved){
    if(!m||!input||!output)return false;double **activations=(double**)calloc(m->layer_count,sizeof(double*));if(!activations)return false;
    for(size_t l=0;l<m->layer_count;l++){activations[l]=(double*)calloc(m->sizes[l],sizeof(double));if(!activations[l]){for(size_t j=0;j<l;j++)free(activations[j]);free(activations);return false;}}
    memcpy(activations[0],input,m->sizes[0]*sizeof(double));
    for(size_t l=1;l<m->layer_count;l++)for(size_t j=0;j<m->sizes[l];j++){double z=m->biases[l][j];for(size_t k=0;k<m->sizes[l-1];k++)z+=m->weights[l][j*m->sizes[l-1]+k]*activations[l-1][k];activations[l][j]=vm_ai_sigmoid(z);}
    *output=activations[m->layer_count-1][0];if(saved)*saved=activations;else{for(size_t l=0;l<m->layer_count;l++)free(activations[l]);free(activations);}return true;
}
static bool vm_ai_train(vm_ai_model *m,size_t epochs,double rate){
    if(!m||!m->example_count||!epochs||epochs>1000000||!isfinite(rate)||rate<=0||rate>10)return false;uint64_t parameters=0;for(size_t l=1;l<m->layer_count;l++)parameters+=(uint64_t)m->sizes[l]*((uint64_t)m->sizes[l-1]+1u);if(parameters&&(uint64_t)epochs>(UINT64_C(100000000)/(uint64_t)m->example_count/parameters))return false;
    double **activations=(double**)calloc(m->layer_count,sizeof(double*)),**deltas=(double**)calloc(m->layer_count,sizeof(double*));if(!activations||!deltas){free(activations);free(deltas);return false;}
    bool ok=true;for(size_t l=0;l<m->layer_count;l++){activations[l]=(double*)calloc(m->sizes[l],sizeof(double));deltas[l]=(double*)calloc(m->sizes[l],sizeof(double));if(!activations[l]||!deltas[l])ok=false;}
    if(!ok){for(size_t l=0;l<m->layer_count;l++){free(activations[l]);free(deltas[l]);}free(activations);free(deltas);return false;}
    for(size_t epoch=0;epoch<epochs;epoch++)for(size_t e=0;e<m->example_count;e++){
        vm_ai_example *sample=&m->examples[e];memcpy(activations[0],sample->inputs,m->sizes[0]*sizeof(double));
        for(size_t l=1;l<m->layer_count;l++)for(size_t j=0;j<m->sizes[l];j++){double z=m->biases[l][j];for(size_t k=0;k<m->sizes[l-1];k++)z+=m->weights[l][j*m->sizes[l-1]+k]*activations[l-1][k];activations[l][j]=vm_ai_sigmoid(z);}
        size_t last=m->layer_count-1;double out=activations[last][0];deltas[last][0]=(out-sample->expected)*out*(1.0-out);
        for(size_t l=last;l>1;l--)for(size_t j=0;j<m->sizes[l-1];j++){double propagated=0;for(size_t k=0;k<m->sizes[l];k++)propagated+=m->weights[l][k*m->sizes[l-1]+j]*deltas[l][k];double a=activations[l-1][j];deltas[l-1][j]=propagated*a*(1.0-a);}
        for(size_t l=1;l<m->layer_count;l++){for(size_t j=0;j<m->sizes[l];j++){m->biases[l][j]-=rate*deltas[l][j];for(size_t k=0;k<m->sizes[l-1];k++)m->weights[l][j*m->sizes[l-1]+k]-=rate*deltas[l][j]*activations[l-1][k];}}
    }
    for(size_t l=0;l<m->layer_count;l++){free(activations[l]);free(deltas[l]);}free(activations);free(deltas);return true;
}
static bool vm_ai_parse_vector(const char *text,double **values,size_t *count){
    *values=NULL;*count=0;if(!text||!*text)return false;char *copy=slice(text,strlen(text));if(!copy)return false;size_t cap=0;char *at=copy;
    while(at&&*at){char *end=strchr(at,';');if(end)*end=0;char *tail=NULL;errno=0;double v=strtod(at,&tail);if(tail==at||*tail||errno==ERANGE||!isfinite(v)||!grow((void**)values,&cap,*count,sizeof(double))){free(*values);*values=NULL;*count=0;free(copy);return false;}(*values)[(*count)++]=v;if(!end)break;at=end+1;if(!*at){free(*values);*values=NULL;*count=0;free(copy);return false;}}
    free(copy);return *count>0;
}
static char *vm_ai_next(char **cursor){char *p=*cursor;while(*p==' '||*p=='\t')p++;if(!*p){*cursor=p;return NULL;}char *start=p;while(*p&&*p!=' '&&*p!='\t'&&*p!='\r'&&*p!='\n')p++;if(*p)*p++=0;*cursor=p;return start;}
static char *vm_command_next(char **cursor);
static bool vm_ai_write_u32(FILE *f,uint32_t value);
static bool vm_ai_read_u32(FILE *f,uint32_t *value);
static bool vm_ai_write_f64(FILE *f,double value);
static bool vm_ai_read_f64(FILE *f,double *value);
static bool vm_ai_set_number(const trg_vm_host_api *host,const char *name,double number){trg_vm_host_value v={0};v.kind=TRG_VM_HOST_NUMBER;v.number=number;return host->set&&host->set(host->context,name,strlen(name),&v);}
static bool vm_ai_set_bool(const trg_vm_host_api *host,const char *name,bool value){trg_vm_host_value v={0};v.kind=TRG_VM_HOST_BOOL;v.boolean=value;return host->set&&host->set(host->context,name,strlen(name),&v);}
static char *vm_command_next(char **cursor){
    char *p=*cursor;while(*p==' '||*p=='\t')p++;if(!*p){*cursor=p;return NULL;}
    if(*p=='"'||*p=='\''){char quote=*p++,*out=p,*start=out;while(*p&&*p!=quote){char ch=*p++;if(ch=='\\'&&*p){char escaped=*p++;ch=escaped=='n'?'\n':escaped=='t'?'\t':escaped=='r'?'\r':escaped;}*out++=ch;}if(*p!=quote)return NULL;p++;*out=0;*cursor=p;return start;}
    char *start=p;while(*p&&*p!=' '&&*p!='\t'&&*p!='\r'&&*p!='\n')p++;if(*p)*p++=0;*cursor=p;return start;
}
static bool vm_compress_command(const char *source,const trg_vm_host_api *host){
    char *line=slice(source,strlen(source));if(!line)return false;char *cursor=line;char *root=vm_command_next(&cursor),*operation=vm_command_next(&cursor);while(*cursor==' '||*cursor=='\t')cursor++;bool input_quoted=*cursor=='"'||*cursor=='\'';char *input_name=vm_command_next(&cursor),*destination=vm_command_next(&cursor);bool ok=false;
    if(!root||strcmp(root,"compress")||!operation||!input_name||!destination){free(line);return false;}
    char *input=NULL;size_t input_length=0;trg_vm_host_value existing={0};
    if(!input_quoted&&input_name[0]&&host&&host->get&&host->get(host->context,input_name,strlen(input_name),&existing)&&existing.kind==TRG_VM_HOST_WORD){input=slice(existing.text?existing.text:"",existing.text_length);input_length=existing.text_length;}
    else{input=slice(input_name,strlen(input_name));input_length=strlen(input_name);}
    if(!input){free(line);return false;}
    char *output=NULL;size_t output_length=0,output_capacity=0;
    if(strcmp(operation,"encode")==0){
        size_t i=0;while(i<input_length){size_t run=1;while(i+run<input_length&&(unsigned char)input[i+run]==(unsigned char)input[i]&&run<255)run++;char chunk[32];int n=snprintf(chunk,sizeof(chunk),"%s%zu:%02X",output_length?",":"",run,(unsigned char)input[i]);if(n<0||(size_t)n>=sizeof(chunk)||!append_text(&output,&output_length,&output_capacity,chunk,(size_t)n)){free(input);free(output);free(line);return false;}i+=run;}
        if(!output){output=slice("",0);if(!output){free(input);free(line);return false;}}
    }else if(strcmp(operation,"decode")==0){
        size_t at=0;while(at<input_length){size_t count=0,digits=0;while(at<input_length&&input[at]>='0'&&input[at]<='9'){if(count>1000000u){free(input);free(output);free(line);return false;}count=count*10u+(size_t)(input[at++]-'0');digits++;}if(!digits||!count||at>=input_length||input[at++]!=':'||at+2>input_length){free(input);free(output);free(line);return false;}unsigned byte=0;for(size_t k=0;k<2;k++){char ch=input[at++];unsigned nibble=ch>='0'&&ch<='9'?(unsigned)(ch-'0'):ch>='A'&&ch<='F'?(unsigned)(ch-'A'+10):ch>='a'&&ch<='f'?(unsigned)(ch-'a'+10):16;if(nibble>15){free(input);free(output);free(line);return false;}byte=(byte<<4)|nibble;}if(count>16u*1024u*1024u-output_length){free(input);free(output);free(line);return false;}for(size_t k=0;k<count;k++){char value=(char)byte;if(!append_text(&output,&output_length,&output_capacity,&value,1)){free(input);free(output);free(line);return false;}}if(at<input_length){if(input[at++]!=','){free(input);free(output);free(line);return false;}if(at==input_length){free(input);free(output);free(line);return false;}}}
        if(!output){output=slice("",0);if(!output){free(input);free(line);return false;}}
    }else{free(input);free(line);return false;}
    trg_vm_host_value value={0};value.kind=TRG_VM_HOST_WORD;value.text=output;value.text_length=output_length;ok=host&&host->set&&host->set(host->context,destination,strlen(destination),&value);free(output);free(input);free(line);return ok;
}

static bool vm_binary_input(const char *token,const trg_vm_host_api *host,bool quoted,char **text,size_t *length){
    *text=NULL;*length=0;if(!quoted&&host&&host->get){trg_vm_host_value value={0};if(host->get(host->context,token,strlen(token),&value)){if(value.kind==TRG_VM_HOST_WORD){*text=slice(value.text?value.text:"",value.text_length);*length=value.text_length;return *text!=NULL;}if(value.kind==TRG_VM_HOST_NUMBER){char buffer[96];int n=snprintf(buffer,sizeof(buffer),"%.17g",value.number);if(n<0||(size_t)n>=sizeof(buffer))return false;*text=slice(buffer,(size_t)n);*length=(size_t)n;return *text!=NULL;}return false;}}
    *length=strlen(token);*text=slice(token,*length);return *text!=NULL;
}
static bool vm_binary_parse_u32(const char *text,uint32_t *value){if(!text||!*text)return false;char *end=NULL;errno=0;unsigned long long n=strtoull(text,&end,10);if(errno==ERANGE||!end||*end||n>UINT32_MAX)return false;*value=(uint32_t)n;return true;}
static bool vm_binary_command(const char *source,const trg_vm_host_api *host){
    char *line=slice(source,strlen(source));if(!line)return false;char *cursor=line;char *root=vm_command_next(&cursor),*operation=vm_command_next(&cursor);
    while(*cursor==' '||*cursor=='\t')cursor++;bool quoted=*cursor=='"'||*cursor=='\'';char *arg1=vm_command_next(&cursor);
    char *arg2=vm_command_next(&cursor);
    char *arg3=vm_command_next(&cursor);
    bool ok=false;if(!root||!operation||!arg1){free(line);return false;}
    if(strcmp(root,"binary")==0){
        char *input=NULL;size_t n=0;if(!vm_binary_input(arg1,host,quoted,&input,&n)){free(line);return false;}
        if(!arg2){free(input);free(line);return false;}
        if(strcmp(operation,"to_bin")==0){char *end=NULL;errno=0;double number=strtod(input,&end);if(!end||*end||errno==ERANGE||!isfinite(number)||number<0||number>9007199254740991.0||floor(number)!=number){free(input);free(line);return false;}uint64_t value=(uint64_t)number;char buffer[65];size_t used=0;do{buffer[used++]=(char)('0'+(value&1u));value>>=1;}while(value&&used<64);for(size_t i=0;i<used/2;i++){char temp=buffer[i];buffer[i]=buffer[used-1-i];buffer[used-1-i]=temp;}trg_vm_host_value out={0};out.kind=TRG_VM_HOST_WORD;out.text=buffer;out.text_length=used;ok=host&&host->set&&host->set(host->context,arg2,strlen(arg2),&out);}
        else if(strcmp(operation,"from_bin")==0){uint64_t value=0;if(n>53){free(input);free(line);return false;}for(size_t i=0;i<n;i++){if(input[i]!='0'&&input[i]!='1'){free(input);free(line);return false;}value=(value<<1)|(uint64_t)(input[i]-'0');}ok=vm_ai_set_number(host,arg2,(double)value);}
        else if(strcmp(operation,"to_hex")==0){if(n>8u*1024u*1024u){free(input);free(line);return false;}if(n>SIZE_MAX/2){free(input);free(line);return false;}char *hex=(char*)malloc(n*2+1);if(!hex){free(input);free(line);return false;}static const char digits[]="0123456789ABCDEF";for(size_t i=0;i<n;i++){unsigned char b=(unsigned char)input[i];hex[i*2]=digits[b>>4];hex[i*2+1]=digits[b&15];}hex[n*2]=0;trg_vm_host_value out={0};out.kind=TRG_VM_HOST_WORD;out.text=hex;out.text_length=n*2;ok=host&&host->set&&host->set(host->context,arg2,strlen(arg2),&out);free(hex);}
        else if(strcmp(operation,"from_hex")==0){if(n%2||n/2>16u*1024u*1024u){free(input);free(line);return false;}char *decoded=(char*)malloc(n/2+1);if(!decoded){free(input);free(line);return false;}for(size_t i=0;i<n;i+=2){unsigned value=0;for(size_t j=0;j<2;j++){char ch=input[i+j];unsigned nibble=ch>='0'&&ch<='9'?(unsigned)(ch-'0'):ch>='A'&&ch<='F'?(unsigned)(ch-'A'+10):ch>='a'&&ch<='f'?(unsigned)(ch-'a'+10):16;if(nibble>15){free(decoded);free(input);free(line);return false;}value=(value<<4)|nibble;}decoded[i/2]=(char)value;}decoded[n/2]=0;trg_vm_host_value out={0};out.kind=TRG_VM_HOST_WORD;out.text=decoded;out.text_length=n/2;ok=host&&host->set&&host->set(host->context,arg2,strlen(arg2),&out);free(decoded);}
        else if(strcmp(operation,"base64_encode")==0){static const char alphabet[]="ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";if(n>8u*1024u*1024u){free(input);free(line);return false;}size_t out_n=((n+2)/3)*4;char *encoded=(char*)malloc(out_n+1);if(!encoded){free(input);free(line);return false;}size_t at=0;for(size_t i=0;i<n;i+=3){unsigned a=(unsigned char)input[i],b=i+1<n?(unsigned char)input[i+1]:0,cbyte=i+2<n?(unsigned char)input[i+2]:0;encoded[at++]=alphabet[a>>2];encoded[at++]=alphabet[((a&3)<<4)|(b>>4)];encoded[at++]=i+1<n?alphabet[((b&15)<<2)|(cbyte>>6)]:'=';encoded[at++]=i+2<n?alphabet[cbyte&63]:'=';}encoded[at]=0;trg_vm_host_value out={0};out.kind=TRG_VM_HOST_WORD;out.text=encoded;out.text_length=at;ok=host&&host->set&&host->set(host->context,arg2,strlen(arg2),&out);free(encoded);}
        else if(strcmp(operation,"base64_decode")==0){if(n%4||n>32u*1024u*1024u){free(input);free(line);return false;}size_t out_n=(n/4)*3;if(n&&input[n-1]=='=')out_n--;if(n>1&&input[n-2]=='=')out_n--;if(out_n>16u*1024u*1024u){free(input);free(line);return false;}char *decoded=(char*)malloc(out_n+1);if(!decoded){free(input);free(line);return false;}static const char alphabet[]="ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";size_t at=0;bool valid=true;for(size_t i=0;i<n;i+=4){unsigned v[4]={0};bool last=i+4==n;if(input[i]=='='||input[i+1]=='='||(input[i+2]=='='&&(!last||input[i+3]!='='))||(input[i+3]=='='&&!last)){valid=false;break;}for(size_t j=0;j<4;j++){char ch=input[i+j];if(ch=='='&&last&&j>=2){v[j]=0;continue;}const char *found=strchr(alphabet,ch);if(!found){valid=false;break;}v[j]=(unsigned)(found-alphabet);}if(!valid)break;unsigned triple=(v[0]<<18)|(v[1]<<12)|(v[2]<<6)|v[3];if(at<out_n)decoded[at++]=(char)(triple>>16);if(at<out_n)decoded[at++]=(char)(triple>>8);if(at<out_n)decoded[at++]=(char)triple;}if(!valid||at!=out_n){free(decoded);free(input);free(line);return false;}decoded[out_n]=0;trg_vm_host_value out={0};out.kind=TRG_VM_HOST_WORD;out.text=decoded;out.text_length=out_n;ok=host&&host->set&&host->set(host->context,arg2,strlen(arg2),&out);free(decoded);}
        free(input);
    }else if(strcmp(root,"bit")==0){
        uint32_t a=0,b=0,result=0;if(!vm_binary_parse_u32(arg1,&a)){free(line);return false;}
        if(strcmp(operation,"not")==0){if(!arg2){free(line);return false;}result=~a;ok=vm_ai_set_number(host,arg2,(double)result);}
        else{if(!arg2||!arg3||!vm_binary_parse_u32(arg2,&b)){free(line);return false;}if(strcmp(operation,"and")==0)result=a&b;else if(strcmp(operation,"or")==0)result=a|b;else if(strcmp(operation,"xor")==0)result=a^b;else if(strcmp(operation,"shift_left")==0){if(b>31){free(line);return false;}result=a<<b;}else if(strcmp(operation,"shift_right")==0){if(b>31){free(line);return false;}result=a>>b;}else{free(line);return false;}ok=vm_ai_set_number(host,arg3,(double)result);}
    }else if(strcmp(root,"checksum")==0){
        char *input=NULL;size_t n=0;if(!vm_binary_input(arg1,host,quoted,&input,&n)||!arg2){free(input);free(line);return false;}uint32_t hash=0;
        if(strcmp(operation,"fnv1a")==0){hash=2166136261u;for(size_t i=0;i<n;i++){hash^=(unsigned char)input[i];hash*=16777619u;}}
        else if(strcmp(operation,"crc32")==0){hash=0xFFFFFFFFu;for(size_t i=0;i<n;i++){hash^=(unsigned char)input[i];for(unsigned bit=0;bit<8;bit++)hash=(hash>>1)^((hash&1u)?0xEDB88320u:0u);}hash^=0xFFFFFFFFu;}
        else{free(input);free(line);return false;}ok=vm_ai_set_number(host,arg2,(double)hash);free(input);
    }
    free(line);return ok;
}
static bool vm_ai_write_u32(FILE *f,uint32_t value){unsigned char b[4]={(unsigned char)value,(unsigned char)(value>>8),(unsigned char)(value>>16),(unsigned char)(value>>24)};return fwrite(b,1,4,f)==4;}
static bool vm_ai_read_u32(FILE *f,uint32_t *value){unsigned char b[4];if(fread(b,1,4,f)!=4)return false;*value=(uint32_t)b[0]|((uint32_t)b[1]<<8)|((uint32_t)b[2]<<16)|((uint32_t)b[3]<<24);return true;}
static bool vm_ai_write_f64(FILE *f,double value){uint64_t bits=0;unsigned char b[8];memcpy(&bits,&value,8);for(size_t i=0;i<8;i++)b[i]=(unsigned char)(bits>>(i*8));return fwrite(b,1,8,f)==8;}
static bool vm_ai_read_f64(FILE *f,double *value){unsigned char b[8];uint64_t bits=0;if(fread(b,1,8,f)!=8)return false;for(size_t i=0;i<8;i++)bits|=(uint64_t)b[i]<<(i*8);memcpy(value,&bits,8);return isfinite(*value);}
static char *vm_regex_next(char **cursor){
 while(**cursor==' '||**cursor=='\\t')(*cursor)++;if(!**cursor)return NULL;char *start=*cursor,*out=NULL;
 if(*start=='"'){start++;(*cursor)++;size_t cap=strlen(*cursor)+1;out=(char*)malloc(cap);if(!out)return NULL;size_t n=0;while(**cursor&&**cursor!='"'){char ch=*(*cursor)++;if(ch=='\\'&&**cursor){char e=*(*cursor)++;if(e=='n')ch='\\n';else if(e=='t')ch='\\t';else ch=e;}out[n++]=ch;}if(**cursor=='"')(*cursor)++;out[n]=0;return out;}
 while(**cursor&&**cursor!=' '&&**cursor!='\\t')(*cursor)++;return slice(start,(size_t)(*cursor-start));
}
static bool vm_regex_class_match(const char **pattern,unsigned char ch,size_t *consumed){
 const char *p=*pattern;if(*p=='\\\\'){p++;if(*p=='d'){*consumed=2;*pattern=p+1;return isdigit(ch)!=0;}if(*p=='w'){*consumed=2;*pattern=p+1;return isalnum(ch)||ch=='_';}if(*p=='s'){*consumed=2;*pattern=p+1;return isspace(ch)!=0;}if(!*p)return false;bool ok=ch==(unsigned char)*p;*consumed=2;*pattern=p+1;return ok;}
 if(*p=='['){p++;bool negate=false,matched=false;if(*p=='^'){negate=true;p++;}while(*p&&*p!=']'){unsigned char first=(unsigned char)*p++;if(*p=='-'&&p[1]&&p[1]!=']'){p++;unsigned char last=(unsigned char)*p++;if(ch>=first&&ch<=last)matched=true;}else if(ch==first)matched=true;}if(*p!=']')return false;*consumed=(size_t)(p-*pattern)+1;*pattern=p+1;return negate?!matched:matched;}
 *consumed=1;if(*p=='.'){*pattern=p+1;return true;}*pattern=p+1;return ch==(unsigned char)*p;
}
static bool vm_regex_here(const char *text,const char *pattern,size_t *match_length,size_t *budget){
 if(*budget==0)return false;--*budget;if(*pattern=='char *name;uint32_t *pixels;size_t width,height;bool visible;} vm_pixel_buffer;
typedef struct vm_pixel_registry {vm_pixel_buffer *items;size_t count,capacity;} vm_pixel_registry;
static void vm_pixel_registry_destroy(vm_pixel_registry *registry){if(!registry)return;for(size_t i=0;i<registry->count;i++){free(registry->items[i].name);free(registry->items[i].pixels);}free(registry->items);memset(registry,0,sizeof(*registry));}
static vm_pixel_buffer *vm_pixel_find(vm_pixel_registry *registry,const char *name){for(size_t i=0;i<registry->count;i++)if(strcmp(registry->items[i].name,name)==0)return &registry->items[i];return NULL;}
static bool vm_pixel_number(const char *text,long long *value){if(!text||!*text)return false;char *end=NULL;errno=0;long long n=strtoll(text,&end,0);if(errno==ERANGE||!end||*end)return false;*value=n;return true;}
static bool vm_pixel_color(const char *text,uint32_t *value){if(!text)return false;char *end=NULL;errno=0;unsigned long n;if(*text=='#'){text++;if(strlen(text)!=8)return false;n=strtoul(text,&end,16);}else n=strtoul(text,&end,0);if(errno||!end||*end||n>UINT32_MAX)return false;*value=(uint32_t)n;return true;}
static bool vm_pixel_set_output(const trg_vm_host_api *host,const char *name,double number){trg_vm_host_value value={0};value.kind=TRG_VM_HOST_NUMBER;value.number=number;return host&&host->set&&host->set(host->context,name,strlen(name),&value);}
static bool vm_pixel_command(vm_pixel_registry *registry,const char *source,const trg_vm_host_api *host,trg_vm_pixel_present_fn present,void *context){
 char *line=slice(source,strlen(source));if(!line)return false;char *cursor=line;char *root=vm_ai_next(&cursor),*op=vm_ai_next(&cursor),*name=vm_ai_next(&cursor);bool ok=false;
 if(!root||strcmp(root,"pixel_buffer")||!op||!name){free(line);return false;}
 vm_pixel_buffer *buffer=vm_pixel_find(registry,name);
 if(strcmp(op,"create")==0){
  char *wtext=vm_ai_next(&cursor),*htext=vm_ai_next(&cursor),*initial=vm_ai_next(&cursor);long long w=0,h=0;uint32_t background=0;bool color_ok=!initial||vm_pixel_color(initial,&background);
  if(wtext&&htext&&color_ok&&vm_pixel_number(wtext,&w)&&vm_pixel_number(htext,&h)&&w>0&&h>0&&w<=4096&&h<=4096&&(uint64_t)w*(uint64_t)h<=16777216u&&!buffer&&registry->count<64&&grow((void**)&registry->items,&registry->capacity,registry->count,sizeof(*registry->items))){
   size_t pixel_count=(size_t)w*(size_t)h;uint32_t *pixels=(uint32_t*)malloc(pixel_count*sizeof(uint32_t));char *copy=slice(name,strlen(name));
   if(pixels&&copy){for(size_t i=0;i<pixel_count;i++)pixels[i]=background;buffer=&registry->items[registry->count++];*buffer=(vm_pixel_buffer){copy,pixels,(size_t)w,(size_t)h,true};ok=true;}else{free(pixels);free(copy);}
  }
 }else if(buffer&&strcmp(op,"address")==0){
  char *xtext=vm_ai_next(&cursor),*ytext=vm_ai_next(&cursor),*dest=vm_ai_next(&cursor);long long x=0,y=0;
  if(xtext&&ytext&&dest&&vm_pixel_number(xtext,&x)&&vm_pixel_number(ytext,&y)&&x>=0&&y>=0&&(uint64_t)x<buffer->width&&(uint64_t)y<buffer->height)ok=vm_pixel_set_output(host,dest,(double)((size_t)y*buffer->width+(size_t)x));
 }else if(buffer&&strcmp(op,"row")==0){
  char *ytext=vm_ai_next(&cursor),*dest=vm_ai_next(&cursor);long long y=0;
  if(ytext&&dest&&vm_pixel_number(ytext,&y)&&y>=0&&(uint64_t)y<buffer->height)ok=vm_pixel_set_output(host,dest,(double)((size_t)y*buffer->width));
 }else if(buffer&&(strcmp(op,"read")==0||strcmp(op,"write")==0)){
  char *atext=vm_ai_next(&cursor),*value=vm_ai_next(&cursor);long long address=0;
  if(atext&&value&&vm_pixel_number(atext,&address)&&address>=0&&(uint64_t)address<buffer->width*buffer->height){
   if(strcmp(op,"read")==0){ok=vm_pixel_set_output(host,value,(double)buffer->pixels[address]);}
   else{uint32_t color=0;if(vm_pixel_color(value,&color)){buffer->pixels[address]=color;ok=true;}}
  }
 }else if(buffer&&(strcmp(op,"get")==0||strcmp(op,"set")==0)){
  char *xtext=vm_ai_next(&cursor),*ytext=vm_ai_next(&cursor),*value=vm_ai_next(&cursor);long long x=0,y=0;
  if(xtext&&ytext&&value&&vm_pixel_number(xtext,&x)&&vm_pixel_number(ytext,&y)&&x>=0&&y>=0&&(uint64_t)x<buffer->width&&(uint64_t)y<buffer->height){
   size_t address=(size_t)y*buffer->width+(size_t)x;
   if(strcmp(op,"get")==0)ok=vm_pixel_set_output(host,value,(double)buffer->pixels[address]);
   else{uint32_t color=0;if(vm_pixel_color(value,&color)){buffer->pixels[address]=color;ok=true;}}
  }
 }else if(buffer&&strcmp(op,"fill")==0){
  char *xtext=vm_ai_next(&cursor),*ytext=vm_ai_next(&cursor),*wtext=vm_ai_next(&cursor),*htext=vm_ai_next(&cursor),*color_text=vm_ai_next(&cursor);long long x=0,y=0,w=0,h=0;uint32_t color=0;
  if(xtext&&ytext&&wtext&&htext&&color_text&&vm_pixel_number(xtext,&x)&&vm_pixel_number(ytext,&y)&&vm_pixel_number(wtext,&w)&&vm_pixel_number(htext,&h)&&vm_pixel_color(color_text,&color)&&x>=0&&y>=0&&w>0&&h>0&&(uint64_t)x+(uint64_t)w<=buffer->width&&(uint64_t)y+(uint64_t)h<=buffer->height){
   for(long long row=0;row<h;row++)for(long long col=0;col<w;col++)buffer->pixels[((size_t)y+(size_t)row)*buffer->width+(size_t)x+(size_t)col]=color;ok=true;
  }
 }else if(buffer&&strcmp(op,"line")==0){
  char *x0t=vm_ai_next(&cursor),*y0t=vm_ai_next(&cursor),*x1t=vm_ai_next(&cursor),*y1t=vm_ai_next(&cursor),*ct=vm_ai_next(&cursor);long long x0=0,y0=0,x1=0,y1=0;uint32_t color=0;
  if(x0t&&y0t&&x1t&&y1t&&ct&&vm_pixel_number(x0t,&x0)&&vm_pixel_number(y0t,&y0)&&vm_pixel_number(x1t,&x1)&&vm_pixel_number(y1t,&y1)&&vm_pixel_color(ct,&color)&&x0>=0&&y0>=0&&x1>=0&&y1>=0&&(uint64_t)x0<buffer->width&&(uint64_t)x1<buffer->width&&(uint64_t)y0<buffer->height&&(uint64_t)y1<buffer->height){
   long long dx=llabs(x1-x0),sx=x0<x1?1:-1,dy=-llabs(y1-y0),sy=y0<y1?1:-1,err=dx+dy;
   for(;;){buffer->pixels[(size_t)y0*buffer->width+(size_t)x0]=color;if(x0==x1&&y0==y1)break;long long twice=2*err;if(twice>=dy){err+=dy;x0+=sx;}if(twice<=dx){err+=dx;y0+=sy;}}ok=true;
  }
 }else if(buffer&&strcmp(op,"clear")==0){
  char *ct=vm_ai_next(&cursor);uint32_t color=0;if(ct&&vm_pixel_color(ct,&color)){for(size_t i=0;i<buffer->width*buffer->height;i++)buffer->pixels[i]=color;ok=true;}
 }else if(buffer&&(strcmp(op,"hide")==0||strcmp(op,"show")==0)){buffer->visible=strcmp(op,"show")==0;if(present)present(context,buffer->name,buffer->width,buffer->height,buffer->pixels,buffer->visible);ok=true;}
 else if(buffer&&strcmp(op,"present")==0){if(present)present(context,buffer->name,buffer->width,buffer->height,buffer->pixels,buffer->visible);ok=true;}
 free(line);return ok;
}
static bool vm_ai_command(vm_ai_registry *registry,const char *source,const trg_vm_host_api *host){
    if(!registry||!registry->loaded)return false;
    char *line=slice(source,strlen(source));if(!line)return false;char *cursor=line;char *root=vm_ai_next(&cursor),*op=vm_ai_next(&cursor);bool ok=false;
    if(!root||strcmp(root,"ai")!=0||!op){free(line);return false;}
    if(strcmp(op,"network")==0||strcmp(op,"create")==0){
        char *name=vm_ai_next(&cursor),*shape=vm_ai_next(&cursor);double *sizes_d=NULL;size_t count=0;size_t sizes[6]={0};
        if(name&&shape&&vm_ai_parse_vector(shape,&sizes_d,&count)){
            if(strcmp(op,"create")==0){if(count==1&&sizes_d[0]>=1&&sizes_d[0]<=64){sizes[0]=(size_t)sizes_d[0];sizes[1]=1;count=2;}else count=0;}
            else if(count>=2&&count<=6){for(size_t i=0;i<count;i++)if(sizes_d[i]<1||sizes_d[i]>64||floor(sizes_d[i])!=sizes_d[i])count=0;else sizes[i]=(size_t)sizes_d[i];}
            if(count)ok=vm_ai_create(registry,name,sizes,count);
        }free(sizes_d);
    }else if(strcmp(op,"teach")==0){
        char *name=vm_ai_next(&cursor),*vector=vm_ai_next(&cursor),*target=vm_ai_next(&cursor);vm_ai_model *m=name?vm_ai_find(registry,name):NULL;double *inputs=NULL;size_t count=0;
        if(m&&m->example_count<10000&&vector&&target&&vm_ai_parse_vector(vector,&inputs,&count)&&count==m->sizes[0]){char *end=NULL;errno=0;double expected=strtod(target,&end);if(end&&!*end&&errno!=ERANGE&&isfinite(expected)&&(expected==0.0||expected==1.0)&&grow((void**)&m->examples,&m->example_capacity,m->example_count,sizeof(*m->examples))){m->examples[m->example_count++]=(vm_ai_example){inputs,expected};inputs=NULL;ok=true;}}
        free(inputs);
    }else if(strcmp(op,"train")==0){
        char *name=vm_ai_next(&cursor),*epochs_text=vm_ai_next(&cursor),*rate_text=vm_ai_next(&cursor);vm_ai_model *m=name?vm_ai_find(registry,name):NULL;
        if(m&&epochs_text){char *end=NULL;errno=0;double epochs=strtod(epochs_text,&end);double rate=0.4;if(end&&!*end&&errno!=ERANGE&&epochs>=1&&epochs<=1000000&&floor(epochs)==epochs){if(rate_text){errno=0;rate=strtod(rate_text,&end);if(!end||*end||errno==ERANGE)rate=-1;}ok=vm_ai_train(m,(size_t)epochs,rate);}}
    }else if(strcmp(op,"predict")==0||strcmp(op,"classify")==0){
        char *name=vm_ai_next(&cursor),*vector=vm_ai_next(&cursor),*destination=vm_ai_next(&cursor);vm_ai_model *m=name?vm_ai_find(registry,name):NULL;double *inputs=NULL;size_t count=0;double prediction=0;
        if(m&&vector&&destination&&vm_ai_parse_vector(vector,&inputs,&count)&&count==m->sizes[0]&&vm_ai_predict(m,inputs,&prediction,NULL)){if(strcmp(op,"predict")==0)ok=vm_ai_set_number(host,destination,prediction);else ok=vm_ai_set_bool(host,destination,prediction>=0.5);}free(inputs);
    }else if(strcmp(op,"evaluate")==0){
        char *name=vm_ai_next(&cursor),*accuracy_name=vm_ai_next(&cursor),*mse_name=vm_ai_next(&cursor);vm_ai_model *m=name?vm_ai_find(registry,name):NULL;
        if(m&&m->example_count&&accuracy_name&&mse_name){double correct=0,mse=0;for(size_t i=0;i<m->example_count;i++){double prediction=0;if(!vm_ai_predict(m,m->examples[i].inputs,&prediction,NULL)){mse=-1;break;}double delta=prediction-m->examples[i].expected;mse+=delta*delta;if((prediction>=0.5)==(m->examples[i].expected>=0.5))correct++;}if(mse>=0)ok=vm_ai_set_number(host,accuracy_name,correct/(double)m->example_count)&&vm_ai_set_number(host,mse_name,mse/(double)m->example_count);}
    }else if(strcmp(op,"save")==0){
        char *name=vm_ai_next(&cursor),*path=vm_command_next(&cursor);vm_ai_model *m=name?vm_ai_find(registry,name):NULL;
        if(m&&path){char *safe_path=vm_project_path(path);if(safe_path){FILE *f=fopen(safe_path,"wb");if(f){const char magic[8]={'T','R','G','A','I','0','0','1'};ok=fwrite(magic,1,8,f)==8&&vm_ai_write_u32(f,(uint32_t)m->layer_count);for(size_t l=0;ok&&l<m->layer_count;l++)ok=vm_ai_write_u32(f,(uint32_t)m->sizes[l]);for(size_t l=1;ok&&l<m->layer_count;l++){size_t n=m->sizes[l]*m->sizes[l-1];for(size_t j=0;ok&&j<n;j++)ok=vm_ai_write_f64(f,m->weights[l][j]);for(size_t j=0;ok&&j<m->sizes[l];j++)ok=vm_ai_write_f64(f,m->biases[l][j]);}if(fclose(f)!=0)ok=false;}free(safe_path);}}
    }else if(strcmp(op,"load")==0){
        char *path=vm_command_next(&cursor),*name=vm_ai_next(&cursor);if(path&&name){char *safe_path=vm_project_path(path);if(safe_path){FILE *f=fopen(safe_path,"rb");if(f){char magic[8];uint32_t layers=0;size_t sizes[6]={0};bool read_ok=fread(magic,1,8,f)==8&&memcmp(magic,"TRGAI001",8)==0&&vm_ai_read_u32(f,&layers)&&layers>=2&&layers<=6;for(size_t l=0;read_ok&&l<layers;l++){uint32_t size=0;read_ok=vm_ai_read_u32(f,&size)&&size>=1&&size<=64;sizes[l]=(size_t)size;}read_ok=read_ok&&sizes[layers-1]==1;vm_ai_model *m=NULL;if(read_ok){read_ok=vm_ai_create(registry,name,sizes,layers);if(read_ok)m=vm_ai_find(registry,name);}if(m){for(size_t l=1;l<layers;l++){size_t n=sizes[l]*sizes[l-1];for(size_t j=0;read_ok&&j<n;j++)read_ok=vm_ai_read_f64(f,&m->weights[l][j]);for(size_t j=0;read_ok&&j<sizes[l];j++)read_ok=vm_ai_read_f64(f,&m->biases[l][j]);}if(fgetc(f)!=EOF)read_ok=false;if(!read_ok){vm_ai_model_destroy(m);registry->count--;}}ok=read_ok;(void)fclose(f);}free(safe_path);}}
    }
    free(line);return ok;
}

static bool vm_run_internal(const trg_vm_program *p,const trg_vm_io *io,trg_diagnostic *d,const trg_vm_program *parent_program,vm_value *parent_vars,unsigned depth,vm_runtime_state *shared_state){if(!p||!d)return false;trg_diagnostic_clear(d);if(depth>16){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",1,1,"dynamic code recursion limit exceeded");return false;}vm_runtime_state local_state={0};vm_runtime_state *state=shared_state?shared_state:&local_state;vm_value vars[VM_MAX_VARS]={0},stack[VM_MAX_STACK];size_t sp=0,active_line=1,steps=0,runtime_error_count=0;vm_frame frames[128];size_t frame_count=0;vm_try_frame try_frames[128];size_t try_count=0;memset(frames,0,sizeof(frames));memset(try_frames,0,sizeof(try_frames));for(size_t i=0;i<p->var_count;i++){if(p->vars[i].declared_type==DECL_NUMBER){vars[i].type=V_NUMBER;vars[i].number=0;}else if(p->vars[i].declared_type==DECL_WORD||p->vars[i].declared_type==DECL_CODE){vars[i].type=V_STRING;vars[i].text=slice("",0);if(!vars[i].text)goto oom;vars[i].length=0;}else if(p->vars[i].declared_type==DECL_BOOL){vars[i].type=V_BOOL;vars[i].boolean=0;}}if(parent_program&&parent_vars){for(size_t i=0;i<p->var_count;i++)if(p->vars[i].owner_function<0){for(size_t j=0;j<parent_program->var_count;j++)if(parent_program->vars[j].owner_function<0&&strcmp(p->vars[i].name,parent_program->vars[j].name)==0){value_free(&vars[i]);if(!value_copy(&vars[i],&parent_vars[j]))goto oom;break;}}}
size_t pc=0;while(pc<p->code_count){execute_next: if(++steps>10000000u){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"instruction execution limit exceeded");goto cleanup;}vm_ins in=p->code[pc++];active_line=in.line;vm_value a,b,r={0},key_value={0},dict_value={0};char *key=NULL;size_t key_length=0;int found=-1;double x,y;switch(in.op){case BC_HALT:goto success;case BC_MAKE_DATAFRAME:{vm_dataframe *table=(vm_dataframe*)calloc(1,sizeof(*table));if(!table)goto oom;table->references=1;r.type=V_DATAFRAME;r.dataframe=table;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_EXEC_CODE:{if(!sp)goto stack_error;a=stack[--sp];if(a.type!=V_STRING){value_free(&a);goto type_error;}char *combined=NULL;size_t combined_length=0,combined_capacity=0;for(size_t i=0;i<p->var_count;i++)if(p->vars[i].owner_function<0){if(!append_text(&combined,&combined_length,&combined_capacity,vm_decl_type_name(p->vars[i].declared_type),strlen(vm_decl_type_name(p->vars[i].declared_type)))||!append_text(&combined,&combined_length,&combined_capacity," ",1)||!append_text(&combined,&combined_length,&combined_capacity,p->vars[i].name,strlen(p->vars[i].name))||!append_text(&combined,&combined_length,&combined_capacity,"\n",1)){free(combined);value_free(&a);goto oom;}}if(!append_text(&combined,&combined_length,&combined_capacity,a.text,a.length)){free(combined);value_free(&a);goto oom;}value_free(&a);trg_vm_program *dynamic_program=NULL;if(!trg_vm_compile(combined,combined_length,"dynamic-code",&dynamic_program,d)){free(combined);goto raise_error;}free(combined);bool dynamic_ok=vm_run_internal(dynamic_program,io,d,p,vars,depth+1,state);trg_vm_program_destroy(dynamic_program);if(!dynamic_ok)goto raise_error;break;}
case BC_FILE_READ:{if(!sp)goto stack_error;a=stack[--sp];size_t path_n=0;char *path=value_text(a,&path_n);value_free(&a);if(!path)goto oom;char *safe_path=vm_project_path(path);free(path);path=safe_path;if(!path){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file path must remain inside the project directory");goto raise_error;}FILE *file=fopen(path,"rb");if(!file){free(path);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"cannot open file for reading");goto raise_error;}if(fseek(file,0,SEEK_END)!=0){fclose(file);free(path);goto type_error;}long size=ftell(file);if(size<0||size>64L*1024L*1024L||fseek(file,0,SEEK_SET)!=0){fclose(file);free(path);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file exceeds the 64 MiB read limit");goto raise_error;}r.type=V_STRING;r.length=(size_t)size;r.text=(char*)malloc(r.length+1);if(!r.text){fclose(file);free(path);goto oom;}if(r.length&&fread(r.text,1,r.length,file)!=r.length){fclose(file);free(path);value_free(&r);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"failed reading file");goto raise_error;}r.text[r.length]=0;fclose(file);free(path);if(in.destination<0||(size_t)in.destination>=p->var_count){value_free(&r);goto stack_error;}if(p->vars[in.destination].declared_type!=DECL_DYNAMIC&&p->vars[in.destination].declared_type!=DECL_WORD){value_free(&r);goto type_error;}value_free(&vars[in.destination]);vars[in.destination]=r;break;}
case BC_FILE_WRITE:case BC_FILE_APPEND:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];size_t path_n=0,data_n=0;char *path=value_text(a,&path_n),*data=value_text(b,&data_n);value_free(&a);value_free(&b);if(!path||!data){free(path);free(data);goto oom;}char *safe_path=vm_project_path(path);free(path);path=safe_path;if(!path){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file path must remain inside the project directory");goto raise_error;}FILE *file=fopen(path,in.op==BC_FILE_WRITE?"wb":"ab");if(!file){free(path);free(data);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"cannot open file for writing");goto raise_error;}bool wrote=!data_n||fwrite(data,1,data_n,file)==data_n;int close_status=fclose(file);bool ok=wrote&&close_status==0;free(path);free(data);if(!ok){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"failed writing file");goto raise_error;}break;}
case BC_FILE_EXISTS:case BC_FILE_SIZE:{if(!sp)goto stack_error;a=stack[--sp];size_t path_n=0;char *path=value_text(a,&path_n);value_free(&a);if(!path)goto oom;char *safe_path=vm_project_path(path);free(path);path=safe_path;if(!path){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file path must remain inside the project directory");goto raise_error;}FILE *file=fopen(path,"rb");if(in.op==BC_FILE_EXISTS){r.type=V_BOOL;r.boolean=file!=NULL;if(file)fclose(file);}else{if(!file){free(path);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"cannot open file to measure size");goto raise_error;}if(fseek(file,0,SEEK_END)!=0){fclose(file);free(path);goto type_error;}long size=ftell(file);fclose(file);if(size<0){free(path);goto type_error;}r.type=V_NUMBER;r.number=(double)size;}free(path);if(in.destination<0||(size_t)in.destination>=p->var_count){value_free(&r);goto stack_error;}if(p->vars[in.destination].declared_type!=DECL_DYNAMIC&&(in.op==BC_FILE_EXISTS?p->vars[in.destination].declared_type!=DECL_BOOL:p->vars[in.destination].declared_type!=DECL_NUMBER)){value_free(&r);goto type_error;}value_free(&vars[in.destination]);vars[in.destination]=r;break;}
case BC_FILE_LIST:{if(!sp)goto stack_error;a=stack[--sp];size_t path_n=0;char *path=value_text(a,&path_n);value_free(&a);if(!path)goto oom;char *safe_path=vm_project_path(path);free(path);path=safe_path;if(!path){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file path must remain inside the project directory");goto raise_error;}vm_list *list=(vm_list*)calloc(1,sizeof(*list));if(!list){free(path);goto oom;}list->references=1;bool ok=true;
#ifdef _WIN32
size_t pattern_length=strlen(path);char *pattern=(char*)malloc(pattern_length+3);if(!pattern){free(path);r.type=V_LIST;r.list=list;value_free(&r);goto oom;}snprintf(pattern,pattern_length+3,"%s\\*",path);struct _finddata_t entry;intptr_t handle=_findfirst(pattern,&entry);free(pattern);if(handle==-1)ok=false;else{do{if(strcmp(entry.name,".")&&strcmp(entry.name,"..")){if(list->count>=100000||!grow((void**)&list->items,&list->capacity,list->count,sizeof(vm_value))){ok=false;break;}vm_value value={0};value.type=V_STRING;value.length=strlen(entry.name);value.text=slice(entry.name,value.length);if(!value.text){ok=false;break;}list->items[list->count++]=value;}}while(_findnext(handle,&entry)==0);_findclose(handle);}
#else
DIR *directory=opendir(path);if(!directory)ok=false;else{struct dirent *entry;while((entry=readdir(directory))!=NULL){if(strcmp(entry->d_name,".")&&strcmp(entry->d_name,"..")){if(list->count>=100000||!grow((void**)&list->items,&list->capacity,list->count,sizeof(vm_value))){ok=false;break;}vm_value value={0};value.type=V_STRING;value.length=strlen(entry->d_name);value.text=slice(entry->d_name,value.length);if(!value.text){ok=false;break;}list->items[list->count++]=value;}}closedir(directory);}
#endif
free(path);if(!ok){r.type=V_LIST;r.list=list;value_free(&r);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"unable to list directory");goto raise_error;}r.type=V_LIST;r.list=list;if(in.destination<0||(size_t)in.destination>=p->var_count){value_free(&r);goto stack_error;}if(p->vars[in.destination].declared_type!=DECL_DYNAMIC&&p->vars[in.destination].declared_type!=DECL_LIST){value_free(&r);goto type_error;}value_free(&vars[in.destination]);vars[in.destination]=r;break;}
case BC_FILE_IS_DIRECTORY:{if(!sp)goto stack_error;a=stack[--sp];size_t path_n=0;char *path=value_text(a,&path_n);value_free(&a);if(!path)goto oom;char *safe_path=vm_project_path(path);free(path);path=safe_path;if(!path){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file path must remain inside the project directory");goto raise_error;}struct stat info;r.type=V_BOOL;
#ifdef _WIN32
r.boolean=stat(path,&info)==0&&((info.st_mode&_S_IFMT)==_S_IFDIR);
#else
r.boolean=stat(path,&info)==0&&((info.st_mode&S_IFMT)==S_IFDIR);
#endif
free(path);if(in.destination<0||(size_t)in.destination>=p->var_count){value_free(&r);goto stack_error;}if(p->vars[in.destination].declared_type!=DECL_DYNAMIC&&p->vars[in.destination].declared_type!=DECL_BOOL){value_free(&r);goto type_error;}value_free(&vars[in.destination]);vars[in.destination]=r;break;}
case BC_FILE_MKDIR:case BC_FILE_RMDIR:{if(!sp)goto stack_error;a=stack[--sp];size_t path_n=0;char *path=value_text(a,&path_n);value_free(&a);if(!path)goto oom;char *safe_path=vm_project_path(path);free(path);path=safe_path;if(!path){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file path must remain inside the project directory");goto raise_error;}
#ifdef _WIN32
int result=in.op==BC_FILE_MKDIR?_mkdir(path):_rmdir(path);
#else
int result=in.op==BC_FILE_MKDIR?mkdir(path,0777):rmdir(path);
#endif
free(path);if(result!=0){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,in.op==BC_FILE_MKDIR?"unable to create directory":"unable to remove directory");goto raise_error;}break;}
case BC_FILE_DELETE:{if(!sp)goto stack_error;a=stack[--sp];size_t path_n=0;char *path=value_text(a,&path_n);value_free(&a);if(!path)goto oom;char *safe_path=vm_project_path(path);free(path);path=safe_path;if(!path){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file path must remain inside the project directory");goto raise_error;}bool ok=remove(path)==0;free(path);if(!ok){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"unable to delete file");goto raise_error;}break;}
case BC_FILE_COPY:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];size_t n=0;char *source=value_text(a,&n),*destination=value_text(b,&n);value_free(&a);value_free(&b);if(!source||!destination){free(source);free(destination);goto oom;}char *safe_source=vm_project_path(source),*safe_destination=vm_project_path(destination);free(source);free(destination);source=safe_source;destination=safe_destination;if(!source||!destination){free(source);free(destination);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file paths must remain inside the project directory");goto raise_error;}if(strcmp(source,destination)==0){free(source);free(destination);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"source and destination paths must differ");goto raise_error;}FILE *input=fopen(source,"rb"),*output=input?fopen(destination,"wb"):NULL;if(!input||!output){if(input)fclose(input);if(output)fclose(output);free(source);free(destination);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"unable to open source or destination for file copy");goto raise_error;}char buffer[65536];bool ok=true;size_t count;while((count=fread(buffer,1,sizeof(buffer),input))>0)if(fwrite(buffer,1,count,output)!=count){ok=false;break;}if(ferror(input))ok=false;if(fclose(input)!=0)ok=false;if(fclose(output)!=0)ok=false;free(source);free(destination);if(!ok){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file copy failed");goto raise_error;}break;}
case BC_FILE_MOVE:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];size_t n=0;char *source=value_text(a,&n),*destination=value_text(b,&n);value_free(&a);value_free(&b);if(!source||!destination){free(source);free(destination);goto oom;}char *safe_source=vm_project_path(source),*safe_destination=vm_project_path(destination);free(source);free(destination);source=safe_source;destination=safe_destination;if(!source||!destination){free(source);free(destination);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file paths must remain inside the project directory");goto raise_error;}bool ok=rename(source,destination)==0;free(source);free(destination);if(!ok){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file move failed");goto raise_error;}break;}
case BC_DATA_LOAD:{if(!sp)goto stack_error;a=stack[--sp];size_t path_length=0;char *path=value_text(a,&path_length);value_free(&a);if(!path)goto oom;char *safe_path=vm_project_path(path);free(path);path=safe_path;if(!path){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file path must remain inside the project directory");goto raise_error;}char message[512];vm_dataframe *table=NULL;if(!dataframe_load_csv(path,&table,message,sizeof(message))){free(path);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,message);goto raise_error;}free(path);r.type=V_DATAFRAME;r.dataframe=table;int dest=in.destination;if(dest<0||(size_t)dest>=p->var_count){value_free(&r);goto stack_error;}if(p->vars[dest].declared_type!=DECL_DYNAMIC&&p->vars[dest].declared_type!=DECL_DATAFRAME){value_free(&r);goto type_error;}value_free(&vars[dest]);vars[dest]=r;break;}
case BC_DATA_ROWS:case BC_DATA_COLUMNS:{if(!sp)goto stack_error;a=stack[--sp];if(a.type!=V_DATAFRAME||!a.dataframe){value_free(&a);goto type_error;}r.type=V_NUMBER;r.number=(double)(in.op==BC_DATA_ROWS?a.dataframe->row_count:a.dataframe->column_count);value_free(&a);if(!push(stack,&sp,r))goto stack_error;break;}
case BC_DATA_MEAN:case BC_DATA_MEDIAN:case BC_DATA_STD:case BC_DATA_SUM:case BC_DATA_MIN:case BC_DATA_MAX:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_DATAFRAME||!a.dataframe||b.type!=V_STRING){value_free(&a);value_free(&b);goto type_error;}int column=dataframe_column(a.dataframe,b.text);if(column<0){value_free(&a);value_free(&b);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"CSV column not found");goto raise_error;}double *values=(double*)malloc((a.dataframe->row_count?a.dataframe->row_count:1)*sizeof(double));if(!values){value_free(&a);value_free(&b);goto oom;}size_t count=0;for(size_t i=0;i<a.dataframe->row_count;i++){double value;if(parse_data_number(a.dataframe->rows[i][column],&value))values[count++]=value;}value_free(&a);value_free(&b);if(!count){free(values);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"data statistic has no numeric values");goto raise_error;}double result=0;if(in.op==BC_DATA_SUM||in.op==BC_DATA_MEAN){for(size_t i=0;i<count;i++)result+=values[i];if(in.op==BC_DATA_MEAN)result/=(double)count;}else if(in.op==BC_DATA_MIN||in.op==BC_DATA_MAX){result=values[0];for(size_t i=1;i<count;i++)if((in.op==BC_DATA_MIN&&values[i]<result)||(in.op==BC_DATA_MAX&&values[i]>result))result=values[i];}else if(in.op==BC_DATA_MEDIAN){qsort(values,count,sizeof(double),compare_double);result=count%2?values[count/2]:(values[count/2-1]+values[count/2])/2.0;}else{for(size_t i=0;i<count;i++)result+=values[i];double mean=result/(double)count;result=0;for(size_t i=0;i<count;i++){double delta=values[i]-mean;result+=delta*delta;}result=sqrt(result/(double)count);}free(values);if(!isfinite(result))goto nonfinite;r.type=V_NUMBER;r.number=result;if(!push(stack,&sp,r))goto stack_error;break;}
case BC_DATA_AGGREGATE:{
 if(sp<4)goto stack_error;vm_value aggregation=stack[--sp],value_column=stack[--sp],group_column=stack[--sp],source=stack[--sp];
 if(source.type!=V_DATAFRAME||!source.dataframe||aggregation.type!=V_STRING||value_column.type!=V_STRING||group_column.type!=V_STRING){value_free(&aggregation);value_free(&value_column);value_free(&group_column);value_free(&source);goto type_error;}
 int group_index=dataframe_column(source.dataframe,group_column.text),value_index=dataframe_column(source.dataframe,value_column.text);
 if(group_index<0||value_index<0){value_free(&aggregation);value_free(&value_column);value_free(&group_column);value_free(&source);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"data aggregate column not found");goto raise_error;}if(source.dataframe->row_count>10000){value_free(&aggregation);value_free(&value_column);value_free(&group_column);value_free(&source);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"data aggregate is limited to 10000 source rows");goto raise_error;}
 bool is_count=strcmp(aggregation.text,"count")==0,is_sum=strcmp(aggregation.text,"sum")==0,is_mean=strcmp(aggregation.text,"mean")==0,is_min=strcmp(aggregation.text,"min")==0,is_max=strcmp(aggregation.text,"max")==0;
 if(!is_count&&!is_sum&&!is_mean&&!is_min&&!is_max){value_free(&aggregation);value_free(&value_column);value_free(&group_column);value_free(&source);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"unsupported dataframe aggregation");goto raise_error;}
 vm_dict *groups=(vm_dict*)calloc(1,sizeof(*groups));size_t *group_counts=(size_t*)calloc(source.dataframe->row_count?source.dataframe->row_count:1,sizeof(size_t));if(!groups||!group_counts){free(group_counts);free(groups);value_free(&aggregation);value_free(&value_column);value_free(&group_column);value_free(&source);goto oom;}groups->references=1;
 for(size_t row=0;row<source.dataframe->row_count;row++){
  const char *group=source.dataframe->rows[row][group_index];double number=0;
  if(!is_count&&!parse_data_number(source.dataframe->rows[row][value_index],&number))continue;
  int found_group=dict_find(groups,group);
  if(found_group<0){vm_value initial={0};initial.type=V_NUMBER;initial.number=is_count?1:number;if(!dict_store(groups,group,&initial)){free(group_counts);value_free(&aggregation);value_free(&value_column);value_free(&group_column);value_free(&source);r.type=V_DICT;r.dict=groups;value_free(&r);goto oom;}found_group=(int)groups->count-1;group_counts[found_group]=1;}
  else {group_counts[found_group]++;vm_value *current=&groups->entries[found_group].value;if(is_count||is_sum||is_mean)current->number+=is_count?1:number;else if(is_min&&number<current->number)current->number=number;else if(is_max&&number>current->number)current->number=number;}
 }
 if(is_mean)for(size_t group_id=0;group_id<groups->count;group_id++)if(group_counts[group_id])groups->entries[group_id].value.number/=(double)group_counts[group_id];
 free(group_counts);value_free(&aggregation);value_free(&value_column);value_free(&group_column);value_free(&source);r.type=V_DICT;r.dict=groups;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;
}
case BC_DATA_PIVOT:{
 if(sp<4)goto stack_error;vm_value value_name=stack[--sp],column_name=stack[--sp],row_name=stack[--sp],source=stack[--sp];
 if(source.type!=V_DATAFRAME||!source.dataframe||value_name.type!=V_STRING||column_name.type!=V_STRING||row_name.type!=V_STRING){value_free(&value_name);value_free(&column_name);value_free(&row_name);value_free(&source);goto type_error;}
 vm_dataframe *input=source.dataframe;if(input->row_count>10000){value_free(&value_name);value_free(&column_name);value_free(&row_name);value_free(&source);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"data pivot is limited to 10000 source rows");goto raise_error;}int row_col=dataframe_column(input,row_name.text),column_col=dataframe_column(input,column_name.text),value_col=dataframe_column(input,value_name.text);
 if(row_col<0||column_col<0||value_col<0){value_free(&value_name);value_free(&column_name);value_free(&row_name);value_free(&source);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"data pivot column not found");goto raise_error;}
 char **row_labels=(char**)calloc(input->row_count?input->row_count:1,sizeof(char*)),**column_labels=(char**)calloc(input->row_count?input->row_count:1,sizeof(char*));if(!row_labels||!column_labels){free(row_labels);free(column_labels);value_free(&value_name);value_free(&column_name);value_free(&row_name);value_free(&source);goto oom;}
 size_t row_count=0,column_count=0;bool labels_ok=true;
 for(size_t i=0;i<input->row_count;i++){
  const char *rv=input->rows[i][row_col],*cv=input->rows[i][column_col];bool seen=false;for(size_t j=0;j<row_count;j++)if(strcmp(row_labels[j],rv)==0){seen=true;break;}if(!seen){row_labels[row_count]=slice(rv,strlen(rv));if(!row_labels[row_count++]){labels_ok=false;break;}}
  seen=false;for(size_t j=0;j<column_count;j++)if(strcmp(column_labels[j],cv)==0){seen=true;break;}if(!seen){column_labels[column_count]=slice(cv,strlen(cv));if(!column_labels[column_count++]){labels_ok=false;break;}}
 }
 if(!labels_ok||column_count==SIZE_MAX||row_count&&column_count>1000000u/row_count){for(size_t i=0;i<row_count;i++)free(row_labels[i]);for(size_t i=0;i<column_count;i++)free(column_labels[i]);free(row_labels);free(column_labels);value_free(&value_name);value_free(&column_name);value_free(&row_name);value_free(&source);if(!labels_ok)goto oom;trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"data pivot exceeds the one-million-cell limit");goto raise_error;}
 size_t cell_count=row_count*column_count;double *matrix=(double*)calloc(cell_count?cell_count:1,sizeof(double));if(!matrix){for(size_t i=0;i<row_count;i++)free(row_labels[i]);for(size_t i=0;i<column_count;i++)free(column_labels[i]);free(row_labels);free(column_labels);value_free(&value_name);value_free(&column_name);value_free(&row_name);value_free(&source);goto oom;}
 for(size_t i=0;i<input->row_count;i++){size_t ri=0,ci=0;while(ri<row_count&&strcmp(row_labels[ri],input->rows[i][row_col])!=0)ri++;while(ci<column_count&&strcmp(column_labels[ci],input->rows[i][column_col])!=0)ci++;double number;if(ri<row_count&&ci<column_count&&parse_data_number(input->rows[i][value_col],&number))matrix[ri*column_count+ci]+=number;}
 vm_dataframe *pivot=(vm_dataframe*)calloc(1,sizeof(*pivot));if(!pivot){free(matrix);for(size_t i=0;i<row_count;i++)free(row_labels[i]);for(size_t i=0;i<column_count;i++)free(column_labels[i]);free(row_labels);free(column_labels);value_free(&value_name);value_free(&column_name);value_free(&row_name);value_free(&source);goto oom;}pivot->references=1;pivot->column_count=column_count+1;pivot->columns=(char**)calloc(pivot->column_count,sizeof(char*));const char **fields=(const char**)calloc(pivot->column_count,sizeof(char*));char **cells=(char**)calloc(column_count?column_count:1,sizeof(char*));bool built=pivot->columns&&fields&&cells;
 if(built){pivot->columns[0]=slice(row_name.text,row_name.length);built=pivot->columns[0]!=NULL;for(size_t j=0;built&&j<column_count;j++){pivot->columns[j+1]=slice(column_labels[j],strlen(column_labels[j]));if(!pivot->columns[j+1])built=false;}}
 for(size_t i=0;built&&i<row_count;i++){fields[0]=row_labels[i];for(size_t j=0;j<column_count;j++){char buffer[64];int n=snprintf(buffer,sizeof(buffer),"%.15g",matrix[i*column_count+j]);if(n<0||(size_t)n>=sizeof(buffer)){built=false;break;}cells[j]=slice(buffer,(size_t)n);if(!cells[j]){built=false;break;}fields[j+1]=cells[j];}if(built&&!dataframe_add_row(pivot,fields))built=false;for(size_t j=0;j<column_count;j++){free(cells[j]);cells[j]=NULL;}}
 free(matrix);for(size_t i=0;i<row_count;i++)free(row_labels[i]);for(size_t i=0;i<column_count;i++)free(column_labels[i]);free(row_labels);free(column_labels);free(fields);free(cells);value_free(&value_name);value_free(&column_name);value_free(&row_name);value_free(&source);
 if(!built){dataframe_destroy(pivot);goto oom;}r.type=V_DATAFRAME;r.dataframe=pivot;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;
}
case BC_DATA_FILTER:{if(sp<4)goto stack_error;vm_value threshold=stack[--sp],comparison=stack[--sp],column_value=stack[--sp],source=stack[--sp];if(source.type!=V_DATAFRAME||!source.dataframe||column_value.type!=V_STRING||comparison.type!=V_STRING){value_free(&threshold);value_free(&comparison);value_free(&column_value);value_free(&source);goto type_error;}int column=dataframe_column(source.dataframe,column_value.text);if(column<0){value_free(&threshold);value_free(&comparison);value_free(&column_value);value_free(&source);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"CSV filter column not found");goto raise_error;}size_t threshold_length=0;char *threshold_text=value_text(threshold,&threshold_length);double threshold_number=0;bool threshold_numeric=threshold_text&&parse_data_number(threshold_text,&threshold_number);vm_dataframe *filtered=dataframe_new_like(source.dataframe);if(!threshold_text||!filtered){free(threshold_text);value_free(&threshold);value_free(&comparison);value_free(&column_value);value_free(&source);if(filtered)dataframe_destroy(filtered);goto oom;}for(size_t i=0;i<source.dataframe->row_count;i++){const char *field=source.dataframe->rows[i][column];double field_number=0;bool field_numeric=threshold_numeric&&parse_data_number(field,&field_number);int cmp=field_numeric?(field_number<threshold_number?-1:field_number>threshold_number?1:0):strcmp(field,threshold_text);bool keep=false;const char *op=comparison.text;if(strcmp(op,">")==0)keep=cmp>0;else if(strcmp(op,">=")==0)keep=cmp>=0;else if(strcmp(op,"<")==0)keep=cmp<0;else if(strcmp(op,"<=")==0)keep=cmp<=0;else if(strcmp(op,"=")==0||strcmp(op,"==")==0)keep=cmp==0;else if(strcmp(op,"!=")==0)keep=cmp!=0;else if(strcmp(op,"contains")==0)keep=strstr(field,threshold_text)!=NULL;if(keep&&!dataframe_add_row(filtered,(const char *const*)source.dataframe->rows[i])){free(threshold_text);value_free(&threshold);value_free(&comparison);value_free(&column_value);value_free(&source);dataframe_destroy(filtered);goto oom;}}free(threshold_text);value_free(&threshold);value_free(&comparison);value_free(&column_value);value_free(&source);r.type=V_DATAFRAME;r.dataframe=filtered;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_DATA_SORT:{if(sp<3)goto stack_error;b=stack[--sp];key_value=stack[--sp];a=stack[--sp];if(a.type!=V_DATAFRAME||!a.dataframe||b.type!=V_STRING||key_value.type!=V_STRING){value_free(&a);value_free(&b);value_free(&key_value);goto type_error;}int column=dataframe_column(a.dataframe,key_value.text);if(column<0){value_free(&a);value_free(&b);value_free(&key_value);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"CSV sort column not found");goto raise_error;}bool descending=strcmp(b.text,"desc")==0||strcmp(b.text,"descending")==0;vm_dataframe *table=a.dataframe;for(size_t i=1;i<table->row_count;i++){char **row=table->rows[i];size_t j=i;while(j>0){const char *left=table->rows[j-1][column],*right=row[column];double ln=0,rn=0;int cmp;if(parse_data_number(left,&ln)&&parse_data_number(right,&rn))cmp=ln<rn?-1:ln>rn?1:0;else cmp=strcmp(left,right);if(descending?cmp>=0:cmp<=0)break;table->rows[j]=table->rows[j-1];j--;}table->rows[j]=row;}value_free(&a);value_free(&b);value_free(&key_value);break;}
case BC_DATA_UNIQUE:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_DATAFRAME||!a.dataframe||b.type!=V_STRING){value_free(&a);value_free(&b);goto type_error;}int column=dataframe_column(a.dataframe,b.text);if(column<0){value_free(&a);value_free(&b);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"CSV unique column not found");goto raise_error;}if(a.dataframe->row_count>10000){value_free(&a);value_free(&b);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"data unique is limited to 10000 source rows");goto raise_error;}size_t cap=a.dataframe->row_count;char **values=(char**)calloc(cap?cap:1,sizeof(char*));if(!values){value_free(&a);value_free(&b);goto oom;}size_t count=0;bool ok=true;for(size_t i=0;i<a.dataframe->row_count;i++){const char *field=a.dataframe->rows[i][column];bool seen=false;for(size_t j=0;j<count;j++)if(strcmp(values[j],field)==0){seen=true;break;}if(!seen){values[count]=slice(field,strlen(field));if(!values[count++]){ok=false;break;}}}if(ok)qsort(values,count,sizeof(char*),compare_string_pointer);char *joined=NULL;size_t joined_length=0,joined_capacity=0;for(size_t i=0;ok&&i<count;i++){if(i)ok=append_text(&joined,&joined_length,&joined_capacity,";",1);if(ok)ok=append_text(&joined,&joined_length,&joined_capacity,values[i],strlen(values[i]));}for(size_t i=0;i<count;i++)free(values[i]);free(values);value_free(&a);value_free(&b);if(!ok){free(joined);goto oom;}if(!joined){joined=slice("",0);if(!joined)goto oom;}r.type=V_STRING;r.text=joined;r.length=joined_length;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_DATA_GROUP:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_DATAFRAME||!a.dataframe||b.type!=V_STRING){value_free(&a);value_free(&b);goto type_error;}int column=dataframe_column(a.dataframe,b.text);if(column<0){value_free(&a);value_free(&b);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"CSV group column not found");goto raise_error;}if(a.dataframe->row_count>10000){value_free(&a);value_free(&b);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"data group is limited to 10000 source rows");goto raise_error;}vm_dict *dict=(vm_dict*)calloc(1,sizeof(*dict));if(!dict){value_free(&a);value_free(&b);goto oom;}dict->references=1;for(size_t i=0;i<a.dataframe->row_count;i++){const char *field=a.dataframe->rows[i][column];int index=dict_find(dict,field);if(index>=0)dict->entries[index].value.number+=1;else{vm_value count={0};count.type=V_NUMBER;count.number=1;if(!dict_store(dict,field,&count)){value_free(&a);value_free(&b);r.type=V_DICT;r.dict=dict;value_free(&r);goto oom;}}}value_free(&a);value_free(&b);r.type=V_DICT;r.dict=dict;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_DATA_JOIN:{if(sp<4)goto stack_error;vm_value right_key=stack[--sp],left_key=stack[--sp],right_value=stack[--sp],left_value=stack[--sp];if(right_key.type!=V_STRING||left_key.type!=V_STRING||right_value.type!=V_DATAFRAME||left_value.type!=V_DATAFRAME||!right_value.dataframe||!left_value.dataframe){value_free(&right_key);value_free(&left_key);value_free(&right_value);value_free(&left_value);goto type_error;}vm_dataframe *left=left_value.dataframe,*right=right_value.dataframe;int li=dataframe_column(left,left_key.text),ri=dataframe_column(right,right_key.text);if(li<0||ri<0){value_free(&right_key);value_free(&left_key);value_free(&right_value);value_free(&left_value);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"CSV join key not found");goto raise_error;}vm_dataframe *joined=(vm_dataframe*)calloc(1,sizeof(*joined));if(!joined){value_free(&right_key);value_free(&left_key);value_free(&right_value);value_free(&left_value);goto oom;}joined->references=1;joined->column_count=left->column_count;for(size_t j=0;j<right->column_count;j++)if(strcmp(right_key.text,left_key.text)!=0||j!=(size_t)ri)joined->column_count++;joined->columns=(char**)calloc(joined->column_count,sizeof(char*));if(joined->column_count&&!joined->columns){dataframe_destroy(joined);value_free(&right_key);value_free(&left_key);value_free(&right_value);value_free(&left_value);goto oom;}size_t col=0;bool copied=true;for(size_t j=0;j<left->column_count;j++){joined->columns[col]=slice(left->columns[j],strlen(left->columns[j]));if(!joined->columns[col++])copied=false;}for(size_t j=0;j<right->column_count;j++)if(strcmp(right_key.text,left_key.text)!=0||j!=(size_t)ri){joined->columns[col]=slice(right->columns[j],strlen(right->columns[j]));if(!joined->columns[col++])copied=false;}if(!copied){dataframe_destroy(joined);value_free(&right_key);value_free(&left_key);value_free(&right_value);value_free(&left_value);goto oom;}const char **row_values=(const char**)calloc(joined->column_count,sizeof(char*));if(joined->column_count&&!row_values){dataframe_destroy(joined);value_free(&right_key);value_free(&left_key);value_free(&right_value);value_free(&left_value);goto oom;}for(size_t i=0;i<left->row_count;i++)for(size_t j=0;j<right->row_count;j++)if(strcmp(left->rows[i][li],right->rows[j][ri])==0){col=0;for(size_t k=0;k<left->column_count;k++)row_values[col++]=left->rows[i][k];for(size_t k=0;k<right->column_count;k++)if(strcmp(right_key.text,left_key.text)!=0||k!=(size_t)ri)row_values[col++]=right->rows[j][k];if(!dataframe_add_row(joined,row_values)){free(row_values);dataframe_destroy(joined);value_free(&right_key);value_free(&left_key);value_free(&right_value);value_free(&left_value);goto oom;}}free(row_values);value_free(&right_key);value_free(&left_key);value_free(&right_value);value_free(&left_value);r.type=V_DATAFRAME;r.dataframe=joined;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_DATA_HEAD:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_DATAFRAME||!a.dataframe||!numeric(b,&x)||x<0||floor(x)!=x){value_free(&a);value_free(&b);goto type_error;}size_t limit=x>(double)a.dataframe->row_count?a.dataframe->row_count:(size_t)x;char *rendered=NULL;size_t length=0,capacity=0;for(size_t row=0;row<=limit;row++){for(size_t col=0;col<a.dataframe->column_count;col++){if(col&&!append_text(&rendered,&length,&capacity," | ",3)){free(rendered);value_free(&a);value_free(&b);goto oom;}const char *field=row==0?a.dataframe->columns[col]:a.dataframe->rows[row-1][col];if(!append_text(&rendered,&length,&capacity,field,strlen(field))){free(rendered);value_free(&a);value_free(&b);goto oom;}}if(!append_text(&rendered,&length,&capacity,"\n",1)){free(rendered);value_free(&a);value_free(&b);goto oom;}}if(io&&io->output)io->output(io->context,rendered,length);free(rendered);value_free(&a);value_free(&b);break;}
case BC_DATA_DROP:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_DATAFRAME||!a.dataframe||b.type!=V_STRING){value_free(&a);value_free(&b);goto type_error;}vm_dataframe *table=a.dataframe;int column=dataframe_column(table,b.text);if(column<0){value_free(&a);value_free(&b);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"CSV drop column not found");goto raise_error;}free(table->columns[column]);for(size_t row=0;row<table->row_count;row++){free(table->rows[row][column]);for(size_t col=(size_t)column+1;col<table->column_count;col++)table->rows[row][col-1]=table->rows[row][col];}for(size_t col=(size_t)column+1;col<table->column_count;col++)table->columns[col-1]=table->columns[col];table->column_count--;value_free(&a);value_free(&b);break;}
case BC_DATA_RENAME:{if(sp<3)goto stack_error;dict_value=stack[--sp];b=stack[--sp];a=stack[--sp];if(a.type!=V_DATAFRAME||!a.dataframe||b.type!=V_STRING||dict_value.type!=V_STRING){value_free(&a);value_free(&b);value_free(&dict_value);goto type_error;}int column=dataframe_column(a.dataframe,b.text);if(column<0||dataframe_column(a.dataframe,dict_value.text)>=0){value_free(&a);value_free(&b);value_free(&dict_value);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"CSV rename source missing or destination already exists");goto raise_error;}char *replacement=slice(dict_value.text,dict_value.length);if(!replacement){value_free(&a);value_free(&b);value_free(&dict_value);goto oom;}free(a.dataframe->columns[column]);a.dataframe->columns[column]=replacement;value_free(&a);value_free(&b);value_free(&dict_value);break;}
case BC_DATA_SHOW:{if(!sp)goto stack_error;a=stack[--sp];if(a.type!=V_DATAFRAME||!a.dataframe){value_free(&a);goto type_error;}char *rendered=NULL;size_t length=0,capacity=0;for(size_t row=0;row<=a.dataframe->row_count;row++){for(size_t col=0;col<a.dataframe->column_count;col++){if(col&&!append_text(&rendered,&length,&capacity," | ",3)){free(rendered);value_free(&a);goto oom;}const char *field=row==0?a.dataframe->columns[col]:a.dataframe->rows[row-1][col];if(!append_text(&rendered,&length,&capacity,field,strlen(field))){free(rendered);value_free(&a);goto oom;}}if(!append_text(&rendered,&length,&capacity,"\n",1)){free(rendered);value_free(&a);goto oom;}}if(io&&io->output)io->output(io->context,rendered,length);free(rendered);value_free(&a);break;}
case BC_DATA_SAVE:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_DATAFRAME||!a.dataframe||b.type!=V_STRING){value_free(&a);value_free(&b);goto type_error;}char *safe_path=vm_project_path(b.text);if(!safe_path){value_free(&a);value_free(&b);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"data output path must remain inside the project directory");goto raise_error;}bool ok=dataframe_save_csv(a.dataframe,safe_path);free(safe_path);value_free(&a);value_free(&b);if(!ok){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"unable to write CSV file");goto raise_error;}break;}
case BC_MATH:{int count=(int)in.number;if(count<1||count>4||sp<(size_t)count)goto stack_error;double values[4]={0};for(int i=count-1;i>=0;i--){vm_value value=stack[--sp];if(!numeric(value,&values[i])){value_free(&value);goto type_error;}value_free(&value);}r.type=V_NUMBER;switch(in.a){case 0:r.number=sin(values[0]);break;case 1:r.number=cos(values[0]);break;case 2:r.number=tan(values[0]);break;case 3:if(values[0]<0)goto nonfinite;r.number=sqrt(values[0]);break;case 4:r.number=round(values[0]);break;case 5:r.number=fabs(values[0]);break;case 6:r.number=floor(values[0]);break;case 7:r.number=ceil(values[0]);break;case 8:r.number=fmin(values[0],values[1]);break;case 9:r.number=fmax(values[0],values[1]);break;case 10:if(values[1]>values[2])goto type_error;r.number=fmin(fmax(values[0],values[1]),values[2]);break;case 11:r.number=hypot(values[2]-values[0],values[3]-values[1]);break;case 12:r.number=values[0]+values[1];break;case 13:r.number=values[0]-values[1];break;case 14:r.number=values[0]*values[1];break;case 15:if(values[1]==0)goto divzero;r.number=values[0]/values[1];break;default:goto type_error;}if(!isfinite(r.number))goto nonfinite;if(!push(stack,&sp,r))goto stack_error;break;}
case BC_INTERPOLATE:{if(!sp)goto stack_error;a=stack[--sp];if(a.type!=V_STRING){value_free(&a);goto type_error;}r.type=V_STRING;if(!interpolate_text(p,vars,a.text,a.length,&r.text,&r.length)){value_free(&a);goto oom;}value_free(&a);if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_IMPORT:{
 if(in.a<0||(size_t)in.a>=p->string_count)goto stack_error;
 const char *module_name=p->strings[in.a].text;size_t module_length=p->strings[in.a].length;
 if(io&&io->load_module&&io->load_module(io->context,module_name,module_length))break;
 if(strcmp(module_name,"ai")==0){state->ai_registry.loaded=true;break;}
 if(strcmp(module_name,"compression")==0){state->compression_loaded=true;break;}
 if(strcmp(module_name,"binary")==0){state->binary_loaded=true;break;}
 if(strcmp(module_name,"manual")==0||strcmp(module_name,"math")==0||strcmp(module_name,"string")==0||strcmp(module_name,"text")==0||strcmp(module_name,"data")==0||strcmp(module_name,"collections")==0||strcmp(module_name,"files")==0)break;
 if(strcmp(module_name,"ui")==0){state->ui_loaded=true;break;}
 if(strcmp(module_name,"regex")==0){state->regex_loaded=true;break;}
 if(strcmp(module_name,"database")==0){state->database_loaded=true;break;}
 if(strcmp(module_name,"all")==0){state->ai_registry.loaded=true;state->compression_loaded=true;state->binary_loaded=true;state->ui_loaded=true;break;}
 if(module_length>=4&&strcmp(module_name+module_length-4,".trg")==0){
  char *module_path=vm_project_path(module_name);if(!module_path){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"source module path must remain inside the project directory");goto raise_error;}
  FILE *module_file=fopen(module_path,"rb");if(!module_file){free(module_path);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"unable to open source module");goto raise_error;}
  if(fseek(module_file,0,SEEK_END)!=0){fclose(module_file);free(module_path);goto type_error;}long module_size=ftell(module_file);if(module_size<0||module_size>64L*1024L*1024L||fseek(module_file,0,SEEK_SET)!=0){fclose(module_file);free(module_path);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"source module exceeds the 64 MiB limit");goto raise_error;}
  char *module_source=(char*)malloc((size_t)module_size+1);if(!module_source){fclose(module_file);free(module_path);goto oom;}bool read_ok=!module_size||fread(module_source,1,(size_t)module_size,module_file)==(size_t)module_size;fclose(module_file);module_source[module_size]=0;
  if(!read_ok){free(module_source);free(module_path);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"failed reading source module");goto raise_error;}
  trg_vm_program *module_program=NULL;if(!trg_vm_compile(module_source,(size_t)module_size,module_path,&module_program,d)){free(module_source);free(module_path);goto raise_error;}free(module_source);
  if(module_program->function_count){trg_vm_program_destroy(module_program);free(module_path);trg_diagnostic_set(d,TRG_ERROR_UNSUPPORTED,"TRGVM",active_line,1,"C source modules currently export shared global values only; function exports are not yet supported");goto raise_error;}
  bool globals_match=true;for(size_t mi=0;mi<module_program->var_count;mi++)if(module_program->vars[mi].owner_function<0&&strncmp(module_program->vars[mi].name,"__trg_",6)!=0){bool found=false;for(size_t pi=0;pi<p->var_count;pi++)if(p->vars[pi].owner_function<0&&strcmp(module_program->vars[mi].name,p->vars[pi].name)==0){found=true;break;}if(!found){globals_match=false;break;}}
  if(!globals_match){trg_vm_program_destroy(module_program);free(module_path);trg_diagnostic_set(d,TRG_ERROR_UNSUPPORTED,"TRGVM",active_line,1,"declare each source-module global in the importing program before add");goto raise_error;}
  bool module_ok=vm_run_internal(module_program,io,d,p,vars,depth+1,state);trg_vm_program_destroy(module_program);free(module_path);if(!module_ok)goto raise_error;break;
 }
 trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"module import failed or no module loader is configured");goto raise_error;
}
case BC_HOST_COMMAND:{if(in.a<0||(size_t)in.a>=p->string_count)goto stack_error;vm_host_context host_context={p,vars,frames,frame_count};trg_vm_host_api host_api={&host_context,vm_host_get,vm_host_set};if(strncmp(p->strings[in.a].text,"database ",9)==0){if(!state->database_loaded||!vm_db_command(&state->database,p->strings[in.a].text,&host_api)){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"database command failed or database module is not loaded");goto raise_error;}}else if(strncmp(p->strings[in.a].text,"table ",6)==0){if(!state->database_loaded||!vm_db_table_command(&state->database,p->strings[in.a].text,&host_api)){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"table command failed or database module is not loaded");goto raise_error;}}else if(strncmp(p->strings[in.a].text,"row ",4)==0||strncmp(p->strings[in.a].text,"record ",7)==0){if(!state->database_loaded||!vm_db_row_command(&state->database,p->strings[in.a].text,&host_api)){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"row command failed or database module is not loaded");goto raise_error;}}else if(strncmp(p->strings[in.a].text,"query ",6)==0){if(!state->database_loaded||!vm_db_query_command(&state->database,p->strings[in.a].text,&host_api)){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"query command failed or database module is not loaded");goto raise_error;}}else if(strncmp(p->strings[in.a].text,"regex ",6)==0){if(!state->regex_loaded||!vm_regex_command(p->strings[in.a].text,&host_api)){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"regex command failed or regex module is not loaded");goto raise_error;}}else if(strncmp(p->strings[in.a].text,"pixel_buffer ",13)==0){if(!state->ui_loaded||!state->manual_loaded||!vm_pixel_command(&state->pixel_registry,p->strings[in.a].text,&host_api,io?io->present_pixel_buffer:NULL,io?io->context:NULL)){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"pixel_buffer command requires both UI and manual modules and valid arguments");goto raise_error;}}else if(strncmp(p->strings[in.a].text,"ai ",3)==0){if(!vm_ai_command(&state->ai_registry,p->strings[in.a].text,&host_api)){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"AI command failed or its arguments are invalid");goto raise_error;}}else if(strncmp(p->strings[in.a].text,"compress ",9)==0){if(!state->compression_loaded||!vm_compress_command(p->strings[in.a].text,&host_api)){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"compression command failed or its arguments are invalid");goto raise_error;}}else if(strncmp(p->strings[in.a].text,"binary ",7)==0||strncmp(p->strings[in.a].text,"bit ",4)==0||strncmp(p->strings[in.a].text,"checksum ",9)==0){if(!state->binary_loaded||!vm_binary_command(p->strings[in.a].text,&host_api)){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"binary/bit/checksum command failed or its arguments are invalid");goto raise_error;}}else if(!io||!io->execute_command||!io->execute_command(io->context,p->strings[in.a].text,p->strings[in.a].length,&host_api)){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"extension command failed or no host command handler is configured");goto raise_error;}break;}

case BC_MAKE_LIST:{size_t count=(size_t)in.a;if(count>sp)goto stack_error;vm_list *list=(vm_list*)calloc(1,sizeof(vm_list));if(!list)goto oom;list->references=1;if(count){list->items=(vm_value*)calloc(count,sizeof(vm_value));if(!list->items){free(list);goto oom;}list->capacity=list->count=count;for(size_t i=count;i>0;i--)list->items[i-1]=stack[--sp];}r.type=V_LIST;r.list=list;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_LIST_APPEND:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_LIST||!a.list){value_free(&a);value_free(&b);goto type_error;}vm_list *list=a.list;if(!grow((void**)&list->items,&list->capacity,list->count,sizeof(vm_value))){value_free(&a);value_free(&b);goto oom;}list->items[list->count++]=b;memset(&b,0,sizeof(b));value_free(&a);break;}
case BC_LIST_GET:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_LIST||!a.list||!numeric(b,&x)){value_free(&a);value_free(&b);goto type_error;}if(x<0||x>=(double)a.list->count||floor(x)!=x){value_free(&a);value_free(&b);goto bounds_error;}int dest=in.destination;if(dest<0||(size_t)dest>=p->var_count){value_free(&a);value_free(&b);goto stack_error;}if(!value_copy(&r,&a.list->items[(size_t)x])){value_free(&a);value_free(&b);goto oom;}if((p->vars[dest].declared_type==DECL_NUMBER&&r.type!=V_NUMBER)||(p->vars[dest].declared_type==DECL_WORD&&r.type!=V_STRING)||(p->vars[dest].declared_type==DECL_BOOL&&r.type!=V_BOOL)||(p->vars[dest].declared_type==DECL_LIST&&r.type!=V_LIST)){value_free(&r);value_free(&a);value_free(&b);goto type_error;}value_free(&vars[dest]);vars[dest]=r;value_free(&a);value_free(&b);break;}
case BC_LIST_PEEK_BACK:{if(!sp)goto stack_error;a=stack[--sp];if(a.type!=V_LIST||!a.list||!a.list->count){value_free(&a);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"cannot peek an empty stack");goto raise_error;}if(in.destination<0||(size_t)in.destination>=p->var_count){value_free(&a);goto stack_error;}vm_value value={0};if(!value_copy(&value,&a.list->items[a.list->count-1])){value_free(&a);goto oom;}value_free(&a);if(p->vars[in.destination].declared_type!=DECL_DYNAMIC&&((p->vars[in.destination].declared_type==DECL_NUMBER&&value.type!=V_NUMBER)||(p->vars[in.destination].declared_type==DECL_WORD&&value.type!=V_STRING)||(p->vars[in.destination].declared_type==DECL_BOOL&&value.type!=V_BOOL)||(p->vars[in.destination].declared_type==DECL_LIST&&value.type!=V_LIST))){value_free(&value);goto type_error;}value_free(&vars[in.destination]);vars[in.destination]=value;break;}
case BC_LIST_POP_FRONT:{if(!sp)goto stack_error;a=stack[--sp];if(a.type!=V_LIST||!a.list){value_free(&a);goto type_error;}if(!a.list->count){value_free(&a);goto bounds_error;}int dest=in.destination;if(dest<0||(size_t)dest>=p->var_count){value_free(&a);goto stack_error;}r=a.list->items[0];if(a.list->count>1)memmove(&a.list->items[0],&a.list->items[1],(a.list->count-1)*sizeof(vm_value));a.list->count--;memset(&a.list->items[a.list->count],0,sizeof(vm_value));if((p->vars[dest].declared_type==DECL_NUMBER&&r.type!=V_NUMBER)||(p->vars[dest].declared_type==DECL_WORD&&r.type!=V_STRING)||(p->vars[dest].declared_type==DECL_BOOL&&r.type!=V_BOOL)||(p->vars[dest].declared_type==DECL_LIST&&r.type!=V_LIST)||(p->vars[dest].declared_type==DECL_COLOR&&r.type!=V_STRING)||(p->vars[dest].declared_type==DECL_DICT&&r.type!=V_DICT)||(p->vars[dest].declared_type==DECL_SET&&r.type!=V_SET)){value_free(&r);value_free(&a);goto type_error;}value_free(&vars[dest]);vars[dest]=r;value_free(&a);break;}
case BC_LIST_POP:{if(!sp)goto stack_error;a=stack[--sp];if(a.type!=V_LIST||!a.list){value_free(&a);goto type_error;}if(!a.list->count){value_free(&a);goto bounds_error;}int dest=in.destination;if(dest<0||(size_t)dest>=p->var_count){value_free(&a);goto stack_error;}r=a.list->items[--a.list->count];memset(&a.list->items[a.list->count],0,sizeof(vm_value));if((p->vars[dest].declared_type==DECL_NUMBER&&r.type!=V_NUMBER)||(p->vars[dest].declared_type==DECL_WORD&&r.type!=V_STRING)||(p->vars[dest].declared_type==DECL_BOOL&&r.type!=V_BOOL)||(p->vars[dest].declared_type==DECL_LIST&&r.type!=V_LIST)){value_free(&r);value_free(&a);goto type_error;}value_free(&vars[dest]);vars[dest]=r;value_free(&a);break;}
case BC_LENGTH:{if(!sp)goto stack_error;a=stack[--sp];r.type=V_NUMBER;if(a.type==V_LIST&&a.list)r.number=(double)a.list->count;else if(a.type==V_STRING)r.number=(double)a.length;else{value_free(&a);goto type_error;}value_free(&a);if(!push(stack,&sp,r))goto stack_error;break;}
case BC_LIST_INSERT:{if(sp<3)goto stack_error;vm_value inserted=stack[--sp],index_value=stack[--sp],list_value=stack[--sp];if(list_value.type!=V_LIST||!list_value.list||inserted.type==V_LIST||!numeric(index_value,&x)){value_free(&inserted);value_free(&index_value);value_free(&list_value);goto type_error;}vm_list *list=list_value.list;if(x<0||x>(double)list->count||floor(x)!=x){value_free(&inserted);value_free(&index_value);value_free(&list_value);goto bounds_error;}size_t index=(size_t)x;if(!grow((void**)&list->items,&list->capacity,list->count,sizeof(vm_value))){value_free(&inserted);value_free(&index_value);value_free(&list_value);goto oom;}if(index<list->count)memmove(&list->items[index+1],&list->items[index],(list->count-index)*sizeof(vm_value));list->items[index]=inserted;list->count++;value_free(&index_value);value_free(&list_value);break;}
case BC_LIST_SORT:{if(!sp)goto stack_error;a=stack[--sp];if(a.type!=V_LIST||!a.list){value_free(&a);goto type_error;}for(size_t i=1;i<a.list->count;i++){vm_value item=a.list->items[i];size_t j=i;while(j>0){int cmp=value_compare(a.list->items[j-1],item);if(in.a?cmp>=0:cmp<=0)break;a.list->items[j]=a.list->items[j-1];j--;}a.list->items[j]=item;}if(!push(stack,&sp,a)){value_free(&a);goto stack_error;}break;}
case BC_LIST_UNIQUE:{if(!sp)goto stack_error;a=stack[--sp];if(a.type!=V_LIST||!a.list){value_free(&a);goto type_error;}for(size_t i=0;i<a.list->count;i++){size_t j=i+1;while(j<a.list->count){if(value_equal(a.list->items[i],a.list->items[j])){value_free(&a.list->items[j]);if(j+1<a.list->count)memmove(&a.list->items[j],&a.list->items[j+1],(a.list->count-j-1)*sizeof(vm_value));a.list->count--;memset(&a.list->items[a.list->count],0,sizeof(vm_value));}else j++;}}if(!push(stack,&sp,a)){value_free(&a);goto stack_error;}break;}
case BC_LIST_REVERSE:{if(!sp)goto stack_error;a=stack[--sp];if(a.type!=V_LIST||!a.list){value_free(&a);goto type_error;}for(size_t i=0;i<a.list->count/2;i++){vm_value temp=a.list->items[i];a.list->items[i]=a.list->items[a.list->count-1-i];a.list->items[a.list->count-1-i]=temp;}if(!push(stack,&sp,a)){value_free(&a);goto stack_error;}break;}
case BC_TRIM:{if(!sp)goto stack_error;a=stack[--sp];if(a.type!=V_STRING){value_free(&a);goto type_error;}size_t begin=0,end=a.length;while(begin<end&&isspace((unsigned char)a.text[begin]))begin++;while(end>begin&&isspace((unsigned char)a.text[end-1]))end--;r.type=V_STRING;r.length=end-begin;r.text=slice(a.text+begin,r.length);value_free(&a);if(!r.text)goto oom;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_CONTAINS:case BC_INDEX_OF:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_STRING||b.type!=V_STRING){value_free(&a);value_free(&b);goto type_error;}char *match=strstr(a.text,b.text);if(in.op==BC_CONTAINS){r.type=V_BOOL;r.boolean=match!=NULL;}else{r.type=V_NUMBER;r.number=match?(double)(match-a.text):-1.0;}value_free(&a);value_free(&b);if(!push(stack,&sp,r))goto stack_error;break;}
case BC_SUBSTRING:{if(sp<3)goto stack_error;vm_value length_value=stack[--sp],start_value=stack[--sp];a=stack[--sp];if(a.type!=V_STRING||!numeric(start_value,&x)||!numeric(length_value,&y)||x<0||y<0||floor(x)!=x||floor(y)!=y){value_free(&a);value_free(&start_value);value_free(&length_value);goto type_error;}if(x>(double)a.length){value_free(&a);value_free(&start_value);value_free(&length_value);goto bounds_error;}size_t begin=(size_t)x,count=(size_t)y;if(count>a.length-begin)count=a.length-begin;r.type=V_STRING;r.length=count;r.text=slice(a.text+begin,count);value_free(&a);value_free(&start_value);value_free(&length_value);if(!r.text)goto oom;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_REPLACE:{if(sp<3)goto stack_error;vm_value replacement=stack[--sp],needle=stack[--sp];a=stack[--sp];if(a.type!=V_STRING||needle.type!=V_STRING||replacement.type!=V_STRING||needle.length==0){value_free(&a);value_free(&needle);value_free(&replacement);goto type_error;}size_t matches=0;char *scan=a.text,*found_text;while((found_text=strstr(scan,needle.text))!=NULL){matches++;scan=found_text+needle.length;}size_t new_length=a.length;if(replacement.length>=needle.length){size_t delta=replacement.length-needle.length;if(delta&&matches>(SIZE_MAX-new_length-1)/delta){value_free(&a);value_free(&needle);value_free(&replacement);goto oom;}new_length+=matches*delta;}else new_length-=matches*(needle.length-replacement.length);r.text=(char*)malloc(new_length+1);if(!r.text){value_free(&a);value_free(&needle);value_free(&replacement);goto oom;}size_t out_at=0;scan=a.text;while((found_text=strstr(scan,needle.text))!=NULL){size_t prefix=(size_t)(found_text-scan);memcpy(r.text+out_at,scan,prefix);out_at+=prefix;memcpy(r.text+out_at,replacement.text,replacement.length);out_at+=replacement.length;scan=found_text+needle.length;}size_t tail=strlen(scan);memcpy(r.text+out_at,scan,tail);out_at+=tail;r.text[out_at]=0;r.type=V_STRING;r.length=out_at;value_free(&a);value_free(&needle);value_free(&replacement);if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_TRY_BEGIN:{if(try_count>=128)goto stack_error;try_frames[try_count++]=(vm_try_frame){(size_t)in.a,(size_t)in.number,pc,sp,frame_count,in.destination};break;}
case BC_TRY_END:if(!try_count)goto stack_error;try_count--;break;
case BC_LOAD_ERROR_COUNT:r.type=V_NUMBER;r.number=(double)runtime_error_count;if(!push(stack,&sp,r))goto stack_error;break;
case BC_ASSERT:{if(!sp)goto stack_error;a=stack[--sp];bool ok=truth(a);value_free(&a);if(!ok)goto assertion_error;break;}
case BC_ASSERT_EQUAL:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];bool equal=value_equal(a,b);value_free(&a);value_free(&b);if(!equal)goto assertion_error;break;}
case BC_THROW:{if(!sp)goto stack_error;a=stack[--sp];size_t message_length=0;char *message=value_text(a,&message_length);value_free(&a);if(!message)goto oom;trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,message);free(message);goto raise_error;}
case BC_TYPE_OF:{if(!sp)goto stack_error;a=stack[--sp];const char *name=in.a==DECL_NUMBER?"number":in.a==DECL_WORD?"word":in.a==DECL_BOOL?"toggle":in.a==DECL_LIST?"list":in.a==DECL_COLOR?"color":in.a==DECL_DICT?"dictionary":in.a==DECL_SET?"set":in.a==DECL_DATAFRAME?"dataframe":in.a==DECL_CODE?"code":a.type==V_NUMBER?"number":a.type==V_STRING?"word":a.type==V_BOOL?"toggle":a.type==V_LIST?"list":a.type==V_DICT?"dictionary":a.type==V_SET?"set":a.type==V_DATAFRAME?"dataframe":"nil";r.type=V_STRING;r.length=strlen(name);r.text=slice(name,r.length);value_free(&a);if(!r.text)goto oom;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_FORMAT_NUMBER:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_NUMBER||!numeric(b,&x)||x<0||x>15||floor(x)!=x){value_free(&a);value_free(&b);goto type_error;}char formatted[128];int count=snprintf(formatted,sizeof(formatted),"%.*f",(int)x,a.number);value_free(&a);value_free(&b);if(count<0||(size_t)count>=sizeof(formatted))goto oom;r.type=V_STRING;r.length=(size_t)count;r.text=slice(formatted,r.length);if(!r.text)goto oom;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_STARTS_WITH:case BC_ENDS_WITH:case BC_COUNT_TEXT:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_STRING||b.type!=V_STRING){value_free(&a);value_free(&b);goto type_error;}if(in.op==BC_STARTS_WITH){r.type=V_BOOL;r.boolean=b.length<=a.length&&memcmp(a.text,b.text,b.length)==0;}else if(in.op==BC_ENDS_WITH){r.type=V_BOOL;r.boolean=b.length<=a.length&&memcmp(a.text+a.length-b.length,b.text,b.length)==0;}else{size_t count=0;if(b.length){char *scan=a.text,*hit;while((hit=strstr(scan,b.text))!=NULL){count++;scan=hit+b.length;}}r.type=V_NUMBER;r.number=(double)count;}value_free(&a);value_free(&b);if(!push(stack,&sp,r))goto stack_error;break;}
case BC_SPLIT:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_STRING||b.type!=V_STRING||b.length==0){value_free(&a);value_free(&b);goto type_error;}size_t count=1;char *scan=a.text,*hit;while((hit=strstr(scan,b.text))!=NULL){count++;scan=hit+b.length;}vm_list *list=(vm_list*)calloc(1,sizeof(vm_list));if(!list){value_free(&a);value_free(&b);goto oom;}list->items=(vm_value*)calloc(count,sizeof(vm_value));if(!list->items){free(list);value_free(&a);value_free(&b);goto oom;}list->references=1;list->capacity=count;scan=a.text;size_t index=0;while((hit=strstr(scan,b.text))!=NULL){size_t part=(size_t)(hit-scan);list->items[index].type=V_STRING;list->items[index].length=part;list->items[index].text=slice(scan,part);if(!list->items[index].text){for(size_t j=0;j<=index;j++)value_free(&list->items[j]);free(list->items);free(list);value_free(&a);value_free(&b);goto oom;}index++;scan=hit+b.length;}size_t tail=strlen(scan);list->items[index].type=V_STRING;list->items[index].length=tail;list->items[index].text=slice(scan,tail);if(!list->items[index].text){for(size_t j=0;j<=index;j++)value_free(&list->items[j]);free(list->items);free(list);value_free(&a);value_free(&b);goto oom;}list->count=count;int dest=in.destination;if(dest<0||(size_t)dest>=p->var_count){for(size_t j=0;j<list->count;j++)value_free(&list->items[j]);free(list->items);free(list);value_free(&a);value_free(&b);goto stack_error;}if(p->vars[dest].declared_type!=DECL_DYNAMIC&&p->vars[dest].declared_type!=DECL_LIST){for(size_t j=0;j<list->count;j++)value_free(&list->items[j]);free(list->items);free(list);value_free(&a);value_free(&b);goto type_error;}value_free(&vars[dest]);vars[dest].type=V_LIST;vars[dest].list=list;value_free(&a);value_free(&b);break;}
case BC_JOIN:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_LIST||!a.list||b.type!=V_STRING){value_free(&a);value_free(&b);goto type_error;}size_t total=0;char **parts=(char**)calloc(a.list->count?a.list->count:1,sizeof(char*));size_t *sizes=(size_t*)calloc(a.list->count?a.list->count:1,sizeof(size_t));if(!parts||!sizes){free(parts);free(sizes);value_free(&a);value_free(&b);goto oom;}bool ok=true;for(size_t i=0;i<a.list->count;i++){parts[i]=value_text(a.list->items[i],&sizes[i]);if(!parts[i]||sizes[i]>SIZE_MAX-total||(i&&b.length>SIZE_MAX-total-sizes[i])){ok=false;break;}total+=sizes[i];if(i)total+=b.length;}if(!ok||total==SIZE_MAX){for(size_t i=0;i<a.list->count;i++)free(parts[i]);free(parts);free(sizes);value_free(&a);value_free(&b);goto oom;}r.type=V_STRING;r.length=total;r.text=(char*)malloc(total+1);if(!r.text){for(size_t i=0;i<a.list->count;i++)free(parts[i]);free(parts);free(sizes);value_free(&a);value_free(&b);goto oom;}size_t at=0;for(size_t i=0;i<a.list->count;i++){if(i){memcpy(r.text+at,b.text,b.length);at+=b.length;}memcpy(r.text+at,parts[i],sizes[i]);at+=sizes[i];free(parts[i]);}r.text[at]=0;free(parts);free(sizes);value_free(&a);value_free(&b);if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_MAKE_DICT:case BC_MAKE_SET:{vm_dict *dict=(vm_dict*)calloc(1,sizeof(vm_dict));if(!dict)goto oom;dict->references=1;r.type=in.op==BC_MAKE_DICT?V_DICT:V_SET;r.dict=dict;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_DICT_SET:{if(sp<3)goto stack_error;vm_value value=stack[--sp],key_value=stack[--sp],dict_value=stack[--sp];if(dict_value.type!=V_DICT||!dict_value.dict){value_free(&value);value_free(&key_value);value_free(&dict_value);goto type_error;}size_t key_length=0;char *key=value_text(key_value,&key_length);if(!key){value_free(&value);value_free(&key_value);value_free(&dict_value);goto oom;}if(!dict_store(dict_value.dict,key,&value)){free(key);value_free(&value);value_free(&key_value);value_free(&dict_value);goto oom;}free(key);value_free(&key_value);value_free(&dict_value);break;}
case BC_DICT_GET:case BC_DICT_HAS:{if(sp<2)goto stack_error;key_value=stack[--sp];dict_value=stack[--sp];if(dict_value.type!=V_DICT||!dict_value.dict){value_free(&key_value);value_free(&dict_value);goto type_error;}key=value_text(key_value,&key_length);if(!key){value_free(&key_value);value_free(&dict_value);goto oom;}found=dict_find(dict_value.dict,key);free(key);value_free(&key_value);if(in.op==BC_DICT_HAS){int dest=in.destination;if(dest<0||(size_t)dest>=p->var_count){value_free(&dict_value);goto stack_error;}r.type=V_BOOL;r.boolean=found>=0;if(p->vars[dest].declared_type==DECL_BOOL||p->vars[dest].declared_type==DECL_DYNAMIC){value_free(&vars[dest]);vars[dest]=r;}else{value_free(&dict_value);goto type_error;}}else{int dest=in.destination;if(dest<0||(size_t)dest>=p->var_count){value_free(&dict_value);goto stack_error;}if(found>=0){if(!value_copy(&r,&dict_value.dict->entries[found].value)){value_free(&dict_value);goto oom;}}else r.type=V_NIL;if((p->vars[dest].declared_type==DECL_NUMBER&&r.type!=V_NUMBER)||(p->vars[dest].declared_type==DECL_WORD&&r.type!=V_STRING)||(p->vars[dest].declared_type==DECL_BOOL&&r.type!=V_BOOL)||(p->vars[dest].declared_type==DECL_LIST&&r.type!=V_LIST)||(p->vars[dest].declared_type==DECL_COLOR&&r.type!=V_STRING)||(p->vars[dest].declared_type==DECL_DICT&&r.type!=V_DICT)||(p->vars[dest].declared_type==DECL_SET&&r.type!=V_SET)){value_free(&r);value_free(&dict_value);goto type_error;}value_free(&vars[dest]);vars[dest]=r;}value_free(&dict_value);break;}
case BC_DICT_REMOVE:{if(sp<2)goto stack_error;key_value=stack[--sp];dict_value=stack[--sp];if(dict_value.type!=V_DICT||!dict_value.dict){value_free(&key_value);value_free(&dict_value);goto type_error;}key=value_text(key_value,&key_length);if(!key){value_free(&key_value);value_free(&dict_value);goto oom;}found=dict_find(dict_value.dict,key);if(found>=0)dict_remove_at(dict_value.dict,(size_t)found);free(key);value_free(&key_value);value_free(&dict_value);break;}
case BC_DICT_COUNT:{if(!sp)goto stack_error;dict_value=stack[--sp];if(dict_value.type!=V_DICT||!dict_value.dict){value_free(&dict_value);goto type_error;}r.type=V_NUMBER;r.number=(double)dict_value.dict->count;value_free(&dict_value);if(!push(stack,&sp,r))goto stack_error;break;}
case BC_SET_ADD:case BC_SET_HAS:{if(sp<2)goto stack_error;key_value=stack[--sp];dict_value=stack[--sp];if(dict_value.type!=V_SET||!dict_value.dict||key_value.type==V_LIST||key_value.type==V_DICT||key_value.type==V_SET){value_free(&key_value);value_free(&dict_value);goto type_error;}key=value_text(key_value,&key_length);if(!key){value_free(&key_value);value_free(&dict_value);goto oom;}found=dict_find(dict_value.dict,key);if(in.op==BC_SET_ADD){if(found<0){vm_value yes={0};yes.type=V_BOOL;yes.boolean=1;if(!dict_store(dict_value.dict,key,&yes)){free(key);value_free(&key_value);value_free(&dict_value);goto oom;}}}else{r.type=V_BOOL;r.boolean=found>=0;if(!push(stack,&sp,r)){free(key);value_free(&key_value);value_free(&dict_value);goto stack_error;}}free(key);value_free(&key_value);value_free(&dict_value);break;}
case BC_SET_COUNT:{if(!sp)goto stack_error;dict_value=stack[--sp];if(dict_value.type!=V_SET||!dict_value.dict){value_free(&dict_value);goto type_error;}r.type=V_NUMBER;r.number=(double)dict_value.dict->count;value_free(&dict_value);if(!push(stack,&sp,r))goto stack_error;break;}
case BC_CALL:{if(in.a<0||(size_t)in.a>=p->function_count)goto stack_error;vm_function *fn=&p->functions[in.a];size_t argc=(size_t)in.number;if(argc!=fn->parameter_count||argc>VM_MAX_VARS||sp<argc||frame_count>=128)goto stack_error;for(size_t ai=0;ai<argc;ai++){int slot=fn->parameters[ai];int type=p->vars[slot].declared_type;int value_type=stack[sp-argc+ai].type;if((type==DECL_NUMBER&&value_type!=V_NUMBER)||(type==DECL_WORD&&value_type!=V_STRING)||(type==DECL_BOOL&&value_type!=V_BOOL)||(type==DECL_LIST&&value_type!=V_LIST)||(type==DECL_COLOR&&value_type!=V_STRING)||(type==DECL_DICT&&value_type!=V_DICT)||(type==DECL_SET&&value_type!=V_SET))goto type_error;}vm_frame *frame=&frames[frame_count];frame->saved_locals=(vm_value*)calloc(fn->local_count?fn->local_count:1,sizeof(vm_value));if(!frame->saved_locals)goto oom;frame->return_pc=pc;frame->function_index=in.a;frame->destination=in.destination;frame->call_line=active_line;frame_count++;for(size_t i=0;i<fn->local_count;i++){int slot=fn->locals[i];if(slot<0||(size_t)slot>=p->var_count||!value_copy(&frame->saved_locals[i],&vars[slot]))goto oom;value_free(&vars[slot]);}vm_value args[VM_MAX_VARS];memset(args,0,sizeof(args));for(size_t i=argc;i>0;i--)args[i-1]=stack[--sp];for(size_t i=0;i<fn->parameter_count;i++){int slot=fn->parameters[i];vars[slot]=args[i];memset(&args[i],0,sizeof(args[i]));}for(size_t i=0;i<argc;i++)value_free(&args[i]);pc=fn->entry;break;}
case BC_RETURN:{if(!frame_count||!sp)goto stack_error;r=stack[--sp];vm_frame *frame=&frames[--frame_count];vm_function *fn=&p->functions[frame->function_index];for(size_t i=0;i<fn->local_count;i++){int slot=fn->locals[i];value_free(&vars[slot]);vars[slot]=frame->saved_locals[i];memset(&frame->saved_locals[i],0,sizeof(vm_value));}free(frame->saved_locals);frame->saved_locals=NULL;while(try_count&&try_frames[try_count-1].frame_depth>frame_count)try_count--;pc=frame->return_pc;if(frame->destination>=0){int slot=frame->destination;if((size_t)slot>=p->var_count||(p->vars[slot].declared_type==DECL_NUMBER&&r.type!=V_NUMBER)||(p->vars[slot].declared_type==DECL_WORD&&r.type!=V_STRING)||(p->vars[slot].declared_type==DECL_BOOL&&r.type!=V_BOOL)||(p->vars[slot].declared_type==DECL_LIST&&r.type!=V_LIST)||(p->vars[slot].declared_type==DECL_COLOR&&r.type!=V_STRING)||(p->vars[slot].declared_type==DECL_DICT&&r.type!=V_DICT)||(p->vars[slot].declared_type==DECL_SET&&r.type!=V_SET)){value_free(&r);goto type_error;}value_free(&vars[slot]);vars[slot]=r;}else if(frame->destination==-1){if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}}else value_free(&r);break;}case BC_JUMP_FALSE_KEEP:case BC_JUMP_TRUE_KEEP:if(!sp)goto stack_error;if((in.op==BC_JUMP_FALSE_KEEP&&!truth(stack[sp-1]))||(in.op==BC_JUMP_TRUE_KEEP&&truth(stack[sp-1]))){value_free(&stack[sp-1]);stack[sp-1].type=V_BOOL;stack[sp-1].boolean=in.op==BC_JUMP_TRUE_KEEP;pc=(size_t)in.a;}else value_free(&stack[--sp]);break;case BC_TO_WORD:{if(!sp)goto stack_error;a=stack[--sp];size_t n=0;r.text=value_text(a,&n);value_free(&a);if(!r.text)goto oom;r.type=V_STRING;r.length=n;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_TO_NUMBER:{if(!sp)goto stack_error;a=stack[--sp];if(!numeric(a,&r.number)){value_free(&a);goto type_error;}value_free(&a);r.type=V_NUMBER;if(!push(stack,&sp,r))goto stack_error;break;}
case BC_TO_BOOL:if(!sp)goto stack_error;a=stack[--sp];r.type=V_BOOL;r.boolean=truth(a);value_free(&a);if(!push(stack,&sp,r))goto stack_error;break;case BC_PUSH_NUM:r.type=V_NUMBER;r.number=in.number;if(!push(stack,&sp,r))goto stack_error;break;case BC_PUSH_BOOL:r.type=V_BOOL;r.boolean=in.a;if(!push(stack,&sp,r))goto stack_error;break;case BC_PUSH_STR:r.type=V_STRING;r.length=p->strings[in.a].length;r.text=slice(p->strings[in.a].text,r.length);if(!r.text)goto oom;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;case BC_LOAD:if(in.a<0||(size_t)in.a>=p->var_count)goto stack_error;r=vars[in.a];if(!value_copy(&r,&vars[in.a]))goto oom;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;case BC_STORE:if(!sp||in.a<0||(size_t)in.a>=p->var_count)goto stack_error;a=stack[--sp];if(p->vars[in.a].declared_type==DECL_NUMBER&&a.type!=V_NUMBER){value_free(&a);goto type_error;}if((p->vars[in.a].declared_type==DECL_WORD||p->vars[in.a].declared_type==DECL_CODE)&&a.type!=V_STRING){value_free(&a);goto type_error;}if(p->vars[in.a].declared_type==DECL_BOOL&&a.type!=V_BOOL){value_free(&a);goto type_error;}if(p->vars[in.a].declared_type==DECL_LIST&&a.type!=V_LIST){value_free(&a);goto type_error;}if(p->vars[in.a].declared_type==DECL_COLOR&&a.type!=V_STRING){value_free(&a);goto type_error;}if(p->vars[in.a].declared_type==DECL_DICT&&a.type!=V_DICT){value_free(&a);goto type_error;}if((p->vars[in.a].declared_type==DECL_SET&&a.type!=V_SET)||(p->vars[in.a].declared_type==DECL_DATAFRAME&&a.type!=V_DATAFRAME)){value_free(&a);goto type_error;}value_free(&vars[in.a]);vars[in.a]=a;break;case BC_POP:if(!sp)goto stack_error;value_free(&stack[--sp]);break;case BC_DEBUG:{if(in.a<0||(size_t)in.a>=p->var_count)goto stack_error;size_t value_length=0;char *rendered=value_text(vars[in.a],&value_length);if(!rendered)goto oom;char *line=NULL;size_t line_length=0,line_capacity=0;bool ok=append_text(&line,&line_length,&line_capacity,p->vars[in.a].name,strlen(p->vars[in.a].name))&&append_text(&line,&line_length,&line_capacity," = ",3)&&append_text(&line,&line_length,&line_capacity,rendered,value_length)&&append_text(&line,&line_length,&line_capacity,"\n",1);free(rendered);if(!ok){free(line);goto oom;}if(io&&io->output)io->output(io->context,line,line_length);free(line);break;}
case BC_SAY_LINE:{if(!sp)goto stack_error;a=stack[--sp];size_t n=0;char *text=value_text(a,&n);value_free(&a);if(!text)goto oom;char *line=(char*)realloc(text,n+2);if(!line){free(text);goto oom;}line[n]='\n';line[n+1]=0;if(io&&io->output)io->output(io->context,line,n+1);free(line);break;}
case BC_SAY:if(!sp)goto stack_error;a=stack[--sp];if(in.a&&io&&io->output)io->output(io->context," ",1);{size_t n=0;char *s=value_text(a,&n);if(!s){value_free(&a);goto oom;}if(io&&io->output)io->output(io->context,s,n);free(s);}value_free(&a);break;case BC_ASK_STACK:{if(!sp)goto stack_error;a=stack[--sp];size_t prompt_length=0;char *prompt=value_text(a,&prompt_length);value_free(&a);if(!prompt)goto oom;if(prompt_length&&prompt[prompt_length-1]!=' '&&prompt[prompt_length-1]!='\n'){char *grown=(char*)realloc(prompt,prompt_length+2);if(!grown){free(prompt);goto oom;}prompt=grown;prompt[prompt_length++]=' ';prompt[prompt_length]=0;}if(io&&io->output)io->output(io->context,prompt,prompt_length);free(prompt);if(in.destination<0||(size_t)in.destination>=p->var_count||(p->vars[in.destination].declared_type!=DECL_DYNAMIC&&p->vars[in.destination].declared_type!=DECL_WORD))goto type_error;if(!io||!io->input)goto input_error;size_t capacity=1024u*1024u;char *buffer=(char*)malloc(capacity+1);if(!buffer)goto oom;size_t written=0;if(!io->input(io->context,"",0,buffer,capacity,&written)||written>capacity){free(buffer);goto input_error;}buffer[written]=0;value_free(&vars[in.destination]);vars[in.destination].type=V_STRING;vars[in.destination].length=written;vars[in.destination].text=buffer;break;}
case BC_ASK:{int sid=(int)in.number;char buffer[4096];size_t n=0;if(in.a<0||(size_t)in.a>=p->var_count||(p->vars[in.a].declared_type!=DECL_DYNAMIC&&p->vars[in.a].declared_type!=DECL_WORD))goto type_error;if(!io||!io->input||!io->input(io->context,p->strings[sid].text,p->strings[sid].length,buffer,sizeof(buffer)-1,&n)||n>=sizeof(buffer))goto input_error;buffer[n]=0;value_free(&vars[in.a]);vars[in.a].type=V_STRING;vars[in.a].text=slice(buffer,n);vars[in.a].length=n;if(!vars[in.a].text)goto oom;break;}case BC_JUMP:pc=(size_t)in.a;while(try_count&&(pc<try_frames[try_count-1].start_pc||pc>=try_frames[try_count-1].end_pc))try_count--;break;case BC_JUMP_FALSE:if(!sp)goto stack_error;a=stack[--sp];if(!truth(a))pc=(size_t)in.a;value_free(&a);break;case BC_NOT:case BC_NEG:case BC_SQRT:if(!sp)goto stack_error;a=stack[--sp];if(in.op==BC_NOT){r.type=V_BOOL;r.boolean=!truth(a);}else{if(!numeric(a,&x)){value_free(&a);goto type_error;}r.type=V_NUMBER;r.number=in.op==BC_NEG?-x:sqrt(x);}value_free(&a);if(r.type==V_NUMBER&&!isfinite(r.number)){value_free(&r);goto nonfinite;}if(!push(stack,&sp,r))goto stack_error;break;default:if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];r.type=V_NUMBER;if(in.op==BC_ADD&&(a.type==V_STRING||b.type==V_STRING)){size_t an,bn;char *as=value_text(a,&an),*bs=value_text(b,&bn);if(an>SIZE_MAX-bn-1){free(as);free(bs);value_free(&a);value_free(&b);goto oom;}r.text=(char*)malloc(an+bn+1);if(!as||!bs||!r.text){free(as);free(bs);free(r.text);value_free(&a);value_free(&b);goto oom;}memcpy(r.text,as,an);memcpy(r.text+an,bs,bn);r.text[an+bn]=0;r.length=an+bn;r.type=V_STRING;free(as);free(bs);}else if(in.op==BC_EQ||in.op==BC_NE){bool eq;if(a.type==V_STRING&&b.type==V_STRING)eq=a.length==b.length&&!memcmp(a.text,b.text,a.length);else if(numeric(a,&x)&&numeric(b,&y))eq=x==y;else if(a.type!=b.type)eq=false;else if(a.type==V_LIST)eq=a.list==b.list;else if(a.type==V_DICT||a.type==V_SET)eq=a.dict==b.dict;else if(a.type==V_NIL)eq=true;else eq=truth(a)==truth(b);r.type=V_BOOL;r.boolean=in.op==BC_EQ?eq:!eq;}else{if(in.op==BC_AND||in.op==BC_OR){r.type=V_BOOL;r.boolean=in.op==BC_AND?(truth(a)&&truth(b)):(truth(a)||truth(b));}else{if(!numeric(a,&x)||!numeric(b,&y)){value_free(&a);value_free(&b);goto type_error;}switch(in.op){case BC_ADD:r.number=x+y;break;case BC_SUB:r.number=x-y;break;case BC_MUL:r.number=x*y;break;case BC_DIV:if(y==0){value_free(&a);value_free(&b);goto divzero;}r.number=x/y;break;case BC_MOD:if(y==0){value_free(&a);value_free(&b);goto divzero;}r.number=fmod(x,y);break;case BC_POW:r.number=pow(x,y);break;case BC_LT:r.type=V_BOOL;r.boolean=x<y;break;case BC_LE:r.type=V_BOOL;r.boolean=x<=y;break;case BC_GT:r.type=V_BOOL;r.boolean=x>y;break;case BC_GE:r.type=V_BOOL;r.boolean=x>=y;break;case BC_AND:r.type=V_BOOL;r.boolean=truth(a)&&truth(b);break;case BC_OR:r.type=V_BOOL;r.boolean=truth(a)||truth(b);break;default:value_free(&a);value_free(&b);goto type_error;}}}value_free(&a);value_free(&b);if(r.type==V_NUMBER&&!isfinite(r.number)){value_free(&r);goto nonfinite;}if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}}
success:
    if(!shared_state){vm_ai_registry_destroy(&state->ai_registry);vm_pixel_registry_destroy(&state->pixel_registry);vm_db_destroy(&state->database);}
    if(parent_program&&parent_vars){for(size_t i=0;i<p->var_count;i++)if(p->vars[i].owner_function<0){for(size_t j=0;j<parent_program->var_count;j++)if(parent_program->vars[j].owner_function<0&&strcmp(p->vars[i].name,parent_program->vars[j].name)==0){vm_value value=vars[i];int type=parent_program->vars[j].declared_type;bool valid=type==DECL_DYNAMIC||(type==DECL_NUMBER&&value.type==V_NUMBER)||((type==DECL_WORD||type==DECL_CODE)&&value.type==V_STRING)||(type==DECL_BOOL&&value.type==V_BOOL)||(type==DECL_LIST&&value.type==V_LIST)||(type==DECL_COLOR&&value.type==V_STRING)||(type==DECL_DICT&&value.type==V_DICT)||(type==DECL_SET&&value.type==V_SET)||(type==DECL_DATAFRAME&&value.type==V_DATAFRAME);if(!valid){trg_diagnostic_set(d,TRG_ERROR_TYPE,"TRGVM",active_line,1,"dynamic code changed a variable to an incompatible type");goto raise_error;}vm_value copied={0};if(!value_copy(&copied,&value))goto oom;value_free(&parent_vars[j]);parent_vars[j]=copied;break;}}}
    for(size_t f=0;f<frame_count;f++){if(frames[f].saved_locals){vm_function *fn=&p->functions[frames[f].function_index];for(size_t j=0;j<fn->local_count;j++)value_free(&frames[f].saved_locals[j]);free(frames[f].saved_locals);}}
    for(size_t i=0;i<VM_MAX_VARS;i++) value_free(&vars[i]);
    while(sp) value_free(&stack[--sp]);
    return true;
stack_error:trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"bytecode stack underflow or overflow");goto raise_error;
type_error:trg_diagnostic_set(d,TRG_ERROR_TYPE,"TRGVM",active_line,1,"value cannot be used with this operator");goto raise_error;
assertion_error:trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"TRG assertion failed");goto raise_error;
bounds_error:trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"list index is outside the valid range");goto raise_error;
divzero:trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"division by zero");goto raise_error;
nonfinite:trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"numeric result is not finite");goto raise_error;
input_error:trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"ask requires a working input callback");goto raise_error;
raise_error:runtime_error_count++;if(try_count){vm_try_frame handler=try_frames[--try_count];while(frame_count>handler.frame_depth){vm_frame *active=&frames[--frame_count];vm_function *fn=&p->functions[active->function_index];for(size_t j=0;j<fn->local_count;j++){int slot=fn->locals[j];value_free(&vars[slot]);vars[slot]=active->saved_locals[j];memset(&active->saved_locals[j],0,sizeof(vm_value));}free(active->saved_locals);active->saved_locals=NULL;}while(sp>handler.stack_depth)value_free(&stack[--sp]);if(handler.error_slot>=0&&(size_t)handler.error_slot<p->var_count){value_free(&vars[handler.error_slot]);vars[handler.error_slot].type=V_STRING;vars[handler.error_slot].length=strlen(d->message);vars[handler.error_slot].text=slice(d->message,vars[handler.error_slot].length);if(!vars[handler.error_slot].text)goto cleanup;}pc=handler.handler_pc;trg_diagnostic_clear(d);if(pc>=p->code_count)goto success;goto execute_next;}goto cleanup;
oom:trg_diagnostic_set(d,TRG_ERROR_OUT_OF_MEMORY,"TRGVM",active_line,1,"out of memory");
cleanup:if(!shared_state){vm_ai_registry_destroy(&state->ai_registry);vm_pixel_registry_destroy(&state->pixel_registry);vm_db_destroy(&state->database);}for(size_t f=0;f<frame_count;f++){if(frames[f].saved_locals){vm_function *fn=&p->functions[frames[f].function_index];for(size_t j=0;j<fn->local_count;j++)value_free(&frames[f].saved_locals[j]);free(frames[f].saved_locals);}}for(size_t i=0;i<VM_MAX_VARS;i++)value_free(&vars[i]);while(sp)value_free(&stack[--sp]);return false;}
bool trg_vm_run(const trg_vm_program *p,const trg_vm_io *io,trg_diagnostic *d){return vm_run_internal(p,io,d,NULL,NULL,0,NULL);}
)return pattern[1]==0&&*text==0;if(!*pattern){*match_length=0;return true;}
 const char *after=pattern;size_t atom_size=0;bool first=vm_regex_class_match(&after,(unsigned char)*text,&atom_size);
 if(!*text)first=false;char quant=*after;if(quant=='*'||quant=='+'||quant=='?'){
  size_t max=0;const char *scan=text;while(*scan&&vm_regex_class_match(&(const char*){pattern},(unsigned char)*scan,&atom_size)){max++;scan++;if(quant=='?')break;if(max>4096)break;}
  size_t min=quant=='+'?1:0;if(max<min)return false;
  for(size_t n=max+1;n-->min;){size_t tail=0;if(vm_regex_here(text+n,after+1,&tail,budget)){*match_length=n+tail;return true;}}
  return false;
 }
 if(!first)return false;size_t tail=0;if(vm_regex_here(text+1,after,&tail,budget)){*match_length=1+tail;return true;}return false;
}
static bool vm_regex_search(const char *text,const char *pattern,size_t *position,size_t *length){
 if(!text||!pattern)return false;size_t budget=100000;
 bool anchored=*pattern=='^';if(anchored)pattern++;
 for(size_t i=0;;i++){size_t matched=0;if(vm_regex_here(text+i,pattern,&matched,&budget)){*position=i;*length=matched;return true;}if(anchored||!text[i])break;}
 return false;
}
static bool vm_regex_command(const char *source,const trg_vm_host_api *host){
 char *line=slice(source,strlen(source));if(!line)return false;char *cursor=line;char *root=vm_regex_next(&cursor),*op=vm_regex_next(&cursor),*textarg=vm_regex_next(&cursor),*pattern=vm_regex_next(&cursor),*extra=NULL,*dest=NULL;bool ok=false;
 if(!root||strcmp(root,"regex")||!op||!textarg||!pattern)goto done;
 if(strcmp(op,"replace")==0){extra=vm_regex_next(&cursor);dest=vm_regex_next(&cursor);}else dest=vm_regex_next(&cursor);
 if(!dest)goto done;
 trg_vm_host_value input={0};char *input_text=NULL;size_t input_length=0;
 if(textarg[0]=='char *name;uint32_t *pixels;size_t width,height;bool visible;} vm_pixel_buffer;
typedef struct vm_pixel_registry {vm_pixel_buffer *items;size_t count,capacity;} vm_pixel_registry;
static void vm_pixel_registry_destroy(vm_pixel_registry *registry){if(!registry)return;for(size_t i=0;i<registry->count;i++){free(registry->items[i].name);free(registry->items[i].pixels);}free(registry->items);memset(registry,0,sizeof(*registry));}
static vm_pixel_buffer *vm_pixel_find(vm_pixel_registry *registry,const char *name){for(size_t i=0;i<registry->count;i++)if(strcmp(registry->items[i].name,name)==0)return &registry->items[i];return NULL;}
static bool vm_pixel_number(const char *text,long long *value){if(!text||!*text)return false;char *end=NULL;errno=0;long long n=strtoll(text,&end,0);if(errno==ERANGE||!end||*end)return false;*value=n;return true;}
static bool vm_pixel_color(const char *text,uint32_t *value){if(!text)return false;char *end=NULL;errno=0;unsigned long n;if(*text=='#'){text++;if(strlen(text)!=8)return false;n=strtoul(text,&end,16);}else n=strtoul(text,&end,0);if(errno||!end||*end||n>UINT32_MAX)return false;*value=(uint32_t)n;return true;}
static bool vm_pixel_set_output(const trg_vm_host_api *host,const char *name,double number){trg_vm_host_value value={0};value.kind=TRG_VM_HOST_NUMBER;value.number=number;return host&&host->set&&host->set(host->context,name,strlen(name),&value);}
static bool vm_pixel_command(vm_pixel_registry *registry,const char *source,const trg_vm_host_api *host,trg_vm_pixel_present_fn present,void *context){
 char *line=slice(source,strlen(source));if(!line)return false;char *cursor=line;char *root=vm_ai_next(&cursor),*op=vm_ai_next(&cursor),*name=vm_ai_next(&cursor);bool ok=false;
 if(!root||strcmp(root,"pixel_buffer")||!op||!name){free(line);return false;}
 vm_pixel_buffer *buffer=vm_pixel_find(registry,name);
 if(strcmp(op,"create")==0){
  char *wtext=vm_ai_next(&cursor),*htext=vm_ai_next(&cursor),*initial=vm_ai_next(&cursor);long long w=0,h=0;uint32_t background=0;bool color_ok=!initial||vm_pixel_color(initial,&background);
  if(wtext&&htext&&color_ok&&vm_pixel_number(wtext,&w)&&vm_pixel_number(htext,&h)&&w>0&&h>0&&w<=4096&&h<=4096&&(uint64_t)w*(uint64_t)h<=16777216u&&!buffer&&registry->count<64&&grow((void**)&registry->items,&registry->capacity,registry->count,sizeof(*registry->items))){
   size_t pixel_count=(size_t)w*(size_t)h;uint32_t *pixels=(uint32_t*)malloc(pixel_count*sizeof(uint32_t));char *copy=slice(name,strlen(name));
   if(pixels&&copy){for(size_t i=0;i<pixel_count;i++)pixels[i]=background;buffer=&registry->items[registry->count++];*buffer=(vm_pixel_buffer){copy,pixels,(size_t)w,(size_t)h,true};ok=true;}else{free(pixels);free(copy);}
  }
 }else if(buffer&&strcmp(op,"address")==0){
  char *xtext=vm_ai_next(&cursor),*ytext=vm_ai_next(&cursor),*dest=vm_ai_next(&cursor);long long x=0,y=0;
  if(xtext&&ytext&&dest&&vm_pixel_number(xtext,&x)&&vm_pixel_number(ytext,&y)&&x>=0&&y>=0&&(uint64_t)x<buffer->width&&(uint64_t)y<buffer->height)ok=vm_pixel_set_output(host,dest,(double)((size_t)y*buffer->width+(size_t)x));
 }else if(buffer&&strcmp(op,"row")==0){
  char *ytext=vm_ai_next(&cursor),*dest=vm_ai_next(&cursor);long long y=0;
  if(ytext&&dest&&vm_pixel_number(ytext,&y)&&y>=0&&(uint64_t)y<buffer->height)ok=vm_pixel_set_output(host,dest,(double)((size_t)y*buffer->width));
 }else if(buffer&&(strcmp(op,"read")==0||strcmp(op,"write")==0)){
  char *atext=vm_ai_next(&cursor),*value=vm_ai_next(&cursor);long long address=0;
  if(atext&&value&&vm_pixel_number(atext,&address)&&address>=0&&(uint64_t)address<buffer->width*buffer->height){
   if(strcmp(op,"read")==0){ok=vm_pixel_set_output(host,value,(double)buffer->pixels[address]);}
   else{uint32_t color=0;if(vm_pixel_color(value,&color)){buffer->pixels[address]=color;ok=true;}}
  }
 }else if(buffer&&(strcmp(op,"get")==0||strcmp(op,"set")==0)){
  char *xtext=vm_ai_next(&cursor),*ytext=vm_ai_next(&cursor),*value=vm_ai_next(&cursor);long long x=0,y=0;
  if(xtext&&ytext&&value&&vm_pixel_number(xtext,&x)&&vm_pixel_number(ytext,&y)&&x>=0&&y>=0&&(uint64_t)x<buffer->width&&(uint64_t)y<buffer->height){
   size_t address=(size_t)y*buffer->width+(size_t)x;
   if(strcmp(op,"get")==0)ok=vm_pixel_set_output(host,value,(double)buffer->pixels[address]);
   else{uint32_t color=0;if(vm_pixel_color(value,&color)){buffer->pixels[address]=color;ok=true;}}
  }
 }else if(buffer&&strcmp(op,"fill")==0){
  char *xtext=vm_ai_next(&cursor),*ytext=vm_ai_next(&cursor),*wtext=vm_ai_next(&cursor),*htext=vm_ai_next(&cursor),*color_text=vm_ai_next(&cursor);long long x=0,y=0,w=0,h=0;uint32_t color=0;
  if(xtext&&ytext&&wtext&&htext&&color_text&&vm_pixel_number(xtext,&x)&&vm_pixel_number(ytext,&y)&&vm_pixel_number(wtext,&w)&&vm_pixel_number(htext,&h)&&vm_pixel_color(color_text,&color)&&x>=0&&y>=0&&w>0&&h>0&&(uint64_t)x+(uint64_t)w<=buffer->width&&(uint64_t)y+(uint64_t)h<=buffer->height){
   for(long long row=0;row<h;row++)for(long long col=0;col<w;col++)buffer->pixels[((size_t)y+(size_t)row)*buffer->width+(size_t)x+(size_t)col]=color;ok=true;
  }
 }else if(buffer&&strcmp(op,"line")==0){
  char *x0t=vm_ai_next(&cursor),*y0t=vm_ai_next(&cursor),*x1t=vm_ai_next(&cursor),*y1t=vm_ai_next(&cursor),*ct=vm_ai_next(&cursor);long long x0=0,y0=0,x1=0,y1=0;uint32_t color=0;
  if(x0t&&y0t&&x1t&&y1t&&ct&&vm_pixel_number(x0t,&x0)&&vm_pixel_number(y0t,&y0)&&vm_pixel_number(x1t,&x1)&&vm_pixel_number(y1t,&y1)&&vm_pixel_color(ct,&color)&&x0>=0&&y0>=0&&x1>=0&&y1>=0&&(uint64_t)x0<buffer->width&&(uint64_t)x1<buffer->width&&(uint64_t)y0<buffer->height&&(uint64_t)y1<buffer->height){
   long long dx=llabs(x1-x0),sx=x0<x1?1:-1,dy=-llabs(y1-y0),sy=y0<y1?1:-1,err=dx+dy;
   for(;;){buffer->pixels[(size_t)y0*buffer->width+(size_t)x0]=color;if(x0==x1&&y0==y1)break;long long twice=2*err;if(twice>=dy){err+=dy;x0+=sx;}if(twice<=dx){err+=dx;y0+=sy;}}ok=true;
  }
 }else if(buffer&&strcmp(op,"clear")==0){
  char *ct=vm_ai_next(&cursor);uint32_t color=0;if(ct&&vm_pixel_color(ct,&color)){for(size_t i=0;i<buffer->width*buffer->height;i++)buffer->pixels[i]=color;ok=true;}
 }else if(buffer&&(strcmp(op,"hide")==0||strcmp(op,"show")==0)){buffer->visible=strcmp(op,"show")==0;if(present)present(context,buffer->name,buffer->width,buffer->height,buffer->pixels,buffer->visible);ok=true;}
 else if(buffer&&strcmp(op,"present")==0){if(present)present(context,buffer->name,buffer->width,buffer->height,buffer->pixels,buffer->visible);ok=true;}
 free(line);return ok;
}
static bool vm_ai_command(vm_ai_registry *registry,const char *source,const trg_vm_host_api *host){
    if(!registry||!registry->loaded)return false;
    char *line=slice(source,strlen(source));if(!line)return false;char *cursor=line;char *root=vm_ai_next(&cursor),*op=vm_ai_next(&cursor);bool ok=false;
    if(!root||strcmp(root,"ai")!=0||!op){free(line);return false;}
    if(strcmp(op,"network")==0||strcmp(op,"create")==0){
        char *name=vm_ai_next(&cursor),*shape=vm_ai_next(&cursor);double *sizes_d=NULL;size_t count=0;size_t sizes[6]={0};
        if(name&&shape&&vm_ai_parse_vector(shape,&sizes_d,&count)){
            if(strcmp(op,"create")==0){if(count==1&&sizes_d[0]>=1&&sizes_d[0]<=64){sizes[0]=(size_t)sizes_d[0];sizes[1]=1;count=2;}else count=0;}
            else if(count>=2&&count<=6){for(size_t i=0;i<count;i++)if(sizes_d[i]<1||sizes_d[i]>64||floor(sizes_d[i])!=sizes_d[i])count=0;else sizes[i]=(size_t)sizes_d[i];}
            if(count)ok=vm_ai_create(registry,name,sizes,count);
        }free(sizes_d);
    }else if(strcmp(op,"teach")==0){
        char *name=vm_ai_next(&cursor),*vector=vm_ai_next(&cursor),*target=vm_ai_next(&cursor);vm_ai_model *m=name?vm_ai_find(registry,name):NULL;double *inputs=NULL;size_t count=0;
        if(m&&m->example_count<10000&&vector&&target&&vm_ai_parse_vector(vector,&inputs,&count)&&count==m->sizes[0]){char *end=NULL;errno=0;double expected=strtod(target,&end);if(end&&!*end&&errno!=ERANGE&&isfinite(expected)&&(expected==0.0||expected==1.0)&&grow((void**)&m->examples,&m->example_capacity,m->example_count,sizeof(*m->examples))){m->examples[m->example_count++]=(vm_ai_example){inputs,expected};inputs=NULL;ok=true;}}
        free(inputs);
    }else if(strcmp(op,"train")==0){
        char *name=vm_ai_next(&cursor),*epochs_text=vm_ai_next(&cursor),*rate_text=vm_ai_next(&cursor);vm_ai_model *m=name?vm_ai_find(registry,name):NULL;
        if(m&&epochs_text){char *end=NULL;errno=0;double epochs=strtod(epochs_text,&end);double rate=0.4;if(end&&!*end&&errno!=ERANGE&&epochs>=1&&epochs<=1000000&&floor(epochs)==epochs){if(rate_text){errno=0;rate=strtod(rate_text,&end);if(!end||*end||errno==ERANGE)rate=-1;}ok=vm_ai_train(m,(size_t)epochs,rate);}}
    }else if(strcmp(op,"predict")==0||strcmp(op,"classify")==0){
        char *name=vm_ai_next(&cursor),*vector=vm_ai_next(&cursor),*destination=vm_ai_next(&cursor);vm_ai_model *m=name?vm_ai_find(registry,name):NULL;double *inputs=NULL;size_t count=0;double prediction=0;
        if(m&&vector&&destination&&vm_ai_parse_vector(vector,&inputs,&count)&&count==m->sizes[0]&&vm_ai_predict(m,inputs,&prediction,NULL)){if(strcmp(op,"predict")==0)ok=vm_ai_set_number(host,destination,prediction);else ok=vm_ai_set_bool(host,destination,prediction>=0.5);}free(inputs);
    }else if(strcmp(op,"evaluate")==0){
        char *name=vm_ai_next(&cursor),*accuracy_name=vm_ai_next(&cursor),*mse_name=vm_ai_next(&cursor);vm_ai_model *m=name?vm_ai_find(registry,name):NULL;
        if(m&&m->example_count&&accuracy_name&&mse_name){double correct=0,mse=0;for(size_t i=0;i<m->example_count;i++){double prediction=0;if(!vm_ai_predict(m,m->examples[i].inputs,&prediction,NULL)){mse=-1;break;}double delta=prediction-m->examples[i].expected;mse+=delta*delta;if((prediction>=0.5)==(m->examples[i].expected>=0.5))correct++;}if(mse>=0)ok=vm_ai_set_number(host,accuracy_name,correct/(double)m->example_count)&&vm_ai_set_number(host,mse_name,mse/(double)m->example_count);}
    }else if(strcmp(op,"save")==0){
        char *name=vm_ai_next(&cursor),*path=vm_command_next(&cursor);vm_ai_model *m=name?vm_ai_find(registry,name):NULL;
        if(m&&path){char *safe_path=vm_project_path(path);if(safe_path){FILE *f=fopen(safe_path,"wb");if(f){const char magic[8]={'T','R','G','A','I','0','0','1'};ok=fwrite(magic,1,8,f)==8&&vm_ai_write_u32(f,(uint32_t)m->layer_count);for(size_t l=0;ok&&l<m->layer_count;l++)ok=vm_ai_write_u32(f,(uint32_t)m->sizes[l]);for(size_t l=1;ok&&l<m->layer_count;l++){size_t n=m->sizes[l]*m->sizes[l-1];for(size_t j=0;ok&&j<n;j++)ok=vm_ai_write_f64(f,m->weights[l][j]);for(size_t j=0;ok&&j<m->sizes[l];j++)ok=vm_ai_write_f64(f,m->biases[l][j]);}if(fclose(f)!=0)ok=false;}free(safe_path);}}
    }else if(strcmp(op,"load")==0){
        char *path=vm_command_next(&cursor),*name=vm_ai_next(&cursor);if(path&&name){char *safe_path=vm_project_path(path);if(safe_path){FILE *f=fopen(safe_path,"rb");if(f){char magic[8];uint32_t layers=0;size_t sizes[6]={0};bool read_ok=fread(magic,1,8,f)==8&&memcmp(magic,"TRGAI001",8)==0&&vm_ai_read_u32(f,&layers)&&layers>=2&&layers<=6;for(size_t l=0;read_ok&&l<layers;l++){uint32_t size=0;read_ok=vm_ai_read_u32(f,&size)&&size>=1&&size<=64;sizes[l]=(size_t)size;}read_ok=read_ok&&sizes[layers-1]==1;vm_ai_model *m=NULL;if(read_ok){read_ok=vm_ai_create(registry,name,sizes,layers);if(read_ok)m=vm_ai_find(registry,name);}if(m){for(size_t l=1;l<layers;l++){size_t n=sizes[l]*sizes[l-1];for(size_t j=0;read_ok&&j<n;j++)read_ok=vm_ai_read_f64(f,&m->weights[l][j]);for(size_t j=0;read_ok&&j<sizes[l];j++)read_ok=vm_ai_read_f64(f,&m->biases[l][j]);}if(fgetc(f)!=EOF)read_ok=false;if(!read_ok){vm_ai_model_destroy(m);registry->count--;}}ok=read_ok;(void)fclose(f);}free(safe_path);}}
    }
    free(line);return ok;
}

static bool vm_run_internal(const trg_vm_program *p,const trg_vm_io *io,trg_diagnostic *d,const trg_vm_program *parent_program,vm_value *parent_vars,unsigned depth,vm_runtime_state *shared_state){if(!p||!d)return false;trg_diagnostic_clear(d);if(depth>16){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",1,1,"dynamic code recursion limit exceeded");return false;}vm_runtime_state local_state={0};vm_runtime_state *state=shared_state?shared_state:&local_state;vm_value vars[VM_MAX_VARS]={0},stack[VM_MAX_STACK];size_t sp=0,active_line=1,steps=0,runtime_error_count=0;vm_frame frames[128];size_t frame_count=0;vm_try_frame try_frames[128];size_t try_count=0;memset(frames,0,sizeof(frames));memset(try_frames,0,sizeof(try_frames));for(size_t i=0;i<p->var_count;i++){if(p->vars[i].declared_type==DECL_NUMBER){vars[i].type=V_NUMBER;vars[i].number=0;}else if(p->vars[i].declared_type==DECL_WORD||p->vars[i].declared_type==DECL_CODE){vars[i].type=V_STRING;vars[i].text=slice("",0);if(!vars[i].text)goto oom;vars[i].length=0;}else if(p->vars[i].declared_type==DECL_BOOL){vars[i].type=V_BOOL;vars[i].boolean=0;}}if(parent_program&&parent_vars){for(size_t i=0;i<p->var_count;i++)if(p->vars[i].owner_function<0){for(size_t j=0;j<parent_program->var_count;j++)if(parent_program->vars[j].owner_function<0&&strcmp(p->vars[i].name,parent_program->vars[j].name)==0){value_free(&vars[i]);if(!value_copy(&vars[i],&parent_vars[j]))goto oom;break;}}}
size_t pc=0;while(pc<p->code_count){execute_next: if(++steps>10000000u){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"instruction execution limit exceeded");goto cleanup;}vm_ins in=p->code[pc++];active_line=in.line;vm_value a,b,r={0},key_value={0},dict_value={0};char *key=NULL;size_t key_length=0;int found=-1;double x,y;switch(in.op){case BC_HALT:goto success;case BC_MAKE_DATAFRAME:{vm_dataframe *table=(vm_dataframe*)calloc(1,sizeof(*table));if(!table)goto oom;table->references=1;r.type=V_DATAFRAME;r.dataframe=table;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_EXEC_CODE:{if(!sp)goto stack_error;a=stack[--sp];if(a.type!=V_STRING){value_free(&a);goto type_error;}char *combined=NULL;size_t combined_length=0,combined_capacity=0;for(size_t i=0;i<p->var_count;i++)if(p->vars[i].owner_function<0){if(!append_text(&combined,&combined_length,&combined_capacity,vm_decl_type_name(p->vars[i].declared_type),strlen(vm_decl_type_name(p->vars[i].declared_type)))||!append_text(&combined,&combined_length,&combined_capacity," ",1)||!append_text(&combined,&combined_length,&combined_capacity,p->vars[i].name,strlen(p->vars[i].name))||!append_text(&combined,&combined_length,&combined_capacity,"\n",1)){free(combined);value_free(&a);goto oom;}}if(!append_text(&combined,&combined_length,&combined_capacity,a.text,a.length)){free(combined);value_free(&a);goto oom;}value_free(&a);trg_vm_program *dynamic_program=NULL;if(!trg_vm_compile(combined,combined_length,"dynamic-code",&dynamic_program,d)){free(combined);goto raise_error;}free(combined);bool dynamic_ok=vm_run_internal(dynamic_program,io,d,p,vars,depth+1,state);trg_vm_program_destroy(dynamic_program);if(!dynamic_ok)goto raise_error;break;}
case BC_FILE_READ:{if(!sp)goto stack_error;a=stack[--sp];size_t path_n=0;char *path=value_text(a,&path_n);value_free(&a);if(!path)goto oom;char *safe_path=vm_project_path(path);free(path);path=safe_path;if(!path){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file path must remain inside the project directory");goto raise_error;}FILE *file=fopen(path,"rb");if(!file){free(path);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"cannot open file for reading");goto raise_error;}if(fseek(file,0,SEEK_END)!=0){fclose(file);free(path);goto type_error;}long size=ftell(file);if(size<0||size>64L*1024L*1024L||fseek(file,0,SEEK_SET)!=0){fclose(file);free(path);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file exceeds the 64 MiB read limit");goto raise_error;}r.type=V_STRING;r.length=(size_t)size;r.text=(char*)malloc(r.length+1);if(!r.text){fclose(file);free(path);goto oom;}if(r.length&&fread(r.text,1,r.length,file)!=r.length){fclose(file);free(path);value_free(&r);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"failed reading file");goto raise_error;}r.text[r.length]=0;fclose(file);free(path);if(in.destination<0||(size_t)in.destination>=p->var_count){value_free(&r);goto stack_error;}if(p->vars[in.destination].declared_type!=DECL_DYNAMIC&&p->vars[in.destination].declared_type!=DECL_WORD){value_free(&r);goto type_error;}value_free(&vars[in.destination]);vars[in.destination]=r;break;}
case BC_FILE_WRITE:case BC_FILE_APPEND:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];size_t path_n=0,data_n=0;char *path=value_text(a,&path_n),*data=value_text(b,&data_n);value_free(&a);value_free(&b);if(!path||!data){free(path);free(data);goto oom;}char *safe_path=vm_project_path(path);free(path);path=safe_path;if(!path){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file path must remain inside the project directory");goto raise_error;}FILE *file=fopen(path,in.op==BC_FILE_WRITE?"wb":"ab");if(!file){free(path);free(data);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"cannot open file for writing");goto raise_error;}bool wrote=!data_n||fwrite(data,1,data_n,file)==data_n;int close_status=fclose(file);bool ok=wrote&&close_status==0;free(path);free(data);if(!ok){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"failed writing file");goto raise_error;}break;}
case BC_FILE_EXISTS:case BC_FILE_SIZE:{if(!sp)goto stack_error;a=stack[--sp];size_t path_n=0;char *path=value_text(a,&path_n);value_free(&a);if(!path)goto oom;char *safe_path=vm_project_path(path);free(path);path=safe_path;if(!path){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file path must remain inside the project directory");goto raise_error;}FILE *file=fopen(path,"rb");if(in.op==BC_FILE_EXISTS){r.type=V_BOOL;r.boolean=file!=NULL;if(file)fclose(file);}else{if(!file){free(path);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"cannot open file to measure size");goto raise_error;}if(fseek(file,0,SEEK_END)!=0){fclose(file);free(path);goto type_error;}long size=ftell(file);fclose(file);if(size<0){free(path);goto type_error;}r.type=V_NUMBER;r.number=(double)size;}free(path);if(in.destination<0||(size_t)in.destination>=p->var_count){value_free(&r);goto stack_error;}if(p->vars[in.destination].declared_type!=DECL_DYNAMIC&&(in.op==BC_FILE_EXISTS?p->vars[in.destination].declared_type!=DECL_BOOL:p->vars[in.destination].declared_type!=DECL_NUMBER)){value_free(&r);goto type_error;}value_free(&vars[in.destination]);vars[in.destination]=r;break;}
case BC_FILE_LIST:{if(!sp)goto stack_error;a=stack[--sp];size_t path_n=0;char *path=value_text(a,&path_n);value_free(&a);if(!path)goto oom;char *safe_path=vm_project_path(path);free(path);path=safe_path;if(!path){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file path must remain inside the project directory");goto raise_error;}vm_list *list=(vm_list*)calloc(1,sizeof(*list));if(!list){free(path);goto oom;}list->references=1;bool ok=true;
#ifdef _WIN32
size_t pattern_length=strlen(path);char *pattern=(char*)malloc(pattern_length+3);if(!pattern){free(path);r.type=V_LIST;r.list=list;value_free(&r);goto oom;}snprintf(pattern,pattern_length+3,"%s\\*",path);struct _finddata_t entry;intptr_t handle=_findfirst(pattern,&entry);free(pattern);if(handle==-1)ok=false;else{do{if(strcmp(entry.name,".")&&strcmp(entry.name,"..")){if(list->count>=100000||!grow((void**)&list->items,&list->capacity,list->count,sizeof(vm_value))){ok=false;break;}vm_value value={0};value.type=V_STRING;value.length=strlen(entry.name);value.text=slice(entry.name,value.length);if(!value.text){ok=false;break;}list->items[list->count++]=value;}}while(_findnext(handle,&entry)==0);_findclose(handle);}
#else
DIR *directory=opendir(path);if(!directory)ok=false;else{struct dirent *entry;while((entry=readdir(directory))!=NULL){if(strcmp(entry->d_name,".")&&strcmp(entry->d_name,"..")){if(list->count>=100000||!grow((void**)&list->items,&list->capacity,list->count,sizeof(vm_value))){ok=false;break;}vm_value value={0};value.type=V_STRING;value.length=strlen(entry->d_name);value.text=slice(entry->d_name,value.length);if(!value.text){ok=false;break;}list->items[list->count++]=value;}}closedir(directory);}
#endif
free(path);if(!ok){r.type=V_LIST;r.list=list;value_free(&r);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"unable to list directory");goto raise_error;}r.type=V_LIST;r.list=list;if(in.destination<0||(size_t)in.destination>=p->var_count){value_free(&r);goto stack_error;}if(p->vars[in.destination].declared_type!=DECL_DYNAMIC&&p->vars[in.destination].declared_type!=DECL_LIST){value_free(&r);goto type_error;}value_free(&vars[in.destination]);vars[in.destination]=r;break;}
case BC_FILE_IS_DIRECTORY:{if(!sp)goto stack_error;a=stack[--sp];size_t path_n=0;char *path=value_text(a,&path_n);value_free(&a);if(!path)goto oom;char *safe_path=vm_project_path(path);free(path);path=safe_path;if(!path){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file path must remain inside the project directory");goto raise_error;}struct stat info;r.type=V_BOOL;
#ifdef _WIN32
r.boolean=stat(path,&info)==0&&((info.st_mode&_S_IFMT)==_S_IFDIR);
#else
r.boolean=stat(path,&info)==0&&((info.st_mode&S_IFMT)==S_IFDIR);
#endif
free(path);if(in.destination<0||(size_t)in.destination>=p->var_count){value_free(&r);goto stack_error;}if(p->vars[in.destination].declared_type!=DECL_DYNAMIC&&p->vars[in.destination].declared_type!=DECL_BOOL){value_free(&r);goto type_error;}value_free(&vars[in.destination]);vars[in.destination]=r;break;}
case BC_FILE_MKDIR:case BC_FILE_RMDIR:{if(!sp)goto stack_error;a=stack[--sp];size_t path_n=0;char *path=value_text(a,&path_n);value_free(&a);if(!path)goto oom;char *safe_path=vm_project_path(path);free(path);path=safe_path;if(!path){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file path must remain inside the project directory");goto raise_error;}
#ifdef _WIN32
int result=in.op==BC_FILE_MKDIR?_mkdir(path):_rmdir(path);
#else
int result=in.op==BC_FILE_MKDIR?mkdir(path,0777):rmdir(path);
#endif
free(path);if(result!=0){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,in.op==BC_FILE_MKDIR?"unable to create directory":"unable to remove directory");goto raise_error;}break;}
case BC_FILE_DELETE:{if(!sp)goto stack_error;a=stack[--sp];size_t path_n=0;char *path=value_text(a,&path_n);value_free(&a);if(!path)goto oom;char *safe_path=vm_project_path(path);free(path);path=safe_path;if(!path){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file path must remain inside the project directory");goto raise_error;}bool ok=remove(path)==0;free(path);if(!ok){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"unable to delete file");goto raise_error;}break;}
case BC_FILE_COPY:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];size_t n=0;char *source=value_text(a,&n),*destination=value_text(b,&n);value_free(&a);value_free(&b);if(!source||!destination){free(source);free(destination);goto oom;}char *safe_source=vm_project_path(source),*safe_destination=vm_project_path(destination);free(source);free(destination);source=safe_source;destination=safe_destination;if(!source||!destination){free(source);free(destination);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file paths must remain inside the project directory");goto raise_error;}if(strcmp(source,destination)==0){free(source);free(destination);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"source and destination paths must differ");goto raise_error;}FILE *input=fopen(source,"rb"),*output=input?fopen(destination,"wb"):NULL;if(!input||!output){if(input)fclose(input);if(output)fclose(output);free(source);free(destination);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"unable to open source or destination for file copy");goto raise_error;}char buffer[65536];bool ok=true;size_t count;while((count=fread(buffer,1,sizeof(buffer),input))>0)if(fwrite(buffer,1,count,output)!=count){ok=false;break;}if(ferror(input))ok=false;if(fclose(input)!=0)ok=false;if(fclose(output)!=0)ok=false;free(source);free(destination);if(!ok){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file copy failed");goto raise_error;}break;}
case BC_FILE_MOVE:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];size_t n=0;char *source=value_text(a,&n),*destination=value_text(b,&n);value_free(&a);value_free(&b);if(!source||!destination){free(source);free(destination);goto oom;}char *safe_source=vm_project_path(source),*safe_destination=vm_project_path(destination);free(source);free(destination);source=safe_source;destination=safe_destination;if(!source||!destination){free(source);free(destination);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file paths must remain inside the project directory");goto raise_error;}bool ok=rename(source,destination)==0;free(source);free(destination);if(!ok){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file move failed");goto raise_error;}break;}
case BC_DATA_LOAD:{if(!sp)goto stack_error;a=stack[--sp];size_t path_length=0;char *path=value_text(a,&path_length);value_free(&a);if(!path)goto oom;char *safe_path=vm_project_path(path);free(path);path=safe_path;if(!path){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file path must remain inside the project directory");goto raise_error;}char message[512];vm_dataframe *table=NULL;if(!dataframe_load_csv(path,&table,message,sizeof(message))){free(path);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,message);goto raise_error;}free(path);r.type=V_DATAFRAME;r.dataframe=table;int dest=in.destination;if(dest<0||(size_t)dest>=p->var_count){value_free(&r);goto stack_error;}if(p->vars[dest].declared_type!=DECL_DYNAMIC&&p->vars[dest].declared_type!=DECL_DATAFRAME){value_free(&r);goto type_error;}value_free(&vars[dest]);vars[dest]=r;break;}
case BC_DATA_ROWS:case BC_DATA_COLUMNS:{if(!sp)goto stack_error;a=stack[--sp];if(a.type!=V_DATAFRAME||!a.dataframe){value_free(&a);goto type_error;}r.type=V_NUMBER;r.number=(double)(in.op==BC_DATA_ROWS?a.dataframe->row_count:a.dataframe->column_count);value_free(&a);if(!push(stack,&sp,r))goto stack_error;break;}
case BC_DATA_MEAN:case BC_DATA_MEDIAN:case BC_DATA_STD:case BC_DATA_SUM:case BC_DATA_MIN:case BC_DATA_MAX:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_DATAFRAME||!a.dataframe||b.type!=V_STRING){value_free(&a);value_free(&b);goto type_error;}int column=dataframe_column(a.dataframe,b.text);if(column<0){value_free(&a);value_free(&b);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"CSV column not found");goto raise_error;}double *values=(double*)malloc((a.dataframe->row_count?a.dataframe->row_count:1)*sizeof(double));if(!values){value_free(&a);value_free(&b);goto oom;}size_t count=0;for(size_t i=0;i<a.dataframe->row_count;i++){double value;if(parse_data_number(a.dataframe->rows[i][column],&value))values[count++]=value;}value_free(&a);value_free(&b);if(!count){free(values);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"data statistic has no numeric values");goto raise_error;}double result=0;if(in.op==BC_DATA_SUM||in.op==BC_DATA_MEAN){for(size_t i=0;i<count;i++)result+=values[i];if(in.op==BC_DATA_MEAN)result/=(double)count;}else if(in.op==BC_DATA_MIN||in.op==BC_DATA_MAX){result=values[0];for(size_t i=1;i<count;i++)if((in.op==BC_DATA_MIN&&values[i]<result)||(in.op==BC_DATA_MAX&&values[i]>result))result=values[i];}else if(in.op==BC_DATA_MEDIAN){qsort(values,count,sizeof(double),compare_double);result=count%2?values[count/2]:(values[count/2-1]+values[count/2])/2.0;}else{for(size_t i=0;i<count;i++)result+=values[i];double mean=result/(double)count;result=0;for(size_t i=0;i<count;i++){double delta=values[i]-mean;result+=delta*delta;}result=sqrt(result/(double)count);}free(values);if(!isfinite(result))goto nonfinite;r.type=V_NUMBER;r.number=result;if(!push(stack,&sp,r))goto stack_error;break;}
case BC_DATA_AGGREGATE:{
 if(sp<4)goto stack_error;vm_value aggregation=stack[--sp],value_column=stack[--sp],group_column=stack[--sp],source=stack[--sp];
 if(source.type!=V_DATAFRAME||!source.dataframe||aggregation.type!=V_STRING||value_column.type!=V_STRING||group_column.type!=V_STRING){value_free(&aggregation);value_free(&value_column);value_free(&group_column);value_free(&source);goto type_error;}
 int group_index=dataframe_column(source.dataframe,group_column.text),value_index=dataframe_column(source.dataframe,value_column.text);
 if(group_index<0||value_index<0){value_free(&aggregation);value_free(&value_column);value_free(&group_column);value_free(&source);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"data aggregate column not found");goto raise_error;}if(source.dataframe->row_count>10000){value_free(&aggregation);value_free(&value_column);value_free(&group_column);value_free(&source);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"data aggregate is limited to 10000 source rows");goto raise_error;}
 bool is_count=strcmp(aggregation.text,"count")==0,is_sum=strcmp(aggregation.text,"sum")==0,is_mean=strcmp(aggregation.text,"mean")==0,is_min=strcmp(aggregation.text,"min")==0,is_max=strcmp(aggregation.text,"max")==0;
 if(!is_count&&!is_sum&&!is_mean&&!is_min&&!is_max){value_free(&aggregation);value_free(&value_column);value_free(&group_column);value_free(&source);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"unsupported dataframe aggregation");goto raise_error;}
 vm_dict *groups=(vm_dict*)calloc(1,sizeof(*groups));size_t *group_counts=(size_t*)calloc(source.dataframe->row_count?source.dataframe->row_count:1,sizeof(size_t));if(!groups||!group_counts){free(group_counts);free(groups);value_free(&aggregation);value_free(&value_column);value_free(&group_column);value_free(&source);goto oom;}groups->references=1;
 for(size_t row=0;row<source.dataframe->row_count;row++){
  const char *group=source.dataframe->rows[row][group_index];double number=0;
  if(!is_count&&!parse_data_number(source.dataframe->rows[row][value_index],&number))continue;
  int found_group=dict_find(groups,group);
  if(found_group<0){vm_value initial={0};initial.type=V_NUMBER;initial.number=is_count?1:number;if(!dict_store(groups,group,&initial)){free(group_counts);value_free(&aggregation);value_free(&value_column);value_free(&group_column);value_free(&source);r.type=V_DICT;r.dict=groups;value_free(&r);goto oom;}found_group=(int)groups->count-1;group_counts[found_group]=1;}
  else {group_counts[found_group]++;vm_value *current=&groups->entries[found_group].value;if(is_count||is_sum||is_mean)current->number+=is_count?1:number;else if(is_min&&number<current->number)current->number=number;else if(is_max&&number>current->number)current->number=number;}
 }
 if(is_mean)for(size_t group_id=0;group_id<groups->count;group_id++)if(group_counts[group_id])groups->entries[group_id].value.number/=(double)group_counts[group_id];
 free(group_counts);value_free(&aggregation);value_free(&value_column);value_free(&group_column);value_free(&source);r.type=V_DICT;r.dict=groups;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;
}
case BC_DATA_PIVOT:{
 if(sp<4)goto stack_error;vm_value value_name=stack[--sp],column_name=stack[--sp],row_name=stack[--sp],source=stack[--sp];
 if(source.type!=V_DATAFRAME||!source.dataframe||value_name.type!=V_STRING||column_name.type!=V_STRING||row_name.type!=V_STRING){value_free(&value_name);value_free(&column_name);value_free(&row_name);value_free(&source);goto type_error;}
 vm_dataframe *input=source.dataframe;if(input->row_count>10000){value_free(&value_name);value_free(&column_name);value_free(&row_name);value_free(&source);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"data pivot is limited to 10000 source rows");goto raise_error;}int row_col=dataframe_column(input,row_name.text),column_col=dataframe_column(input,column_name.text),value_col=dataframe_column(input,value_name.text);
 if(row_col<0||column_col<0||value_col<0){value_free(&value_name);value_free(&column_name);value_free(&row_name);value_free(&source);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"data pivot column not found");goto raise_error;}
 char **row_labels=(char**)calloc(input->row_count?input->row_count:1,sizeof(char*)),**column_labels=(char**)calloc(input->row_count?input->row_count:1,sizeof(char*));if(!row_labels||!column_labels){free(row_labels);free(column_labels);value_free(&value_name);value_free(&column_name);value_free(&row_name);value_free(&source);goto oom;}
 size_t row_count=0,column_count=0;bool labels_ok=true;
 for(size_t i=0;i<input->row_count;i++){
  const char *rv=input->rows[i][row_col],*cv=input->rows[i][column_col];bool seen=false;for(size_t j=0;j<row_count;j++)if(strcmp(row_labels[j],rv)==0){seen=true;break;}if(!seen){row_labels[row_count]=slice(rv,strlen(rv));if(!row_labels[row_count++]){labels_ok=false;break;}}
  seen=false;for(size_t j=0;j<column_count;j++)if(strcmp(column_labels[j],cv)==0){seen=true;break;}if(!seen){column_labels[column_count]=slice(cv,strlen(cv));if(!column_labels[column_count++]){labels_ok=false;break;}}
 }
 if(!labels_ok||column_count==SIZE_MAX||row_count&&column_count>1000000u/row_count){for(size_t i=0;i<row_count;i++)free(row_labels[i]);for(size_t i=0;i<column_count;i++)free(column_labels[i]);free(row_labels);free(column_labels);value_free(&value_name);value_free(&column_name);value_free(&row_name);value_free(&source);if(!labels_ok)goto oom;trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"data pivot exceeds the one-million-cell limit");goto raise_error;}
 size_t cell_count=row_count*column_count;double *matrix=(double*)calloc(cell_count?cell_count:1,sizeof(double));if(!matrix){for(size_t i=0;i<row_count;i++)free(row_labels[i]);for(size_t i=0;i<column_count;i++)free(column_labels[i]);free(row_labels);free(column_labels);value_free(&value_name);value_free(&column_name);value_free(&row_name);value_free(&source);goto oom;}
 for(size_t i=0;i<input->row_count;i++){size_t ri=0,ci=0;while(ri<row_count&&strcmp(row_labels[ri],input->rows[i][row_col])!=0)ri++;while(ci<column_count&&strcmp(column_labels[ci],input->rows[i][column_col])!=0)ci++;double number;if(ri<row_count&&ci<column_count&&parse_data_number(input->rows[i][value_col],&number))matrix[ri*column_count+ci]+=number;}
 vm_dataframe *pivot=(vm_dataframe*)calloc(1,sizeof(*pivot));if(!pivot){free(matrix);for(size_t i=0;i<row_count;i++)free(row_labels[i]);for(size_t i=0;i<column_count;i++)free(column_labels[i]);free(row_labels);free(column_labels);value_free(&value_name);value_free(&column_name);value_free(&row_name);value_free(&source);goto oom;}pivot->references=1;pivot->column_count=column_count+1;pivot->columns=(char**)calloc(pivot->column_count,sizeof(char*));const char **fields=(const char**)calloc(pivot->column_count,sizeof(char*));char **cells=(char**)calloc(column_count?column_count:1,sizeof(char*));bool built=pivot->columns&&fields&&cells;
 if(built){pivot->columns[0]=slice(row_name.text,row_name.length);built=pivot->columns[0]!=NULL;for(size_t j=0;built&&j<column_count;j++){pivot->columns[j+1]=slice(column_labels[j],strlen(column_labels[j]));if(!pivot->columns[j+1])built=false;}}
 for(size_t i=0;built&&i<row_count;i++){fields[0]=row_labels[i];for(size_t j=0;j<column_count;j++){char buffer[64];int n=snprintf(buffer,sizeof(buffer),"%.15g",matrix[i*column_count+j]);if(n<0||(size_t)n>=sizeof(buffer)){built=false;break;}cells[j]=slice(buffer,(size_t)n);if(!cells[j]){built=false;break;}fields[j+1]=cells[j];}if(built&&!dataframe_add_row(pivot,fields))built=false;for(size_t j=0;j<column_count;j++){free(cells[j]);cells[j]=NULL;}}
 free(matrix);for(size_t i=0;i<row_count;i++)free(row_labels[i]);for(size_t i=0;i<column_count;i++)free(column_labels[i]);free(row_labels);free(column_labels);free(fields);free(cells);value_free(&value_name);value_free(&column_name);value_free(&row_name);value_free(&source);
 if(!built){dataframe_destroy(pivot);goto oom;}r.type=V_DATAFRAME;r.dataframe=pivot;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;
}
case BC_DATA_FILTER:{if(sp<4)goto stack_error;vm_value threshold=stack[--sp],comparison=stack[--sp],column_value=stack[--sp],source=stack[--sp];if(source.type!=V_DATAFRAME||!source.dataframe||column_value.type!=V_STRING||comparison.type!=V_STRING){value_free(&threshold);value_free(&comparison);value_free(&column_value);value_free(&source);goto type_error;}int column=dataframe_column(source.dataframe,column_value.text);if(column<0){value_free(&threshold);value_free(&comparison);value_free(&column_value);value_free(&source);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"CSV filter column not found");goto raise_error;}size_t threshold_length=0;char *threshold_text=value_text(threshold,&threshold_length);double threshold_number=0;bool threshold_numeric=threshold_text&&parse_data_number(threshold_text,&threshold_number);vm_dataframe *filtered=dataframe_new_like(source.dataframe);if(!threshold_text||!filtered){free(threshold_text);value_free(&threshold);value_free(&comparison);value_free(&column_value);value_free(&source);if(filtered)dataframe_destroy(filtered);goto oom;}for(size_t i=0;i<source.dataframe->row_count;i++){const char *field=source.dataframe->rows[i][column];double field_number=0;bool field_numeric=threshold_numeric&&parse_data_number(field,&field_number);int cmp=field_numeric?(field_number<threshold_number?-1:field_number>threshold_number?1:0):strcmp(field,threshold_text);bool keep=false;const char *op=comparison.text;if(strcmp(op,">")==0)keep=cmp>0;else if(strcmp(op,">=")==0)keep=cmp>=0;else if(strcmp(op,"<")==0)keep=cmp<0;else if(strcmp(op,"<=")==0)keep=cmp<=0;else if(strcmp(op,"=")==0||strcmp(op,"==")==0)keep=cmp==0;else if(strcmp(op,"!=")==0)keep=cmp!=0;else if(strcmp(op,"contains")==0)keep=strstr(field,threshold_text)!=NULL;if(keep&&!dataframe_add_row(filtered,(const char *const*)source.dataframe->rows[i])){free(threshold_text);value_free(&threshold);value_free(&comparison);value_free(&column_value);value_free(&source);dataframe_destroy(filtered);goto oom;}}free(threshold_text);value_free(&threshold);value_free(&comparison);value_free(&column_value);value_free(&source);r.type=V_DATAFRAME;r.dataframe=filtered;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_DATA_SORT:{if(sp<3)goto stack_error;b=stack[--sp];key_value=stack[--sp];a=stack[--sp];if(a.type!=V_DATAFRAME||!a.dataframe||b.type!=V_STRING||key_value.type!=V_STRING){value_free(&a);value_free(&b);value_free(&key_value);goto type_error;}int column=dataframe_column(a.dataframe,key_value.text);if(column<0){value_free(&a);value_free(&b);value_free(&key_value);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"CSV sort column not found");goto raise_error;}bool descending=strcmp(b.text,"desc")==0||strcmp(b.text,"descending")==0;vm_dataframe *table=a.dataframe;for(size_t i=1;i<table->row_count;i++){char **row=table->rows[i];size_t j=i;while(j>0){const char *left=table->rows[j-1][column],*right=row[column];double ln=0,rn=0;int cmp;if(parse_data_number(left,&ln)&&parse_data_number(right,&rn))cmp=ln<rn?-1:ln>rn?1:0;else cmp=strcmp(left,right);if(descending?cmp>=0:cmp<=0)break;table->rows[j]=table->rows[j-1];j--;}table->rows[j]=row;}value_free(&a);value_free(&b);value_free(&key_value);break;}
case BC_DATA_UNIQUE:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_DATAFRAME||!a.dataframe||b.type!=V_STRING){value_free(&a);value_free(&b);goto type_error;}int column=dataframe_column(a.dataframe,b.text);if(column<0){value_free(&a);value_free(&b);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"CSV unique column not found");goto raise_error;}if(a.dataframe->row_count>10000){value_free(&a);value_free(&b);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"data unique is limited to 10000 source rows");goto raise_error;}size_t cap=a.dataframe->row_count;char **values=(char**)calloc(cap?cap:1,sizeof(char*));if(!values){value_free(&a);value_free(&b);goto oom;}size_t count=0;bool ok=true;for(size_t i=0;i<a.dataframe->row_count;i++){const char *field=a.dataframe->rows[i][column];bool seen=false;for(size_t j=0;j<count;j++)if(strcmp(values[j],field)==0){seen=true;break;}if(!seen){values[count]=slice(field,strlen(field));if(!values[count++]){ok=false;break;}}}if(ok)qsort(values,count,sizeof(char*),compare_string_pointer);char *joined=NULL;size_t joined_length=0,joined_capacity=0;for(size_t i=0;ok&&i<count;i++){if(i)ok=append_text(&joined,&joined_length,&joined_capacity,";",1);if(ok)ok=append_text(&joined,&joined_length,&joined_capacity,values[i],strlen(values[i]));}for(size_t i=0;i<count;i++)free(values[i]);free(values);value_free(&a);value_free(&b);if(!ok){free(joined);goto oom;}if(!joined){joined=slice("",0);if(!joined)goto oom;}r.type=V_STRING;r.text=joined;r.length=joined_length;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_DATA_GROUP:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_DATAFRAME||!a.dataframe||b.type!=V_STRING){value_free(&a);value_free(&b);goto type_error;}int column=dataframe_column(a.dataframe,b.text);if(column<0){value_free(&a);value_free(&b);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"CSV group column not found");goto raise_error;}if(a.dataframe->row_count>10000){value_free(&a);value_free(&b);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"data group is limited to 10000 source rows");goto raise_error;}vm_dict *dict=(vm_dict*)calloc(1,sizeof(*dict));if(!dict){value_free(&a);value_free(&b);goto oom;}dict->references=1;for(size_t i=0;i<a.dataframe->row_count;i++){const char *field=a.dataframe->rows[i][column];int index=dict_find(dict,field);if(index>=0)dict->entries[index].value.number+=1;else{vm_value count={0};count.type=V_NUMBER;count.number=1;if(!dict_store(dict,field,&count)){value_free(&a);value_free(&b);r.type=V_DICT;r.dict=dict;value_free(&r);goto oom;}}}value_free(&a);value_free(&b);r.type=V_DICT;r.dict=dict;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_DATA_JOIN:{if(sp<4)goto stack_error;vm_value right_key=stack[--sp],left_key=stack[--sp],right_value=stack[--sp],left_value=stack[--sp];if(right_key.type!=V_STRING||left_key.type!=V_STRING||right_value.type!=V_DATAFRAME||left_value.type!=V_DATAFRAME||!right_value.dataframe||!left_value.dataframe){value_free(&right_key);value_free(&left_key);value_free(&right_value);value_free(&left_value);goto type_error;}vm_dataframe *left=left_value.dataframe,*right=right_value.dataframe;int li=dataframe_column(left,left_key.text),ri=dataframe_column(right,right_key.text);if(li<0||ri<0){value_free(&right_key);value_free(&left_key);value_free(&right_value);value_free(&left_value);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"CSV join key not found");goto raise_error;}vm_dataframe *joined=(vm_dataframe*)calloc(1,sizeof(*joined));if(!joined){value_free(&right_key);value_free(&left_key);value_free(&right_value);value_free(&left_value);goto oom;}joined->references=1;joined->column_count=left->column_count;for(size_t j=0;j<right->column_count;j++)if(strcmp(right_key.text,left_key.text)!=0||j!=(size_t)ri)joined->column_count++;joined->columns=(char**)calloc(joined->column_count,sizeof(char*));if(joined->column_count&&!joined->columns){dataframe_destroy(joined);value_free(&right_key);value_free(&left_key);value_free(&right_value);value_free(&left_value);goto oom;}size_t col=0;bool copied=true;for(size_t j=0;j<left->column_count;j++){joined->columns[col]=slice(left->columns[j],strlen(left->columns[j]));if(!joined->columns[col++])copied=false;}for(size_t j=0;j<right->column_count;j++)if(strcmp(right_key.text,left_key.text)!=0||j!=(size_t)ri){joined->columns[col]=slice(right->columns[j],strlen(right->columns[j]));if(!joined->columns[col++])copied=false;}if(!copied){dataframe_destroy(joined);value_free(&right_key);value_free(&left_key);value_free(&right_value);value_free(&left_value);goto oom;}const char **row_values=(const char**)calloc(joined->column_count,sizeof(char*));if(joined->column_count&&!row_values){dataframe_destroy(joined);value_free(&right_key);value_free(&left_key);value_free(&right_value);value_free(&left_value);goto oom;}for(size_t i=0;i<left->row_count;i++)for(size_t j=0;j<right->row_count;j++)if(strcmp(left->rows[i][li],right->rows[j][ri])==0){col=0;for(size_t k=0;k<left->column_count;k++)row_values[col++]=left->rows[i][k];for(size_t k=0;k<right->column_count;k++)if(strcmp(right_key.text,left_key.text)!=0||k!=(size_t)ri)row_values[col++]=right->rows[j][k];if(!dataframe_add_row(joined,row_values)){free(row_values);dataframe_destroy(joined);value_free(&right_key);value_free(&left_key);value_free(&right_value);value_free(&left_value);goto oom;}}free(row_values);value_free(&right_key);value_free(&left_key);value_free(&right_value);value_free(&left_value);r.type=V_DATAFRAME;r.dataframe=joined;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_DATA_HEAD:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_DATAFRAME||!a.dataframe||!numeric(b,&x)||x<0||floor(x)!=x){value_free(&a);value_free(&b);goto type_error;}size_t limit=x>(double)a.dataframe->row_count?a.dataframe->row_count:(size_t)x;char *rendered=NULL;size_t length=0,capacity=0;for(size_t row=0;row<=limit;row++){for(size_t col=0;col<a.dataframe->column_count;col++){if(col&&!append_text(&rendered,&length,&capacity," | ",3)){free(rendered);value_free(&a);value_free(&b);goto oom;}const char *field=row==0?a.dataframe->columns[col]:a.dataframe->rows[row-1][col];if(!append_text(&rendered,&length,&capacity,field,strlen(field))){free(rendered);value_free(&a);value_free(&b);goto oom;}}if(!append_text(&rendered,&length,&capacity,"\n",1)){free(rendered);value_free(&a);value_free(&b);goto oom;}}if(io&&io->output)io->output(io->context,rendered,length);free(rendered);value_free(&a);value_free(&b);break;}
case BC_DATA_DROP:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_DATAFRAME||!a.dataframe||b.type!=V_STRING){value_free(&a);value_free(&b);goto type_error;}vm_dataframe *table=a.dataframe;int column=dataframe_column(table,b.text);if(column<0){value_free(&a);value_free(&b);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"CSV drop column not found");goto raise_error;}free(table->columns[column]);for(size_t row=0;row<table->row_count;row++){free(table->rows[row][column]);for(size_t col=(size_t)column+1;col<table->column_count;col++)table->rows[row][col-1]=table->rows[row][col];}for(size_t col=(size_t)column+1;col<table->column_count;col++)table->columns[col-1]=table->columns[col];table->column_count--;value_free(&a);value_free(&b);break;}
case BC_DATA_RENAME:{if(sp<3)goto stack_error;dict_value=stack[--sp];b=stack[--sp];a=stack[--sp];if(a.type!=V_DATAFRAME||!a.dataframe||b.type!=V_STRING||dict_value.type!=V_STRING){value_free(&a);value_free(&b);value_free(&dict_value);goto type_error;}int column=dataframe_column(a.dataframe,b.text);if(column<0||dataframe_column(a.dataframe,dict_value.text)>=0){value_free(&a);value_free(&b);value_free(&dict_value);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"CSV rename source missing or destination already exists");goto raise_error;}char *replacement=slice(dict_value.text,dict_value.length);if(!replacement){value_free(&a);value_free(&b);value_free(&dict_value);goto oom;}free(a.dataframe->columns[column]);a.dataframe->columns[column]=replacement;value_free(&a);value_free(&b);value_free(&dict_value);break;}
case BC_DATA_SHOW:{if(!sp)goto stack_error;a=stack[--sp];if(a.type!=V_DATAFRAME||!a.dataframe){value_free(&a);goto type_error;}char *rendered=NULL;size_t length=0,capacity=0;for(size_t row=0;row<=a.dataframe->row_count;row++){for(size_t col=0;col<a.dataframe->column_count;col++){if(col&&!append_text(&rendered,&length,&capacity," | ",3)){free(rendered);value_free(&a);goto oom;}const char *field=row==0?a.dataframe->columns[col]:a.dataframe->rows[row-1][col];if(!append_text(&rendered,&length,&capacity,field,strlen(field))){free(rendered);value_free(&a);goto oom;}}if(!append_text(&rendered,&length,&capacity,"\n",1)){free(rendered);value_free(&a);goto oom;}}if(io&&io->output)io->output(io->context,rendered,length);free(rendered);value_free(&a);break;}
case BC_DATA_SAVE:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_DATAFRAME||!a.dataframe||b.type!=V_STRING){value_free(&a);value_free(&b);goto type_error;}char *safe_path=vm_project_path(b.text);if(!safe_path){value_free(&a);value_free(&b);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"data output path must remain inside the project directory");goto raise_error;}bool ok=dataframe_save_csv(a.dataframe,safe_path);free(safe_path);value_free(&a);value_free(&b);if(!ok){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"unable to write CSV file");goto raise_error;}break;}
case BC_MATH:{int count=(int)in.number;if(count<1||count>4||sp<(size_t)count)goto stack_error;double values[4]={0};for(int i=count-1;i>=0;i--){vm_value value=stack[--sp];if(!numeric(value,&values[i])){value_free(&value);goto type_error;}value_free(&value);}r.type=V_NUMBER;switch(in.a){case 0:r.number=sin(values[0]);break;case 1:r.number=cos(values[0]);break;case 2:r.number=tan(values[0]);break;case 3:if(values[0]<0)goto nonfinite;r.number=sqrt(values[0]);break;case 4:r.number=round(values[0]);break;case 5:r.number=fabs(values[0]);break;case 6:r.number=floor(values[0]);break;case 7:r.number=ceil(values[0]);break;case 8:r.number=fmin(values[0],values[1]);break;case 9:r.number=fmax(values[0],values[1]);break;case 10:if(values[1]>values[2])goto type_error;r.number=fmin(fmax(values[0],values[1]),values[2]);break;case 11:r.number=hypot(values[2]-values[0],values[3]-values[1]);break;case 12:r.number=values[0]+values[1];break;case 13:r.number=values[0]-values[1];break;case 14:r.number=values[0]*values[1];break;case 15:if(values[1]==0)goto divzero;r.number=values[0]/values[1];break;default:goto type_error;}if(!isfinite(r.number))goto nonfinite;if(!push(stack,&sp,r))goto stack_error;break;}
case BC_INTERPOLATE:{if(!sp)goto stack_error;a=stack[--sp];if(a.type!=V_STRING){value_free(&a);goto type_error;}r.type=V_STRING;if(!interpolate_text(p,vars,a.text,a.length,&r.text,&r.length)){value_free(&a);goto oom;}value_free(&a);if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_IMPORT:{
 if(in.a<0||(size_t)in.a>=p->string_count)goto stack_error;
 const char *module_name=p->strings[in.a].text;size_t module_length=p->strings[in.a].length;
 if(strcmp(module_name,"ai")==0){state->ai_registry.loaded=true;break;}
 if(strcmp(module_name,"compression")==0){state->compression_loaded=true;break;}
 if(strcmp(module_name,"binary")==0){state->binary_loaded=true;break;}
 if(strcmp(module_name,"manual")==0){state->manual_loaded=true;break;}
 if(strcmp(module_name,"ui")==0){state->ui_loaded=true;break;}
 if(strcmp(module_name,"database")==0){state->database_loaded=true;break;}
 if(strcmp(module_name,"regex")==0){state->regex_loaded=true;break;}
 if(strcmp(module_name,"math")==0||strcmp(module_name,"string")==0||strcmp(module_name,"text")==0||strcmp(module_name,"data")==0||strcmp(module_name,"collections")==0||strcmp(module_name,"files")==0){if(io&&io->load_module&&io->load_module(io->context,module_name,module_length))break;break;}
 if(strcmp(module_name,"all")==0){state->ai_registry.loaded=true;state->compression_loaded=true;state->binary_loaded=true;state->ui_loaded=true;state->manual_loaded=true;state->database_loaded=true;state->regex_loaded=true;if(io&&io->load_module) (void)io->load_module(io->context,module_name,module_length);break;}
 if(io&&io->load_module&&io->load_module(io->context,module_name,module_length))break;
 if(module_length>=4&&strcmp(module_name+module_length-4,".trg")==0){
  char *module_path=vm_project_path(module_name);if(!module_path){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"source module path must remain inside the project directory");goto raise_error;}
  FILE *module_file=fopen(module_path,"rb");if(!module_file){free(module_path);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"unable to open source module");goto raise_error;}
  if(fseek(module_file,0,SEEK_END)!=0){fclose(module_file);free(module_path);goto type_error;}long module_size=ftell(module_file);if(module_size<0||module_size>64L*1024L*1024L||fseek(module_file,0,SEEK_SET)!=0){fclose(module_file);free(module_path);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"source module exceeds the 64 MiB limit");goto raise_error;}
  char *module_source=(char*)malloc((size_t)module_size+1);if(!module_source){fclose(module_file);free(module_path);goto oom;}bool read_ok=!module_size||fread(module_source,1,(size_t)module_size,module_file)==(size_t)module_size;fclose(module_file);module_source[module_size]=0;
  if(!read_ok){free(module_source);free(module_path);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"failed reading source module");goto raise_error;}
  trg_vm_program *module_program=NULL;if(!trg_vm_compile(module_source,(size_t)module_size,module_path,&module_program,d)){free(module_source);free(module_path);goto raise_error;}free(module_source);
  if(module_program->function_count){trg_vm_program_destroy(module_program);free(module_path);trg_diagnostic_set(d,TRG_ERROR_UNSUPPORTED,"TRGVM",active_line,1,"C source modules currently export shared global values only; function exports are not yet supported");goto raise_error;}
  bool globals_match=true;for(size_t mi=0;mi<module_program->var_count;mi++)if(module_program->vars[mi].owner_function<0&&strncmp(module_program->vars[mi].name,"__trg_",6)!=0){bool found=false;for(size_t pi=0;pi<p->var_count;pi++)if(p->vars[pi].owner_function<0&&strcmp(module_program->vars[mi].name,p->vars[pi].name)==0){found=true;break;}if(!found){globals_match=false;break;}}
  if(!globals_match){trg_vm_program_destroy(module_program);free(module_path);trg_diagnostic_set(d,TRG_ERROR_UNSUPPORTED,"TRGVM",active_line,1,"declare each source-module global in the importing program before add");goto raise_error;}
  bool module_ok=vm_run_internal(module_program,io,d,p,vars,depth+1,state);trg_vm_program_destroy(module_program);free(module_path);if(!module_ok)goto raise_error;break;
 }
 trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"module import failed or no module loader is configured");goto raise_error;
}
case BC_HOST_COMMAND:{if(in.a<0||(size_t)in.a>=p->string_count)goto stack_error;vm_host_context host_context={p,vars,frames,frame_count};trg_vm_host_api host_api={&host_context,vm_host_get,vm_host_set};if(strncmp(p->strings[in.a].text,"pixel_buffer ",13)==0){if(!state->ui_loaded||!vm_pixel_command(&state->pixel_registry,p->strings[in.a].text,&host_api)){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"pixel_buffer command failed or UI module is not loaded");goto raise_error;}}else if(strncmp(p->strings[in.a].text,"ai ",3)==0){if(!vm_ai_command(&state->ai_registry,p->strings[in.a].text,&host_api)){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"AI command failed or its arguments are invalid");goto raise_error;}}else if(strncmp(p->strings[in.a].text,"compress ",9)==0){if(!state->compression_loaded||!vm_compress_command(p->strings[in.a].text,&host_api)){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"compression command failed or its arguments are invalid");goto raise_error;}}else if(strncmp(p->strings[in.a].text,"binary ",7)==0||strncmp(p->strings[in.a].text,"bit ",4)==0||strncmp(p->strings[in.a].text,"checksum ",9)==0){if(!state->binary_loaded||!vm_binary_command(p->strings[in.a].text,&host_api)){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"binary/bit/checksum command failed or its arguments are invalid");goto raise_error;}}else if(!io||!io->execute_command||!io->execute_command(io->context,p->strings[in.a].text,p->strings[in.a].length,&host_api)){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"extension command failed or no host command handler is configured");goto raise_error;}break;}

case BC_MAKE_LIST:{size_t count=(size_t)in.a;if(count>sp)goto stack_error;vm_list *list=(vm_list*)calloc(1,sizeof(vm_list));if(!list)goto oom;list->references=1;if(count){list->items=(vm_value*)calloc(count,sizeof(vm_value));if(!list->items){free(list);goto oom;}list->capacity=list->count=count;for(size_t i=count;i>0;i--)list->items[i-1]=stack[--sp];}r.type=V_LIST;r.list=list;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_LIST_APPEND:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_LIST||!a.list){value_free(&a);value_free(&b);goto type_error;}vm_list *list=a.list;if(!grow((void**)&list->items,&list->capacity,list->count,sizeof(vm_value))){value_free(&a);value_free(&b);goto oom;}list->items[list->count++]=b;memset(&b,0,sizeof(b));value_free(&a);break;}
case BC_LIST_GET:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_LIST||!a.list||!numeric(b,&x)){value_free(&a);value_free(&b);goto type_error;}if(x<0||x>=(double)a.list->count||floor(x)!=x){value_free(&a);value_free(&b);goto bounds_error;}int dest=in.destination;if(dest<0||(size_t)dest>=p->var_count){value_free(&a);value_free(&b);goto stack_error;}if(!value_copy(&r,&a.list->items[(size_t)x])){value_free(&a);value_free(&b);goto oom;}if((p->vars[dest].declared_type==DECL_NUMBER&&r.type!=V_NUMBER)||(p->vars[dest].declared_type==DECL_WORD&&r.type!=V_STRING)||(p->vars[dest].declared_type==DECL_BOOL&&r.type!=V_BOOL)||(p->vars[dest].declared_type==DECL_LIST&&r.type!=V_LIST)){value_free(&r);value_free(&a);value_free(&b);goto type_error;}value_free(&vars[dest]);vars[dest]=r;value_free(&a);value_free(&b);break;}
case BC_LIST_PEEK_BACK:{if(!sp)goto stack_error;a=stack[--sp];if(a.type!=V_LIST||!a.list||!a.list->count){value_free(&a);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"cannot peek an empty stack");goto raise_error;}if(in.destination<0||(size_t)in.destination>=p->var_count){value_free(&a);goto stack_error;}vm_value value={0};if(!value_copy(&value,&a.list->items[a.list->count-1])){value_free(&a);goto oom;}value_free(&a);if(p->vars[in.destination].declared_type!=DECL_DYNAMIC&&((p->vars[in.destination].declared_type==DECL_NUMBER&&value.type!=V_NUMBER)||(p->vars[in.destination].declared_type==DECL_WORD&&value.type!=V_STRING)||(p->vars[in.destination].declared_type==DECL_BOOL&&value.type!=V_BOOL)||(p->vars[in.destination].declared_type==DECL_LIST&&value.type!=V_LIST))){value_free(&value);goto type_error;}value_free(&vars[in.destination]);vars[in.destination]=value;break;}
case BC_LIST_POP_FRONT:{if(!sp)goto stack_error;a=stack[--sp];if(a.type!=V_LIST||!a.list){value_free(&a);goto type_error;}if(!a.list->count){value_free(&a);goto bounds_error;}int dest=in.destination;if(dest<0||(size_t)dest>=p->var_count){value_free(&a);goto stack_error;}r=a.list->items[0];if(a.list->count>1)memmove(&a.list->items[0],&a.list->items[1],(a.list->count-1)*sizeof(vm_value));a.list->count--;memset(&a.list->items[a.list->count],0,sizeof(vm_value));if((p->vars[dest].declared_type==DECL_NUMBER&&r.type!=V_NUMBER)||(p->vars[dest].declared_type==DECL_WORD&&r.type!=V_STRING)||(p->vars[dest].declared_type==DECL_BOOL&&r.type!=V_BOOL)||(p->vars[dest].declared_type==DECL_LIST&&r.type!=V_LIST)||(p->vars[dest].declared_type==DECL_COLOR&&r.type!=V_STRING)||(p->vars[dest].declared_type==DECL_DICT&&r.type!=V_DICT)||(p->vars[dest].declared_type==DECL_SET&&r.type!=V_SET)){value_free(&r);value_free(&a);goto type_error;}value_free(&vars[dest]);vars[dest]=r;value_free(&a);break;}
case BC_LIST_POP:{if(!sp)goto stack_error;a=stack[--sp];if(a.type!=V_LIST||!a.list){value_free(&a);goto type_error;}if(!a.list->count){value_free(&a);goto bounds_error;}int dest=in.destination;if(dest<0||(size_t)dest>=p->var_count){value_free(&a);goto stack_error;}r=a.list->items[--a.list->count];memset(&a.list->items[a.list->count],0,sizeof(vm_value));if((p->vars[dest].declared_type==DECL_NUMBER&&r.type!=V_NUMBER)||(p->vars[dest].declared_type==DECL_WORD&&r.type!=V_STRING)||(p->vars[dest].declared_type==DECL_BOOL&&r.type!=V_BOOL)||(p->vars[dest].declared_type==DECL_LIST&&r.type!=V_LIST)){value_free(&r);value_free(&a);goto type_error;}value_free(&vars[dest]);vars[dest]=r;value_free(&a);break;}
case BC_LENGTH:{if(!sp)goto stack_error;a=stack[--sp];r.type=V_NUMBER;if(a.type==V_LIST&&a.list)r.number=(double)a.list->count;else if(a.type==V_STRING)r.number=(double)a.length;else{value_free(&a);goto type_error;}value_free(&a);if(!push(stack,&sp,r))goto stack_error;break;}
case BC_LIST_INSERT:{if(sp<3)goto stack_error;vm_value inserted=stack[--sp],index_value=stack[--sp],list_value=stack[--sp];if(list_value.type!=V_LIST||!list_value.list||inserted.type==V_LIST||!numeric(index_value,&x)){value_free(&inserted);value_free(&index_value);value_free(&list_value);goto type_error;}vm_list *list=list_value.list;if(x<0||x>(double)list->count||floor(x)!=x){value_free(&inserted);value_free(&index_value);value_free(&list_value);goto bounds_error;}size_t index=(size_t)x;if(!grow((void**)&list->items,&list->capacity,list->count,sizeof(vm_value))){value_free(&inserted);value_free(&index_value);value_free(&list_value);goto oom;}if(index<list->count)memmove(&list->items[index+1],&list->items[index],(list->count-index)*sizeof(vm_value));list->items[index]=inserted;list->count++;value_free(&index_value);value_free(&list_value);break;}
case BC_LIST_SORT:{if(!sp)goto stack_error;a=stack[--sp];if(a.type!=V_LIST||!a.list){value_free(&a);goto type_error;}for(size_t i=1;i<a.list->count;i++){vm_value item=a.list->items[i];size_t j=i;while(j>0){int cmp=value_compare(a.list->items[j-1],item);if(in.a?cmp>=0:cmp<=0)break;a.list->items[j]=a.list->items[j-1];j--;}a.list->items[j]=item;}if(!push(stack,&sp,a)){value_free(&a);goto stack_error;}break;}
case BC_LIST_UNIQUE:{if(!sp)goto stack_error;a=stack[--sp];if(a.type!=V_LIST||!a.list){value_free(&a);goto type_error;}for(size_t i=0;i<a.list->count;i++){size_t j=i+1;while(j<a.list->count){if(value_equal(a.list->items[i],a.list->items[j])){value_free(&a.list->items[j]);if(j+1<a.list->count)memmove(&a.list->items[j],&a.list->items[j+1],(a.list->count-j-1)*sizeof(vm_value));a.list->count--;memset(&a.list->items[a.list->count],0,sizeof(vm_value));}else j++;}}if(!push(stack,&sp,a)){value_free(&a);goto stack_error;}break;}
case BC_LIST_REVERSE:{if(!sp)goto stack_error;a=stack[--sp];if(a.type!=V_LIST||!a.list){value_free(&a);goto type_error;}for(size_t i=0;i<a.list->count/2;i++){vm_value temp=a.list->items[i];a.list->items[i]=a.list->items[a.list->count-1-i];a.list->items[a.list->count-1-i]=temp;}if(!push(stack,&sp,a)){value_free(&a);goto stack_error;}break;}
case BC_TRIM:{if(!sp)goto stack_error;a=stack[--sp];if(a.type!=V_STRING){value_free(&a);goto type_error;}size_t begin=0,end=a.length;while(begin<end&&isspace((unsigned char)a.text[begin]))begin++;while(end>begin&&isspace((unsigned char)a.text[end-1]))end--;r.type=V_STRING;r.length=end-begin;r.text=slice(a.text+begin,r.length);value_free(&a);if(!r.text)goto oom;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_CONTAINS:case BC_INDEX_OF:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_STRING||b.type!=V_STRING){value_free(&a);value_free(&b);goto type_error;}char *match=strstr(a.text,b.text);if(in.op==BC_CONTAINS){r.type=V_BOOL;r.boolean=match!=NULL;}else{r.type=V_NUMBER;r.number=match?(double)(match-a.text):-1.0;}value_free(&a);value_free(&b);if(!push(stack,&sp,r))goto stack_error;break;}
case BC_SUBSTRING:{if(sp<3)goto stack_error;vm_value length_value=stack[--sp],start_value=stack[--sp];a=stack[--sp];if(a.type!=V_STRING||!numeric(start_value,&x)||!numeric(length_value,&y)||x<0||y<0||floor(x)!=x||floor(y)!=y){value_free(&a);value_free(&start_value);value_free(&length_value);goto type_error;}if(x>(double)a.length){value_free(&a);value_free(&start_value);value_free(&length_value);goto bounds_error;}size_t begin=(size_t)x,count=(size_t)y;if(count>a.length-begin)count=a.length-begin;r.type=V_STRING;r.length=count;r.text=slice(a.text+begin,count);value_free(&a);value_free(&start_value);value_free(&length_value);if(!r.text)goto oom;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_REPLACE:{if(sp<3)goto stack_error;vm_value replacement=stack[--sp],needle=stack[--sp];a=stack[--sp];if(a.type!=V_STRING||needle.type!=V_STRING||replacement.type!=V_STRING||needle.length==0){value_free(&a);value_free(&needle);value_free(&replacement);goto type_error;}size_t matches=0;char *scan=a.text,*found_text;while((found_text=strstr(scan,needle.text))!=NULL){matches++;scan=found_text+needle.length;}size_t new_length=a.length;if(replacement.length>=needle.length){size_t delta=replacement.length-needle.length;if(delta&&matches>(SIZE_MAX-new_length-1)/delta){value_free(&a);value_free(&needle);value_free(&replacement);goto oom;}new_length+=matches*delta;}else new_length-=matches*(needle.length-replacement.length);r.text=(char*)malloc(new_length+1);if(!r.text){value_free(&a);value_free(&needle);value_free(&replacement);goto oom;}size_t out_at=0;scan=a.text;while((found_text=strstr(scan,needle.text))!=NULL){size_t prefix=(size_t)(found_text-scan);memcpy(r.text+out_at,scan,prefix);out_at+=prefix;memcpy(r.text+out_at,replacement.text,replacement.length);out_at+=replacement.length;scan=found_text+needle.length;}size_t tail=strlen(scan);memcpy(r.text+out_at,scan,tail);out_at+=tail;r.text[out_at]=0;r.type=V_STRING;r.length=out_at;value_free(&a);value_free(&needle);value_free(&replacement);if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_TRY_BEGIN:{if(try_count>=128)goto stack_error;try_frames[try_count++]=(vm_try_frame){(size_t)in.a,(size_t)in.number,pc,sp,frame_count,in.destination};break;}
case BC_TRY_END:if(!try_count)goto stack_error;try_count--;break;
case BC_LOAD_ERROR_COUNT:r.type=V_NUMBER;r.number=(double)runtime_error_count;if(!push(stack,&sp,r))goto stack_error;break;
case BC_ASSERT:{if(!sp)goto stack_error;a=stack[--sp];bool ok=truth(a);value_free(&a);if(!ok)goto assertion_error;break;}
case BC_ASSERT_EQUAL:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];bool equal=value_equal(a,b);value_free(&a);value_free(&b);if(!equal)goto assertion_error;break;}
case BC_THROW:{if(!sp)goto stack_error;a=stack[--sp];size_t message_length=0;char *message=value_text(a,&message_length);value_free(&a);if(!message)goto oom;trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,message);free(message);goto raise_error;}
case BC_TYPE_OF:{if(!sp)goto stack_error;a=stack[--sp];const char *name=in.a==DECL_NUMBER?"number":in.a==DECL_WORD?"word":in.a==DECL_BOOL?"toggle":in.a==DECL_LIST?"list":in.a==DECL_COLOR?"color":in.a==DECL_DICT?"dictionary":in.a==DECL_SET?"set":in.a==DECL_DATAFRAME?"dataframe":in.a==DECL_CODE?"code":a.type==V_NUMBER?"number":a.type==V_STRING?"word":a.type==V_BOOL?"toggle":a.type==V_LIST?"list":a.type==V_DICT?"dictionary":a.type==V_SET?"set":a.type==V_DATAFRAME?"dataframe":"nil";r.type=V_STRING;r.length=strlen(name);r.text=slice(name,r.length);value_free(&a);if(!r.text)goto oom;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_FORMAT_NUMBER:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_NUMBER||!numeric(b,&x)||x<0||x>15||floor(x)!=x){value_free(&a);value_free(&b);goto type_error;}char formatted[128];int count=snprintf(formatted,sizeof(formatted),"%.*f",(int)x,a.number);value_free(&a);value_free(&b);if(count<0||(size_t)count>=sizeof(formatted))goto oom;r.type=V_STRING;r.length=(size_t)count;r.text=slice(formatted,r.length);if(!r.text)goto oom;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_STARTS_WITH:case BC_ENDS_WITH:case BC_COUNT_TEXT:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_STRING||b.type!=V_STRING){value_free(&a);value_free(&b);goto type_error;}if(in.op==BC_STARTS_WITH){r.type=V_BOOL;r.boolean=b.length<=a.length&&memcmp(a.text,b.text,b.length)==0;}else if(in.op==BC_ENDS_WITH){r.type=V_BOOL;r.boolean=b.length<=a.length&&memcmp(a.text+a.length-b.length,b.text,b.length)==0;}else{size_t count=0;if(b.length){char *scan=a.text,*hit;while((hit=strstr(scan,b.text))!=NULL){count++;scan=hit+b.length;}}r.type=V_NUMBER;r.number=(double)count;}value_free(&a);value_free(&b);if(!push(stack,&sp,r))goto stack_error;break;}
case BC_SPLIT:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_STRING||b.type!=V_STRING||b.length==0){value_free(&a);value_free(&b);goto type_error;}size_t count=1;char *scan=a.text,*hit;while((hit=strstr(scan,b.text))!=NULL){count++;scan=hit+b.length;}vm_list *list=(vm_list*)calloc(1,sizeof(vm_list));if(!list){value_free(&a);value_free(&b);goto oom;}list->items=(vm_value*)calloc(count,sizeof(vm_value));if(!list->items){free(list);value_free(&a);value_free(&b);goto oom;}list->references=1;list->capacity=count;scan=a.text;size_t index=0;while((hit=strstr(scan,b.text))!=NULL){size_t part=(size_t)(hit-scan);list->items[index].type=V_STRING;list->items[index].length=part;list->items[index].text=slice(scan,part);if(!list->items[index].text){for(size_t j=0;j<=index;j++)value_free(&list->items[j]);free(list->items);free(list);value_free(&a);value_free(&b);goto oom;}index++;scan=hit+b.length;}size_t tail=strlen(scan);list->items[index].type=V_STRING;list->items[index].length=tail;list->items[index].text=slice(scan,tail);if(!list->items[index].text){for(size_t j=0;j<=index;j++)value_free(&list->items[j]);free(list->items);free(list);value_free(&a);value_free(&b);goto oom;}list->count=count;int dest=in.destination;if(dest<0||(size_t)dest>=p->var_count){for(size_t j=0;j<list->count;j++)value_free(&list->items[j]);free(list->items);free(list);value_free(&a);value_free(&b);goto stack_error;}if(p->vars[dest].declared_type!=DECL_DYNAMIC&&p->vars[dest].declared_type!=DECL_LIST){for(size_t j=0;j<list->count;j++)value_free(&list->items[j]);free(list->items);free(list);value_free(&a);value_free(&b);goto type_error;}value_free(&vars[dest]);vars[dest].type=V_LIST;vars[dest].list=list;value_free(&a);value_free(&b);break;}
case BC_JOIN:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_LIST||!a.list||b.type!=V_STRING){value_free(&a);value_free(&b);goto type_error;}size_t total=0;char **parts=(char**)calloc(a.list->count?a.list->count:1,sizeof(char*));size_t *sizes=(size_t*)calloc(a.list->count?a.list->count:1,sizeof(size_t));if(!parts||!sizes){free(parts);free(sizes);value_free(&a);value_free(&b);goto oom;}bool ok=true;for(size_t i=0;i<a.list->count;i++){parts[i]=value_text(a.list->items[i],&sizes[i]);if(!parts[i]||sizes[i]>SIZE_MAX-total||(i&&b.length>SIZE_MAX-total-sizes[i])){ok=false;break;}total+=sizes[i];if(i)total+=b.length;}if(!ok||total==SIZE_MAX){for(size_t i=0;i<a.list->count;i++)free(parts[i]);free(parts);free(sizes);value_free(&a);value_free(&b);goto oom;}r.type=V_STRING;r.length=total;r.text=(char*)malloc(total+1);if(!r.text){for(size_t i=0;i<a.list->count;i++)free(parts[i]);free(parts);free(sizes);value_free(&a);value_free(&b);goto oom;}size_t at=0;for(size_t i=0;i<a.list->count;i++){if(i){memcpy(r.text+at,b.text,b.length);at+=b.length;}memcpy(r.text+at,parts[i],sizes[i]);at+=sizes[i];free(parts[i]);}r.text[at]=0;free(parts);free(sizes);value_free(&a);value_free(&b);if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_MAKE_DICT:case BC_MAKE_SET:{vm_dict *dict=(vm_dict*)calloc(1,sizeof(vm_dict));if(!dict)goto oom;dict->references=1;r.type=in.op==BC_MAKE_DICT?V_DICT:V_SET;r.dict=dict;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_DICT_SET:{if(sp<3)goto stack_error;vm_value value=stack[--sp],key_value=stack[--sp],dict_value=stack[--sp];if(dict_value.type!=V_DICT||!dict_value.dict){value_free(&value);value_free(&key_value);value_free(&dict_value);goto type_error;}size_t key_length=0;char *key=value_text(key_value,&key_length);if(!key){value_free(&value);value_free(&key_value);value_free(&dict_value);goto oom;}if(!dict_store(dict_value.dict,key,&value)){free(key);value_free(&value);value_free(&key_value);value_free(&dict_value);goto oom;}free(key);value_free(&key_value);value_free(&dict_value);break;}
case BC_DICT_GET:case BC_DICT_HAS:{if(sp<2)goto stack_error;key_value=stack[--sp];dict_value=stack[--sp];if(dict_value.type!=V_DICT||!dict_value.dict){value_free(&key_value);value_free(&dict_value);goto type_error;}key=value_text(key_value,&key_length);if(!key){value_free(&key_value);value_free(&dict_value);goto oom;}found=dict_find(dict_value.dict,key);free(key);value_free(&key_value);if(in.op==BC_DICT_HAS){int dest=in.destination;if(dest<0||(size_t)dest>=p->var_count){value_free(&dict_value);goto stack_error;}r.type=V_BOOL;r.boolean=found>=0;if(p->vars[dest].declared_type==DECL_BOOL||p->vars[dest].declared_type==DECL_DYNAMIC){value_free(&vars[dest]);vars[dest]=r;}else{value_free(&dict_value);goto type_error;}}else{int dest=in.destination;if(dest<0||(size_t)dest>=p->var_count){value_free(&dict_value);goto stack_error;}if(found>=0){if(!value_copy(&r,&dict_value.dict->entries[found].value)){value_free(&dict_value);goto oom;}}else r.type=V_NIL;if((p->vars[dest].declared_type==DECL_NUMBER&&r.type!=V_NUMBER)||(p->vars[dest].declared_type==DECL_WORD&&r.type!=V_STRING)||(p->vars[dest].declared_type==DECL_BOOL&&r.type!=V_BOOL)||(p->vars[dest].declared_type==DECL_LIST&&r.type!=V_LIST)||(p->vars[dest].declared_type==DECL_COLOR&&r.type!=V_STRING)||(p->vars[dest].declared_type==DECL_DICT&&r.type!=V_DICT)||(p->vars[dest].declared_type==DECL_SET&&r.type!=V_SET)){value_free(&r);value_free(&dict_value);goto type_error;}value_free(&vars[dest]);vars[dest]=r;}value_free(&dict_value);break;}
case BC_DICT_REMOVE:{if(sp<2)goto stack_error;key_value=stack[--sp];dict_value=stack[--sp];if(dict_value.type!=V_DICT||!dict_value.dict){value_free(&key_value);value_free(&dict_value);goto type_error;}key=value_text(key_value,&key_length);if(!key){value_free(&key_value);value_free(&dict_value);goto oom;}found=dict_find(dict_value.dict,key);if(found>=0)dict_remove_at(dict_value.dict,(size_t)found);free(key);value_free(&key_value);value_free(&dict_value);break;}
case BC_DICT_COUNT:{if(!sp)goto stack_error;dict_value=stack[--sp];if(dict_value.type!=V_DICT||!dict_value.dict){value_free(&dict_value);goto type_error;}r.type=V_NUMBER;r.number=(double)dict_value.dict->count;value_free(&dict_value);if(!push(stack,&sp,r))goto stack_error;break;}
case BC_SET_ADD:case BC_SET_HAS:{if(sp<2)goto stack_error;key_value=stack[--sp];dict_value=stack[--sp];if(dict_value.type!=V_SET||!dict_value.dict||key_value.type==V_LIST||key_value.type==V_DICT||key_value.type==V_SET){value_free(&key_value);value_free(&dict_value);goto type_error;}key=value_text(key_value,&key_length);if(!key){value_free(&key_value);value_free(&dict_value);goto oom;}found=dict_find(dict_value.dict,key);if(in.op==BC_SET_ADD){if(found<0){vm_value yes={0};yes.type=V_BOOL;yes.boolean=1;if(!dict_store(dict_value.dict,key,&yes)){free(key);value_free(&key_value);value_free(&dict_value);goto oom;}}}else{r.type=V_BOOL;r.boolean=found>=0;if(!push(stack,&sp,r)){free(key);value_free(&key_value);value_free(&dict_value);goto stack_error;}}free(key);value_free(&key_value);value_free(&dict_value);break;}
case BC_SET_COUNT:{if(!sp)goto stack_error;dict_value=stack[--sp];if(dict_value.type!=V_SET||!dict_value.dict){value_free(&dict_value);goto type_error;}r.type=V_NUMBER;r.number=(double)dict_value.dict->count;value_free(&dict_value);if(!push(stack,&sp,r))goto stack_error;break;}
case BC_CALL:{if(in.a<0||(size_t)in.a>=p->function_count)goto stack_error;vm_function *fn=&p->functions[in.a];size_t argc=(size_t)in.number;if(argc!=fn->parameter_count||argc>VM_MAX_VARS||sp<argc||frame_count>=128)goto stack_error;for(size_t ai=0;ai<argc;ai++){int slot=fn->parameters[ai];int type=p->vars[slot].declared_type;int value_type=stack[sp-argc+ai].type;if((type==DECL_NUMBER&&value_type!=V_NUMBER)||(type==DECL_WORD&&value_type!=V_STRING)||(type==DECL_BOOL&&value_type!=V_BOOL)||(type==DECL_LIST&&value_type!=V_LIST)||(type==DECL_COLOR&&value_type!=V_STRING)||(type==DECL_DICT&&value_type!=V_DICT)||(type==DECL_SET&&value_type!=V_SET))goto type_error;}vm_frame *frame=&frames[frame_count];frame->saved_locals=(vm_value*)calloc(fn->local_count?fn->local_count:1,sizeof(vm_value));if(!frame->saved_locals)goto oom;frame->return_pc=pc;frame->function_index=in.a;frame->destination=in.destination;frame->call_line=active_line;frame_count++;for(size_t i=0;i<fn->local_count;i++){int slot=fn->locals[i];if(slot<0||(size_t)slot>=p->var_count||!value_copy(&frame->saved_locals[i],&vars[slot]))goto oom;value_free(&vars[slot]);}vm_value args[VM_MAX_VARS];memset(args,0,sizeof(args));for(size_t i=argc;i>0;i--)args[i-1]=stack[--sp];for(size_t i=0;i<fn->parameter_count;i++){int slot=fn->parameters[i];vars[slot]=args[i];memset(&args[i],0,sizeof(args[i]));}for(size_t i=0;i<argc;i++)value_free(&args[i]);pc=fn->entry;break;}
case BC_RETURN:{if(!frame_count||!sp)goto stack_error;r=stack[--sp];vm_frame *frame=&frames[--frame_count];vm_function *fn=&p->functions[frame->function_index];for(size_t i=0;i<fn->local_count;i++){int slot=fn->locals[i];value_free(&vars[slot]);vars[slot]=frame->saved_locals[i];memset(&frame->saved_locals[i],0,sizeof(vm_value));}free(frame->saved_locals);frame->saved_locals=NULL;while(try_count&&try_frames[try_count-1].frame_depth>frame_count)try_count--;pc=frame->return_pc;if(frame->destination>=0){int slot=frame->destination;if((size_t)slot>=p->var_count||(p->vars[slot].declared_type==DECL_NUMBER&&r.type!=V_NUMBER)||(p->vars[slot].declared_type==DECL_WORD&&r.type!=V_STRING)||(p->vars[slot].declared_type==DECL_BOOL&&r.type!=V_BOOL)||(p->vars[slot].declared_type==DECL_LIST&&r.type!=V_LIST)||(p->vars[slot].declared_type==DECL_COLOR&&r.type!=V_STRING)||(p->vars[slot].declared_type==DECL_DICT&&r.type!=V_DICT)||(p->vars[slot].declared_type==DECL_SET&&r.type!=V_SET)){value_free(&r);goto type_error;}value_free(&vars[slot]);vars[slot]=r;}else if(frame->destination==-1){if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}}else value_free(&r);break;}case BC_JUMP_FALSE_KEEP:case BC_JUMP_TRUE_KEEP:if(!sp)goto stack_error;if((in.op==BC_JUMP_FALSE_KEEP&&!truth(stack[sp-1]))||(in.op==BC_JUMP_TRUE_KEEP&&truth(stack[sp-1]))){value_free(&stack[sp-1]);stack[sp-1].type=V_BOOL;stack[sp-1].boolean=in.op==BC_JUMP_TRUE_KEEP;pc=(size_t)in.a;}else value_free(&stack[--sp]);break;case BC_TO_WORD:{if(!sp)goto stack_error;a=stack[--sp];size_t n=0;r.text=value_text(a,&n);value_free(&a);if(!r.text)goto oom;r.type=V_STRING;r.length=n;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_TO_NUMBER:{if(!sp)goto stack_error;a=stack[--sp];if(!numeric(a,&r.number)){value_free(&a);goto type_error;}value_free(&a);r.type=V_NUMBER;if(!push(stack,&sp,r))goto stack_error;break;}
case BC_TO_BOOL:if(!sp)goto stack_error;a=stack[--sp];r.type=V_BOOL;r.boolean=truth(a);value_free(&a);if(!push(stack,&sp,r))goto stack_error;break;case BC_PUSH_NUM:r.type=V_NUMBER;r.number=in.number;if(!push(stack,&sp,r))goto stack_error;break;case BC_PUSH_BOOL:r.type=V_BOOL;r.boolean=in.a;if(!push(stack,&sp,r))goto stack_error;break;case BC_PUSH_STR:r.type=V_STRING;r.length=p->strings[in.a].length;r.text=slice(p->strings[in.a].text,r.length);if(!r.text)goto oom;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;case BC_LOAD:if(in.a<0||(size_t)in.a>=p->var_count)goto stack_error;r=vars[in.a];if(!value_copy(&r,&vars[in.a]))goto oom;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;case BC_STORE:if(!sp||in.a<0||(size_t)in.a>=p->var_count)goto stack_error;a=stack[--sp];if(p->vars[in.a].declared_type==DECL_NUMBER&&a.type!=V_NUMBER){value_free(&a);goto type_error;}if((p->vars[in.a].declared_type==DECL_WORD||p->vars[in.a].declared_type==DECL_CODE)&&a.type!=V_STRING){value_free(&a);goto type_error;}if(p->vars[in.a].declared_type==DECL_BOOL&&a.type!=V_BOOL){value_free(&a);goto type_error;}if(p->vars[in.a].declared_type==DECL_LIST&&a.type!=V_LIST){value_free(&a);goto type_error;}if(p->vars[in.a].declared_type==DECL_COLOR&&a.type!=V_STRING){value_free(&a);goto type_error;}if(p->vars[in.a].declared_type==DECL_DICT&&a.type!=V_DICT){value_free(&a);goto type_error;}if((p->vars[in.a].declared_type==DECL_SET&&a.type!=V_SET)||(p->vars[in.a].declared_type==DECL_DATAFRAME&&a.type!=V_DATAFRAME)){value_free(&a);goto type_error;}value_free(&vars[in.a]);vars[in.a]=a;break;case BC_POP:if(!sp)goto stack_error;value_free(&stack[--sp]);break;case BC_DEBUG:{if(in.a<0||(size_t)in.a>=p->var_count)goto stack_error;size_t value_length=0;char *rendered=value_text(vars[in.a],&value_length);if(!rendered)goto oom;char *line=NULL;size_t line_length=0,line_capacity=0;bool ok=append_text(&line,&line_length,&line_capacity,p->vars[in.a].name,strlen(p->vars[in.a].name))&&append_text(&line,&line_length,&line_capacity," = ",3)&&append_text(&line,&line_length,&line_capacity,rendered,value_length)&&append_text(&line,&line_length,&line_capacity,"\n",1);free(rendered);if(!ok){free(line);goto oom;}if(io&&io->output)io->output(io->context,line,line_length);free(line);break;}
case BC_SAY_LINE:{if(!sp)goto stack_error;a=stack[--sp];size_t n=0;char *text=value_text(a,&n);value_free(&a);if(!text)goto oom;char *line=(char*)realloc(text,n+2);if(!line){free(text);goto oom;}line[n]='\n';line[n+1]=0;if(io&&io->output)io->output(io->context,line,n+1);free(line);break;}
case BC_SAY:if(!sp)goto stack_error;a=stack[--sp];if(in.a&&io&&io->output)io->output(io->context," ",1);{size_t n=0;char *s=value_text(a,&n);if(!s){value_free(&a);goto oom;}if(io&&io->output)io->output(io->context,s,n);free(s);}value_free(&a);break;case BC_ASK_STACK:{if(!sp)goto stack_error;a=stack[--sp];size_t prompt_length=0;char *prompt=value_text(a,&prompt_length);value_free(&a);if(!prompt)goto oom;if(prompt_length&&prompt[prompt_length-1]!=' '&&prompt[prompt_length-1]!='\n'){char *grown=(char*)realloc(prompt,prompt_length+2);if(!grown){free(prompt);goto oom;}prompt=grown;prompt[prompt_length++]=' ';prompt[prompt_length]=0;}if(io&&io->output)io->output(io->context,prompt,prompt_length);free(prompt);if(in.destination<0||(size_t)in.destination>=p->var_count||(p->vars[in.destination].declared_type!=DECL_DYNAMIC&&p->vars[in.destination].declared_type!=DECL_WORD))goto type_error;if(!io||!io->input)goto input_error;size_t capacity=1024u*1024u;char *buffer=(char*)malloc(capacity+1);if(!buffer)goto oom;size_t written=0;if(!io->input(io->context,"",0,buffer,capacity,&written)||written>capacity){free(buffer);goto input_error;}buffer[written]=0;value_free(&vars[in.destination]);vars[in.destination].type=V_STRING;vars[in.destination].length=written;vars[in.destination].text=buffer;break;}
case BC_ASK:{int sid=(int)in.number;char buffer[4096];size_t n=0;if(in.a<0||(size_t)in.a>=p->var_count||(p->vars[in.a].declared_type!=DECL_DYNAMIC&&p->vars[in.a].declared_type!=DECL_WORD))goto type_error;if(!io||!io->input||!io->input(io->context,p->strings[sid].text,p->strings[sid].length,buffer,sizeof(buffer)-1,&n)||n>=sizeof(buffer))goto input_error;buffer[n]=0;value_free(&vars[in.a]);vars[in.a].type=V_STRING;vars[in.a].text=slice(buffer,n);vars[in.a].length=n;if(!vars[in.a].text)goto oom;break;}case BC_JUMP:pc=(size_t)in.a;while(try_count&&(pc<try_frames[try_count-1].start_pc||pc>=try_frames[try_count-1].end_pc))try_count--;break;case BC_JUMP_FALSE:if(!sp)goto stack_error;a=stack[--sp];if(!truth(a))pc=(size_t)in.a;value_free(&a);break;case BC_NOT:case BC_NEG:case BC_SQRT:if(!sp)goto stack_error;a=stack[--sp];if(in.op==BC_NOT){r.type=V_BOOL;r.boolean=!truth(a);}else{if(!numeric(a,&x)){value_free(&a);goto type_error;}r.type=V_NUMBER;r.number=in.op==BC_NEG?-x:sqrt(x);}value_free(&a);if(r.type==V_NUMBER&&!isfinite(r.number)){value_free(&r);goto nonfinite;}if(!push(stack,&sp,r))goto stack_error;break;default:if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];r.type=V_NUMBER;if(in.op==BC_ADD&&(a.type==V_STRING||b.type==V_STRING)){size_t an,bn;char *as=value_text(a,&an),*bs=value_text(b,&bn);if(an>SIZE_MAX-bn-1){free(as);free(bs);value_free(&a);value_free(&b);goto oom;}r.text=(char*)malloc(an+bn+1);if(!as||!bs||!r.text){free(as);free(bs);free(r.text);value_free(&a);value_free(&b);goto oom;}memcpy(r.text,as,an);memcpy(r.text+an,bs,bn);r.text[an+bn]=0;r.length=an+bn;r.type=V_STRING;free(as);free(bs);}else if(in.op==BC_EQ||in.op==BC_NE){bool eq;if(a.type==V_STRING&&b.type==V_STRING)eq=a.length==b.length&&!memcmp(a.text,b.text,a.length);else if(numeric(a,&x)&&numeric(b,&y))eq=x==y;else if(a.type!=b.type)eq=false;else if(a.type==V_LIST)eq=a.list==b.list;else if(a.type==V_DICT||a.type==V_SET)eq=a.dict==b.dict;else if(a.type==V_NIL)eq=true;else eq=truth(a)==truth(b);r.type=V_BOOL;r.boolean=in.op==BC_EQ?eq:!eq;}else{if(in.op==BC_AND||in.op==BC_OR){r.type=V_BOOL;r.boolean=in.op==BC_AND?(truth(a)&&truth(b)):(truth(a)||truth(b));}else{if(!numeric(a,&x)||!numeric(b,&y)){value_free(&a);value_free(&b);goto type_error;}switch(in.op){case BC_ADD:r.number=x+y;break;case BC_SUB:r.number=x-y;break;case BC_MUL:r.number=x*y;break;case BC_DIV:if(y==0){value_free(&a);value_free(&b);goto divzero;}r.number=x/y;break;case BC_MOD:if(y==0){value_free(&a);value_free(&b);goto divzero;}r.number=fmod(x,y);break;case BC_POW:r.number=pow(x,y);break;case BC_LT:r.type=V_BOOL;r.boolean=x<y;break;case BC_LE:r.type=V_BOOL;r.boolean=x<=y;break;case BC_GT:r.type=V_BOOL;r.boolean=x>y;break;case BC_GE:r.type=V_BOOL;r.boolean=x>=y;break;case BC_AND:r.type=V_BOOL;r.boolean=truth(a)&&truth(b);break;case BC_OR:r.type=V_BOOL;r.boolean=truth(a)||truth(b);break;default:value_free(&a);value_free(&b);goto type_error;}}}value_free(&a);value_free(&b);if(r.type==V_NUMBER&&!isfinite(r.number)){value_free(&r);goto nonfinite;}if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}}
success:
    if(!shared_state){vm_ai_registry_destroy(&state->ai_registry);vm_pixel_registry_destroy(&state->pixel_registry);}
    if(parent_program&&parent_vars){for(size_t i=0;i<p->var_count;i++)if(p->vars[i].owner_function<0){for(size_t j=0;j<parent_program->var_count;j++)if(parent_program->vars[j].owner_function<0&&strcmp(p->vars[i].name,parent_program->vars[j].name)==0){vm_value value=vars[i];int type=parent_program->vars[j].declared_type;bool valid=type==DECL_DYNAMIC||(type==DECL_NUMBER&&value.type==V_NUMBER)||((type==DECL_WORD||type==DECL_CODE)&&value.type==V_STRING)||(type==DECL_BOOL&&value.type==V_BOOL)||(type==DECL_LIST&&value.type==V_LIST)||(type==DECL_COLOR&&value.type==V_STRING)||(type==DECL_DICT&&value.type==V_DICT)||(type==DECL_SET&&value.type==V_SET)||(type==DECL_DATAFRAME&&value.type==V_DATAFRAME);if(!valid){trg_diagnostic_set(d,TRG_ERROR_TYPE,"TRGVM",active_line,1,"dynamic code changed a variable to an incompatible type");goto raise_error;}vm_value copied={0};if(!value_copy(&copied,&value))goto oom;value_free(&parent_vars[j]);parent_vars[j]=copied;break;}}}
    for(size_t f=0;f<frame_count;f++){if(frames[f].saved_locals){vm_function *fn=&p->functions[frames[f].function_index];for(size_t j=0;j<fn->local_count;j++)value_free(&frames[f].saved_locals[j]);free(frames[f].saved_locals);}}
    for(size_t i=0;i<VM_MAX_VARS;i++) value_free(&vars[i]);
    while(sp) value_free(&stack[--sp]);
    return true;
stack_error:trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"bytecode stack underflow or overflow");goto raise_error;
type_error:trg_diagnostic_set(d,TRG_ERROR_TYPE,"TRGVM",active_line,1,"value cannot be used with this operator");goto raise_error;
assertion_error:trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"TRG assertion failed");goto raise_error;
bounds_error:trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"list index is outside the valid range");goto raise_error;
divzero:trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"division by zero");goto raise_error;
nonfinite:trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"numeric result is not finite");goto raise_error;
input_error:trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"ask requires a working input callback");goto raise_error;
raise_error:runtime_error_count++;if(try_count){vm_try_frame handler=try_frames[--try_count];while(frame_count>handler.frame_depth){vm_frame *active=&frames[--frame_count];vm_function *fn=&p->functions[active->function_index];for(size_t j=0;j<fn->local_count;j++){int slot=fn->locals[j];value_free(&vars[slot]);vars[slot]=active->saved_locals[j];memset(&active->saved_locals[j],0,sizeof(vm_value));}free(active->saved_locals);active->saved_locals=NULL;}while(sp>handler.stack_depth)value_free(&stack[--sp]);if(handler.error_slot>=0&&(size_t)handler.error_slot<p->var_count){value_free(&vars[handler.error_slot]);vars[handler.error_slot].type=V_STRING;vars[handler.error_slot].length=strlen(d->message);vars[handler.error_slot].text=slice(d->message,vars[handler.error_slot].length);if(!vars[handler.error_slot].text)goto cleanup;}pc=handler.handler_pc;trg_diagnostic_clear(d);if(pc>=p->code_count)goto success;goto execute_next;}goto cleanup;
oom:trg_diagnostic_set(d,TRG_ERROR_OUT_OF_MEMORY,"TRGVM",active_line,1,"out of memory");
cleanup:if(!shared_state){vm_ai_registry_destroy(&state->ai_registry);vm_pixel_registry_destroy(&state->pixel_registry);}for(size_t f=0;f<frame_count;f++){if(frames[f].saved_locals){vm_function *fn=&p->functions[frames[f].function_index];for(size_t j=0;j<fn->local_count;j++)value_free(&frames[f].saved_locals[j]);free(frames[f].saved_locals);}}for(size_t i=0;i<VM_MAX_VARS;i++)value_free(&vars[i]);while(sp)value_free(&stack[--sp]);return false;}
bool trg_vm_run(const trg_vm_program *p,const trg_vm_io *io,trg_diagnostic *d){return vm_run_internal(p,io,d,NULL,NULL,0,NULL);}
){if(!host||!host->get||!host->get(host->context,textarg+1,strlen(textarg+1),&input))goto done;
  if(input.kind==TRG_VM_HOST_WORD){input_text=slice(input.text?input.text:"",input.text_length);input_length=input.text_length;}
  else if(input.kind==TRG_VM_HOST_NUMBER){char b[96];int n=snprintf(b,sizeof(b),"%.15g",input.number);if(n<0)goto done;input_text=slice(b,(size_t)n);input_length=(size_t)n;}
  else if(input.kind==TRG_VM_HOST_BOOL){const char *b=input.boolean?"true":"false";input_length=strlen(b);input_text=slice(b,input_length);}
 }else{input_length=strlen(textarg);input_text=slice(textarg,input_length);}
 if(!input_text)goto done;
 size_t position=0,match_length=0;bool found=vm_regex_search(input_text,pattern,&position,&match_length);
 if(strcmp(op,"match")==0){trg_vm_host_value v={0};v.kind=TRG_VM_HOST_BOOL;v.boolean=found;ok=host&&host->set&&host->set(host->context,dest,strlen(dest),&v);}
 else if(strcmp(op,"search")==0){trg_vm_host_value v={0};v.kind=TRG_VM_HOST_NUMBER;v.number=found?(double)position:-1.0;ok=host&&host->set&&host->set(host->context,dest,strlen(dest),&v);}
 else if(strcmp(op,"replace")==0&&extra&&found){
  size_t replacement_length=strlen(extra),total;if(position>SIZE_MAX-replacement_length||position+replacement_length>SIZE_MAX-(input_length-position-match_length))goto done;
  total=position+replacement_length+(input_length-position-match_length);char *output=(char*)malloc(total+1);if(!output)goto done;
  memcpy(output,input_text,position);memcpy(output+position,extra,replacement_length);memcpy(output+position+replacement_length,input_text+position+match_length,input_length-position-match_length);output[total]=0;
  trg_vm_host_value v={0};v.kind=TRG_VM_HOST_WORD;v.text=output;v.text_length=total;ok=host&&host->set&&host->set(host->context,dest,strlen(dest),&v);free(output);
 }else if(strcmp(op,"replace")==0&&extra){trg_vm_host_value v={0};v.kind=TRG_VM_HOST_WORD;v.text=input_text;v.text_length=input_length;ok=host&&host->set&&host->set(host->context,dest,strlen(dest),&v);}
 free(input_text);
done:free(root);free(op);free(textarg);free(pattern);free(extra);free(dest);free(line);return ok;
}
typedef struct vm_pixel_buffer {char *name;uint32_t *pixels;size_t width,height;bool visible;} vm_pixel_buffer;
typedef struct vm_pixel_registry {vm_pixel_buffer *items;size_t count,capacity;} vm_pixel_registry;
static void vm_pixel_registry_destroy(vm_pixel_registry *registry){if(!registry)return;for(size_t i=0;i<registry->count;i++){free(registry->items[i].name);free(registry->items[i].pixels);}free(registry->items);memset(registry,0,sizeof(*registry));}
static vm_pixel_buffer *vm_pixel_find(vm_pixel_registry *registry,const char *name){for(size_t i=0;i<registry->count;i++)if(strcmp(registry->items[i].name,name)==0)return &registry->items[i];return NULL;}
static bool vm_pixel_number(const char *text,long long *value){if(!text||!*text)return false;char *end=NULL;errno=0;long long n=strtoll(text,&end,0);if(errno==ERANGE||!end||*end)return false;*value=n;return true;}
static bool vm_pixel_color(const char *text,uint32_t *value){if(!text)return false;char *end=NULL;errno=0;unsigned long n;if(*text=='#'){text++;if(strlen(text)!=8)return false;n=strtoul(text,&end,16);}else n=strtoul(text,&end,0);if(errno||!end||*end||n>UINT32_MAX)return false;*value=(uint32_t)n;return true;}
static bool vm_pixel_set_output(const trg_vm_host_api *host,const char *name,double number){trg_vm_host_value value={0};value.kind=TRG_VM_HOST_NUMBER;value.number=number;return host&&host->set&&host->set(host->context,name,strlen(name),&value);}
static bool vm_pixel_command(vm_pixel_registry *registry,const char *source,const trg_vm_host_api *host,trg_vm_pixel_present_fn present,void *context){
 char *line=slice(source,strlen(source));if(!line)return false;char *cursor=line;char *root=vm_ai_next(&cursor),*op=vm_ai_next(&cursor),*name=vm_ai_next(&cursor);bool ok=false;
 if(!root||strcmp(root,"pixel_buffer")||!op||!name){free(line);return false;}
 vm_pixel_buffer *buffer=vm_pixel_find(registry,name);
 if(strcmp(op,"create")==0){
  char *wtext=vm_ai_next(&cursor),*htext=vm_ai_next(&cursor),*initial=vm_ai_next(&cursor);long long w=0,h=0;uint32_t background=0;bool color_ok=!initial||vm_pixel_color(initial,&background);
  if(wtext&&htext&&color_ok&&vm_pixel_number(wtext,&w)&&vm_pixel_number(htext,&h)&&w>0&&h>0&&w<=4096&&h<=4096&&(uint64_t)w*(uint64_t)h<=16777216u&&!buffer&&registry->count<64&&grow((void**)&registry->items,&registry->capacity,registry->count,sizeof(*registry->items))){
   size_t pixel_count=(size_t)w*(size_t)h;uint32_t *pixels=(uint32_t*)malloc(pixel_count*sizeof(uint32_t));char *copy=slice(name,strlen(name));
   if(pixels&&copy){for(size_t i=0;i<pixel_count;i++)pixels[i]=background;buffer=&registry->items[registry->count++];*buffer=(vm_pixel_buffer){copy,pixels,(size_t)w,(size_t)h,true};ok=true;}else{free(pixels);free(copy);}
  }
 }else if(buffer&&strcmp(op,"address")==0){
  char *xtext=vm_ai_next(&cursor),*ytext=vm_ai_next(&cursor),*dest=vm_ai_next(&cursor);long long x=0,y=0;
  if(xtext&&ytext&&dest&&vm_pixel_number(xtext,&x)&&vm_pixel_number(ytext,&y)&&x>=0&&y>=0&&(uint64_t)x<buffer->width&&(uint64_t)y<buffer->height)ok=vm_pixel_set_output(host,dest,(double)((size_t)y*buffer->width+(size_t)x));
 }else if(buffer&&strcmp(op,"row")==0){
  char *ytext=vm_ai_next(&cursor),*dest=vm_ai_next(&cursor);long long y=0;
  if(ytext&&dest&&vm_pixel_number(ytext,&y)&&y>=0&&(uint64_t)y<buffer->height)ok=vm_pixel_set_output(host,dest,(double)((size_t)y*buffer->width));
 }else if(buffer&&(strcmp(op,"read")==0||strcmp(op,"write")==0)){
  char *atext=vm_ai_next(&cursor),*value=vm_ai_next(&cursor);long long address=0;
  if(atext&&value&&vm_pixel_number(atext,&address)&&address>=0&&(uint64_t)address<buffer->width*buffer->height){
   if(strcmp(op,"read")==0){ok=vm_pixel_set_output(host,value,(double)buffer->pixels[address]);}
   else{uint32_t color=0;if(vm_pixel_color(value,&color)){buffer->pixels[address]=color;ok=true;}}
  }
 }else if(buffer&&(strcmp(op,"get")==0||strcmp(op,"set")==0)){
  char *xtext=vm_ai_next(&cursor),*ytext=vm_ai_next(&cursor),*value=vm_ai_next(&cursor);long long x=0,y=0;
  if(xtext&&ytext&&value&&vm_pixel_number(xtext,&x)&&vm_pixel_number(ytext,&y)&&x>=0&&y>=0&&(uint64_t)x<buffer->width&&(uint64_t)y<buffer->height){
   size_t address=(size_t)y*buffer->width+(size_t)x;
   if(strcmp(op,"get")==0)ok=vm_pixel_set_output(host,value,(double)buffer->pixels[address]);
   else{uint32_t color=0;if(vm_pixel_color(value,&color)){buffer->pixels[address]=color;ok=true;}}
  }
 }else if(buffer&&strcmp(op,"fill")==0){
  char *xtext=vm_ai_next(&cursor),*ytext=vm_ai_next(&cursor),*wtext=vm_ai_next(&cursor),*htext=vm_ai_next(&cursor),*color_text=vm_ai_next(&cursor);long long x=0,y=0,w=0,h=0;uint32_t color=0;
  if(xtext&&ytext&&wtext&&htext&&color_text&&vm_pixel_number(xtext,&x)&&vm_pixel_number(ytext,&y)&&vm_pixel_number(wtext,&w)&&vm_pixel_number(htext,&h)&&vm_pixel_color(color_text,&color)&&x>=0&&y>=0&&w>0&&h>0&&(uint64_t)x+(uint64_t)w<=buffer->width&&(uint64_t)y+(uint64_t)h<=buffer->height){
   for(long long row=0;row<h;row++)for(long long col=0;col<w;col++)buffer->pixels[((size_t)y+(size_t)row)*buffer->width+(size_t)x+(size_t)col]=color;ok=true;
  }
 }else if(buffer&&strcmp(op,"line")==0){
  char *x0t=vm_ai_next(&cursor),*y0t=vm_ai_next(&cursor),*x1t=vm_ai_next(&cursor),*y1t=vm_ai_next(&cursor),*ct=vm_ai_next(&cursor);long long x0=0,y0=0,x1=0,y1=0;uint32_t color=0;
  if(x0t&&y0t&&x1t&&y1t&&ct&&vm_pixel_number(x0t,&x0)&&vm_pixel_number(y0t,&y0)&&vm_pixel_number(x1t,&x1)&&vm_pixel_number(y1t,&y1)&&vm_pixel_color(ct,&color)&&x0>=0&&y0>=0&&x1>=0&&y1>=0&&(uint64_t)x0<buffer->width&&(uint64_t)x1<buffer->width&&(uint64_t)y0<buffer->height&&(uint64_t)y1<buffer->height){
   long long dx=llabs(x1-x0),sx=x0<x1?1:-1,dy=-llabs(y1-y0),sy=y0<y1?1:-1,err=dx+dy;
   for(;;){buffer->pixels[(size_t)y0*buffer->width+(size_t)x0]=color;if(x0==x1&&y0==y1)break;long long twice=2*err;if(twice>=dy){err+=dy;x0+=sx;}if(twice<=dx){err+=dx;y0+=sy;}}ok=true;
  }
 }else if(buffer&&strcmp(op,"clear")==0){
  char *ct=vm_ai_next(&cursor);uint32_t color=0;if(ct&&vm_pixel_color(ct,&color)){for(size_t i=0;i<buffer->width*buffer->height;i++)buffer->pixels[i]=color;ok=true;}
 }else if(buffer&&(strcmp(op,"hide")==0||strcmp(op,"show")==0)){buffer->visible=strcmp(op,"show")==0;if(present)present(context,buffer->name,buffer->width,buffer->height,buffer->pixels,buffer->visible);ok=true;}
 else if(buffer&&strcmp(op,"present")==0){if(present)present(context,buffer->name,buffer->width,buffer->height,buffer->pixels,buffer->visible);ok=true;}
 free(line);return ok;
}
static bool vm_ai_command(vm_ai_registry *registry,const char *source,const trg_vm_host_api *host){
    if(!registry||!registry->loaded)return false;
    char *line=slice(source,strlen(source));if(!line)return false;char *cursor=line;char *root=vm_ai_next(&cursor),*op=vm_ai_next(&cursor);bool ok=false;
    if(!root||strcmp(root,"ai")!=0||!op){free(line);return false;}
    if(strcmp(op,"network")==0||strcmp(op,"create")==0){
        char *name=vm_ai_next(&cursor),*shape=vm_ai_next(&cursor);double *sizes_d=NULL;size_t count=0;size_t sizes[6]={0};
        if(name&&shape&&vm_ai_parse_vector(shape,&sizes_d,&count)){
            if(strcmp(op,"create")==0){if(count==1&&sizes_d[0]>=1&&sizes_d[0]<=64){sizes[0]=(size_t)sizes_d[0];sizes[1]=1;count=2;}else count=0;}
            else if(count>=2&&count<=6){for(size_t i=0;i<count;i++)if(sizes_d[i]<1||sizes_d[i]>64||floor(sizes_d[i])!=sizes_d[i])count=0;else sizes[i]=(size_t)sizes_d[i];}
            if(count)ok=vm_ai_create(registry,name,sizes,count);
        }free(sizes_d);
    }else if(strcmp(op,"teach")==0){
        char *name=vm_ai_next(&cursor),*vector=vm_ai_next(&cursor),*target=vm_ai_next(&cursor);vm_ai_model *m=name?vm_ai_find(registry,name):NULL;double *inputs=NULL;size_t count=0;
        if(m&&m->example_count<10000&&vector&&target&&vm_ai_parse_vector(vector,&inputs,&count)&&count==m->sizes[0]){char *end=NULL;errno=0;double expected=strtod(target,&end);if(end&&!*end&&errno!=ERANGE&&isfinite(expected)&&(expected==0.0||expected==1.0)&&grow((void**)&m->examples,&m->example_capacity,m->example_count,sizeof(*m->examples))){m->examples[m->example_count++]=(vm_ai_example){inputs,expected};inputs=NULL;ok=true;}}
        free(inputs);
    }else if(strcmp(op,"train")==0){
        char *name=vm_ai_next(&cursor),*epochs_text=vm_ai_next(&cursor),*rate_text=vm_ai_next(&cursor);vm_ai_model *m=name?vm_ai_find(registry,name):NULL;
        if(m&&epochs_text){char *end=NULL;errno=0;double epochs=strtod(epochs_text,&end);double rate=0.4;if(end&&!*end&&errno!=ERANGE&&epochs>=1&&epochs<=1000000&&floor(epochs)==epochs){if(rate_text){errno=0;rate=strtod(rate_text,&end);if(!end||*end||errno==ERANGE)rate=-1;}ok=vm_ai_train(m,(size_t)epochs,rate);}}
    }else if(strcmp(op,"predict")==0||strcmp(op,"classify")==0){
        char *name=vm_ai_next(&cursor),*vector=vm_ai_next(&cursor),*destination=vm_ai_next(&cursor);vm_ai_model *m=name?vm_ai_find(registry,name):NULL;double *inputs=NULL;size_t count=0;double prediction=0;
        if(m&&vector&&destination&&vm_ai_parse_vector(vector,&inputs,&count)&&count==m->sizes[0]&&vm_ai_predict(m,inputs,&prediction,NULL)){if(strcmp(op,"predict")==0)ok=vm_ai_set_number(host,destination,prediction);else ok=vm_ai_set_bool(host,destination,prediction>=0.5);}free(inputs);
    }else if(strcmp(op,"evaluate")==0){
        char *name=vm_ai_next(&cursor),*accuracy_name=vm_ai_next(&cursor),*mse_name=vm_ai_next(&cursor);vm_ai_model *m=name?vm_ai_find(registry,name):NULL;
        if(m&&m->example_count&&accuracy_name&&mse_name){double correct=0,mse=0;for(size_t i=0;i<m->example_count;i++){double prediction=0;if(!vm_ai_predict(m,m->examples[i].inputs,&prediction,NULL)){mse=-1;break;}double delta=prediction-m->examples[i].expected;mse+=delta*delta;if((prediction>=0.5)==(m->examples[i].expected>=0.5))correct++;}if(mse>=0)ok=vm_ai_set_number(host,accuracy_name,correct/(double)m->example_count)&&vm_ai_set_number(host,mse_name,mse/(double)m->example_count);}
    }else if(strcmp(op,"save")==0){
        char *name=vm_ai_next(&cursor),*path=vm_command_next(&cursor);vm_ai_model *m=name?vm_ai_find(registry,name):NULL;
        if(m&&path){char *safe_path=vm_project_path(path);if(safe_path){FILE *f=fopen(safe_path,"wb");if(f){const char magic[8]={'T','R','G','A','I','0','0','1'};ok=fwrite(magic,1,8,f)==8&&vm_ai_write_u32(f,(uint32_t)m->layer_count);for(size_t l=0;ok&&l<m->layer_count;l++)ok=vm_ai_write_u32(f,(uint32_t)m->sizes[l]);for(size_t l=1;ok&&l<m->layer_count;l++){size_t n=m->sizes[l]*m->sizes[l-1];for(size_t j=0;ok&&j<n;j++)ok=vm_ai_write_f64(f,m->weights[l][j]);for(size_t j=0;ok&&j<m->sizes[l];j++)ok=vm_ai_write_f64(f,m->biases[l][j]);}if(fclose(f)!=0)ok=false;}free(safe_path);}}
    }else if(strcmp(op,"load")==0){
        char *path=vm_command_next(&cursor),*name=vm_ai_next(&cursor);if(path&&name){char *safe_path=vm_project_path(path);if(safe_path){FILE *f=fopen(safe_path,"rb");if(f){char magic[8];uint32_t layers=0;size_t sizes[6]={0};bool read_ok=fread(magic,1,8,f)==8&&memcmp(magic,"TRGAI001",8)==0&&vm_ai_read_u32(f,&layers)&&layers>=2&&layers<=6;for(size_t l=0;read_ok&&l<layers;l++){uint32_t size=0;read_ok=vm_ai_read_u32(f,&size)&&size>=1&&size<=64;sizes[l]=(size_t)size;}read_ok=read_ok&&sizes[layers-1]==1;vm_ai_model *m=NULL;if(read_ok){read_ok=vm_ai_create(registry,name,sizes,layers);if(read_ok)m=vm_ai_find(registry,name);}if(m){for(size_t l=1;l<layers;l++){size_t n=sizes[l]*sizes[l-1];for(size_t j=0;read_ok&&j<n;j++)read_ok=vm_ai_read_f64(f,&m->weights[l][j]);for(size_t j=0;read_ok&&j<sizes[l];j++)read_ok=vm_ai_read_f64(f,&m->biases[l][j]);}if(fgetc(f)!=EOF)read_ok=false;if(!read_ok){vm_ai_model_destroy(m);registry->count--;}}ok=read_ok;(void)fclose(f);}free(safe_path);}}
    }
    free(line);return ok;
}

static bool vm_run_internal(const trg_vm_program *p,const trg_vm_io *io,trg_diagnostic *d,const trg_vm_program *parent_program,vm_value *parent_vars,unsigned depth,vm_runtime_state *shared_state){if(!p||!d)return false;trg_diagnostic_clear(d);if(depth>16){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",1,1,"dynamic code recursion limit exceeded");return false;}vm_runtime_state local_state={0};vm_runtime_state *state=shared_state?shared_state:&local_state;vm_value vars[VM_MAX_VARS]={0},stack[VM_MAX_STACK];size_t sp=0,active_line=1,steps=0,runtime_error_count=0;vm_frame frames[128];size_t frame_count=0;vm_try_frame try_frames[128];size_t try_count=0;memset(frames,0,sizeof(frames));memset(try_frames,0,sizeof(try_frames));for(size_t i=0;i<p->var_count;i++){if(p->vars[i].declared_type==DECL_NUMBER){vars[i].type=V_NUMBER;vars[i].number=0;}else if(p->vars[i].declared_type==DECL_WORD||p->vars[i].declared_type==DECL_CODE){vars[i].type=V_STRING;vars[i].text=slice("",0);if(!vars[i].text)goto oom;vars[i].length=0;}else if(p->vars[i].declared_type==DECL_BOOL){vars[i].type=V_BOOL;vars[i].boolean=0;}}if(parent_program&&parent_vars){for(size_t i=0;i<p->var_count;i++)if(p->vars[i].owner_function<0){for(size_t j=0;j<parent_program->var_count;j++)if(parent_program->vars[j].owner_function<0&&strcmp(p->vars[i].name,parent_program->vars[j].name)==0){value_free(&vars[i]);if(!value_copy(&vars[i],&parent_vars[j]))goto oom;break;}}}
size_t pc=0;while(pc<p->code_count){execute_next: if(++steps>10000000u){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"instruction execution limit exceeded");goto cleanup;}vm_ins in=p->code[pc++];active_line=in.line;vm_value a,b,r={0},key_value={0},dict_value={0};char *key=NULL;size_t key_length=0;int found=-1;double x,y;switch(in.op){case BC_HALT:goto success;case BC_MAKE_DATAFRAME:{vm_dataframe *table=(vm_dataframe*)calloc(1,sizeof(*table));if(!table)goto oom;table->references=1;r.type=V_DATAFRAME;r.dataframe=table;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_EXEC_CODE:{if(!sp)goto stack_error;a=stack[--sp];if(a.type!=V_STRING){value_free(&a);goto type_error;}char *combined=NULL;size_t combined_length=0,combined_capacity=0;for(size_t i=0;i<p->var_count;i++)if(p->vars[i].owner_function<0){if(!append_text(&combined,&combined_length,&combined_capacity,vm_decl_type_name(p->vars[i].declared_type),strlen(vm_decl_type_name(p->vars[i].declared_type)))||!append_text(&combined,&combined_length,&combined_capacity," ",1)||!append_text(&combined,&combined_length,&combined_capacity,p->vars[i].name,strlen(p->vars[i].name))||!append_text(&combined,&combined_length,&combined_capacity,"\n",1)){free(combined);value_free(&a);goto oom;}}if(!append_text(&combined,&combined_length,&combined_capacity,a.text,a.length)){free(combined);value_free(&a);goto oom;}value_free(&a);trg_vm_program *dynamic_program=NULL;if(!trg_vm_compile(combined,combined_length,"dynamic-code",&dynamic_program,d)){free(combined);goto raise_error;}free(combined);bool dynamic_ok=vm_run_internal(dynamic_program,io,d,p,vars,depth+1,state);trg_vm_program_destroy(dynamic_program);if(!dynamic_ok)goto raise_error;break;}
case BC_FILE_READ:{if(!sp)goto stack_error;a=stack[--sp];size_t path_n=0;char *path=value_text(a,&path_n);value_free(&a);if(!path)goto oom;char *safe_path=vm_project_path(path);free(path);path=safe_path;if(!path){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file path must remain inside the project directory");goto raise_error;}FILE *file=fopen(path,"rb");if(!file){free(path);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"cannot open file for reading");goto raise_error;}if(fseek(file,0,SEEK_END)!=0){fclose(file);free(path);goto type_error;}long size=ftell(file);if(size<0||size>64L*1024L*1024L||fseek(file,0,SEEK_SET)!=0){fclose(file);free(path);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file exceeds the 64 MiB read limit");goto raise_error;}r.type=V_STRING;r.length=(size_t)size;r.text=(char*)malloc(r.length+1);if(!r.text){fclose(file);free(path);goto oom;}if(r.length&&fread(r.text,1,r.length,file)!=r.length){fclose(file);free(path);value_free(&r);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"failed reading file");goto raise_error;}r.text[r.length]=0;fclose(file);free(path);if(in.destination<0||(size_t)in.destination>=p->var_count){value_free(&r);goto stack_error;}if(p->vars[in.destination].declared_type!=DECL_DYNAMIC&&p->vars[in.destination].declared_type!=DECL_WORD){value_free(&r);goto type_error;}value_free(&vars[in.destination]);vars[in.destination]=r;break;}
case BC_FILE_WRITE:case BC_FILE_APPEND:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];size_t path_n=0,data_n=0;char *path=value_text(a,&path_n),*data=value_text(b,&data_n);value_free(&a);value_free(&b);if(!path||!data){free(path);free(data);goto oom;}char *safe_path=vm_project_path(path);free(path);path=safe_path;if(!path){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file path must remain inside the project directory");goto raise_error;}FILE *file=fopen(path,in.op==BC_FILE_WRITE?"wb":"ab");if(!file){free(path);free(data);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"cannot open file for writing");goto raise_error;}bool wrote=!data_n||fwrite(data,1,data_n,file)==data_n;int close_status=fclose(file);bool ok=wrote&&close_status==0;free(path);free(data);if(!ok){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"failed writing file");goto raise_error;}break;}
case BC_FILE_EXISTS:case BC_FILE_SIZE:{if(!sp)goto stack_error;a=stack[--sp];size_t path_n=0;char *path=value_text(a,&path_n);value_free(&a);if(!path)goto oom;char *safe_path=vm_project_path(path);free(path);path=safe_path;if(!path){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file path must remain inside the project directory");goto raise_error;}FILE *file=fopen(path,"rb");if(in.op==BC_FILE_EXISTS){r.type=V_BOOL;r.boolean=file!=NULL;if(file)fclose(file);}else{if(!file){free(path);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"cannot open file to measure size");goto raise_error;}if(fseek(file,0,SEEK_END)!=0){fclose(file);free(path);goto type_error;}long size=ftell(file);fclose(file);if(size<0){free(path);goto type_error;}r.type=V_NUMBER;r.number=(double)size;}free(path);if(in.destination<0||(size_t)in.destination>=p->var_count){value_free(&r);goto stack_error;}if(p->vars[in.destination].declared_type!=DECL_DYNAMIC&&(in.op==BC_FILE_EXISTS?p->vars[in.destination].declared_type!=DECL_BOOL:p->vars[in.destination].declared_type!=DECL_NUMBER)){value_free(&r);goto type_error;}value_free(&vars[in.destination]);vars[in.destination]=r;break;}
case BC_FILE_LIST:{if(!sp)goto stack_error;a=stack[--sp];size_t path_n=0;char *path=value_text(a,&path_n);value_free(&a);if(!path)goto oom;char *safe_path=vm_project_path(path);free(path);path=safe_path;if(!path){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file path must remain inside the project directory");goto raise_error;}vm_list *list=(vm_list*)calloc(1,sizeof(*list));if(!list){free(path);goto oom;}list->references=1;bool ok=true;
#ifdef _WIN32
size_t pattern_length=strlen(path);char *pattern=(char*)malloc(pattern_length+3);if(!pattern){free(path);r.type=V_LIST;r.list=list;value_free(&r);goto oom;}snprintf(pattern,pattern_length+3,"%s\\*",path);struct _finddata_t entry;intptr_t handle=_findfirst(pattern,&entry);free(pattern);if(handle==-1)ok=false;else{do{if(strcmp(entry.name,".")&&strcmp(entry.name,"..")){if(list->count>=100000||!grow((void**)&list->items,&list->capacity,list->count,sizeof(vm_value))){ok=false;break;}vm_value value={0};value.type=V_STRING;value.length=strlen(entry.name);value.text=slice(entry.name,value.length);if(!value.text){ok=false;break;}list->items[list->count++]=value;}}while(_findnext(handle,&entry)==0);_findclose(handle);}
#else
DIR *directory=opendir(path);if(!directory)ok=false;else{struct dirent *entry;while((entry=readdir(directory))!=NULL){if(strcmp(entry->d_name,".")&&strcmp(entry->d_name,"..")){if(list->count>=100000||!grow((void**)&list->items,&list->capacity,list->count,sizeof(vm_value))){ok=false;break;}vm_value value={0};value.type=V_STRING;value.length=strlen(entry->d_name);value.text=slice(entry->d_name,value.length);if(!value.text){ok=false;break;}list->items[list->count++]=value;}}closedir(directory);}
#endif
free(path);if(!ok){r.type=V_LIST;r.list=list;value_free(&r);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"unable to list directory");goto raise_error;}r.type=V_LIST;r.list=list;if(in.destination<0||(size_t)in.destination>=p->var_count){value_free(&r);goto stack_error;}if(p->vars[in.destination].declared_type!=DECL_DYNAMIC&&p->vars[in.destination].declared_type!=DECL_LIST){value_free(&r);goto type_error;}value_free(&vars[in.destination]);vars[in.destination]=r;break;}
case BC_FILE_IS_DIRECTORY:{if(!sp)goto stack_error;a=stack[--sp];size_t path_n=0;char *path=value_text(a,&path_n);value_free(&a);if(!path)goto oom;char *safe_path=vm_project_path(path);free(path);path=safe_path;if(!path){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file path must remain inside the project directory");goto raise_error;}struct stat info;r.type=V_BOOL;
#ifdef _WIN32
r.boolean=stat(path,&info)==0&&((info.st_mode&_S_IFMT)==_S_IFDIR);
#else
r.boolean=stat(path,&info)==0&&((info.st_mode&S_IFMT)==S_IFDIR);
#endif
free(path);if(in.destination<0||(size_t)in.destination>=p->var_count){value_free(&r);goto stack_error;}if(p->vars[in.destination].declared_type!=DECL_DYNAMIC&&p->vars[in.destination].declared_type!=DECL_BOOL){value_free(&r);goto type_error;}value_free(&vars[in.destination]);vars[in.destination]=r;break;}
case BC_FILE_MKDIR:case BC_FILE_RMDIR:{if(!sp)goto stack_error;a=stack[--sp];size_t path_n=0;char *path=value_text(a,&path_n);value_free(&a);if(!path)goto oom;char *safe_path=vm_project_path(path);free(path);path=safe_path;if(!path){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file path must remain inside the project directory");goto raise_error;}
#ifdef _WIN32
int result=in.op==BC_FILE_MKDIR?_mkdir(path):_rmdir(path);
#else
int result=in.op==BC_FILE_MKDIR?mkdir(path,0777):rmdir(path);
#endif
free(path);if(result!=0){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,in.op==BC_FILE_MKDIR?"unable to create directory":"unable to remove directory");goto raise_error;}break;}
case BC_FILE_DELETE:{if(!sp)goto stack_error;a=stack[--sp];size_t path_n=0;char *path=value_text(a,&path_n);value_free(&a);if(!path)goto oom;char *safe_path=vm_project_path(path);free(path);path=safe_path;if(!path){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file path must remain inside the project directory");goto raise_error;}bool ok=remove(path)==0;free(path);if(!ok){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"unable to delete file");goto raise_error;}break;}
case BC_FILE_COPY:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];size_t n=0;char *source=value_text(a,&n),*destination=value_text(b,&n);value_free(&a);value_free(&b);if(!source||!destination){free(source);free(destination);goto oom;}char *safe_source=vm_project_path(source),*safe_destination=vm_project_path(destination);free(source);free(destination);source=safe_source;destination=safe_destination;if(!source||!destination){free(source);free(destination);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file paths must remain inside the project directory");goto raise_error;}if(strcmp(source,destination)==0){free(source);free(destination);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"source and destination paths must differ");goto raise_error;}FILE *input=fopen(source,"rb"),*output=input?fopen(destination,"wb"):NULL;if(!input||!output){if(input)fclose(input);if(output)fclose(output);free(source);free(destination);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"unable to open source or destination for file copy");goto raise_error;}char buffer[65536];bool ok=true;size_t count;while((count=fread(buffer,1,sizeof(buffer),input))>0)if(fwrite(buffer,1,count,output)!=count){ok=false;break;}if(ferror(input))ok=false;if(fclose(input)!=0)ok=false;if(fclose(output)!=0)ok=false;free(source);free(destination);if(!ok){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file copy failed");goto raise_error;}break;}
case BC_FILE_MOVE:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];size_t n=0;char *source=value_text(a,&n),*destination=value_text(b,&n);value_free(&a);value_free(&b);if(!source||!destination){free(source);free(destination);goto oom;}char *safe_source=vm_project_path(source),*safe_destination=vm_project_path(destination);free(source);free(destination);source=safe_source;destination=safe_destination;if(!source||!destination){free(source);free(destination);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file paths must remain inside the project directory");goto raise_error;}bool ok=rename(source,destination)==0;free(source);free(destination);if(!ok){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file move failed");goto raise_error;}break;}
case BC_DATA_LOAD:{if(!sp)goto stack_error;a=stack[--sp];size_t path_length=0;char *path=value_text(a,&path_length);value_free(&a);if(!path)goto oom;char *safe_path=vm_project_path(path);free(path);path=safe_path;if(!path){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"file path must remain inside the project directory");goto raise_error;}char message[512];vm_dataframe *table=NULL;if(!dataframe_load_csv(path,&table,message,sizeof(message))){free(path);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,message);goto raise_error;}free(path);r.type=V_DATAFRAME;r.dataframe=table;int dest=in.destination;if(dest<0||(size_t)dest>=p->var_count){value_free(&r);goto stack_error;}if(p->vars[dest].declared_type!=DECL_DYNAMIC&&p->vars[dest].declared_type!=DECL_DATAFRAME){value_free(&r);goto type_error;}value_free(&vars[dest]);vars[dest]=r;break;}
case BC_DATA_ROWS:case BC_DATA_COLUMNS:{if(!sp)goto stack_error;a=stack[--sp];if(a.type!=V_DATAFRAME||!a.dataframe){value_free(&a);goto type_error;}r.type=V_NUMBER;r.number=(double)(in.op==BC_DATA_ROWS?a.dataframe->row_count:a.dataframe->column_count);value_free(&a);if(!push(stack,&sp,r))goto stack_error;break;}
case BC_DATA_MEAN:case BC_DATA_MEDIAN:case BC_DATA_STD:case BC_DATA_SUM:case BC_DATA_MIN:case BC_DATA_MAX:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_DATAFRAME||!a.dataframe||b.type!=V_STRING){value_free(&a);value_free(&b);goto type_error;}int column=dataframe_column(a.dataframe,b.text);if(column<0){value_free(&a);value_free(&b);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"CSV column not found");goto raise_error;}double *values=(double*)malloc((a.dataframe->row_count?a.dataframe->row_count:1)*sizeof(double));if(!values){value_free(&a);value_free(&b);goto oom;}size_t count=0;for(size_t i=0;i<a.dataframe->row_count;i++){double value;if(parse_data_number(a.dataframe->rows[i][column],&value))values[count++]=value;}value_free(&a);value_free(&b);if(!count){free(values);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"data statistic has no numeric values");goto raise_error;}double result=0;if(in.op==BC_DATA_SUM||in.op==BC_DATA_MEAN){for(size_t i=0;i<count;i++)result+=values[i];if(in.op==BC_DATA_MEAN)result/=(double)count;}else if(in.op==BC_DATA_MIN||in.op==BC_DATA_MAX){result=values[0];for(size_t i=1;i<count;i++)if((in.op==BC_DATA_MIN&&values[i]<result)||(in.op==BC_DATA_MAX&&values[i]>result))result=values[i];}else if(in.op==BC_DATA_MEDIAN){qsort(values,count,sizeof(double),compare_double);result=count%2?values[count/2]:(values[count/2-1]+values[count/2])/2.0;}else{for(size_t i=0;i<count;i++)result+=values[i];double mean=result/(double)count;result=0;for(size_t i=0;i<count;i++){double delta=values[i]-mean;result+=delta*delta;}result=sqrt(result/(double)count);}free(values);if(!isfinite(result))goto nonfinite;r.type=V_NUMBER;r.number=result;if(!push(stack,&sp,r))goto stack_error;break;}
case BC_DATA_AGGREGATE:{
 if(sp<4)goto stack_error;vm_value aggregation=stack[--sp],value_column=stack[--sp],group_column=stack[--sp],source=stack[--sp];
 if(source.type!=V_DATAFRAME||!source.dataframe||aggregation.type!=V_STRING||value_column.type!=V_STRING||group_column.type!=V_STRING){value_free(&aggregation);value_free(&value_column);value_free(&group_column);value_free(&source);goto type_error;}
 int group_index=dataframe_column(source.dataframe,group_column.text),value_index=dataframe_column(source.dataframe,value_column.text);
 if(group_index<0||value_index<0){value_free(&aggregation);value_free(&value_column);value_free(&group_column);value_free(&source);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"data aggregate column not found");goto raise_error;}if(source.dataframe->row_count>10000){value_free(&aggregation);value_free(&value_column);value_free(&group_column);value_free(&source);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"data aggregate is limited to 10000 source rows");goto raise_error;}
 bool is_count=strcmp(aggregation.text,"count")==0,is_sum=strcmp(aggregation.text,"sum")==0,is_mean=strcmp(aggregation.text,"mean")==0,is_min=strcmp(aggregation.text,"min")==0,is_max=strcmp(aggregation.text,"max")==0;
 if(!is_count&&!is_sum&&!is_mean&&!is_min&&!is_max){value_free(&aggregation);value_free(&value_column);value_free(&group_column);value_free(&source);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"unsupported dataframe aggregation");goto raise_error;}
 vm_dict *groups=(vm_dict*)calloc(1,sizeof(*groups));size_t *group_counts=(size_t*)calloc(source.dataframe->row_count?source.dataframe->row_count:1,sizeof(size_t));if(!groups||!group_counts){free(group_counts);free(groups);value_free(&aggregation);value_free(&value_column);value_free(&group_column);value_free(&source);goto oom;}groups->references=1;
 for(size_t row=0;row<source.dataframe->row_count;row++){
  const char *group=source.dataframe->rows[row][group_index];double number=0;
  if(!is_count&&!parse_data_number(source.dataframe->rows[row][value_index],&number))continue;
  int found_group=dict_find(groups,group);
  if(found_group<0){vm_value initial={0};initial.type=V_NUMBER;initial.number=is_count?1:number;if(!dict_store(groups,group,&initial)){free(group_counts);value_free(&aggregation);value_free(&value_column);value_free(&group_column);value_free(&source);r.type=V_DICT;r.dict=groups;value_free(&r);goto oom;}found_group=(int)groups->count-1;group_counts[found_group]=1;}
  else {group_counts[found_group]++;vm_value *current=&groups->entries[found_group].value;if(is_count||is_sum||is_mean)current->number+=is_count?1:number;else if(is_min&&number<current->number)current->number=number;else if(is_max&&number>current->number)current->number=number;}
 }
 if(is_mean)for(size_t group_id=0;group_id<groups->count;group_id++)if(group_counts[group_id])groups->entries[group_id].value.number/=(double)group_counts[group_id];
 free(group_counts);value_free(&aggregation);value_free(&value_column);value_free(&group_column);value_free(&source);r.type=V_DICT;r.dict=groups;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;
}
case BC_DATA_PIVOT:{
 if(sp<4)goto stack_error;vm_value value_name=stack[--sp],column_name=stack[--sp],row_name=stack[--sp],source=stack[--sp];
 if(source.type!=V_DATAFRAME||!source.dataframe||value_name.type!=V_STRING||column_name.type!=V_STRING||row_name.type!=V_STRING){value_free(&value_name);value_free(&column_name);value_free(&row_name);value_free(&source);goto type_error;}
 vm_dataframe *input=source.dataframe;if(input->row_count>10000){value_free(&value_name);value_free(&column_name);value_free(&row_name);value_free(&source);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"data pivot is limited to 10000 source rows");goto raise_error;}int row_col=dataframe_column(input,row_name.text),column_col=dataframe_column(input,column_name.text),value_col=dataframe_column(input,value_name.text);
 if(row_col<0||column_col<0||value_col<0){value_free(&value_name);value_free(&column_name);value_free(&row_name);value_free(&source);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"data pivot column not found");goto raise_error;}
 char **row_labels=(char**)calloc(input->row_count?input->row_count:1,sizeof(char*)),**column_labels=(char**)calloc(input->row_count?input->row_count:1,sizeof(char*));if(!row_labels||!column_labels){free(row_labels);free(column_labels);value_free(&value_name);value_free(&column_name);value_free(&row_name);value_free(&source);goto oom;}
 size_t row_count=0,column_count=0;bool labels_ok=true;
 for(size_t i=0;i<input->row_count;i++){
  const char *rv=input->rows[i][row_col],*cv=input->rows[i][column_col];bool seen=false;for(size_t j=0;j<row_count;j++)if(strcmp(row_labels[j],rv)==0){seen=true;break;}if(!seen){row_labels[row_count]=slice(rv,strlen(rv));if(!row_labels[row_count++]){labels_ok=false;break;}}
  seen=false;for(size_t j=0;j<column_count;j++)if(strcmp(column_labels[j],cv)==0){seen=true;break;}if(!seen){column_labels[column_count]=slice(cv,strlen(cv));if(!column_labels[column_count++]){labels_ok=false;break;}}
 }
 if(!labels_ok||column_count==SIZE_MAX||row_count&&column_count>1000000u/row_count){for(size_t i=0;i<row_count;i++)free(row_labels[i]);for(size_t i=0;i<column_count;i++)free(column_labels[i]);free(row_labels);free(column_labels);value_free(&value_name);value_free(&column_name);value_free(&row_name);value_free(&source);if(!labels_ok)goto oom;trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"data pivot exceeds the one-million-cell limit");goto raise_error;}
 size_t cell_count=row_count*column_count;double *matrix=(double*)calloc(cell_count?cell_count:1,sizeof(double));if(!matrix){for(size_t i=0;i<row_count;i++)free(row_labels[i]);for(size_t i=0;i<column_count;i++)free(column_labels[i]);free(row_labels);free(column_labels);value_free(&value_name);value_free(&column_name);value_free(&row_name);value_free(&source);goto oom;}
 for(size_t i=0;i<input->row_count;i++){size_t ri=0,ci=0;while(ri<row_count&&strcmp(row_labels[ri],input->rows[i][row_col])!=0)ri++;while(ci<column_count&&strcmp(column_labels[ci],input->rows[i][column_col])!=0)ci++;double number;if(ri<row_count&&ci<column_count&&parse_data_number(input->rows[i][value_col],&number))matrix[ri*column_count+ci]+=number;}
 vm_dataframe *pivot=(vm_dataframe*)calloc(1,sizeof(*pivot));if(!pivot){free(matrix);for(size_t i=0;i<row_count;i++)free(row_labels[i]);for(size_t i=0;i<column_count;i++)free(column_labels[i]);free(row_labels);free(column_labels);value_free(&value_name);value_free(&column_name);value_free(&row_name);value_free(&source);goto oom;}pivot->references=1;pivot->column_count=column_count+1;pivot->columns=(char**)calloc(pivot->column_count,sizeof(char*));const char **fields=(const char**)calloc(pivot->column_count,sizeof(char*));char **cells=(char**)calloc(column_count?column_count:1,sizeof(char*));bool built=pivot->columns&&fields&&cells;
 if(built){pivot->columns[0]=slice(row_name.text,row_name.length);built=pivot->columns[0]!=NULL;for(size_t j=0;built&&j<column_count;j++){pivot->columns[j+1]=slice(column_labels[j],strlen(column_labels[j]));if(!pivot->columns[j+1])built=false;}}
 for(size_t i=0;built&&i<row_count;i++){fields[0]=row_labels[i];for(size_t j=0;j<column_count;j++){char buffer[64];int n=snprintf(buffer,sizeof(buffer),"%.15g",matrix[i*column_count+j]);if(n<0||(size_t)n>=sizeof(buffer)){built=false;break;}cells[j]=slice(buffer,(size_t)n);if(!cells[j]){built=false;break;}fields[j+1]=cells[j];}if(built&&!dataframe_add_row(pivot,fields))built=false;for(size_t j=0;j<column_count;j++){free(cells[j]);cells[j]=NULL;}}
 free(matrix);for(size_t i=0;i<row_count;i++)free(row_labels[i]);for(size_t i=0;i<column_count;i++)free(column_labels[i]);free(row_labels);free(column_labels);free(fields);free(cells);value_free(&value_name);value_free(&column_name);value_free(&row_name);value_free(&source);
 if(!built){dataframe_destroy(pivot);goto oom;}r.type=V_DATAFRAME;r.dataframe=pivot;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;
}
case BC_DATA_FILTER:{if(sp<4)goto stack_error;vm_value threshold=stack[--sp],comparison=stack[--sp],column_value=stack[--sp],source=stack[--sp];if(source.type!=V_DATAFRAME||!source.dataframe||column_value.type!=V_STRING||comparison.type!=V_STRING){value_free(&threshold);value_free(&comparison);value_free(&column_value);value_free(&source);goto type_error;}int column=dataframe_column(source.dataframe,column_value.text);if(column<0){value_free(&threshold);value_free(&comparison);value_free(&column_value);value_free(&source);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"CSV filter column not found");goto raise_error;}size_t threshold_length=0;char *threshold_text=value_text(threshold,&threshold_length);double threshold_number=0;bool threshold_numeric=threshold_text&&parse_data_number(threshold_text,&threshold_number);vm_dataframe *filtered=dataframe_new_like(source.dataframe);if(!threshold_text||!filtered){free(threshold_text);value_free(&threshold);value_free(&comparison);value_free(&column_value);value_free(&source);if(filtered)dataframe_destroy(filtered);goto oom;}for(size_t i=0;i<source.dataframe->row_count;i++){const char *field=source.dataframe->rows[i][column];double field_number=0;bool field_numeric=threshold_numeric&&parse_data_number(field,&field_number);int cmp=field_numeric?(field_number<threshold_number?-1:field_number>threshold_number?1:0):strcmp(field,threshold_text);bool keep=false;const char *op=comparison.text;if(strcmp(op,">")==0)keep=cmp>0;else if(strcmp(op,">=")==0)keep=cmp>=0;else if(strcmp(op,"<")==0)keep=cmp<0;else if(strcmp(op,"<=")==0)keep=cmp<=0;else if(strcmp(op,"=")==0||strcmp(op,"==")==0)keep=cmp==0;else if(strcmp(op,"!=")==0)keep=cmp!=0;else if(strcmp(op,"contains")==0)keep=strstr(field,threshold_text)!=NULL;if(keep&&!dataframe_add_row(filtered,(const char *const*)source.dataframe->rows[i])){free(threshold_text);value_free(&threshold);value_free(&comparison);value_free(&column_value);value_free(&source);dataframe_destroy(filtered);goto oom;}}free(threshold_text);value_free(&threshold);value_free(&comparison);value_free(&column_value);value_free(&source);r.type=V_DATAFRAME;r.dataframe=filtered;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_DATA_SORT:{if(sp<3)goto stack_error;b=stack[--sp];key_value=stack[--sp];a=stack[--sp];if(a.type!=V_DATAFRAME||!a.dataframe||b.type!=V_STRING||key_value.type!=V_STRING){value_free(&a);value_free(&b);value_free(&key_value);goto type_error;}int column=dataframe_column(a.dataframe,key_value.text);if(column<0){value_free(&a);value_free(&b);value_free(&key_value);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"CSV sort column not found");goto raise_error;}bool descending=strcmp(b.text,"desc")==0||strcmp(b.text,"descending")==0;vm_dataframe *table=a.dataframe;for(size_t i=1;i<table->row_count;i++){char **row=table->rows[i];size_t j=i;while(j>0){const char *left=table->rows[j-1][column],*right=row[column];double ln=0,rn=0;int cmp;if(parse_data_number(left,&ln)&&parse_data_number(right,&rn))cmp=ln<rn?-1:ln>rn?1:0;else cmp=strcmp(left,right);if(descending?cmp>=0:cmp<=0)break;table->rows[j]=table->rows[j-1];j--;}table->rows[j]=row;}value_free(&a);value_free(&b);value_free(&key_value);break;}
case BC_DATA_UNIQUE:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_DATAFRAME||!a.dataframe||b.type!=V_STRING){value_free(&a);value_free(&b);goto type_error;}int column=dataframe_column(a.dataframe,b.text);if(column<0){value_free(&a);value_free(&b);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"CSV unique column not found");goto raise_error;}if(a.dataframe->row_count>10000){value_free(&a);value_free(&b);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"data unique is limited to 10000 source rows");goto raise_error;}size_t cap=a.dataframe->row_count;char **values=(char**)calloc(cap?cap:1,sizeof(char*));if(!values){value_free(&a);value_free(&b);goto oom;}size_t count=0;bool ok=true;for(size_t i=0;i<a.dataframe->row_count;i++){const char *field=a.dataframe->rows[i][column];bool seen=false;for(size_t j=0;j<count;j++)if(strcmp(values[j],field)==0){seen=true;break;}if(!seen){values[count]=slice(field,strlen(field));if(!values[count++]){ok=false;break;}}}if(ok)qsort(values,count,sizeof(char*),compare_string_pointer);char *joined=NULL;size_t joined_length=0,joined_capacity=0;for(size_t i=0;ok&&i<count;i++){if(i)ok=append_text(&joined,&joined_length,&joined_capacity,";",1);if(ok)ok=append_text(&joined,&joined_length,&joined_capacity,values[i],strlen(values[i]));}for(size_t i=0;i<count;i++)free(values[i]);free(values);value_free(&a);value_free(&b);if(!ok){free(joined);goto oom;}if(!joined){joined=slice("",0);if(!joined)goto oom;}r.type=V_STRING;r.text=joined;r.length=joined_length;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_DATA_GROUP:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_DATAFRAME||!a.dataframe||b.type!=V_STRING){value_free(&a);value_free(&b);goto type_error;}int column=dataframe_column(a.dataframe,b.text);if(column<0){value_free(&a);value_free(&b);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"CSV group column not found");goto raise_error;}if(a.dataframe->row_count>10000){value_free(&a);value_free(&b);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"data group is limited to 10000 source rows");goto raise_error;}vm_dict *dict=(vm_dict*)calloc(1,sizeof(*dict));if(!dict){value_free(&a);value_free(&b);goto oom;}dict->references=1;for(size_t i=0;i<a.dataframe->row_count;i++){const char *field=a.dataframe->rows[i][column];int index=dict_find(dict,field);if(index>=0)dict->entries[index].value.number+=1;else{vm_value count={0};count.type=V_NUMBER;count.number=1;if(!dict_store(dict,field,&count)){value_free(&a);value_free(&b);r.type=V_DICT;r.dict=dict;value_free(&r);goto oom;}}}value_free(&a);value_free(&b);r.type=V_DICT;r.dict=dict;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_DATA_JOIN:{if(sp<4)goto stack_error;vm_value right_key=stack[--sp],left_key=stack[--sp],right_value=stack[--sp],left_value=stack[--sp];if(right_key.type!=V_STRING||left_key.type!=V_STRING||right_value.type!=V_DATAFRAME||left_value.type!=V_DATAFRAME||!right_value.dataframe||!left_value.dataframe){value_free(&right_key);value_free(&left_key);value_free(&right_value);value_free(&left_value);goto type_error;}vm_dataframe *left=left_value.dataframe,*right=right_value.dataframe;int li=dataframe_column(left,left_key.text),ri=dataframe_column(right,right_key.text);if(li<0||ri<0){value_free(&right_key);value_free(&left_key);value_free(&right_value);value_free(&left_value);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"CSV join key not found");goto raise_error;}vm_dataframe *joined=(vm_dataframe*)calloc(1,sizeof(*joined));if(!joined){value_free(&right_key);value_free(&left_key);value_free(&right_value);value_free(&left_value);goto oom;}joined->references=1;joined->column_count=left->column_count;for(size_t j=0;j<right->column_count;j++)if(strcmp(right_key.text,left_key.text)!=0||j!=(size_t)ri)joined->column_count++;joined->columns=(char**)calloc(joined->column_count,sizeof(char*));if(joined->column_count&&!joined->columns){dataframe_destroy(joined);value_free(&right_key);value_free(&left_key);value_free(&right_value);value_free(&left_value);goto oom;}size_t col=0;bool copied=true;for(size_t j=0;j<left->column_count;j++){joined->columns[col]=slice(left->columns[j],strlen(left->columns[j]));if(!joined->columns[col++])copied=false;}for(size_t j=0;j<right->column_count;j++)if(strcmp(right_key.text,left_key.text)!=0||j!=(size_t)ri){joined->columns[col]=slice(right->columns[j],strlen(right->columns[j]));if(!joined->columns[col++])copied=false;}if(!copied){dataframe_destroy(joined);value_free(&right_key);value_free(&left_key);value_free(&right_value);value_free(&left_value);goto oom;}const char **row_values=(const char**)calloc(joined->column_count,sizeof(char*));if(joined->column_count&&!row_values){dataframe_destroy(joined);value_free(&right_key);value_free(&left_key);value_free(&right_value);value_free(&left_value);goto oom;}for(size_t i=0;i<left->row_count;i++)for(size_t j=0;j<right->row_count;j++)if(strcmp(left->rows[i][li],right->rows[j][ri])==0){col=0;for(size_t k=0;k<left->column_count;k++)row_values[col++]=left->rows[i][k];for(size_t k=0;k<right->column_count;k++)if(strcmp(right_key.text,left_key.text)!=0||k!=(size_t)ri)row_values[col++]=right->rows[j][k];if(!dataframe_add_row(joined,row_values)){free(row_values);dataframe_destroy(joined);value_free(&right_key);value_free(&left_key);value_free(&right_value);value_free(&left_value);goto oom;}}free(row_values);value_free(&right_key);value_free(&left_key);value_free(&right_value);value_free(&left_value);r.type=V_DATAFRAME;r.dataframe=joined;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_DATA_HEAD:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_DATAFRAME||!a.dataframe||!numeric(b,&x)||x<0||floor(x)!=x){value_free(&a);value_free(&b);goto type_error;}size_t limit=x>(double)a.dataframe->row_count?a.dataframe->row_count:(size_t)x;char *rendered=NULL;size_t length=0,capacity=0;for(size_t row=0;row<=limit;row++){for(size_t col=0;col<a.dataframe->column_count;col++){if(col&&!append_text(&rendered,&length,&capacity," | ",3)){free(rendered);value_free(&a);value_free(&b);goto oom;}const char *field=row==0?a.dataframe->columns[col]:a.dataframe->rows[row-1][col];if(!append_text(&rendered,&length,&capacity,field,strlen(field))){free(rendered);value_free(&a);value_free(&b);goto oom;}}if(!append_text(&rendered,&length,&capacity,"\n",1)){free(rendered);value_free(&a);value_free(&b);goto oom;}}if(io&&io->output)io->output(io->context,rendered,length);free(rendered);value_free(&a);value_free(&b);break;}
case BC_DATA_DROP:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_DATAFRAME||!a.dataframe||b.type!=V_STRING){value_free(&a);value_free(&b);goto type_error;}vm_dataframe *table=a.dataframe;int column=dataframe_column(table,b.text);if(column<0){value_free(&a);value_free(&b);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"CSV drop column not found");goto raise_error;}free(table->columns[column]);for(size_t row=0;row<table->row_count;row++){free(table->rows[row][column]);for(size_t col=(size_t)column+1;col<table->column_count;col++)table->rows[row][col-1]=table->rows[row][col];}for(size_t col=(size_t)column+1;col<table->column_count;col++)table->columns[col-1]=table->columns[col];table->column_count--;value_free(&a);value_free(&b);break;}
case BC_DATA_RENAME:{if(sp<3)goto stack_error;dict_value=stack[--sp];b=stack[--sp];a=stack[--sp];if(a.type!=V_DATAFRAME||!a.dataframe||b.type!=V_STRING||dict_value.type!=V_STRING){value_free(&a);value_free(&b);value_free(&dict_value);goto type_error;}int column=dataframe_column(a.dataframe,b.text);if(column<0||dataframe_column(a.dataframe,dict_value.text)>=0){value_free(&a);value_free(&b);value_free(&dict_value);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"CSV rename source missing or destination already exists");goto raise_error;}char *replacement=slice(dict_value.text,dict_value.length);if(!replacement){value_free(&a);value_free(&b);value_free(&dict_value);goto oom;}free(a.dataframe->columns[column]);a.dataframe->columns[column]=replacement;value_free(&a);value_free(&b);value_free(&dict_value);break;}
case BC_DATA_SHOW:{if(!sp)goto stack_error;a=stack[--sp];if(a.type!=V_DATAFRAME||!a.dataframe){value_free(&a);goto type_error;}char *rendered=NULL;size_t length=0,capacity=0;for(size_t row=0;row<=a.dataframe->row_count;row++){for(size_t col=0;col<a.dataframe->column_count;col++){if(col&&!append_text(&rendered,&length,&capacity," | ",3)){free(rendered);value_free(&a);goto oom;}const char *field=row==0?a.dataframe->columns[col]:a.dataframe->rows[row-1][col];if(!append_text(&rendered,&length,&capacity,field,strlen(field))){free(rendered);value_free(&a);goto oom;}}if(!append_text(&rendered,&length,&capacity,"\n",1)){free(rendered);value_free(&a);goto oom;}}if(io&&io->output)io->output(io->context,rendered,length);free(rendered);value_free(&a);break;}
case BC_DATA_SAVE:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_DATAFRAME||!a.dataframe||b.type!=V_STRING){value_free(&a);value_free(&b);goto type_error;}char *safe_path=vm_project_path(b.text);if(!safe_path){value_free(&a);value_free(&b);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"data output path must remain inside the project directory");goto raise_error;}bool ok=dataframe_save_csv(a.dataframe,safe_path);free(safe_path);value_free(&a);value_free(&b);if(!ok){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"unable to write CSV file");goto raise_error;}break;}
case BC_MATH:{int count=(int)in.number;if(count<1||count>4||sp<(size_t)count)goto stack_error;double values[4]={0};for(int i=count-1;i>=0;i--){vm_value value=stack[--sp];if(!numeric(value,&values[i])){value_free(&value);goto type_error;}value_free(&value);}r.type=V_NUMBER;switch(in.a){case 0:r.number=sin(values[0]);break;case 1:r.number=cos(values[0]);break;case 2:r.number=tan(values[0]);break;case 3:if(values[0]<0)goto nonfinite;r.number=sqrt(values[0]);break;case 4:r.number=round(values[0]);break;case 5:r.number=fabs(values[0]);break;case 6:r.number=floor(values[0]);break;case 7:r.number=ceil(values[0]);break;case 8:r.number=fmin(values[0],values[1]);break;case 9:r.number=fmax(values[0],values[1]);break;case 10:if(values[1]>values[2])goto type_error;r.number=fmin(fmax(values[0],values[1]),values[2]);break;case 11:r.number=hypot(values[2]-values[0],values[3]-values[1]);break;case 12:r.number=values[0]+values[1];break;case 13:r.number=values[0]-values[1];break;case 14:r.number=values[0]*values[1];break;case 15:if(values[1]==0)goto divzero;r.number=values[0]/values[1];break;default:goto type_error;}if(!isfinite(r.number))goto nonfinite;if(!push(stack,&sp,r))goto stack_error;break;}
case BC_INTERPOLATE:{if(!sp)goto stack_error;a=stack[--sp];if(a.type!=V_STRING){value_free(&a);goto type_error;}r.type=V_STRING;if(!interpolate_text(p,vars,a.text,a.length,&r.text,&r.length)){value_free(&a);goto oom;}value_free(&a);if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_IMPORT:{
 if(in.a<0||(size_t)in.a>=p->string_count)goto stack_error;
 const char *module_name=p->strings[in.a].text;size_t module_length=p->strings[in.a].length;
 if(io&&io->load_module&&io->load_module(io->context,module_name,module_length))break;
 if(strcmp(module_name,"ai")==0){state->ai_registry.loaded=true;break;}
 if(strcmp(module_name,"compression")==0){state->compression_loaded=true;break;}
 if(strcmp(module_name,"binary")==0){state->binary_loaded=true;break;}
 if(strcmp(module_name,"manual")==0||strcmp(module_name,"math")==0||strcmp(module_name,"string")==0||strcmp(module_name,"text")==0||strcmp(module_name,"data")==0||strcmp(module_name,"collections")==0||strcmp(module_name,"files")==0)break;
 if(strcmp(module_name,"ui")==0){state->ui_loaded=true;break;}
 if(strcmp(module_name,"all")==0){state->ai_registry.loaded=true;state->compression_loaded=true;state->binary_loaded=true;state->ui_loaded=true;break;}
 if(module_length>=4&&strcmp(module_name+module_length-4,".trg")==0){
  char *module_path=vm_project_path(module_name);if(!module_path){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"source module path must remain inside the project directory");goto raise_error;}
  FILE *module_file=fopen(module_path,"rb");if(!module_file){free(module_path);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"unable to open source module");goto raise_error;}
  if(fseek(module_file,0,SEEK_END)!=0){fclose(module_file);free(module_path);goto type_error;}long module_size=ftell(module_file);if(module_size<0||module_size>64L*1024L*1024L||fseek(module_file,0,SEEK_SET)!=0){fclose(module_file);free(module_path);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"source module exceeds the 64 MiB limit");goto raise_error;}
  char *module_source=(char*)malloc((size_t)module_size+1);if(!module_source){fclose(module_file);free(module_path);goto oom;}bool read_ok=!module_size||fread(module_source,1,(size_t)module_size,module_file)==(size_t)module_size;fclose(module_file);module_source[module_size]=0;
  if(!read_ok){free(module_source);free(module_path);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"failed reading source module");goto raise_error;}
  trg_vm_program *module_program=NULL;if(!trg_vm_compile(module_source,(size_t)module_size,module_path,&module_program,d)){free(module_source);free(module_path);goto raise_error;}free(module_source);
  if(module_program->function_count){trg_vm_program_destroy(module_program);free(module_path);trg_diagnostic_set(d,TRG_ERROR_UNSUPPORTED,"TRGVM",active_line,1,"C source modules currently export shared global values only; function exports are not yet supported");goto raise_error;}
  bool globals_match=true;for(size_t mi=0;mi<module_program->var_count;mi++)if(module_program->vars[mi].owner_function<0&&strncmp(module_program->vars[mi].name,"__trg_",6)!=0){bool found=false;for(size_t pi=0;pi<p->var_count;pi++)if(p->vars[pi].owner_function<0&&strcmp(module_program->vars[mi].name,p->vars[pi].name)==0){found=true;break;}if(!found){globals_match=false;break;}}
  if(!globals_match){trg_vm_program_destroy(module_program);free(module_path);trg_diagnostic_set(d,TRG_ERROR_UNSUPPORTED,"TRGVM",active_line,1,"declare each source-module global in the importing program before add");goto raise_error;}
  bool module_ok=vm_run_internal(module_program,io,d,p,vars,depth+1,state);trg_vm_program_destroy(module_program);free(module_path);if(!module_ok)goto raise_error;break;
 }
 trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"module import failed or no module loader is configured");goto raise_error;
}
case BC_HOST_COMMAND:{if(in.a<0||(size_t)in.a>=p->string_count)goto stack_error;vm_host_context host_context={p,vars,frames,frame_count};trg_vm_host_api host_api={&host_context,vm_host_get,vm_host_set};if(strncmp(p->strings[in.a].text,"pixel_buffer ",13)==0){if(!state->ui_loaded||!vm_pixel_command(&state->pixel_registry,p->strings[in.a].text,&host_api)){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"pixel_buffer command failed or UI module is not loaded");goto raise_error;}}else if(strncmp(p->strings[in.a].text,"ai ",3)==0){if(!vm_ai_command(&state->ai_registry,p->strings[in.a].text,&host_api)){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"AI command failed or its arguments are invalid");goto raise_error;}}else if(strncmp(p->strings[in.a].text,"compress ",9)==0){if(!state->compression_loaded||!vm_compress_command(p->strings[in.a].text,&host_api)){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"compression command failed or its arguments are invalid");goto raise_error;}}else if(strncmp(p->strings[in.a].text,"binary ",7)==0||strncmp(p->strings[in.a].text,"bit ",4)==0||strncmp(p->strings[in.a].text,"checksum ",9)==0){if(!state->binary_loaded||!vm_binary_command(p->strings[in.a].text,&host_api)){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"binary/bit/checksum command failed or its arguments are invalid");goto raise_error;}}else if(!io||!io->execute_command||!io->execute_command(io->context,p->strings[in.a].text,p->strings[in.a].length,&host_api)){trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"extension command failed or no host command handler is configured");goto raise_error;}break;}

case BC_MAKE_LIST:{size_t count=(size_t)in.a;if(count>sp)goto stack_error;vm_list *list=(vm_list*)calloc(1,sizeof(vm_list));if(!list)goto oom;list->references=1;if(count){list->items=(vm_value*)calloc(count,sizeof(vm_value));if(!list->items){free(list);goto oom;}list->capacity=list->count=count;for(size_t i=count;i>0;i--)list->items[i-1]=stack[--sp];}r.type=V_LIST;r.list=list;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_LIST_APPEND:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_LIST||!a.list){value_free(&a);value_free(&b);goto type_error;}vm_list *list=a.list;if(!grow((void**)&list->items,&list->capacity,list->count,sizeof(vm_value))){value_free(&a);value_free(&b);goto oom;}list->items[list->count++]=b;memset(&b,0,sizeof(b));value_free(&a);break;}
case BC_LIST_GET:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_LIST||!a.list||!numeric(b,&x)){value_free(&a);value_free(&b);goto type_error;}if(x<0||x>=(double)a.list->count||floor(x)!=x){value_free(&a);value_free(&b);goto bounds_error;}int dest=in.destination;if(dest<0||(size_t)dest>=p->var_count){value_free(&a);value_free(&b);goto stack_error;}if(!value_copy(&r,&a.list->items[(size_t)x])){value_free(&a);value_free(&b);goto oom;}if((p->vars[dest].declared_type==DECL_NUMBER&&r.type!=V_NUMBER)||(p->vars[dest].declared_type==DECL_WORD&&r.type!=V_STRING)||(p->vars[dest].declared_type==DECL_BOOL&&r.type!=V_BOOL)||(p->vars[dest].declared_type==DECL_LIST&&r.type!=V_LIST)){value_free(&r);value_free(&a);value_free(&b);goto type_error;}value_free(&vars[dest]);vars[dest]=r;value_free(&a);value_free(&b);break;}
case BC_LIST_PEEK_BACK:{if(!sp)goto stack_error;a=stack[--sp];if(a.type!=V_LIST||!a.list||!a.list->count){value_free(&a);trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"cannot peek an empty stack");goto raise_error;}if(in.destination<0||(size_t)in.destination>=p->var_count){value_free(&a);goto stack_error;}vm_value value={0};if(!value_copy(&value,&a.list->items[a.list->count-1])){value_free(&a);goto oom;}value_free(&a);if(p->vars[in.destination].declared_type!=DECL_DYNAMIC&&((p->vars[in.destination].declared_type==DECL_NUMBER&&value.type!=V_NUMBER)||(p->vars[in.destination].declared_type==DECL_WORD&&value.type!=V_STRING)||(p->vars[in.destination].declared_type==DECL_BOOL&&value.type!=V_BOOL)||(p->vars[in.destination].declared_type==DECL_LIST&&value.type!=V_LIST))){value_free(&value);goto type_error;}value_free(&vars[in.destination]);vars[in.destination]=value;break;}
case BC_LIST_POP_FRONT:{if(!sp)goto stack_error;a=stack[--sp];if(a.type!=V_LIST||!a.list){value_free(&a);goto type_error;}if(!a.list->count){value_free(&a);goto bounds_error;}int dest=in.destination;if(dest<0||(size_t)dest>=p->var_count){value_free(&a);goto stack_error;}r=a.list->items[0];if(a.list->count>1)memmove(&a.list->items[0],&a.list->items[1],(a.list->count-1)*sizeof(vm_value));a.list->count--;memset(&a.list->items[a.list->count],0,sizeof(vm_value));if((p->vars[dest].declared_type==DECL_NUMBER&&r.type!=V_NUMBER)||(p->vars[dest].declared_type==DECL_WORD&&r.type!=V_STRING)||(p->vars[dest].declared_type==DECL_BOOL&&r.type!=V_BOOL)||(p->vars[dest].declared_type==DECL_LIST&&r.type!=V_LIST)||(p->vars[dest].declared_type==DECL_COLOR&&r.type!=V_STRING)||(p->vars[dest].declared_type==DECL_DICT&&r.type!=V_DICT)||(p->vars[dest].declared_type==DECL_SET&&r.type!=V_SET)){value_free(&r);value_free(&a);goto type_error;}value_free(&vars[dest]);vars[dest]=r;value_free(&a);break;}
case BC_LIST_POP:{if(!sp)goto stack_error;a=stack[--sp];if(a.type!=V_LIST||!a.list){value_free(&a);goto type_error;}if(!a.list->count){value_free(&a);goto bounds_error;}int dest=in.destination;if(dest<0||(size_t)dest>=p->var_count){value_free(&a);goto stack_error;}r=a.list->items[--a.list->count];memset(&a.list->items[a.list->count],0,sizeof(vm_value));if((p->vars[dest].declared_type==DECL_NUMBER&&r.type!=V_NUMBER)||(p->vars[dest].declared_type==DECL_WORD&&r.type!=V_STRING)||(p->vars[dest].declared_type==DECL_BOOL&&r.type!=V_BOOL)||(p->vars[dest].declared_type==DECL_LIST&&r.type!=V_LIST)){value_free(&r);value_free(&a);goto type_error;}value_free(&vars[dest]);vars[dest]=r;value_free(&a);break;}
case BC_LENGTH:{if(!sp)goto stack_error;a=stack[--sp];r.type=V_NUMBER;if(a.type==V_LIST&&a.list)r.number=(double)a.list->count;else if(a.type==V_STRING)r.number=(double)a.length;else{value_free(&a);goto type_error;}value_free(&a);if(!push(stack,&sp,r))goto stack_error;break;}
case BC_LIST_INSERT:{if(sp<3)goto stack_error;vm_value inserted=stack[--sp],index_value=stack[--sp],list_value=stack[--sp];if(list_value.type!=V_LIST||!list_value.list||inserted.type==V_LIST||!numeric(index_value,&x)){value_free(&inserted);value_free(&index_value);value_free(&list_value);goto type_error;}vm_list *list=list_value.list;if(x<0||x>(double)list->count||floor(x)!=x){value_free(&inserted);value_free(&index_value);value_free(&list_value);goto bounds_error;}size_t index=(size_t)x;if(!grow((void**)&list->items,&list->capacity,list->count,sizeof(vm_value))){value_free(&inserted);value_free(&index_value);value_free(&list_value);goto oom;}if(index<list->count)memmove(&list->items[index+1],&list->items[index],(list->count-index)*sizeof(vm_value));list->items[index]=inserted;list->count++;value_free(&index_value);value_free(&list_value);break;}
case BC_LIST_SORT:{if(!sp)goto stack_error;a=stack[--sp];if(a.type!=V_LIST||!a.list){value_free(&a);goto type_error;}for(size_t i=1;i<a.list->count;i++){vm_value item=a.list->items[i];size_t j=i;while(j>0){int cmp=value_compare(a.list->items[j-1],item);if(in.a?cmp>=0:cmp<=0)break;a.list->items[j]=a.list->items[j-1];j--;}a.list->items[j]=item;}if(!push(stack,&sp,a)){value_free(&a);goto stack_error;}break;}
case BC_LIST_UNIQUE:{if(!sp)goto stack_error;a=stack[--sp];if(a.type!=V_LIST||!a.list){value_free(&a);goto type_error;}for(size_t i=0;i<a.list->count;i++){size_t j=i+1;while(j<a.list->count){if(value_equal(a.list->items[i],a.list->items[j])){value_free(&a.list->items[j]);if(j+1<a.list->count)memmove(&a.list->items[j],&a.list->items[j+1],(a.list->count-j-1)*sizeof(vm_value));a.list->count--;memset(&a.list->items[a.list->count],0,sizeof(vm_value));}else j++;}}if(!push(stack,&sp,a)){value_free(&a);goto stack_error;}break;}
case BC_LIST_REVERSE:{if(!sp)goto stack_error;a=stack[--sp];if(a.type!=V_LIST||!a.list){value_free(&a);goto type_error;}for(size_t i=0;i<a.list->count/2;i++){vm_value temp=a.list->items[i];a.list->items[i]=a.list->items[a.list->count-1-i];a.list->items[a.list->count-1-i]=temp;}if(!push(stack,&sp,a)){value_free(&a);goto stack_error;}break;}
case BC_TRIM:{if(!sp)goto stack_error;a=stack[--sp];if(a.type!=V_STRING){value_free(&a);goto type_error;}size_t begin=0,end=a.length;while(begin<end&&isspace((unsigned char)a.text[begin]))begin++;while(end>begin&&isspace((unsigned char)a.text[end-1]))end--;r.type=V_STRING;r.length=end-begin;r.text=slice(a.text+begin,r.length);value_free(&a);if(!r.text)goto oom;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_CONTAINS:case BC_INDEX_OF:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_STRING||b.type!=V_STRING){value_free(&a);value_free(&b);goto type_error;}char *match=strstr(a.text,b.text);if(in.op==BC_CONTAINS){r.type=V_BOOL;r.boolean=match!=NULL;}else{r.type=V_NUMBER;r.number=match?(double)(match-a.text):-1.0;}value_free(&a);value_free(&b);if(!push(stack,&sp,r))goto stack_error;break;}
case BC_SUBSTRING:{if(sp<3)goto stack_error;vm_value length_value=stack[--sp],start_value=stack[--sp];a=stack[--sp];if(a.type!=V_STRING||!numeric(start_value,&x)||!numeric(length_value,&y)||x<0||y<0||floor(x)!=x||floor(y)!=y){value_free(&a);value_free(&start_value);value_free(&length_value);goto type_error;}if(x>(double)a.length){value_free(&a);value_free(&start_value);value_free(&length_value);goto bounds_error;}size_t begin=(size_t)x,count=(size_t)y;if(count>a.length-begin)count=a.length-begin;r.type=V_STRING;r.length=count;r.text=slice(a.text+begin,count);value_free(&a);value_free(&start_value);value_free(&length_value);if(!r.text)goto oom;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_REPLACE:{if(sp<3)goto stack_error;vm_value replacement=stack[--sp],needle=stack[--sp];a=stack[--sp];if(a.type!=V_STRING||needle.type!=V_STRING||replacement.type!=V_STRING||needle.length==0){value_free(&a);value_free(&needle);value_free(&replacement);goto type_error;}size_t matches=0;char *scan=a.text,*found_text;while((found_text=strstr(scan,needle.text))!=NULL){matches++;scan=found_text+needle.length;}size_t new_length=a.length;if(replacement.length>=needle.length){size_t delta=replacement.length-needle.length;if(delta&&matches>(SIZE_MAX-new_length-1)/delta){value_free(&a);value_free(&needle);value_free(&replacement);goto oom;}new_length+=matches*delta;}else new_length-=matches*(needle.length-replacement.length);r.text=(char*)malloc(new_length+1);if(!r.text){value_free(&a);value_free(&needle);value_free(&replacement);goto oom;}size_t out_at=0;scan=a.text;while((found_text=strstr(scan,needle.text))!=NULL){size_t prefix=(size_t)(found_text-scan);memcpy(r.text+out_at,scan,prefix);out_at+=prefix;memcpy(r.text+out_at,replacement.text,replacement.length);out_at+=replacement.length;scan=found_text+needle.length;}size_t tail=strlen(scan);memcpy(r.text+out_at,scan,tail);out_at+=tail;r.text[out_at]=0;r.type=V_STRING;r.length=out_at;value_free(&a);value_free(&needle);value_free(&replacement);if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_TRY_BEGIN:{if(try_count>=128)goto stack_error;try_frames[try_count++]=(vm_try_frame){(size_t)in.a,(size_t)in.number,pc,sp,frame_count,in.destination};break;}
case BC_TRY_END:if(!try_count)goto stack_error;try_count--;break;
case BC_LOAD_ERROR_COUNT:r.type=V_NUMBER;r.number=(double)runtime_error_count;if(!push(stack,&sp,r))goto stack_error;break;
case BC_ASSERT:{if(!sp)goto stack_error;a=stack[--sp];bool ok=truth(a);value_free(&a);if(!ok)goto assertion_error;break;}
case BC_ASSERT_EQUAL:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];bool equal=value_equal(a,b);value_free(&a);value_free(&b);if(!equal)goto assertion_error;break;}
case BC_THROW:{if(!sp)goto stack_error;a=stack[--sp];size_t message_length=0;char *message=value_text(a,&message_length);value_free(&a);if(!message)goto oom;trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,message);free(message);goto raise_error;}
case BC_TYPE_OF:{if(!sp)goto stack_error;a=stack[--sp];const char *name=in.a==DECL_NUMBER?"number":in.a==DECL_WORD?"word":in.a==DECL_BOOL?"toggle":in.a==DECL_LIST?"list":in.a==DECL_COLOR?"color":in.a==DECL_DICT?"dictionary":in.a==DECL_SET?"set":in.a==DECL_DATAFRAME?"dataframe":in.a==DECL_CODE?"code":a.type==V_NUMBER?"number":a.type==V_STRING?"word":a.type==V_BOOL?"toggle":a.type==V_LIST?"list":a.type==V_DICT?"dictionary":a.type==V_SET?"set":a.type==V_DATAFRAME?"dataframe":"nil";r.type=V_STRING;r.length=strlen(name);r.text=slice(name,r.length);value_free(&a);if(!r.text)goto oom;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_FORMAT_NUMBER:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_NUMBER||!numeric(b,&x)||x<0||x>15||floor(x)!=x){value_free(&a);value_free(&b);goto type_error;}char formatted[128];int count=snprintf(formatted,sizeof(formatted),"%.*f",(int)x,a.number);value_free(&a);value_free(&b);if(count<0||(size_t)count>=sizeof(formatted))goto oom;r.type=V_STRING;r.length=(size_t)count;r.text=slice(formatted,r.length);if(!r.text)goto oom;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_STARTS_WITH:case BC_ENDS_WITH:case BC_COUNT_TEXT:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_STRING||b.type!=V_STRING){value_free(&a);value_free(&b);goto type_error;}if(in.op==BC_STARTS_WITH){r.type=V_BOOL;r.boolean=b.length<=a.length&&memcmp(a.text,b.text,b.length)==0;}else if(in.op==BC_ENDS_WITH){r.type=V_BOOL;r.boolean=b.length<=a.length&&memcmp(a.text+a.length-b.length,b.text,b.length)==0;}else{size_t count=0;if(b.length){char *scan=a.text,*hit;while((hit=strstr(scan,b.text))!=NULL){count++;scan=hit+b.length;}}r.type=V_NUMBER;r.number=(double)count;}value_free(&a);value_free(&b);if(!push(stack,&sp,r))goto stack_error;break;}
case BC_SPLIT:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_STRING||b.type!=V_STRING||b.length==0){value_free(&a);value_free(&b);goto type_error;}size_t count=1;char *scan=a.text,*hit;while((hit=strstr(scan,b.text))!=NULL){count++;scan=hit+b.length;}vm_list *list=(vm_list*)calloc(1,sizeof(vm_list));if(!list){value_free(&a);value_free(&b);goto oom;}list->items=(vm_value*)calloc(count,sizeof(vm_value));if(!list->items){free(list);value_free(&a);value_free(&b);goto oom;}list->references=1;list->capacity=count;scan=a.text;size_t index=0;while((hit=strstr(scan,b.text))!=NULL){size_t part=(size_t)(hit-scan);list->items[index].type=V_STRING;list->items[index].length=part;list->items[index].text=slice(scan,part);if(!list->items[index].text){for(size_t j=0;j<=index;j++)value_free(&list->items[j]);free(list->items);free(list);value_free(&a);value_free(&b);goto oom;}index++;scan=hit+b.length;}size_t tail=strlen(scan);list->items[index].type=V_STRING;list->items[index].length=tail;list->items[index].text=slice(scan,tail);if(!list->items[index].text){for(size_t j=0;j<=index;j++)value_free(&list->items[j]);free(list->items);free(list);value_free(&a);value_free(&b);goto oom;}list->count=count;int dest=in.destination;if(dest<0||(size_t)dest>=p->var_count){for(size_t j=0;j<list->count;j++)value_free(&list->items[j]);free(list->items);free(list);value_free(&a);value_free(&b);goto stack_error;}if(p->vars[dest].declared_type!=DECL_DYNAMIC&&p->vars[dest].declared_type!=DECL_LIST){for(size_t j=0;j<list->count;j++)value_free(&list->items[j]);free(list->items);free(list);value_free(&a);value_free(&b);goto type_error;}value_free(&vars[dest]);vars[dest].type=V_LIST;vars[dest].list=list;value_free(&a);value_free(&b);break;}
case BC_JOIN:{if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];if(a.type!=V_LIST||!a.list||b.type!=V_STRING){value_free(&a);value_free(&b);goto type_error;}size_t total=0;char **parts=(char**)calloc(a.list->count?a.list->count:1,sizeof(char*));size_t *sizes=(size_t*)calloc(a.list->count?a.list->count:1,sizeof(size_t));if(!parts||!sizes){free(parts);free(sizes);value_free(&a);value_free(&b);goto oom;}bool ok=true;for(size_t i=0;i<a.list->count;i++){parts[i]=value_text(a.list->items[i],&sizes[i]);if(!parts[i]||sizes[i]>SIZE_MAX-total||(i&&b.length>SIZE_MAX-total-sizes[i])){ok=false;break;}total+=sizes[i];if(i)total+=b.length;}if(!ok||total==SIZE_MAX){for(size_t i=0;i<a.list->count;i++)free(parts[i]);free(parts);free(sizes);value_free(&a);value_free(&b);goto oom;}r.type=V_STRING;r.length=total;r.text=(char*)malloc(total+1);if(!r.text){for(size_t i=0;i<a.list->count;i++)free(parts[i]);free(parts);free(sizes);value_free(&a);value_free(&b);goto oom;}size_t at=0;for(size_t i=0;i<a.list->count;i++){if(i){memcpy(r.text+at,b.text,b.length);at+=b.length;}memcpy(r.text+at,parts[i],sizes[i]);at+=sizes[i];free(parts[i]);}r.text[at]=0;free(parts);free(sizes);value_free(&a);value_free(&b);if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_MAKE_DICT:case BC_MAKE_SET:{vm_dict *dict=(vm_dict*)calloc(1,sizeof(vm_dict));if(!dict)goto oom;dict->references=1;r.type=in.op==BC_MAKE_DICT?V_DICT:V_SET;r.dict=dict;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_DICT_SET:{if(sp<3)goto stack_error;vm_value value=stack[--sp],key_value=stack[--sp],dict_value=stack[--sp];if(dict_value.type!=V_DICT||!dict_value.dict){value_free(&value);value_free(&key_value);value_free(&dict_value);goto type_error;}size_t key_length=0;char *key=value_text(key_value,&key_length);if(!key){value_free(&value);value_free(&key_value);value_free(&dict_value);goto oom;}if(!dict_store(dict_value.dict,key,&value)){free(key);value_free(&value);value_free(&key_value);value_free(&dict_value);goto oom;}free(key);value_free(&key_value);value_free(&dict_value);break;}
case BC_DICT_GET:case BC_DICT_HAS:{if(sp<2)goto stack_error;key_value=stack[--sp];dict_value=stack[--sp];if(dict_value.type!=V_DICT||!dict_value.dict){value_free(&key_value);value_free(&dict_value);goto type_error;}key=value_text(key_value,&key_length);if(!key){value_free(&key_value);value_free(&dict_value);goto oom;}found=dict_find(dict_value.dict,key);free(key);value_free(&key_value);if(in.op==BC_DICT_HAS){int dest=in.destination;if(dest<0||(size_t)dest>=p->var_count){value_free(&dict_value);goto stack_error;}r.type=V_BOOL;r.boolean=found>=0;if(p->vars[dest].declared_type==DECL_BOOL||p->vars[dest].declared_type==DECL_DYNAMIC){value_free(&vars[dest]);vars[dest]=r;}else{value_free(&dict_value);goto type_error;}}else{int dest=in.destination;if(dest<0||(size_t)dest>=p->var_count){value_free(&dict_value);goto stack_error;}if(found>=0){if(!value_copy(&r,&dict_value.dict->entries[found].value)){value_free(&dict_value);goto oom;}}else r.type=V_NIL;if((p->vars[dest].declared_type==DECL_NUMBER&&r.type!=V_NUMBER)||(p->vars[dest].declared_type==DECL_WORD&&r.type!=V_STRING)||(p->vars[dest].declared_type==DECL_BOOL&&r.type!=V_BOOL)||(p->vars[dest].declared_type==DECL_LIST&&r.type!=V_LIST)||(p->vars[dest].declared_type==DECL_COLOR&&r.type!=V_STRING)||(p->vars[dest].declared_type==DECL_DICT&&r.type!=V_DICT)||(p->vars[dest].declared_type==DECL_SET&&r.type!=V_SET)){value_free(&r);value_free(&dict_value);goto type_error;}value_free(&vars[dest]);vars[dest]=r;}value_free(&dict_value);break;}
case BC_DICT_REMOVE:{if(sp<2)goto stack_error;key_value=stack[--sp];dict_value=stack[--sp];if(dict_value.type!=V_DICT||!dict_value.dict){value_free(&key_value);value_free(&dict_value);goto type_error;}key=value_text(key_value,&key_length);if(!key){value_free(&key_value);value_free(&dict_value);goto oom;}found=dict_find(dict_value.dict,key);if(found>=0)dict_remove_at(dict_value.dict,(size_t)found);free(key);value_free(&key_value);value_free(&dict_value);break;}
case BC_DICT_COUNT:{if(!sp)goto stack_error;dict_value=stack[--sp];if(dict_value.type!=V_DICT||!dict_value.dict){value_free(&dict_value);goto type_error;}r.type=V_NUMBER;r.number=(double)dict_value.dict->count;value_free(&dict_value);if(!push(stack,&sp,r))goto stack_error;break;}
case BC_SET_ADD:case BC_SET_HAS:{if(sp<2)goto stack_error;key_value=stack[--sp];dict_value=stack[--sp];if(dict_value.type!=V_SET||!dict_value.dict||key_value.type==V_LIST||key_value.type==V_DICT||key_value.type==V_SET){value_free(&key_value);value_free(&dict_value);goto type_error;}key=value_text(key_value,&key_length);if(!key){value_free(&key_value);value_free(&dict_value);goto oom;}found=dict_find(dict_value.dict,key);if(in.op==BC_SET_ADD){if(found<0){vm_value yes={0};yes.type=V_BOOL;yes.boolean=1;if(!dict_store(dict_value.dict,key,&yes)){free(key);value_free(&key_value);value_free(&dict_value);goto oom;}}}else{r.type=V_BOOL;r.boolean=found>=0;if(!push(stack,&sp,r)){free(key);value_free(&key_value);value_free(&dict_value);goto stack_error;}}free(key);value_free(&key_value);value_free(&dict_value);break;}
case BC_SET_COUNT:{if(!sp)goto stack_error;dict_value=stack[--sp];if(dict_value.type!=V_SET||!dict_value.dict){value_free(&dict_value);goto type_error;}r.type=V_NUMBER;r.number=(double)dict_value.dict->count;value_free(&dict_value);if(!push(stack,&sp,r))goto stack_error;break;}
case BC_CALL:{if(in.a<0||(size_t)in.a>=p->function_count)goto stack_error;vm_function *fn=&p->functions[in.a];size_t argc=(size_t)in.number;if(argc!=fn->parameter_count||argc>VM_MAX_VARS||sp<argc||frame_count>=128)goto stack_error;for(size_t ai=0;ai<argc;ai++){int slot=fn->parameters[ai];int type=p->vars[slot].declared_type;int value_type=stack[sp-argc+ai].type;if((type==DECL_NUMBER&&value_type!=V_NUMBER)||(type==DECL_WORD&&value_type!=V_STRING)||(type==DECL_BOOL&&value_type!=V_BOOL)||(type==DECL_LIST&&value_type!=V_LIST)||(type==DECL_COLOR&&value_type!=V_STRING)||(type==DECL_DICT&&value_type!=V_DICT)||(type==DECL_SET&&value_type!=V_SET))goto type_error;}vm_frame *frame=&frames[frame_count];frame->saved_locals=(vm_value*)calloc(fn->local_count?fn->local_count:1,sizeof(vm_value));if(!frame->saved_locals)goto oom;frame->return_pc=pc;frame->function_index=in.a;frame->destination=in.destination;frame->call_line=active_line;frame_count++;for(size_t i=0;i<fn->local_count;i++){int slot=fn->locals[i];if(slot<0||(size_t)slot>=p->var_count||!value_copy(&frame->saved_locals[i],&vars[slot]))goto oom;value_free(&vars[slot]);}vm_value args[VM_MAX_VARS];memset(args,0,sizeof(args));for(size_t i=argc;i>0;i--)args[i-1]=stack[--sp];for(size_t i=0;i<fn->parameter_count;i++){int slot=fn->parameters[i];vars[slot]=args[i];memset(&args[i],0,sizeof(args[i]));}for(size_t i=0;i<argc;i++)value_free(&args[i]);pc=fn->entry;break;}
case BC_RETURN:{if(!frame_count||!sp)goto stack_error;r=stack[--sp];vm_frame *frame=&frames[--frame_count];vm_function *fn=&p->functions[frame->function_index];for(size_t i=0;i<fn->local_count;i++){int slot=fn->locals[i];value_free(&vars[slot]);vars[slot]=frame->saved_locals[i];memset(&frame->saved_locals[i],0,sizeof(vm_value));}free(frame->saved_locals);frame->saved_locals=NULL;while(try_count&&try_frames[try_count-1].frame_depth>frame_count)try_count--;pc=frame->return_pc;if(frame->destination>=0){int slot=frame->destination;if((size_t)slot>=p->var_count||(p->vars[slot].declared_type==DECL_NUMBER&&r.type!=V_NUMBER)||(p->vars[slot].declared_type==DECL_WORD&&r.type!=V_STRING)||(p->vars[slot].declared_type==DECL_BOOL&&r.type!=V_BOOL)||(p->vars[slot].declared_type==DECL_LIST&&r.type!=V_LIST)||(p->vars[slot].declared_type==DECL_COLOR&&r.type!=V_STRING)||(p->vars[slot].declared_type==DECL_DICT&&r.type!=V_DICT)||(p->vars[slot].declared_type==DECL_SET&&r.type!=V_SET)){value_free(&r);goto type_error;}value_free(&vars[slot]);vars[slot]=r;}else if(frame->destination==-1){if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}}else value_free(&r);break;}case BC_JUMP_FALSE_KEEP:case BC_JUMP_TRUE_KEEP:if(!sp)goto stack_error;if((in.op==BC_JUMP_FALSE_KEEP&&!truth(stack[sp-1]))||(in.op==BC_JUMP_TRUE_KEEP&&truth(stack[sp-1]))){value_free(&stack[sp-1]);stack[sp-1].type=V_BOOL;stack[sp-1].boolean=in.op==BC_JUMP_TRUE_KEEP;pc=(size_t)in.a;}else value_free(&stack[--sp]);break;case BC_TO_WORD:{if(!sp)goto stack_error;a=stack[--sp];size_t n=0;r.text=value_text(a,&n);value_free(&a);if(!r.text)goto oom;r.type=V_STRING;r.length=n;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}
case BC_TO_NUMBER:{if(!sp)goto stack_error;a=stack[--sp];if(!numeric(a,&r.number)){value_free(&a);goto type_error;}value_free(&a);r.type=V_NUMBER;if(!push(stack,&sp,r))goto stack_error;break;}
case BC_TO_BOOL:if(!sp)goto stack_error;a=stack[--sp];r.type=V_BOOL;r.boolean=truth(a);value_free(&a);if(!push(stack,&sp,r))goto stack_error;break;case BC_PUSH_NUM:r.type=V_NUMBER;r.number=in.number;if(!push(stack,&sp,r))goto stack_error;break;case BC_PUSH_BOOL:r.type=V_BOOL;r.boolean=in.a;if(!push(stack,&sp,r))goto stack_error;break;case BC_PUSH_STR:r.type=V_STRING;r.length=p->strings[in.a].length;r.text=slice(p->strings[in.a].text,r.length);if(!r.text)goto oom;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;case BC_LOAD:if(in.a<0||(size_t)in.a>=p->var_count)goto stack_error;r=vars[in.a];if(!value_copy(&r,&vars[in.a]))goto oom;if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;case BC_STORE:if(!sp||in.a<0||(size_t)in.a>=p->var_count)goto stack_error;a=stack[--sp];if(p->vars[in.a].declared_type==DECL_NUMBER&&a.type!=V_NUMBER){value_free(&a);goto type_error;}if((p->vars[in.a].declared_type==DECL_WORD||p->vars[in.a].declared_type==DECL_CODE)&&a.type!=V_STRING){value_free(&a);goto type_error;}if(p->vars[in.a].declared_type==DECL_BOOL&&a.type!=V_BOOL){value_free(&a);goto type_error;}if(p->vars[in.a].declared_type==DECL_LIST&&a.type!=V_LIST){value_free(&a);goto type_error;}if(p->vars[in.a].declared_type==DECL_COLOR&&a.type!=V_STRING){value_free(&a);goto type_error;}if(p->vars[in.a].declared_type==DECL_DICT&&a.type!=V_DICT){value_free(&a);goto type_error;}if((p->vars[in.a].declared_type==DECL_SET&&a.type!=V_SET)||(p->vars[in.a].declared_type==DECL_DATAFRAME&&a.type!=V_DATAFRAME)){value_free(&a);goto type_error;}value_free(&vars[in.a]);vars[in.a]=a;break;case BC_POP:if(!sp)goto stack_error;value_free(&stack[--sp]);break;case BC_DEBUG:{if(in.a<0||(size_t)in.a>=p->var_count)goto stack_error;size_t value_length=0;char *rendered=value_text(vars[in.a],&value_length);if(!rendered)goto oom;char *line=NULL;size_t line_length=0,line_capacity=0;bool ok=append_text(&line,&line_length,&line_capacity,p->vars[in.a].name,strlen(p->vars[in.a].name))&&append_text(&line,&line_length,&line_capacity," = ",3)&&append_text(&line,&line_length,&line_capacity,rendered,value_length)&&append_text(&line,&line_length,&line_capacity,"\n",1);free(rendered);if(!ok){free(line);goto oom;}if(io&&io->output)io->output(io->context,line,line_length);free(line);break;}
case BC_SAY_LINE:{if(!sp)goto stack_error;a=stack[--sp];size_t n=0;char *text=value_text(a,&n);value_free(&a);if(!text)goto oom;char *line=(char*)realloc(text,n+2);if(!line){free(text);goto oom;}line[n]='\n';line[n+1]=0;if(io&&io->output)io->output(io->context,line,n+1);free(line);break;}
case BC_SAY:if(!sp)goto stack_error;a=stack[--sp];if(in.a&&io&&io->output)io->output(io->context," ",1);{size_t n=0;char *s=value_text(a,&n);if(!s){value_free(&a);goto oom;}if(io&&io->output)io->output(io->context,s,n);free(s);}value_free(&a);break;case BC_ASK_STACK:{if(!sp)goto stack_error;a=stack[--sp];size_t prompt_length=0;char *prompt=value_text(a,&prompt_length);value_free(&a);if(!prompt)goto oom;if(prompt_length&&prompt[prompt_length-1]!=' '&&prompt[prompt_length-1]!='\n'){char *grown=(char*)realloc(prompt,prompt_length+2);if(!grown){free(prompt);goto oom;}prompt=grown;prompt[prompt_length++]=' ';prompt[prompt_length]=0;}if(io&&io->output)io->output(io->context,prompt,prompt_length);free(prompt);if(in.destination<0||(size_t)in.destination>=p->var_count||(p->vars[in.destination].declared_type!=DECL_DYNAMIC&&p->vars[in.destination].declared_type!=DECL_WORD))goto type_error;if(!io||!io->input)goto input_error;size_t capacity=1024u*1024u;char *buffer=(char*)malloc(capacity+1);if(!buffer)goto oom;size_t written=0;if(!io->input(io->context,"",0,buffer,capacity,&written)||written>capacity){free(buffer);goto input_error;}buffer[written]=0;value_free(&vars[in.destination]);vars[in.destination].type=V_STRING;vars[in.destination].length=written;vars[in.destination].text=buffer;break;}
case BC_ASK:{int sid=(int)in.number;char buffer[4096];size_t n=0;if(in.a<0||(size_t)in.a>=p->var_count||(p->vars[in.a].declared_type!=DECL_DYNAMIC&&p->vars[in.a].declared_type!=DECL_WORD))goto type_error;if(!io||!io->input||!io->input(io->context,p->strings[sid].text,p->strings[sid].length,buffer,sizeof(buffer)-1,&n)||n>=sizeof(buffer))goto input_error;buffer[n]=0;value_free(&vars[in.a]);vars[in.a].type=V_STRING;vars[in.a].text=slice(buffer,n);vars[in.a].length=n;if(!vars[in.a].text)goto oom;break;}case BC_JUMP:pc=(size_t)in.a;while(try_count&&(pc<try_frames[try_count-1].start_pc||pc>=try_frames[try_count-1].end_pc))try_count--;break;case BC_JUMP_FALSE:if(!sp)goto stack_error;a=stack[--sp];if(!truth(a))pc=(size_t)in.a;value_free(&a);break;case BC_NOT:case BC_NEG:case BC_SQRT:if(!sp)goto stack_error;a=stack[--sp];if(in.op==BC_NOT){r.type=V_BOOL;r.boolean=!truth(a);}else{if(!numeric(a,&x)){value_free(&a);goto type_error;}r.type=V_NUMBER;r.number=in.op==BC_NEG?-x:sqrt(x);}value_free(&a);if(r.type==V_NUMBER&&!isfinite(r.number)){value_free(&r);goto nonfinite;}if(!push(stack,&sp,r))goto stack_error;break;default:if(sp<2)goto stack_error;b=stack[--sp];a=stack[--sp];r.type=V_NUMBER;if(in.op==BC_ADD&&(a.type==V_STRING||b.type==V_STRING)){size_t an,bn;char *as=value_text(a,&an),*bs=value_text(b,&bn);if(an>SIZE_MAX-bn-1){free(as);free(bs);value_free(&a);value_free(&b);goto oom;}r.text=(char*)malloc(an+bn+1);if(!as||!bs||!r.text){free(as);free(bs);free(r.text);value_free(&a);value_free(&b);goto oom;}memcpy(r.text,as,an);memcpy(r.text+an,bs,bn);r.text[an+bn]=0;r.length=an+bn;r.type=V_STRING;free(as);free(bs);}else if(in.op==BC_EQ||in.op==BC_NE){bool eq;if(a.type==V_STRING&&b.type==V_STRING)eq=a.length==b.length&&!memcmp(a.text,b.text,a.length);else if(numeric(a,&x)&&numeric(b,&y))eq=x==y;else if(a.type!=b.type)eq=false;else if(a.type==V_LIST)eq=a.list==b.list;else if(a.type==V_DICT||a.type==V_SET)eq=a.dict==b.dict;else if(a.type==V_NIL)eq=true;else eq=truth(a)==truth(b);r.type=V_BOOL;r.boolean=in.op==BC_EQ?eq:!eq;}else{if(in.op==BC_AND||in.op==BC_OR){r.type=V_BOOL;r.boolean=in.op==BC_AND?(truth(a)&&truth(b)):(truth(a)||truth(b));}else{if(!numeric(a,&x)||!numeric(b,&y)){value_free(&a);value_free(&b);goto type_error;}switch(in.op){case BC_ADD:r.number=x+y;break;case BC_SUB:r.number=x-y;break;case BC_MUL:r.number=x*y;break;case BC_DIV:if(y==0){value_free(&a);value_free(&b);goto divzero;}r.number=x/y;break;case BC_MOD:if(y==0){value_free(&a);value_free(&b);goto divzero;}r.number=fmod(x,y);break;case BC_POW:r.number=pow(x,y);break;case BC_LT:r.type=V_BOOL;r.boolean=x<y;break;case BC_LE:r.type=V_BOOL;r.boolean=x<=y;break;case BC_GT:r.type=V_BOOL;r.boolean=x>y;break;case BC_GE:r.type=V_BOOL;r.boolean=x>=y;break;case BC_AND:r.type=V_BOOL;r.boolean=truth(a)&&truth(b);break;case BC_OR:r.type=V_BOOL;r.boolean=truth(a)||truth(b);break;default:value_free(&a);value_free(&b);goto type_error;}}}value_free(&a);value_free(&b);if(r.type==V_NUMBER&&!isfinite(r.number)){value_free(&r);goto nonfinite;}if(!push(stack,&sp,r)){value_free(&r);goto stack_error;}break;}}
success:
    if(!shared_state){vm_ai_registry_destroy(&state->ai_registry);vm_pixel_registry_destroy(&state->pixel_registry);}
    if(parent_program&&parent_vars){for(size_t i=0;i<p->var_count;i++)if(p->vars[i].owner_function<0){for(size_t j=0;j<parent_program->var_count;j++)if(parent_program->vars[j].owner_function<0&&strcmp(p->vars[i].name,parent_program->vars[j].name)==0){vm_value value=vars[i];int type=parent_program->vars[j].declared_type;bool valid=type==DECL_DYNAMIC||(type==DECL_NUMBER&&value.type==V_NUMBER)||((type==DECL_WORD||type==DECL_CODE)&&value.type==V_STRING)||(type==DECL_BOOL&&value.type==V_BOOL)||(type==DECL_LIST&&value.type==V_LIST)||(type==DECL_COLOR&&value.type==V_STRING)||(type==DECL_DICT&&value.type==V_DICT)||(type==DECL_SET&&value.type==V_SET)||(type==DECL_DATAFRAME&&value.type==V_DATAFRAME);if(!valid){trg_diagnostic_set(d,TRG_ERROR_TYPE,"TRGVM",active_line,1,"dynamic code changed a variable to an incompatible type");goto raise_error;}vm_value copied={0};if(!value_copy(&copied,&value))goto oom;value_free(&parent_vars[j]);parent_vars[j]=copied;break;}}}
    for(size_t f=0;f<frame_count;f++){if(frames[f].saved_locals){vm_function *fn=&p->functions[frames[f].function_index];for(size_t j=0;j<fn->local_count;j++)value_free(&frames[f].saved_locals[j]);free(frames[f].saved_locals);}}
    for(size_t i=0;i<VM_MAX_VARS;i++) value_free(&vars[i]);
    while(sp) value_free(&stack[--sp]);
    return true;
stack_error:trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"bytecode stack underflow or overflow");goto raise_error;
type_error:trg_diagnostic_set(d,TRG_ERROR_TYPE,"TRGVM",active_line,1,"value cannot be used with this operator");goto raise_error;
assertion_error:trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"TRG assertion failed");goto raise_error;
bounds_error:trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"list index is outside the valid range");goto raise_error;
divzero:trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"division by zero");goto raise_error;
nonfinite:trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"numeric result is not finite");goto raise_error;
input_error:trg_diagnostic_set(d,TRG_ERROR_RUNTIME,"TRGVM",active_line,1,"ask requires a working input callback");goto raise_error;
raise_error:runtime_error_count++;if(try_count){vm_try_frame handler=try_frames[--try_count];while(frame_count>handler.frame_depth){vm_frame *active=&frames[--frame_count];vm_function *fn=&p->functions[active->function_index];for(size_t j=0;j<fn->local_count;j++){int slot=fn->locals[j];value_free(&vars[slot]);vars[slot]=active->saved_locals[j];memset(&active->saved_locals[j],0,sizeof(vm_value));}free(active->saved_locals);active->saved_locals=NULL;}while(sp>handler.stack_depth)value_free(&stack[--sp]);if(handler.error_slot>=0&&(size_t)handler.error_slot<p->var_count){value_free(&vars[handler.error_slot]);vars[handler.error_slot].type=V_STRING;vars[handler.error_slot].length=strlen(d->message);vars[handler.error_slot].text=slice(d->message,vars[handler.error_slot].length);if(!vars[handler.error_slot].text)goto cleanup;}pc=handler.handler_pc;trg_diagnostic_clear(d);if(pc>=p->code_count)goto success;goto execute_next;}goto cleanup;
oom:trg_diagnostic_set(d,TRG_ERROR_OUT_OF_MEMORY,"TRGVM",active_line,1,"out of memory");
cleanup:if(!shared_state){vm_ai_registry_destroy(&state->ai_registry);vm_pixel_registry_destroy(&state->pixel_registry);}for(size_t f=0;f<frame_count;f++){if(frames[f].saved_locals){vm_function *fn=&p->functions[frames[f].function_index];for(size_t j=0;j<fn->local_count;j++)value_free(&frames[f].saved_locals[j]);free(frames[f].saved_locals);}}for(size_t i=0;i<VM_MAX_VARS;i++)value_free(&vars[i]);while(sp)value_free(&stack[--sp]);return false;}
bool trg_vm_run(const trg_vm_program *p,const trg_vm_io *io,trg_diagnostic *d){return vm_run_internal(p,io,d,NULL,NULL,0,NULL);}
