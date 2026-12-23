// Engine unit .text 0x8014FA74..0x8014FB58: fn_8014FA74, the setup of fn_8014EA8C
// for a second class: flag word 5 on the target at +0x2C, slot 0x90 on the same
// target, self's slot 0x54, then one vec (two floats and a constant) at +0xC
// through slot 0x50, and the list hookup at +8 -> +0x20.
// Equivalent C: the vtable calls are written as byte offsets.

#include "ig/ig_types.h"

#ifndef NULL
#define NULL 0
#endif

extern "C" void fn_80058A54();
extern "C" void fn_8005B9F8(void* list, void* value);
extern "C" const igF32 lbl_801E7FA0;
extern "C" const igF32 lbl_801E800C;

#define VSLOT(obj, off) (*(void**)((char*)*(void**)(obj) + (off)))

extern "C" void fn_8014FA74(void* self) {
    void* target;
    igU32 flags;
    igF32* out;

    fn_80058A54();
    flags = 5;
    target = *(void**)((char*)self + 0x2C);
    ((void (*)(void*, igU32*, igS32, igS32, igS32))VSLOT(target, 0x74))(target, &flags, 6, 0, 0);
    target = *(void**)((char*)self + 0x2C);
    ((void (*)(void*, igS32, igS32, igS32))VSLOT(target, 0x90))(target, 3, 2, 0);
    ((void (*)(void*))VSLOT(self, 0x54))(self);

    out = (igF32*)self;
    out[3] = lbl_801E800C;
    out[4] = lbl_801E800C;
    out[5] = lbl_801E7FA0;
    ((void (*)(void*, void*))VSLOT(self, 0x50))(self, (char*)self + 0xC);
    fn_8005B9F8(*(void**)((char*)*(void**)((char*)self + 0x8) + 0x20), *(void**)((char*)self + 0x2C));
}
