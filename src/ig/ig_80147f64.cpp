// ig unit .text 0x80147F64-0x80148030
// Field setup of one class meta object (lbl_802426B8).
#include "ig/ig_twins.h"

extern "C" {
extern igMetaObject* lbl_802426B8;
extern char lbl_8021FA10[];
extern void* lbl_802392C8;
igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b, const char* c, igS32 n);
void* fn_800575B0(void* arg);
}

extern "C" void fn_80147F64() {
    igMetaObject* meta = lbl_802426B8;
    char* const base = lbl_8021FA10;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x10, 4);
    char* f;

    f = (char*)fn_80056674(meta, n + 2);
    if (lbl_802392C8 == 0)
        lbl_802392C8 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_802392C8;
    f[0x34] = 1;

    fn_80056738(meta, base + 0x50, base + 0x60, base + 0x70, n);
}
