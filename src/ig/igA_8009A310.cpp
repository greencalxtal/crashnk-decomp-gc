// Engine unit .text 0x8009A310..0x8009A394: builds a stack descriptor, hands it
// to virtual slot 0x330 of the argument (with the field at +0x4C plus 2) and
// to slot 0x74 of self, then stores the result of fn_800E9950 in the byte at
// +0x52 (1 function). Reconstructed from the retail disassembly.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_vtable.h"

typedef void (*VFn2)(void*, void*, void*);

extern "C" {
void fn_800A66FC(void* out);
igU8 fn_800E9950(void* object, igS32 index);
}

extern "C" void fn_8009A310(void* self, void* object) {
    char descriptor[0x40];
    fn_800A66FC(descriptor);
    igS32 index = *(igS32*)((char*)self + 0x4C);
    VFn2 slot = ((VFn2*)(*(void***)object))[0x330 / 4];
    slot(object, (void*)(index + 2), descriptor);
    ((igObjectVt*)self)->v0x074(descriptor);
    *(igU8*)((char*)self + 0x52) = fn_800E9950(object, index);
}
