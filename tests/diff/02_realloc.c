#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
    void *p = malloc(48);
    p = realloc(p , 256);
    p = realloc(p , 32);
    void *b = realloc(NULL , 32);
    p = realloc(p , 0);
    return 0;
}