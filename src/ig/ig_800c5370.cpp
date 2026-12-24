// ig unit .text 0x800C5370-0x800C53E8
#include "ig/ig_object.h"

extern "C" {
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* names, igS32 count);
void* fn_80056674(void* meta, igS32 index);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 first);
}
extern "C" {
extern void* lbl_8023A9A0;
extern char lbl_8020CA98[];
}

extern "C" void fn_800C5370() {
    void* meta = lbl_8023A9A0;
    char* const base = lbl_8020CA98;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x18, 3);
    fn_80056738(meta, base + 0x50, base + 0x5C, base + 0x68, n);
}
