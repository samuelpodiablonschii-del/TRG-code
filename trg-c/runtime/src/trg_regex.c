#include "trg_vm.h"
#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *rx_next(char **cursor){
    while(**cursor==' '||**cursor=='\t')(*cursor)++;
    if(!**cursor)return NULL;
    if(**cursor=='"'){
        (*cursor)++;size_t cap=strlen(*cursor)+1;char *out=(char*)malloc(cap);if(!out)return NULL;size_t n=0;
        while(**cursor&&**cursor!='"'){char ch=*(*cursor)++;if(ch=='\\'&&**cursor){char e=*(*cursor)++;if(e=='n')ch='\n';else if(e=='t')ch='\t';else if(e=='r')ch='\r';else ch=e;}out[n++]=ch;}
        if(**cursor=='"')(*cursor)++;out[n]=0;return out;
    }
    char *start=*cursor;while(**cursor&&**cursor!=' '&&**cursor!='\t')(*cursor)++;
    size_t n=(size_t)(*cursor-start);char *out=(char*)malloc(n+1);if(!out)return NULL;memcpy(out,start,n);out[n]=0;return out;
}
static bool rx_atom(const char **pattern,unsigned char ch){
    const char *p=*pattern;
    if(*p=='\\'){
        p++;if(!*p)return false;char kind=*p++;
        *pattern=p;
        if(kind=='d')return isdigit(ch)!=0;
        if(kind=='w')return isalnum(ch)!=0||ch=='_';
        if(kind=='s')return isspace(ch)!=0;
        return ch==(unsigned char)kind;
    }
    if(*p=='['){
        p++;bool negate=false,matched=false;if(*p=='^'){negate=true;p++;}
        while(*p&&*p!=']'){
            unsigned char first=(unsigned char)*p++;
            if(*p=='-'&&p[1]&&p[1]!=']'){p++;unsigned char last=(unsigned char)*p++;if(ch>=first&&ch<=last)matched=true;}
            else if(ch==first)matched=true;
        }
        if(*p!=']')return false;*pattern=p+1;return negate?!matched:matched;
    }
    if(!*p)return false;
    *pattern=p+1;return *p=='.'||ch==(unsigned char)*p;
}
static bool rx_here(const char *text,const char *pattern,size_t *length,size_t *budget){
    if(*budget==0)return false;--*budget;
    if(*pattern=='$')return pattern[1]==0&&*text==0;
    if(!*pattern){*length=0;return true;}
    const char *after=pattern;bool first=*text&&rx_atom(&after,(unsigned char)*text);char quant=*after;
    if(quant=='*'||quant=='+'||quant=='?'){
        size_t max=0;const char *scan=text;
        while(*scan){const char *next=pattern;if(!rx_atom(&next,(unsigned char)*scan))break;max++;scan++;if(quant=='?')break;if(max>4096)break;}
        size_t min=quant=='+'?1:0;if(max<min)return false;
        for(size_t n=max+1;n-->min;){size_t tail=0;if(rx_here(text+n,after+1,&tail,budget)){*length=n+tail;return true;}}
        return false;
    }
    if(!first)return false;size_t tail=0;if(rx_here(text+1,after,&tail,budget)){*length=tail+1;return true;}return false;
}
static bool rx_search(const char *text,const char *pattern,size_t *position,size_t *length){
    if(!text||!pattern)return false;size_t budget=100000;bool anchored=*pattern=='^';if(anchored)pattern++;
    for(size_t i=0;;i++){size_t n=0;if(rx_here(text+i,pattern,&n,&budget)){*position=i;*length=n;return true;}if(anchored||!text[i])break;}
    return false;
}
static bool rx_set(const trg_vm_host_api *host,const char *name,trg_vm_host_value *value){
    return host&&host->set&&host->set(host->context,name,strlen(name),value);
}
static bool rx_text_value(const trg_vm_host_api *host,const char *argument,char **text,size_t *length){
    if(argument[0]=='$'){
        trg_vm_host_value value={0};if(!host||!host->get||!host->get(host->context,argument+1,strlen(argument+1),&value))return false;
        char number[96];const char *source=NULL;
        if(value.kind==TRG_VM_HOST_WORD){source=value.text?value.text:"";*length=value.text_length;}
        else if(value.kind==TRG_VM_HOST_NUMBER){int n=snprintf(number,sizeof(number),"%.15g",value.number);if(n<0)return false;source=number;*length=(size_t)n;}
        else if(value.kind==TRG_VM_HOST_BOOL){source=value.boolean?"true":"false";*length=strlen(source);}
        else return false;
        *text=(char*)malloc(*length+1);if(!*text)return false;memcpy(*text,source,*length);(*text)[*length]=0;return true;
    }
    *length=strlen(argument);*text=(char*)malloc(*length+1);if(!*text)return false;memcpy(*text,argument,*length+1);return true;
}
bool trg_vm_regex_command(const char *source,const trg_vm_host_api *host){
    if(!source)return false;char *line=(char*)malloc(strlen(source)+1);if(!line)return false;strcpy(line,source);
    char *cursor=line,*root=rx_next(&cursor),*op=rx_next(&cursor),*textarg=rx_next(&cursor),*pattern=rx_next(&cursor),*replacement=NULL,*destination=NULL;
    bool ok=false;if(!root||strcmp(root,"regex")||!op||!textarg||!pattern)goto done;
    if(strcmp(op,"replace")==0){replacement=rx_next(&cursor);destination=rx_next(&cursor);}else destination=rx_next(&cursor);
    if(!destination)goto done;
    char *text=NULL;size_t text_length=0;if(!rx_text_value(host,textarg,&text,&text_length))goto done;
    size_t position=0,matched=0;bool found=rx_search(text,pattern,&position,&matched);
    trg_vm_host_value result={0};
    if(strcmp(op,"match")==0){result.kind=TRG_VM_HOST_BOOL;result.boolean=found;ok=rx_set(host,destination,&result);}
    else if(strcmp(op,"search")==0){result.kind=TRG_VM_HOST_NUMBER;result.number=found?(double)position:-1.0;ok=rx_set(host,destination,&result);}
    else if(strcmp(op,"replace")==0&&replacement){
        const char *prefix=text;size_t prefix_length=found?position:text_length;
        size_t replacement_length=found?strlen(replacement):0;size_t suffix_length=found?text_length-position-matched:0;
        if(prefix_length<=SIZE_MAX-replacement_length&&prefix_length+replacement_length<=SIZE_MAX-suffix_length){
            size_t total=prefix_length+replacement_length+suffix_length;char *output=(char*)malloc(total+1);
            if(output){memcpy(output,prefix,prefix_length);if(found)memcpy(output+prefix_length,replacement,replacement_length);if(found)memcpy(output+prefix_length+replacement_length,text+position+matched,suffix_length);output[total]=0;result.kind=TRG_VM_HOST_WORD;result.text=output;result.text_length=total;ok=rx_set(host,destination,&result);free(output);}
        }
    }
    free(text);
done:
    free(root);free(op);free(textarg);free(pattern);free(replacement);free(destination);free(line);return ok;
}
