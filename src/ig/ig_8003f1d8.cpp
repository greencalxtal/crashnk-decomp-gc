// Meta registration of the class held in lbl_80233088.
// Flags: cflags_engine (GC/2.7).
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VF(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" {
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, int n);
void* fn_80056674(void* meta, igS32 index);
void* fn_800575B0(void* arg);
void fn_8001F2FC(void* field, igS32 n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 index);
void* fn_8003F2F8();
extern void* lbl_80233088;
extern void* lbl_802339E0;
extern char lbl_801F6BE0[];
}

extern "C" void fn_8003F1D8() {
    char* names = lbl_801F6BE0;
    void* meta = lbl_80233088;
    igS32 base = fn_80056B18(meta);
    fn_800566BC(meta, names + 0x1C, 9);
    FLD(igU16, fn_80056674(meta, base), 0x14) = 0x318;
    FLD(igU16, fn_80056674(meta, base + 2), 0x14) = 0x28;
    void* field = fn_80056674(meta, base + 4);
    if (lbl_802339E0 == 0)
        lbl_802339E0 = fn_800575B0(lbl_802329D0->_34);
    FLD(void*, field, 0x38) = lbl_802339E0;
    FLD(igU8, field, 0x34) = 1;
    fn_8001F2FC(fn_80056674(meta, base + 5), 1);
    fn_80056738(meta, names + 0xAC, names + 0xD0, names + 0xF4, base);
    FLD(void*, lbl_80233088, 0x40) = (void*)fn_8003F2F8;
}
