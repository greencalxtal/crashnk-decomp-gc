// Engine unit .text 0x80169228..0x80169348 (fn_80169228): registers two default-valued fields
// of the class meta object, then a third field group (like fn_8016A734).

#include "ig/ig_twins.h"

extern "C" {
extern igMetaObject* lbl_80242988;
extern char lbl_80224C88[];
extern void* lbl_802429A8;

igS32 fn_80056B18(igMetaObject* meta);
void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
void* fn_80056674(igMetaObject* meta, igS32 index);
void fn_80056738(igMetaObject* meta, const char* a, const char* b, const char* c, igS32 n);
void* fn_800575B0(void* arg);
}

extern "C" void fn_80169228() {
    igMetaObject* meta = lbl_80242988;
    char* base = lbl_80224C88;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x24, 2);

    char* f = (char*)fn_80056674(meta, n);
    if (lbl_802429A8 == 0)
        lbl_802429A8 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_802429A8;
    f[0x34] = 1;

    f = (char*)fn_80056674(meta, n + 1);
    if (lbl_802429A8 == 0)
        lbl_802429A8 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_802429A8;
    f[0x34] = 1;

    fn_80056738(meta, base + 0x48, base + 0x50, base + 0x58, n);
}
