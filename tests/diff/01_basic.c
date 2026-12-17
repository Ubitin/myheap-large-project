#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    char *a = malloc(48);
    char *b = malloc(48);
    strcpy(a , "hello");
    strcpy(b , "world");
    printf("%s %s\n" , a , b);
    free(a); free(b);
    return 0;
}