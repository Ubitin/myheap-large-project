#include<stddef.h>
#ifndef MYHEAP_H
#define MYHEAP_H

void arena_init(size_t bytes);
char* arena_begin();
size_t arena_size();

#endif