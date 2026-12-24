// Engine unit .text 0x80148AE0..0x80148C08: field setup of a class.
#include "ig/ig_twins.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(obj, off) ((*(void***)(obj))[(off) / 4])

extern "C" void* lbl_802426F8;
extern "C" void* lbl_80242730;
extern "C" char lbl_8021FBE0[];
extern "C" igF32 lbl_801E7FB0;
extern "C" igF32 lbl_801E7FB4;
extern "C" igF32 __float_max;
extern "C" igS32 fn_80056B18(void* meta);
extern "C" void fn_800566BC(void* meta, void* creators, igS32 count);
extern "C" void* fn_80056674(void* meta, igS32 index);
extern "C" void* fn_800575B0(void* p);
extern "C" void fn_800ADC60(void* field, const igF32* v);
extern "C" void fn_80056738(void* meta, void* a, void* b, void* c, igS32 index);

extern "C" void fn_80148AE0() {
    void* meta = lbl_802426F8;
    char* tbl = lbl_8021FBE0;
    igS32 idx = fn_80056B18(meta);
    fn_800566BC(meta, tbl + 0x20, 3);
    igU8* f = (igU8*)fn_80056674(meta, idx);
    if (!lbl_80242730)
        lbl_80242730 = fn_800575B0(lbl_802329D0->_34);
    FLD(void*, f, 0x38) = lbl_80242730;
    f[0x3C] = 0;
    void* g = fn_80056674(meta, idx + 1);
    igF32 v[3];
    v[0] = v[1] = v[2] = lbl_801E7FB0;
    fn_800ADC60(g, v);
    g = fn_80056674(meta, idx + 2);
    igF32 w[3];
    w[2] = lbl_801E7FB4;
    w[0] = w[1] = __float_max;
    fn_800ADC60(g, w);
    fn_80056738(meta, tbl + 0x4C, tbl + 0x58, tbl + 0x64, idx);
}
