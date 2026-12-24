// ig unit .text 0x80145D08-0x80145E90
// Field setup of one class meta object (lbl_80242660).
#include "ig/ig_twins.h"

extern "C" {
extern igMetaObject* lbl_80242660;
extern char lbl_8021F518[];
extern void* lbl_802426D0;
extern void* lbl_80242640;
extern void* lbl_802422C8;
void fn_80031D30(void* field, const char* name);
void* fn_80145EA0();
igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b, const char* c, igS32 n);
void* fn_800575B0(void* arg);
}

extern "C" void fn_80145D08() {
    igMetaObject* meta = lbl_80242660;
    char* const base = lbl_8021F518;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x28, 6);
    char* f;

    f = (char*)fn_80056674(meta, n);
    if (lbl_802426D0 == 0)
        lbl_802426D0 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_802426D0;

    f = (char*)fn_80056674(meta, n + 1);
    if (lbl_80242640 == 0)
        lbl_80242640 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_80242640;

    f = (char*)fn_80056674(meta, n + 2);
    if (lbl_802422C8 == 0)
        lbl_802422C8 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_802422C8;
    f[0x34] = 1;

    f = (char*)fn_80056674(meta, n + 3);
    fn_80031D30(f, base + 0xDC);
    *(void* (**)())(f + 0x34) = fn_80145EA0;

    fn_80056738(meta, base + 0x94, base + 0xAC, base + 0xC4, n);
}
