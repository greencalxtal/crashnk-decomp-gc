// ig unit .text 0x800393BC-0x80039420: true if the path contains a slash or a backslash.
#include "ig/ig_object.h"

extern "C" char* strchr(const char* s, int c);

extern "C" igU8 fn_800393BC(const char* p) {
    if (!p)
        return 0;
    if (strchr(p, '/'))
        return 1;
    if (strchr(p, '\\'))
        return 1;
    return 0;
}
