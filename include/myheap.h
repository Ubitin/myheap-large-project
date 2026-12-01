#include<stddef.h>
#ifndef MYHEAP_H
#define MYHEAP_H

void arena_init(size_t bytes);
char* arena_begin();
size_t arena_size();
void* my_malloc(size_t n);
void my_free(void* p);
void* my_calloc(size_t n,size_t sz);
void* my_realloc(void* p,size_t n);
void heap_check();
void heap_dump();

#endif