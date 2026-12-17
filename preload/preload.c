#define _GNU_SOURCE
#include <stddef.h>
#include <string.h>
#include "myheap.h"

static volatile int inited = 0;
static void ensure_init(void) {
    if(inited) return;
    inited = 1;
    arena_init(16u << 20);
}

void *malloc(size_t n) {
    ensure_init();
    return my_malloc(n);
}

void free(void *p) {
    if(p == NULL) return;
    ensure_init();
    my_free(p);
}

void *calloc(size_t n , size_t sz) {
    ensure_init();
    my_calloc(n , sz);
}

void *realloc(void *p , size_t n) {
    ensure_init();
    my_realloc(p , n);
}

size_t malloc_usable_size(void *p) {
    ensure_init();
    if(p == NULL) return 0;
    return my_usable_size(p);
}