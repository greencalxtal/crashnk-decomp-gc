// ig unit .text 0x801087D4-0x80108848
// 64-bit member accessors at +0x28 and a sampled-matrix multiply.
#include "ig/ig_twins.h"

extern "C" void fn_800AAAA8(void* q, const void* m);

extern "C" igU64 fn_801087D4(igU8* self) { return *(igU64*)(self + 0x28); }

extern "C" void fn_801087E4(igU8* self, igU64 value) { *(igU64*)(self + 0x28) = value; }

extern "C" void* fn_801087F0(igU8* self, void* out) {
    igF32 tmp[16];
    void** vt = *(void***)self;
    void* r = ((void* (*)(void*, void*))vt[0x54 / 4])(self, tmp);
    fn_800AAAA8(out, tmp);
    return r;
}
