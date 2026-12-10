// Engine unit .text 0x80099328..0x8009948C: three methods of one object: a
// two-way word setter that clamps the 0x20 flag to 1, a setter that stores the
// 0x1C word and clears the flag, and a state dispatcher that issues virtual
// calls 0x6C/0x74/0x70 on the global at lbl_80239700 (or fn_800E9020 when it
// is empty) (3 functions, equivalent in docs/EQUIVALENT.md).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80239700;
void fn_800E9020(void*, igS32, igS32);
}

struct Self {
    void** vtable; // 0x00
    igU8 _04[0x08];
    igS32 f0C;     // 0x0C
    igS32 f10;     // 0x10
    igS32 f14;     // 0x14
    igS32 f18;     // 0x18
    igS32 f1C;     // 0x1C
    igU8 f20;      // 0x20
    igU8 _21[0x03];
    void* f24;     // 0x24
};

// The global object the dispatcher talks to.
struct Global {
    void** vtable; // 0x00
};

extern "C" void fn_80099328(Self* self, int which, igS32 value) {
    if (which == 0)
        self->f14 = value;
    else
        self->f18 = value;
    if (self->f20 != 0)
        self->f20 = 1;
}

extern "C" void fn_80099354(Self* self, igS32 value) {
    self->f1C = value;
    self->f20 = 0;
}

extern "C" void fn_80099364(Self* self, void* arg) {
    self->f20 = 0;
    Global* g = (Global*)lbl_80239700;
    if (g == 0) {
        fn_800E9020(arg, self->f10, self->f0C);
        return;
    }
    void* v24 = self->f24;
    switch (self->f20) {
    case 0:
        (*(void (**)(Global*, igS32, void*, igS32))(*(char**)g + 0x6C))(g, self->f10, v24, self->f1C);
        // fall through
    case 1:
        (*(void (**)(Global*, igS32, void*, int, igS32, int))(*(char**)g + 0x74))(g, self->f10, v24, 0, self->f14, 0);
        (*(void (**)(Global*, igS32, void*, int, igS32, int))(*(char**)g + 0x74))(g, self->f10, v24, 1, self->f18, 0);
        break;
    }
    (*(void (**)(Global*, igS32, void*, igS32))(*(char**)g + 0x70))(g, self->f10, v24, self->f0C);
}
