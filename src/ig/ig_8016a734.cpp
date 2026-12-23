// Engine unit .text 0x8016A734..0x8016A854 (fn_8016A734): registers two
// default-valued fields of the class meta object (lbl_802429D0), then a third
// field group through fn_80056738. The shared default objects are created on
// first use from the engine globals (+0x34).
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

extern "C" {
extern igMetaObject* lbl_802429D0;
extern char lbl_802250B0[];
extern void* lbl_802428E8;
extern void* lbl_802428E0;

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b, const char* c, igS32 n);
void* fn_800575B0(void* arg);
}

extern "C" void fn_8016A734() {
    igMetaObject* meta = lbl_802429D0;
    char* base = lbl_802250B0;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x20, 2);

    char* f = (char*)fn_80056674(meta, n);
    if (lbl_802428E8 == 0)
        lbl_802428E8 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_802428E8;
    f[0x34] = 1;

    f = (char*)fn_80056674(meta, n + 1);
    if (lbl_802428E0 == 0)
        lbl_802428E0 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_802428E0;
    f[0x34] = 1;

    fn_80056738(meta, base + 0x4C, base + 0x54, base + 0x5C, n);
}
