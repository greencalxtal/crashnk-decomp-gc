// ig unit .text 0x800CF1C4-0x800CF464: five small object methods (free a buffer,
// clear a slot, a virtual call, a rodata table lookup, a release-and-clear).
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" void fn_8004B2E0(void* p);
extern "C" void* fn_800E02FC();
extern "C" igU8 lbl_801E735C[];
struct SubTable { igU32 v[2][3][3][2]; };

typedef void (*FnSub)(void* self, igU32 a, igU32 b, void* sub, igF32 f1, igF32 f2);
typedef void (*FnSelf)(void* self);

extern "C" void fn_800CF1C4(void* self) {
    void* p = FLD(void*, self, 0x24);
    if (p)
        fn_8004B2E0(p);
    FLD(void*, self, 0x24) = 0;
    void* r31 = FLD(void*, self, 0x30);
    if (r31 != 0 && FLD(void*, r31, 0x18) == FLD(void*, self, 0x28)) {
        RELEASE(FLD(void*, r31, 0x18));
        FLD(void*, r31, 0x18) = 0;
    }
}

extern "C" void fn_800CF258(void* self) {
    FLD(igU32, self, 0x4C) = 0;
}

extern "C" void fn_800CF264(void* self) {
    void* sub = fn_800E02FC();
    if (sub != 0) {
        void* vt = FLD(void*, self, 0);
        FnSub f = (FnSub)FLD(void*, vt, 0x50);
        f(self, FLD(igU32, self, 8), FLD(igU32, self, 0xC), sub, FLD(igF32, self, 0x14), FLD(igF32, self, 0x18));
    }
}

// Table lookup: index from the 2-bit field of *arg2 and the sizes at self->+8 and +0x10.
extern "C" void fn_800CF2BC(void* self, igU32* arg2) {
    void* P = FLD(void*, self, 8);
    igU32 w = *arg2;
    igS32 bits = (igS32)((w >> 20) & 3);
    igS32 a = FLD(igS32, P, 0xC) - 1;
    igS32 b = FLD(igS32, P, 8) - 2;
    igS32 c = FLD(igS32, P, 0x10) - 1;
    igS32 d = bits - 1;
    if (a < 0) a = 0;
    if (c < 0) c = 0;
    if (d < 0) d = 0;
    SubTable table = *(SubTable*)lbl_801E735C; // retail indexes a stack copy
    if (b >= 0) {
        FLD(igU32, self, 0x4C) = table.v[b][a][c][d];
    }
}

extern "C" void fn_800CF36C(void* self) {
    void* p = FLD(void*, self, 0x2C);
    if (p)
        RELEASE(p);
    FLD(void*, self, 0x2C) = 0;
    void* r30 = FLD(void*, self, 0x30);
    if (r30 != 0) {
        if (FLD(void*, r30, 0x18) == FLD(void*, self, 0x28)) {
            RELEASE(FLD(void*, r30, 0x18));
            FLD(void*, r30, 0x18) = 0;
        }
        RELEASE(FLD(void*, self, 0x30));
        FLD(void*, self, 0x30) = 0;
    }
    void* q = FLD(void*, self, 0x28);
    if (q != 0) {
        void* vt = FLD(void*, q, 0);
        FnSelf f = (FnSelf)FLD(void*, vt, 0xD8);
        f(q);
    }
}
