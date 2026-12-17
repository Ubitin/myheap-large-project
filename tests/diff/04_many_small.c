#include <stdlib.h>
#include <string.h>

int main() {
    int seed = 20261217;
    srand(seed);
    void *slot[512] = {0};
    for(int step = 0;step < 10000;++ step) {
        int i = rand() % 512;
        if(slot[i]) {
            free(slot[i]); slot[i] = NULL;
        }
        else {
            size_t n = (size_t)(rand() % 64 + 1);
            void *p = malloc(n);
            if(p) slot[i] = p;
            if(slot[i]) memset(slot[i] , i & 0xff , n);
        }
    }
    for(int i = 0;i < 256;++ i) {
        if(slot[i]) free(slot[i]);
    }
    return 0;
}