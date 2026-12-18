#include <stdlib.h>
#include <stdio.h>

int main() {
    char *p = malloc(64);
    snprintf(p , (size_t)16 , "hello world\n");
    return 0;
}