// Engine unit .text 0x8014F8E8..0x8014FA74: fn_8014F8E8, six calls of a
// vtable slot 0x68 on the target at this->+0x2C->+0xC. Each vec is built from the
// two floats of arg and the constant lbl_801E8008 (the same constant fills the
// unused components).

#include "ig/ig_types.h"

#ifndef NULL
#define NULL 0
#endif

extern "C" const igF32 lbl_801E8008;

#define VSLOT(obj, off) (*(void**)((char*)*(void**)(obj) + (off)))

typedef void (*SetFn)(void* target, igS32 index, const igF32* vec);

static inline void* targetOf(void* self) {
    return *(void**)((char*)*(void**)((char*)self + 0x2C) + 0xC);
}

extern "C" void fn_8014F8E8(void* self, const igF32* arg) {
    igF32 c = lbl_801E8008;
    igF32 a0 = arg[0];
    igF32 a1 = arg[1];
    igF32 vec[3];

    vec[0] = c; vec[1] = c; vec[2] = c;
    ((SetFn)VSLOT(targetOf(self), 0x68))(targetOf(self), 0, vec);

    vec[0] = a0; vec[1] = a1; vec[2] = c;
    ((SetFn)VSLOT(targetOf(self), 0x68))(targetOf(self), 1, vec);

    vec[0] = a0; vec[1] = c; vec[2] = c;
    ((SetFn)VSLOT(targetOf(self), 0x68))(targetOf(self), 2, vec);

    vec[0] = c; vec[1] = c; vec[2] = c;
    ((SetFn)VSLOT(targetOf(self), 0x68))(targetOf(self), 3, vec);

    vec[0] = c; vec[1] = a1; vec[2] = c;
    ((SetFn)VSLOT(targetOf(self), 0x68))(targetOf(self), 4, vec);

    vec[0] = a0; vec[1] = a1; vec[2] = c;
    ((SetFn)VSLOT(targetOf(self), 0x68))(targetOf(self), 5, vec);
}
