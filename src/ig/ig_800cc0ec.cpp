// ig unit .text 0x800CC0EC-0x800CC1CC
// Engine unit (1 function): dispatches four virtual setters on self, then
// copies the staged buffer (+0x30 bytes) into +0x34 when the source differs.
#include "ig/ig_types.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" {
void fn_800CA3BC(void* self);
void* memcpy(void* dst, const void* src, unsigned long n);
}

extern "C" void fn_800CC0EC(void* self, void* src, igS32 a5, igS32 a6, igS32 a7, igS32 a8) {
    ((void (*)(void*, igS32))VFN(self, 0x6C))(self, a5);
    ((void (*)(void*, igS32))VFN(self, 0x64))(self, a7);
    ((void (*)(void*, igS32))VFN(self, 0x68))(self, a8);
    ((void (*)(void*, igS32))VFN(self, 0x74))(self, a6);
    if (FLD(void*, self, 0x34) != src) {
        ((void (*)(void*))VFN(self, 0x70))(self);
        memcpy(FLD(void*, self, 0x34), src, FLD(igU32, self, 0x30));
    } else {
        FLD(igU8, self, 0x3C) = 1;
        fn_800CA3BC(self);
    }
}
