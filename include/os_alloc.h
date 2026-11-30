#ifndef OS_ALLOC_H
#define OS_ALLOC_H

#include<stddef.h>

void* os_alloc(size_t bytes);
void os_free(void* p,size_t bytes);
int os_protect(void* p,size_t bytes);

#endif