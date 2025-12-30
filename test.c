#include <stdio.h>
#include <stdlib.h>

#include "pool.h"

#define NUMBER 10

void print_bitmap(Pool *p){
    for(int i = 0; i < (int) p->size/p->elem_size; i++){
        printf("%d ", p->bitmap[i]);
    }
    printf("\n\n");
}

int main( int argc, char *argv[]){
    int chunk_size = sizeof(int);
    int chunk_num = NUMBER;
    int *arr[NUMBER] = {};
    clock_t start, end;
    Pool * p = init_pool(chunk_num, chunk_size);
    
    for(int i = 0; i < chunk_num; i++){
        int random_num = 2;
        arr[i] = palloc(p);
        if(arr[i] != NULL)
            *arr[i] = random_num;
    }
    
    for(int i = 0; i < chunk_num; i++){
        pfree(p, arr[i]);
    }

//    pfree(p, arr[4]);
    // pfree(p, arr[4]);

    destroy_pool(p); 


    return 0;
}
