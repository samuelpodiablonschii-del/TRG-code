#include "trg_runtime.h"
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static void *default_allocate(void *c,size_t n){(void)c;return malloc(n);}
static void *default_reallocate(void *c,void *p,size_t n){(void)c;return realloc(p,n);}
static void default_deallocate(void *c,void *p){(void)c;free(p);}
static const trg_allocator default_a={default_allocate,default_reallocate,default_deallocate,NULL};
const trg_allocator *trg_default_allocator(void){return &default_a;}
static const trg_allocator *valid_allocator(const trg_allocator *a){if(!a)return &default_a;if(!a->allocate||!a->deallocate)return NULL;return a;}
void *trg_alloc(const trg_allocator *a,size_t n){a=valid_allocator(a);return (!a||!n)?NULL:a->allocate(a->context,n);}
void *trg_realloc(const trg_allocator *a,void *p,size_t n){
    a=valid_allocator(a);if(!a)return NULL;
    if(!p)return n?a->allocate(a->context,n):NULL;
    if(!n){a->deallocate(a->context,p);return NULL;}
    if(a->reallocate)return a->reallocate(a->context,p,n);
    return NULL; /* Without the old allocation size, a safe realloc fallback is impossible. */
}
void trg_free(const trg_allocator *a,void *p){a=valid_allocator(a);if(a&&p)a->deallocate(a->context,p);}
bool trg_size_add(size_t a,size_t b,size_t *r){if(!r||b>SIZE_MAX-a)return false;*r=a+b;return true;}
bool trg_size_multiply(size_t a,size_t b,size_t *r){if(!r||(a&&b>SIZE_MAX/a))return false;*r=a*b;return true;}

struct trg_arena_block { struct trg_arena_block *next; size_t capacity,used; unsigned char data[]; };
bool trg_arena_init(trg_arena *a,size_t block_size,const trg_allocator *allocator){
    if(!a)return false;memset(a,0,sizeof(*a));allocator=valid_allocator(allocator);if(!allocator)return false;
    a->allocator=*allocator;a->default_block_size=block_size<1024?4096:block_size;return true;
}
void *trg_arena_alloc(trg_arena *a,size_t size,size_t alignment){
    if(!a||!size)return NULL;if(!alignment)alignment=1;
    if((alignment&(alignment-1))!=0)return NULL;
    for(trg_arena_block *b=a->first;b;b=b->next){
        uintptr_t cur=(uintptr_t)b->data+b->used;
        uintptr_t aligned=(cur+(alignment-1))&~(uintptr_t)(alignment-1);
        size_t padding=(size_t)(aligned-cur),needed;
        if(trg_size_add(b->used,padding,&needed)&&trg_size_add(needed,size,&needed)&&needed<=b->capacity){
            b->used=needed;a->bytes_used+=padding+size;return (void*)aligned;
        }
    }
    size_t capacity=a->default_block_size,minimum,total;
    if(!trg_size_add(size,alignment-1,&minimum))return NULL;if(capacity<minimum)capacity=minimum;
    if(!trg_size_add(sizeof(trg_arena_block),capacity,&total))return NULL;
    trg_arena_block *b=(trg_arena_block*)trg_alloc(&a->allocator,total);if(!b)return NULL;
    b->next=a->first;b->capacity=capacity;b->used=0;a->first=b;a->bytes_reserved+=capacity;
    return trg_arena_alloc(a,size,alignment);
}
void trg_arena_reset(trg_arena *a){if(!a)return;for(trg_arena_block*b=a->first;b;b=b->next)b->used=0;a->bytes_used=0;}
void trg_arena_destroy(trg_arena *a){if(!a)return;trg_arena_block*b=a->first;while(b){trg_arena_block*n=b->next;trg_free(&a->allocator,b);b=n;}memset(a,0,sizeof(*a));}
