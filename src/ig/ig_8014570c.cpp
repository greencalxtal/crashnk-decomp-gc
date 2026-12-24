// ig unit .text 0x8014570C-0x80145798
// Field setup of one class meta object (lbl_80242648).
#include "ig/ig_twins.h"

extern "C" {
extern igMetaObject* lbl_80242648;
extern char lbl_8021F4B0[];
igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b, const char* c, igS32 n);
void* fn_800575B0(void* arg);
}

extern "C" void fn_8014570C() {
    igMetaObject* meta = lbl_80242648;
    char* const base = lbl_8021F4B0;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x14, 2);

    char* f = (char*)fn_80056674(meta, n);
    *(igS32*)(f + 0x34) = 4;

    fn_80056738(meta, base + 0x34, base + 0x3C, base + 0x44, n);
}
