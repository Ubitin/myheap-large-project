#include <stddef.h>
#include <stdio.h>
#include "myheap.h"
#include "block.h"
#include <stdlib.h>

int main(int argc , char *argv[]) {
    if(argc != 2) {
        printf("please give a num in 1 2 3\n");
        exit(1);
    }

    arena_init(1u << 20);
    int opt = *argv[1] - '0';

    switch(opt) {
        case 1 : {
            block* p = flist_head();
            if((char*)p == arena_begin() && heap_check() == 0) {
                printf("the flist_head = %p , the arena_head = %p\n" , p , arena_begin());
            }
            else exit(1);
            break;
        }

        case 2 : {
            for(int i = 0;i < 3;++ i) {
                block *p = my_malloc(48);
                int ok = heap_check();
                printf("the %dth = %p\n" , i + 1 , p);
                if(ok) exit(2);
            }
            break;
        }

        case 3 : {
            for(int i = 0;i < 3;++ i) {
                my_malloc(48);
                int ok = heap_check();
                printf("the flist_head = %p\n" , flist_head());
                if(ok) exit(3);
            }
            block *B = (block*)arena_begin();
            block *A[3]; A[0] = next_block(B);
            for(int i = 1;i < 3;++ i) A[i] = next_block(A[i - 1]);
            for(int i = 0;i < 3;++ i) {
                printf("the %dth: size = %lld , prev_size = %lld\n" , i + 1 , ((long long)A[i]->size & SIZE_MASK), (long long)A[i]->prev_size);
            }
            printf("the prev_size of B = %lld" , ((long long)B->prev_size & SIZE_MASK));
            break;
        }

        default : break;
    }

    return 0;
}