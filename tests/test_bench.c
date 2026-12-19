#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include "myheap.h"
#define NSLOT 512
#define MAXMEM 5

const int large_block[] = {4096 , 8192 , 16384 , 32768 , 65536};
const int small_block[] = {8 , 16 , 32 , 64 , 128};
const long long N = 1e6;

static double now_sec() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC , &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
}
static int seed = 20261219;

static size_t malloc_failed = 0;
static void run_largeBench(void *(*p)(size_t) , void (*q)(void *)) {
    void *slot[NSLOT] = {NULL};
    size_t idx = 0 , sizes = 0;
    for(int i = 0;i < (int)N;++ i) {
        idx = rand() % NSLOT , sizes = large_block[rand() % MAXMEM];
        if(slot[idx]) {
            q(slot[idx]); slot[idx] = NULL;
        }
        else {
            slot[idx] = p(sizes);
            if(slot[idx] == NULL) {malloc_failed ++; continue;}
        }
    }
    for(int i = 0;i < NSLOT;++ i) {
        if(slot[i]) q(slot[i]);
    }
}
static void run_smallBench(void *(*p)(size_t) , void (*q)(void*)) {
    void *slot[NSLOT] = {NULL};
    size_t idx = 0 , sz = 0;
    for(int i = 0;i < (int)N;++ i) {
        idx = rand() % NSLOT , sz = small_block[rand() % MAXMEM];
        if(slot[idx]) {
            q(slot[idx]); slot[idx] = NULL;
        }
        else {
            slot[idx] = p(sz);
            if(slot[idx] == NULL) {malloc_failed++; continue;}
        }
    }
    for(int i = 0;i < NSLOT;++ i) {
        if(slot[i]) q(slot[i]);
    }
}

int main() {
    arena_init(64u << 20);
    srand(seed);
    double t1 = 0.0 , t2 = 0.0;
    printf("round1:large bench\n");
    t1 = now_sec();
    run_largeBench(*malloc , *free);
    t2 = now_sec();
    double libTime = (double)(t2 - t1);
    double per = N / libTime;
    printf("lib's malloc and free: cost time=%.4lf s %.2lf M ops per sec\n" , libTime , per / 1e6);

    srand(seed);
    t1 = now_sec();
    run_largeBench(*my_malloc , *my_free);
    t2 = now_sec();
    double myTime = (double)(t2 - t1);
    per = N / myTime;
    printf("my malloc and free: cost time=%.4lf s %.2lf M ops per sec\n" , myTime , per / 1e6);

    printf("round2:small bench\n");
    srand(seed);
    t1 = now_sec();
    run_smallBench(*malloc , *free);
    t2 = now_sec();
    libTime = (double)(t2 - t1);
    per = N / libTime;
    printf("lib's malloc and free: cost time=%.4lf s %.2lf M ops per sec\n" , libTime , per / 1e6);
    srand(seed);
    t1 = now_sec();
    run_smallBench(*my_malloc , *my_free);
    t2 = now_sec();
    myTime = t2 - t1;
    per = N / myTime;
    printf("my malloc and free: cost time=%.4lf s %.2lf M pos per sec\n" , myTime , per / 1e6);

    return 0;
}