#include <stdlib.h>
#include <stdio.h>
#define NSLOT 256

static const int Ksize[] = {32 , 64 , 48 , 256 , 512 , 1024 , 4096 , 100245 , 10086 , 45};
#define NSIZE sizeof(Ksize) / sizeof(Ksize[0])
int main() {
    int seed = 20261218;
    srand(seed);

    void *slot[NSLOT] = {NULL};
    int opt = 0;
    size_t sz = 0 , idx = 0;
    size_t u_malloc = 0 , u_free = 0 , u_calloc = 0 ,  realloc_free = 0 , realloc_move = 0 , realloc_still = 0;
    size_t f_malloc = 0 , f_free = 0 , f_calloc = 0;
    for(int step = 0;step < 6000;++ step) {
        opt = rand() % 12;
        sz = rand() % 7;
        idx = rand() % NSIZE;
        if(opt == 0 || opt == 1) {             // 分支一：malloc
            if(!slot[idx]) {
                slot[idx] = malloc(sz);
                if(slot[idx]) u_malloc ++;
                else f_malloc ++;
            }
            else f_malloc ++;
        }

        else if(opt == 2) {                    // 分支二：free
            if(slot[idx]) {
                free(slot[idx]);
                slot[idx] = NULL;
                u_free++;
            }
            else f_free++;
        }

        else if(opt == 3 || opt == 4) {        // 分支三：calloc
            size_t n = rand() % 25;
            if(!slot[idx]) {
                slot[idx] = calloc(n , sz);
                if(!slot[idx]) f_calloc ++;
                else u_calloc ++;
            }
            else f_calloc ++;
        }

        else if(opt == 5 || opt == 6) {        // 分支四：realloc
            void *p = slot[idx];
            slot[idx] = realloc(slot[idx] , sz);
            if(p == NULL) realloc_free++;
            else {
                if(p == slot[idx]) realloc_still ++;
                else if(slot[idx])realloc_move ++;
                else realloc_free++;
            }
        }
        else {
            continue;
        }
    }
    return 0;
}