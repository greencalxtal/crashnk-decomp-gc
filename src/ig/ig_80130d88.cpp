// ig unit .text 0x80130D88-0x80130DE8: fn_80130D88 calls the virtual slot 0x54 with a
// temporary matrix, multiplies the result into the caller's V4 (fn_800AAAA8) and returns the
// virtual call's result; fn_80130DE0 stores one byte at +0x20.
#include "ig/ig_twins.h"

extern "C" void fn_800AAAA8(void* q, const void* m);

extern "C" void* fn_80130D88(igU8* self, void* out) {
    igF32 tmp[16];
    void** vt = *(void***)self;
    void* r = ((void* (*)(void*, void*))vt[0x54 / 4])(self, tmp);
    fn_800AAAA8(out, tmp);
    return r;
}

extern "C" void fn_80130DE0(igU8* self, igU8 v) {
    *(igU8*)(self + 0x20) = v;
}
