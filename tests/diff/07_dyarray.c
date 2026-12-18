#include <stdlib.h>

int main() {
    void *p = malloc(64);

    int seed = 20261218;
    srand(seed);
    for(int step = 0;step < 10000;++ step) {
        size_t sz = rand() % 1024;
        void *b = realloc(p , sz);
        p = b;
    }
    if(p) free(p);
    return 0;
}