#include <stdlib.h>
#define NSLOT 256

int main() {
    int seed = 20261218;
    srand(seed);

    int opt = 0;
    for(int step = 0;step < 6000;++ step) {
        opt = rand() % 12;
        if(opt == 0 || opt == 1) {             // 分支一：malloc
            
        }
    }

    return 0;
}