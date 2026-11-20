#include<stdio.h>
#include<unistd.h>
#include<string.h>

static void show_heap_line(void) {
    FILE *fp = fopen("/proc/self/maps" , "r");
    char line[512];
    while(fp && fgets(line , sizeof(fp) , fp)) {
        if(strstr(line, "[heap]")) { fputs(line, stdout); break;}
    }
    if(fp) fclose(fp); 
}

int main(void) {
    printf("======起始==========");
    printf("sbrk(0)         =%p\n" , sbrk(0));
    show_heap_line();

    void *old = sbrk(4096);
    printf("\n========sbrk(4096)之后======\n");
    printf("返回值(旧)   =%p\n" , old);
    printf("sbrk(0)       =%p\t" , sbrk(0));

    show_heap_line();

    return 0;
}