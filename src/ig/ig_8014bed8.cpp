// Engine unit .text 0x8014BED8..0x8014C0D8: field setup of igGuiSystemModel.
#include "ig/ig_twins.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(obj, off) ((*(void***)(obj))[(off) / 4])

extern "C" void* lbl_80242778;
extern "C" void* lbl_80242738;
extern "C" char lbl_802203F0[];
extern "C" igF32 lbl_801E7FE8;
extern "C" igS32 fn_80056B18(void* meta);
extern "C" void fn_800566BC(void* meta, void* creators, igS32 count);
extern "C" void* fn_80056674(void* meta, igS32 index);
extern "C" void* fn_800575B0(void* p);
extern "C" void fn_8001F2FC(void* field, igS32 value);
extern "C" void fn_800AD3B4(void* field, const igF32* v);
extern "C" void fn_80056738(void* meta, void* a, void* b, void* c, igS32 index);

static inline void* ensureGlobal(void*& slot) {
    if (!slot)
        slot = fn_800575B0(lbl_802329D0->_34);
    return slot;
}

static inline void setType(void* meta, igS32 index) {
    void* f = fn_80056674(meta, index);
    FLD(void*, f, 0x38) = ensureGlobal(lbl_80242738);
}

extern "C" void fn_8014BED8() {
    void* meta = lbl_80242778;
    char* tbl = lbl_802203F0;
    igS32 idx = fn_80056B18(meta);
    fn_800566BC(meta, tbl + 0x1C, 0xB);
    void* f = fn_80056674(meta, idx);
    igF32 a[2];
    a[0] = a[1] = lbl_801E7FE8;
    fn_800AD3B4(f, a);
    f = fn_80056674(meta, idx + 1);
    igF32 b[2];
    b[0] = b[1] = lbl_801E7FE8;
    fn_800AD3B4(f, b);
    fn_8001F2FC(fn_80056674(meta, idx + 5), 1);
    setType(meta, idx + 6);
    setType(meta, idx + 7);
    setType(meta, idx + 8);
    setType(meta, idx + 9);
    fn_80056738(meta, tbl + 0x104, tbl + 0x130, tbl + 0x15C, idx);
}
