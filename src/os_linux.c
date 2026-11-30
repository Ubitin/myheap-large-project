#include<stddef.h>
#include "os_alloc.h"
#include<sys/mman.h>

void* os_alloc(size_t bytes) {
    void* p = mmap(NULL , bytes , PROT_READ | PROT_WRITE , MAP_ANONYMOUS | MAP_PRIVATE , -1 , 0);

    if(p == MAP_FAILED) return NULL;
    return p;
}

void os_free(void* p , size_t bytes) {
    munmap(p,bytes);
}

int os_protect(void* p , size_t bytes) {
    return mprotect(p , bytes , PROT_NONE);
}