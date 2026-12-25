// ig unit .text 0x80121818-0x80121874
// fn_80121818: name lookup, answering +0x14 for the object's own name (+0x8).

#include "ig/ig_types.h"

extern "C" {
int strcmp(const char* a, const char* b);
igS32 fn_80044E38(void* self, const char* name);
}

extern "C" igS32 fn_80121818(void* self, const char* name) {
    if (strcmp(name, *(const char**)((char*)self + 0x8)) == 0)
        return *(igS32*)((char*)self + 0x14);
    return fn_80044E38(self, name);
}
