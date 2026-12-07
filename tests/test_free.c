#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include "myheap.h"
#include "block.h"
#include "check.h"

int main(int argc , char *argv[]) {
    if(argc != 2) {
        printf("please give a num\n");
        exit(-1);
    }

    int opt = *argv[1] - '0';
    arena_init(1u << 20);
    switch(opt) {
        case 1 : {
            void *p = my_malloc(32);
            my_free(p);
            int warn = heap_check();
            printf("check = %d\n" , warn);
            if(warn) exit(1); 
            break;
        }
        case 2 : {
            void *p = my_malloc(32);
            printf("malloc result = %p\n" , p);
            my_free(p);
            void *p_ = my_malloc(32);
            printf("after free,malloc result = %p\n" , p_);
            if(p_ == p) printf("the result is right\n");
            else exit(2);
            break;
        }
        case 3 : {
            block *before_head = flist_head();
            int before_check = heap_check();
            size_t before_size = arena_size();

            printf("call my_free(NULL)...\n");
            fflush(stdout);
            my_free(NULL);
            printf("survived\n");

            CHECK(before_head == flist_head());
            CHECK(before_check == heap_check());
            CHECK(before_size == arena_size());

            printf("my_free is safe\n");
            break;
        }
        case 4 : {
            block *p = my_malloc(32);
            my_free(p);
            my_free(p);

            int steps = 0;
            for(block *b = flist_head(); b != NULL; b = b -> next) {
                if(++steps > 200) {
                    printf("链表自环,错误\n");
                    exit(4);
                }
            }
            printf("lenth of list = %d\n" , steps);

            void *a = my_malloc(32);
            void *b = my_malloc(32);

            CHECK(a != NULL && b != NULL);
            CHECK(a != b);

            CHECK(heap_check() == 0);
            printf("double free PASS\n");
            break;
        }

        default : break;
    }
}