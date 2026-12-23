// Engine unit .text 0x80143F18..0x801440B8 (fn_80143F18, fn_8014405C): registers
// three field groups of the meta class in lbl_80242610 and the getMetaObject thunk
// fn_8014405C, which builds its meta object once in lbl_80242620.
#include "ig/ig_twins.h"

extern "C" void* lbl_80242610;
extern "C" char lbl_8021F108[];
extern "C" void* lbl_802422F0;
extern "C" void* lbl_80242630;
extern "C" char lbl_8021F190[];
extern "C" void* lbl_80242620;
extern "C" igS32 fn_80056B18(igMetaObject* meta);
extern "C" void fn_800566BC(igMetaObject* meta, const char* name, igS32 count);
extern "C" void* fn_80056674(igMetaObject* meta, igS32 index);
extern "C" void fn_80031D30(void* field, const char* name);
extern "C" void fn_80056738(igMetaObject* meta, void* a, void* b, void* c, igS32 index);
extern "C" igU32 fn_80054328(void* a, void* b, void* c, igS32 n);
extern "C" void* fn_800575B0(void* arg);
extern "C" void* fn_8014405C();

extern "C" void fn_80143F18() {
    igMetaObject* meta = (igMetaObject*)lbl_80242610;
    char* d = lbl_8021F108;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, d + 0x18, 3);

    void* f = fn_80056674(meta, n);
    fn_80031D30(f, d + 0x80);
    *(void**)((char*)f + 0x34) = (void*)fn_8014405C;

    f = fn_80056674(meta, n + 1);
    if (lbl_802422F0 == 0) lbl_802422F0 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)((char*)f + 0x38) = lbl_802422F0;
    *(igU8*)((char*)f + 0x34) = 1;

    f = fn_80056674(meta, n + 2);
    if (lbl_80242630 == 0) lbl_80242630 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)((char*)f + 0x38) = lbl_80242630;
    *(igU8*)((char*)f + 0x34) = 1;

    fn_80056738(meta, d + 0x5C, d + 0x68, d + 0x74, n);
}

extern "C" void* fn_8014405C() {
    char* d = lbl_8021F190;
    if (lbl_80242620 == 0) lbl_80242620 = (void*)fn_80054328(d + 0x38, d + 0x20, d + 0x2C, 3);
    return lbl_80242620;
}
