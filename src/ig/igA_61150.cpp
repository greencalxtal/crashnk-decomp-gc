// Engine unit .text 0x80061150..0x8006119C: zero/-1-terminated character
// scan (1 function).
#include "ig/ig_object.h"

extern "C" char* fn_80061150(char* s, char c) {
    while (*s != c && *s != 0 && *s != -1)
        s++;
    if (*s != c)
        return 0;
    return s + 1;
}
