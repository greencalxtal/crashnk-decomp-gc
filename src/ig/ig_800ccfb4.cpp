// ig unit .text 0x800CCFB4-0x800CCFF8
// Engine unit (1 function): last '.' in a string, or NULL.
#include "ig/ig_types.h"

extern "C" {
unsigned long strlen(const char* s);
}

extern "C" char* fn_800CCFB4(char* s) {
    igS32 i = (igS32)strlen(s);
    while (i > 0) {
        i--;
        if (s[i] == '.')
            return s + i;
    }
    return 0;
}
