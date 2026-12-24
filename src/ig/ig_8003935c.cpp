// ig unit .text 0x8003935C-0x800393BC: true for a relative path (no drive: colon).
#include "ig/ig_object.h"

extern "C" char* strchr(const char* s, int c);

extern "C" igU8 fn_8003935C(const char* p) {
    if (!p)
        return 0;
    if (p[0] == '/' || p[0] == '\\')
        return 1;
    return strchr(p, ':') != 0;
}
