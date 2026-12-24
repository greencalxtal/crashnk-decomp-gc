// ig unit .text 0x8004CB1C-0x8004CC98: picks the child at list[self+0x28] for self, then runs its 0xC4 and 0xC0 slots
// over the stream. The byte at child+0x3C is swapped with self+0x30 around the 0xC0 loop when the meta test holds.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))
#define ADDREF(p) do { void* _a = (void*)(p); if (_a) FLD(igU32, _a, 4) += 1; } while (0)
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" igU8 fn_8005A5AC(void* obj, void* meta);
extern "C" void* lbl_80233940;
extern "C" void* lbl_80233850;

extern "C" void fn_8004CB1C(void* self, void* obj) {
    void* list = FLD(void*, obj, 0xA8);
    void* child = ((void**)FLD(void*, list, 0x10))[FLD(igS32, self, 0x28)];
    FLD(void*, self, 0x24) = child;
    igU8 flag = FLD(igU8, obj, 0x94);
    if (!fn_8005A5AC(child, lbl_80233940) && flag) {
        igS32 esz = FLD(igU16, child, 0x14);
        ((void (*)(void*, void*, igS32))VFN(child, 0xC4))(child, FLD(void*, self, 0x18), FLD(igS32, self, 0x1C) / esz);
    }
    if (!fn_8005A5AC(child, lbl_80233940))
        return;
    igS32 esz = FLD(igU16, child, 0x14);
    igU8* base = FLD(igU8*, self, 0x18);
    igS32 n = FLD(igS32, self, 0x1C) / esz;
    igU8 hit = fn_8005A5AC(child, lbl_80233850);
    igU8 saved = 0;
    if (hit) {
        saved = FLD(igU8, child, 0x3C);
        FLD(igU8, child, 0x3C) = FLD(igU8, self, 0x30);
    }
    for (igS32 k = 0; k < n; k++) {
        igU8* p = base + k * esz;
        ((void (*)(void*, void*, void*, void*, igU8))VFN(child, 0xC0))(child, p, p, obj, flag);
    }
    if (hit)
        FLD(igU8, child, 0x3C) = saved;
}
