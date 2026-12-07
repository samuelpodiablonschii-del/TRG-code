#include "trg_runtime.h"
#include <string.h>
static bool copy_allocator(trg_allocator *d,const trg_allocator *s){if(!s)s=trg_default_allocator();if(!s->allocate||!s->deallocate)return false;*d=*s;return true;}
bool trg_string_init(trg_string*s,const trg_allocator*a){if(!s)return false;memset(s,0,sizeof(*s));return copy_allocator(&s->allocator,a);}
bool trg_string_reserve(trg_string*s,size_t capacity){
    if(!s)return false;if(capacity<=s->capacity)return true;
    size_t grown=s->capacity<16?16:s->capacity,bytes;
    while(grown<capacity){if(grown>SIZE_MAX/2){grown=capacity;break;}grown*=2;}
    if(!trg_size_add(grown,1,&bytes))return false;
    char*p;
    if(s->data&&s->allocator.reallocate){
        p=(char*)s->allocator.reallocate(s->allocator.context,s->data,bytes);
    }else{
        p=(char*)s->allocator.allocate(s->allocator.context,bytes);
        if(p&&s->data){memcpy(p,s->data,s->length+1);s->allocator.deallocate(s->allocator.context,s->data);}
        else if(p)p[0]='\\0';
    }
    if(!p)return false;s->data=p;s->capacity=grown;if(!s->length)s->data[0]='\\0';return true;
}
bool trg_string_append_n(trg_string*s,const char*t,size_t n){
    if(!s||(!t&&n))return false;size_t length;if(!trg_size_add(s->length,n,&length)||!trg_string_reserve(s,length))return false;
    if(n)memmove(s->data+s->length,t,n);s->length=length;s->data[length]='\\0';return true;
}
bool trg_string_append(trg_string*s,const char*t){return t&&trg_string_append_n(s,t,strlen(t));}
bool trg_string_from_cstr(trg_string*s,const char*t,const trg_allocator*a){if(!t||!trg_string_init(s,a))return false;if(!trg_string_append_n(s,t,strlen(t))){trg_string_destroy(s);return false;}return true;}
bool trg_string_clone(trg_string*d,const trg_string*s){if(!d||!s||!trg_string_init(d,&s->allocator))return false;if(!trg_string_append_n(d,s->data?s->data:"",s->length)){trg_string_destroy(d);return false;}return true;}
void trg_string_clear(trg_string*s){if(s){s->length=0;if(s->data)s->data[0]='\\0';}}
void trg_string_destroy(trg_string*s){if(s){trg_free(&s->allocator,s->data);memset(s,0,sizeof(*s));}}
bool trg_string_equals_cstr(const trg_string*s,const char*t){if(!s||!t)return false;size_t n=strlen(t);return s->length==n&&(!n||(s->data&&memcmp(s->data,t,n)==0));}
