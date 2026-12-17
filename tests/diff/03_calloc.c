#include <stdlib.h>
#include <stdio.h>

int main() {
    int *p = calloc(16 , 4);
    for(int i = 0;i < 16;++ i) {
        p[i] = i;
    }
    for(int i = 0;i < 16;++ i) {
        printf("%2d" , p[i]);
    }
    printf("\n");
    free(p);
    return 0;
}