#include "heap.h"
#include <stdint.h>
#include <string.h>
#define ALIGNMENT 8
#define ALIGN_UP(x) (((x)+(ALIGNMENT-1)) & ~(ALIGNMENT-1))
typedef struct BlockHeader{size_t size;int free;struct BlockHeader*next;} BlockHeader;
typedef struct{void*base;size_t size;BlockHeader*first;} Heap;
static Heap heap;
static void coalesce(void){BlockHeader*c=heap.first;while(c&&c->next){if(c->free&&c->next->free){c->size+=sizeof(BlockHeader)+c->next->size;c->next=c->next->next;}else c=c->next;}}
void heap_init(void*memory,size_t size){heap.base=memory;heap.size=size;heap.first=(BlockHeader*)memory;heap.first->size=size-sizeof(BlockHeader);heap.first->free=1;heap.first->next=0;}
void*heap_alloc(size_t size){size_t as=ALIGN_UP(size);for(BlockHeader*c=heap.first;c;c=c->next){if(c->free&&c->size>=as){size_t rem=c->size-as; if(rem>sizeof(BlockHeader)+ALIGNMENT){BlockHeader*n=(BlockHeader*)((uint8_t*)(c+1)+as);n->size=rem-sizeof(BlockHeader);n->free=1;n->next=c->next;c->next=n;c->size=as;} c->free=0; return c+1;}} return 0;}
void heap_free(void*ptr){if(!ptr)return; (((BlockHeader*)ptr)-1)->free=1; coalesce();}
void*heap_calloc(size_t count,size_t size){size_t t=count*size; void*p=heap_alloc(t); if(p) memset(p,0,t); return p;}
