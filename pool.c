#include "pool.h"
#include <stdlib.h>
#include <stdio.h>
Pool * init_pool(int16_t chunk_num, int16_t chunk_size){
    POOL_ASSERT(chunk_size > 0);
    POOL_ASSERT(chunk_num > 0);
    Pool * p = malloc(sizeof(Pool));
    
       p->size = (chunk_size >= sizeof(Pnode))?
         chunk_num * chunk_size :
         chunk_num *sizeof(Pnode);

       p->elem_size = (chunk_size >= sizeof(Pnode))? chunk_size : sizeof(Pnode);
       p->bitmap = calloc(chunk_num, sizeof(bool));
       p->mem = malloc( chunk_num * p->elem_size);
       p->head = NULL;
   

    if(p->bitmap == NULL || p->mem == NULL){
        if(p->mem != NULL)
            free(p->mem);
        if(p->bitmap != NULL)
            free(p->bitmap);
        return NULL;
    }
        
 
    for(int n = 0; n < chunk_num; n++){
        Pnode *temp = (Pnode *)(p->mem + p->elem_size * n);
        temp->next = p->head;
        p->head = temp;
    }
    return p;
}

void * palloc(Pool *p){
    POOL_ASSERT(p != NULL);
    POOL_ASSERT(p->mem != NULL);
    POOL_ASSERT(p->head != NULL);
    Pnode * n = p->head;
    int bitpos = (int)((unsigned char *)n - p->mem) / p->elem_size;
    p->bitmap[bitpos] = true;
    p->head = n->next;
    return n;
}

void pfree(Pool *p, void *n){
    POOL_ASSERT(p != NULL);
    POOL_ASSERT(n != NULL);
    POOL_ASSERT(p->mem != NULL);
    POOL_ASSERT((unsigned char *)n >= p->mem);
    POOL_ASSERT((unsigned char *)n <= p->mem + p->size);
    POOL_ASSERT(((unsigned char *)n - p->mem) % p->elem_size == 0);

    int bitpos =(int)((unsigned char *)n - p->mem) / p->elem_size;
    POOL_ASSERT(p->bitmap[bitpos] && "block is already free");
    Pnode *temp = (Pnode *)n;
    Pnode *head = p->head;
    
    p->bitmap[bitpos] = false;
    temp->next = p->head;
    p->head = temp;
}

void destroy_pool(Pool *p){
    POOL_ASSERT(p != NULL);
    p->size = 0;
    p->elem_size = 0;
    free(p->mem);
    free(p->bitmap);
    p->mem = NULL;
    p->head = NULL;
    free(p);
}
