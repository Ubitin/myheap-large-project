#include "check.h"
#include "block.h"
#include "myheap.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc , char *argv[]) {
    if(argc != 2) {printf("usage:give num = case\n"); exit(-1);}

    int opt = atoi(argv[1]);
    char c1[] = "splited!" , c2[] = "no-splite!";
    char *c[2] = {c1 , c2};
    arena_init(4096);
    int choose = 0;
    block *head = (block*)arena_begin();
    switch(opt) {
        case 1 : {
            my_malloc(4016);
            CHECK(heap_check() == 0);
            CHECK(flist_head() == (block*)(arena_begin() + 4048));
            printf("flist_head = %p\n" , flist_head());
            printf("malloc(4016) -> ");
            choose = (flist_head() == NULL ? 1 : 0);
            printf("%s\n" , c[choose]);
            break;
        }
        case 2 : {
            my_malloc(4032);
            CHECK(heap_check() == 0);
            CHECK(flist_head() == NULL);
            CHECK((head->size & SIZE_MASK) == 4096);
            printf("flist_head = %p\n" , flist_head());
            printf("malloc(4032) -> ");
            choose = (flist_head() == NULL ? 1 : 0);
            printf("%s\n" , c[choose]);
            break;
        }
        case 3 : {
            my_malloc(4048);
            CHECK(heap_check() == 0);
            CHECK(flist_head() == NULL);
            CHECK((head->size & SIZE_MASK) == 4096);
            printf("flist_head = %p\n" , flist_head());
            printf("malloc(4048) -> ");
            choose = (flist_head() == NULL ? 1 : 0);
            printf("%s\n" , c[choose]);
            break;
        }
        case 4 : {
            my_malloc(4064);
            CHECK(heap_check() == 0);
            CHECK(flist_head() == NULL);
            CHECK((head->size & SIZE_MASK) == 4096);
            printf("flist_head = %p\n" , flist_head());
            printf("malloc(4064) -> ");
            choose = (flist_head() == NULL ? 1 : 0);
            printf("%s\n" , c[choose]);
            break;
        }
        default : break;
    }

    return 0;
}