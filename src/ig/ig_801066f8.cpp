// ig unit .text 0x801066F8-0x8010681C
// Registers two default-valued fields of the class meta object lbl_8023F828.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

extern "C" {
extern igMetaObject* lbl_8023F828;
extern char lbl_80217000[];
extern void* lbl_80239330;
extern void* lbl_802392B8;

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b, const char* c, igS32 n);
void* fn_800575B0(void* arg);
}

extern "C" void fn_801066F8() {
    igMetaObject* meta = lbl_8023F828;
    char* base = lbl_80217000;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x20, 2);

    char* f = (char*)fn_80056674(meta, n);
    if (lbl_80239330 == 0)
        lbl_80239330 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_80239330;
    f[0x26] = 0;

    f = (char*)fn_80056674(meta, n + 1);
    if (lbl_802392B8 == 0)
        lbl_802392B8 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_802392B8;
    f[0x3C] = 0;
    f[0x26] = 0;

    fn_80056738(meta, base + 0x38, base + 0x40, base + 0x48, n);
}
