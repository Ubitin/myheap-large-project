#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "myheap.h"
#include "block.h"

int main(int argc , char *argv[]) {
    if(argc != 2) {printf("usage: num <case>\n"); return 99;}

    int opt = atoi(argv[1]);
    arena_init(1u << 20);

    switch(opt) {
        case 1 : {
            void *p = my_calloc(10 , 4);
            if(p == NULL) {printf("my_calloc return NULL\n");exit(1);}
            if(heap_check()) {printf("check fail\n"); exit(1);}
            int ok = 1;
            for(int i = 0;i < 40;++ i) {
                if(*((char*)p + i)) {ok = 0; break;}
            }
            if(!ok) {printf("is not all 0\n"); exit(1);}
            printf("the based command passed\n");
            break;
        }
        case 2 : {
            void *p = my_malloc(64);
            memset(p , 0xAA , 64);
            my_free(p);
            void *b = my_calloc(16 , 4);
            int ok = 1;
            for(int i = 0;i < 64;++ i) {
                if(*((char*)b + i)) {ok = 0; break;}
            } 
            if(!ok) {printf("memset fail\n"); exit(2);}
            printf("memset passed\n");
            break;
        }
        case 3 : {
            void *p = my_calloc(1 , 100);
            int ok = 1;
            for(int i = 0;i < 100;++ i) {
                if(*((char*)p + i)) {ok = 0; break;}
            }
            if(!ok) {printf("100 bytes not all 0\n"); exit(3);}
            printf("100 bytes all 0\n");
            break;
        }
        case 4 : {
            printf("call my_calloc overflow...\n");
            fflush(stdout);
            void *p = my_calloc(__SIZE_MAX__ / 2 , 3);
            printf("survived\n");
            if(heap_check()) exit(4);
            if(p != NULL) exit(4);
            printf("overflow passed\n");
            break;
        }
        case 5 : {
            printf("call my_calloc with 0...\n");
            fflush(stdout);
            my_calloc(0 , 4);
            my_calloc(4 , 0);
            printf("survived\n");
            printf("0 passed\n");
            break;
        }
        case 6 : {
            void *p = my_realloc(NULL , 64);
            for(int i = 0;i < 64; ++ i) {
                *((char*)p + i) = 0xaa;
            }
            if(heap_check()) exit(6);
            printf("calloc based passed\n");
            break;
        }
        case 7 : {
            void *p = my_malloc(32);
            printf("befor realloc = %p\n" , p);
            memset(p , 0xaa , 32);
            printf("follow is the context before realloc\n");
            int a[32];
            for(int i = 0;i < 32;++ i) {
                int out = *((char*)p + i);
                a[i] = out;
                printf("%d " , out);
            }
            printf("\n");
            void *b = my_realloc(p , 4096);
            printf("after realloc = %p\n" , b);
            printf("follow is the context after realloc\n");
            int ok = 1;
            for(int i = 0;i < 32;++ i) {
                int out = *((char*)b + i);
                if(out != a[i]) ok = 0;
                printf("%d " , out);
            }
            printf("\n");
            if(!ok) {printf("the context is not same\n"); exit(7);}
            printf("expand passed\n");
            break;
        }
        case 8 : {
            void *p = my_malloc(4096);
            memset(p , 0xaa , 4096);
            printf("before realloc = %p\n" , p);
            int a[32];
            printf("follow is the context before realloc\n");
            for(int i = 0;i < 32;++ i) {
                int out = *((char*)p + i);
                a[i] = out;
                printf("%d " , out);
            }
            printf("\n");
            void *b = my_realloc(p , 32);
            printf("after realloc = %p\n" , b);
            int ok = 1;
            printf("follow is the context after realloc\n");
            for(int i = 0;i < 32;++ i) {
                int out = *((char*)b + i);
                if(a[i] != out) ok = 0;
                printf("%d " , out);
            }
            printf("\n");
            if(!ok) {printf("the context is not same\n"); exit(8);}
            printf("shrink passed\n");
            break;
        }
        case 9 : {
            void *p = my_malloc(32);
            memset(p , 0xaa , 32);
            void *b = my_realloc(p , 0);
            printf("after call my_realloc(p , 0) = %p\n" , b);
            if(b != NULL) {printf("free failed\n"); exit(9);}
            if(heap_check()) {printf("check failed\n"); exit(9);}
            printf("free passed\n");
            break;
        }
        case 10 : {
            void *p = my_malloc(32); printf("before realloc = %p\n" , p);
            memset(p , 0xaa , 32);
            printf("follow is the contain before realloc :\n");
            int a[32];
            for(int i = 0;i < 32;++ i) {
                int out = *((char*)p + i);
                a[i] = out;
                printf("%d " , out);
            }
            printf("\n");
            void *b = my_realloc(p , 2 * arena_size()); printf("after realloc = %p\n" , b);
            if(b != NULL) {printf("overflow failed\n"); exit(10);}
            int ok = 1;
            printf("follow is the contain after realloc :\n");
            for(int i = 0;i < 32;++ i) {
                int out = *((char*)p + i);
                printf("%d " , out);
                if(out != a[i]) ok = 0;
            }
            printf("\n");
            if(!ok) {printf("the contain is not same\n"); exit(10);}
            if(heap_check()) {printf("check failed\n"); exit(10);}
            printf("overflow passed\n");
            break;
        }
        case 11 : {
            void *p = my_malloc(40);
            memset(p , 0xaa , 40);
            printf("before realloc = %p\n" , p);
            int a[48];
            printf("follow is the contain before realloc: \n");
            for(int i = 0;i < 40;++ i) {
                int out = *((char*)p + i);
                printf("%d " , out);
                a[i] = out;
            }
            printf("\n");
            void *b = my_realloc(p , 44);
            printf("after realloc = %p\n" , b);
            printf("follow is the contain after realloc: \n");
            int ok = 1;
            for(int i = 0;i < 40;++ i) {
                int out = *((char*)b + i);
                printf("%d " , out);
                if(a[i] != out) ok = 0;
            }
            if(!ok) {printf("contain is not same\n"); exit(11);}
            if(heap_check()) {printf("check failed\n"); exit(11);}
            break;
        }
        default : break;   
    }
    return 0;
}