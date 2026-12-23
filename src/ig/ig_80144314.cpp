// Engine unit .text 0x80144314..0x801443E0 (fn_80144314, 1 function): adds two
// fields to the meta class in lbl_80242628, the second one caching lbl_80242610.
#include "ig/ig_twins.h"

extern "C" igMetaObject* lbl_80242628;
extern "C" void* lbl_80242610;
extern "C" char lbl_8021F1D8[];
extern "C" igS32 fn_80056B18(igMetaObject* meta);
extern "C" void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
extern "C" void* fn_80056674(igMetaObject* meta, igS32 index);
extern "C" void fn_80056738(igMetaObject* meta, void* a, void* b, void* c, igS32 index);
extern "C" void* fn_800575B0(void* arg);

extern "C" void fn_80144314() {
    igMetaObject* meta = lbl_80242628;
    char* d = lbl_8021F1D8;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, d + 0x1C, 1);

    char* f = (char*)fn_80056674(meta, n);
    if (lbl_80242610 == 0) lbl_80242610 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)(f + 0x38) = lbl_80242610;
    *(igU8*)(f + 0x3C) = 0;

    fn_80056738(meta, d + 0x2C, d + 0x30, d + 0x34, n);
}
