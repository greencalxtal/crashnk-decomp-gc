// fn_8013F6C4: field registration of the random number class.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80242570;
extern char lbl_8021E6D0[];
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* creators, igS32 count);
void* fn_80056674(void* meta, igS32 index);
void fn_80056738(void* meta, void* names, void* slots, void* offsets, igS32 first);
void* fn_800575B0(void* pool);
}

extern "C" void fn_8013F6C4() {
    void* meta = lbl_80242570;
    char* base = lbl_8021E6D0;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x20, 2);
    char* f = (char*)fn_80056674(meta, n + 1);
    *(igS32*)(f + 0x34) = 624;
    fn_80056738(meta, base + 0x34, base + 0x3C, base + 0x44, n);
}
