#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include "myheap.h"
#include "block.h"

int main(int argc ,char *argv[]) {
    
    block b[4];
    b[0].size = 48 , b[1].size = 64 , b[2].size = 80 , b[3].size = 96;
    for(int i = 0;i < 4;++ i) {
        flist_insert(&b[i]);
    }
    
    if(argc != 2) {
        printf("please give a num in 0 , 1 , 3\n");
        exit(1);
    }
    int id = 0;
    id = *argv[1] - '0';

    if(id < 4) flist_erase(&b[id]);

    switch(id) {
        case 0 : {
            block *tmp = flist_head();
            printf("the flist_head = %p , the 4th = %p\n" , tmp , &b[3]);
            printf("the next of the 2th = %p\n" , b[1].next);
            break;
        }
        case 1 : {
            block *tmp = flist_head();
            printf("the pre of 1th = %p , 3th = %p\n" , b[0].pre , &b[2]);
            printf("the next of 3th = %p , 1th = %p\n" , b[2].next , &b[0]);
            printf("the flist_head = %p , the 4th = %p\n" , tmp , &b[3]);
            printf("the pre of 2th = %p , the next of 2th = %p\n" , b[id].pre , b[id].next);
            break;
        }
        case 3 : {
            block *tmp = flist_head();
            printf("the flist_head = %p , the 3th = %p\n" , tmp , &b[2]);
            printf("the pre of the 3th = %p\n" , b[2].pre);
            break;
        }
        default : break;
    }

    if(id == 9) {
        for(int i = 0;i < 4;++ i) {
            flist_erase(&b[i]);
        }
        block *tmp = flist_head();
        printf("the flist_head = %p\n" , tmp);
        if(tmp) exit(2);
    }
    if(id == 8) {
        for(int i = 3;i >= 0;-- i) {
            flist_erase(&b[i]);
        }
        block *tmp = flist_head();
        printf("the flist_head = %p\n" , tmp);
        if(tmp) exit(2);
    }

    return 0;
}