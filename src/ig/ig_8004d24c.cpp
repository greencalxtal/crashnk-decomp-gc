// ig unit .text 0x8004D24C-0x8004D34C: picks the status word for self from obj; mode 0 or 4 reads a named entry.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" void fn_8004D168(char* name, igS32* out1, igS32* out2);
extern "C" igResult lbl_802339D8;
extern "C" igResult lbl_802339DC;

extern "C" void fn_8004D24C(void* self, void* obj, igS32 mode) {
    if (FLD(igU8, obj, 0x2C)) {
        FLD(igResult, self, 0) = lbl_802339D8;
        return;
    }
    if (mode == 8)
        mode = FLD(igS32, obj, 0x14);
    if (mode != 0 && mode != 4) {
        FLD(igResult, self, 0) = lbl_802339DC;
        return;
    }
    igS32 o1 = 0;
    igS32 o2 = 0;
    fn_8004D168(FLD(char*, obj, 0xC), &o1, &o2);
    if (o1 == 0) {
        FLD(igResult, self, 0) = lbl_802339DC;
        return;
    }
    FLD(igS32, obj, 0x38) = 0;
    FLD(igS32, obj, 0x30) = o1;
    FLD(igS32, obj, 0x34) = o2;
    FLD(igU8, obj, 0x2C) = 1;
    FLD(igS32, obj, 0x18) = o1;
    FLD(igResult, self, 0) = lbl_802339D8;
}
