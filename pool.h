#ifndef MYPOOL
#define MYPOOL

#include<stdint.h>
#include<stdbool.h>
#include<assert.h>

//define POOL_DEBUG to run on debug mode
#ifdef POOL_DEBUG 
#define POOL_ASSERT(x) assert(x)
#else
#define POOL_ASSERT(x) ((void) 0)
#endif // POOL_DEBUG

      
typedef struct Pnode {
    struct Pnode * next;
}Pnode;

typedef struct {
   int32_t size;  
   int32_t elem_size;
    bool *bitmap;
   unsigned char * mem;
   Pnode * head;
}Pool;


Pool * init_pool(int16_t chunk_num, int16_t chunk_size);
void * palloc(Pool *p);
void pfree(Pool *p, void *n);
void destroy_pool(Pool *p);

#endif // !MYPOOL
