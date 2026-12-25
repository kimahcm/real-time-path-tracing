#pragma once

#include <cstdio>
#include <cstdlib>

// The tests need nothing else: a failed check says where it is and ends the program.
#define CHECK(condition)                                                        \
    do {                                                                        \
        if (!(condition)) {                                                     \
            std::fprintf(stderr, "%s:%d: %s\n", __FILE__, __LINE__, #condition); \
            std::exit(1);                                                       \
        }                                                                       \
    } while (false)
