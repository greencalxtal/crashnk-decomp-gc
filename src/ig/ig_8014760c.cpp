// ig unit .text 0x8014760C-0x8014772C
// Field setup of one class meta object (lbl_80242698).
#include "ig/ig_twins.h"

extern "C" {
extern igMetaObject* lbl_80242698;
extern char lbl_8021F858[];
extern void* lbl_802426B0;
extern void* lbl_80239820;
igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b, const char* c, igS32 n);
void* fn_800575B0(void* arg);
}

extern "C" void fn_8014760C() {
    igMetaObject* meta = lbl_80242698;
    char* const base = lbl_8021F858;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x20, 2);
    char* f;

    f = (char*)fn_80056674(meta, n);
    if (lbl_802426B0 == 0)
        lbl_802426B0 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_802426B0;
    f[0x34] = 1;

    f = (char*)fn_80056674(meta, n + 1);
    if (lbl_80239820 == 0)
        lbl_80239820 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_80239820;
    f[0x34] = 1;

    fn_80056738(meta, base + 0x48, base + 0x50, base + 0x58, n);
}
