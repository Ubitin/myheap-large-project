#include "myheap.h"
#include <string.h>
extern void segv_install(void);

int main() {
    arena_init(1u << 20);
    segv_install();

    void *p = my_malloc(arena_size() - 100);
    memset(p , 0 , arena_size() - 10);
    
    return 0;
}