#include "trg_vm.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct output { char text[1024]; size_t length; } output;
static void write_out(void *ctx,const char *s,size_t n){output *o=(output*)ctx;if(o->length+n<sizeof(o->text)){memcpy(o->text+o->length,s,n);o->length+=n;o->text[o->length]=0;}}
static bool read_in(void *ctx,const char *prompt,size_t pn,char *buf,size_t cap,size_t *written){(void)ctx;(void)prompt;(void)pn;const char *s="TRG";size_t n=strlen(s);if(n>cap)return false;memcpy(buf,s,n);*written=n;return true;}
int main(void){
 const char src[]="var n = 2\nloop n < 5 (\n say n\n n = n + 1\n)\nif n = 5 (\n say \"done\"\n) else (\n say \"bad\"\n)\nword name = \"Sam\"\nsay \"name:\" / name\nask \"Input name:\" answer\nsay answer\n";
 trg_vm_program *p=NULL;trg_diagnostic d;assert(trg_vm_compile(src,strlen(src),"vm-smoke.trg",&p,&d));assert(trg_vm_instruction_count(p)>10);
 output o={{0},0};trg_vm_io io={write_out,read_in,&o};if(!trg_vm_run(p,&io,&d)){fprintf(stderr,"ERR %d line %zu %s\n",d.code,d.line,d.message);return 2;}
 assert(strcmp(o.text,"234donename: SamTRG")==0);trg_vm_program_destroy(p);puts("TRG C bytecode VM smoke tests passed.");return 0;
}
