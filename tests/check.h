#ifndef TESTS_CHECK_H
#define TESTS_CHECK_H

#include <stdio.h>
#include <stdlib.h>

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            fprintf(stderr, "CHECK FAILED: %s\n  at %s:%d\n",              \
                    #cond, __FILE__, __LINE__);                            \
            exit(1);                                                       \
        }                                                                  \
    } while (0)

#define CHECK_EQ(a, b)                                                     \
    do {                                                                   \
        long long ca = (long long)(a), cb = (long long)(b);                \
        if (ca != cb) {                                                    \
            fprintf(stderr, "CHECK_EQ FAILED: %s=%lld  期望 %s=%lld\n"     \
                    "  at %s:%d\n", #a, ca, #b, cb, __FILE__, __LINE__);   \
            exit(1);                                                       \
        }                                                                  \
    } while (0)

#endif