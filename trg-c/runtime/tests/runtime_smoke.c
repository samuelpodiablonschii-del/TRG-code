#include "trg_runtime.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void *plain_alloc(void *context,size_t n){(void)context;return malloc(n);}
static void plain_free(void *context,void *p){(void)context;free(p);}
int main(void){
    size_t n=0;assert(trg_size_add(12,30,&n)&&n==42);assert(!trg_size_add(SIZE_MAX,1,&n));
    assert(trg_size_multiply(7,6,&n)&&n==42);assert(!trg_size_multiply(SIZE_MAX,2,&n));
    trg_arena arena;assert(trg_arena_init(&arena,1024,NULL));void*a=trg_arena_alloc(&arena,17,16);void*b=trg_arena_alloc(&arena,64,64);
    assert(a&&b&&((uintptr_t)a%16)==0&&((uintptr_t)b%64)==0);assert(arena.bytes_used>=81);trg_arena_reset(&arena);assert(arena.bytes_used==0);trg_arena_destroy(&arena);
    trg_string s;assert(trg_string_from_cstr(&s,"TRG",NULL));assert(trg_string_append(&s," runtime"));assert(trg_string_append_n(&s,"!",1));assert(trg_string_equals_cstr(&s,"TRG runtime!"));
    trg_string c;assert(trg_string_clone(&c,&s));trg_string_clear(&s);assert(trg_string_equals_cstr(&c,"TRG runtime!"));
    trg_allocator no_realloc={plain_alloc,NULL,plain_free,NULL};trg_string custom;assert(trg_string_init(&custom,&no_realloc));
    assert(trg_string_append(&custom,"custom allocator remains supported without realloc callbacks"));
    assert(trg_string_append(&custom,"; growth uses allocate-copy-free"));
    assert(custom.length>16);trg_string_destroy(&custom);
    trg_value v;assert(trg_value_make_string(&v,"owned word",NULL));trg_value cp;assert(trg_value_copy(&cp,&v));trg_value_destroy(&v);
    assert(cp.type==TRG_VALUE_STRING&&trg_string_equals_cstr(&cp.as.string,"owned word"));assert(strcmp(trg_value_type_name(cp.type),"word")==0);
    trg_value_destroy(&cp);trg_string_destroy(&c);trg_string_destroy(&s);
    trg_diagnostic d;trg_diagnostic_set(&d,TRG_ERROR_SYNTAX,"example.trg",8,3,"unexpected token");
    assert(d.code==TRG_ERROR_SYNTAX&&d.line==8&&d.column==3);assert(strcmp(d.source,"example.trg")==0);assert(strcmp(trg_error_code_name(d.code),"syntax")==0);
    trg_diagnostic_clear(&d);assert(d.code==TRG_ERROR_NONE);
    assert(trg_platform_path_separator()=='/'||trg_platform_path_separator()=='\\');
    puts("TRG C runtime foundation tests passed.");return 0;
}
