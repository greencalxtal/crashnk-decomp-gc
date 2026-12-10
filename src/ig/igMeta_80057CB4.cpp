// Engine unit .text 0x80057CB4..0x80057D50: finds a list entry by name, or
// creates one through fn_80044E38 (fn_80057CB4).
#include "ig/ig_types.h"

extern "C" igS32 fn_80044E38(void* self, igS32 name);
extern "C" int strcmp(const char* a, const char* b);

extern "C" igS32 fn_80057CB4(void* self, const char* name) {
    if (!name)
        return 0;
    char* list = *(char**)((char*)self + 0x14);
    igS32 n = *(igS32*)(list + 8);
    char* items = *(char**)(list + 0x10);
    for (igS32 i = 0; i < n; i++) {
        char* item = *(char**)(items + i * 4);
        if (strcmp(*(char**)(item + 8), name) == 0)
            return (igS32)item;
    }
    return fn_80044E38(self, (igS32)name);
}
