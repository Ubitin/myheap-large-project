#include <stdlib.h>
#include <stddef.h>
#include <stdio.h>

typedef struct node node;
struct node{
    int val;
    node *prev;
    node *next;
};

int main() {
    node *slot[256] = {0};
    size_t sz = sizeof(node);
    size_t seed = 20261220;
    srand(seed);
    node *end = NULL;
    for(int i = 0;i < 256;++ i) {
        if(!slot[i]) slot[i] = malloc(sz);
        slot[i]->val = rand() % 1024;
        slot[i]->prev = (i ? slot[i - 1] : NULL);
        if(i) slot[i - 1]->next = slot[i];
        if(i == 255) slot[i]->next = NULL;
    }
    end = slot[255];
    srand(seed);
    for(int step = 0;step < 1000;++ step) {
        int idx = rand() % 256;
        if(slot[idx]) {
            if(slot[idx]->prev) slot[idx]->prev->next = slot[idx]->next;
            if(slot[idx]->next) slot[idx]->next->prev = slot[idx]->prev;
            if(slot[idx] == end) end = slot[idx]->prev;
            free(slot[idx]);
            slot[idx] = NULL;
        }
        else {
            slot[idx] = malloc(sz);
            if(end) end->next = slot[idx];
            slot[idx]->prev = end;
            slot[idx]->next = NULL;
            end = slot[idx];
        }
    }
    for(int i = 0;i < 256;++ i) {
        if(slot[i]) free(slot[i]);
    }
    return 0;
}