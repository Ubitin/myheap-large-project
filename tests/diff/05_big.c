#include <stdlib.h>
#include <stdio.h>

int main() {
    int seed = 20270101;
    srand(seed);
    char *slot[20];
    for(int i = 0;i < 20;++ i) {
        size_t sz = (size_t)(rand() % ((1u << 20) - (1u << 17)) + (1u << 17));      // 大小范围 128 KB ~ 1 MB
        slot[i] = malloc(sz);
        if(slot[i]) slot[i][0] = 'a' + rand() % 26;
    }
    for(int i = 0;i < 20;++ i) {
        if(slot[i]) {
            printf("%s" , slot[i]);
            free(slot[i]);
        }
    }
    printf("\n");
    return 0;
}