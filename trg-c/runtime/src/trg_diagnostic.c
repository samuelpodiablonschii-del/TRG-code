#include "trg_runtime.h"
#include <string.h>
static void copy_text(char*d,size_t cap,const char*s){if(!cap)return;if(!s)s="";size_t n=strlen(s);if(n>=cap)n=cap-1;memcpy(d,s,n);d[n]='\0';}
void trg_diagnostic_clear(trg_diagnostic*d){if(d)memset(d,0,sizeof(*d));}
void trg_diagnostic_set(trg_diagnostic*d,trg_error_code code,const char*source,size_t line,size_t column,const char*message){
    if(!d)return;d->code=code;d->line=line;d->column=column;copy_text(d->source,sizeof(d->source),source);copy_text(d->message,sizeof(d->message),message);
}
const char *trg_error_code_name(trg_error_code c){switch(c){case TRG_ERROR_NONE:return "none";case TRG_ERROR_OUT_OF_MEMORY:return "out_of_memory";case TRG_ERROR_IO:return "io";case TRG_ERROR_INVALID_ARGUMENT:return "invalid_argument";case TRG_ERROR_OVERFLOW:return "overflow";case TRG_ERROR_SYNTAX:return "syntax";case TRG_ERROR_TYPE:return "type";case TRG_ERROR_RUNTIME:return "runtime";case TRG_ERROR_UNSUPPORTED:return "unsupported";default:return "unknown";}}
