#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct {
    int id;
    char *name;
    double score;
} rec;

static int cmp_id(const void *a , const void *b) {
    rec *pa = (rec*)a , *pb = (rec*)b;
    if(pa->id < pb->id) return -1;
    if(pa->id > pb->id) return 1;
    return 0;
}

static int cmp_name(const void *a , const void *b) {
    rec *pa = (rec*)a , *pb = (rec*)b;
    if(strcmp(pa->name , pb->name) < 0) return -1;
    if(strcmp(pa->name , pb->name) > 0) return 1;
    return 0; 
}

static int cmp_score(const void *a , const void *b) {
    rec *pa = (rec*)a , *pb = (rec*)b;
    if(pa->score < pb->score) return -1;
    if(pa->score > pb->score) return 1;
    if(pa->id < pb->id) return -1;
    if(pa->id > pb->id) return 1;
    return 0;
}

static void fill(rec *a , int n) {
    char buf[32];
    for(int i = 0;i < n;++ i) {
        a[i].id = (i * 53 + 1) % n;
        a[i].score = (double)((i * 13 + 7) % 97) / 4.0;
        snprintf(buf , sizeof buf , "rec-%03d" , i);
        size_t len = strlen(buf) + 1;
        a[i].name = malloc(len);
        memcpy(a[i].name , buf , len);
    }
}

int main() {
    const int n = 200;
    rec *a = malloc((size_t)n * sizeof(rec));
    if(!a) return 1;
    fill(a , n);

    qsort(a , (size_t)n , sizeof(rec) , cmp_id);
    for(int i = 0;i < n;++ i) printf("id=%d name=%s score=%.2lf\n" , a[i].id , a[i].name , a[i].score);

    qsort(a , (size_t)n , sizeof(rec) , cmp_name);
    for(int i = 0;i < n;++ i) printf("name=%s\n" , a[i].name);

    qsort(a , (size_t)n , sizeof(rec) , cmp_score);
    for(int i = 0;i < n;++ i) printf("id=%d name=%s score=%.2lf\n" , a[i].id , a[i].name , a[i].score);

    const int m = 400;
    rec *b = realloc(a , (size_t)m * sizeof(rec));
    if(!b) {
        for(int i = 0;i < n;++ i) free(a[i].name);
        free(a);
        return 1;
    }
    a = b;
    char buf[32];
    for(int i = n;i < m;++ i) {
        a[i].id = 1000 + i;
        a[i].score = (double)(i % 50) / 2.0;
        snprintf(buf , sizeof buf , "rec-%03d" , i);
        size_t len = strlen(buf) + 1;
        a[i].name = malloc(len);
        memcpy(a[i].name , buf , len);
    }
    qsort(a , (size_t)m , sizeof(rec) , cmp_id);
    printf("total=%d first=%d last=%d\n" , m , a[0].id , a[m - 1].id);

    for(int i = 0;i < m;++ i) free(a[i].name);
    free(a);
    return 0;
}