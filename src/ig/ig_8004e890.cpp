// ig unit .text 0x8004E890-0x8004E954: when self's 0xB0 slot returns an object, streams it through fn_80036D40 and
// the 0xE8 slot of self, then fn_80036E50. Returns the object.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" igU32 fn_8004B34C(void* p);
extern "C" void fn_80036D40(void* out, igS32 a, void* obj, igU32 h, igU32 m, igS32 p8, igS32 p9, igS32 p10, igS32 p11, igS32 p12, igS32 p13);
extern "C" void fn_80036E50(void* out, igS32 value);

extern "C" void* fn_8004E890(void* self, void* a, igS32 b, igS32 c, igS32 d, igS32 e, igS32 f) {
    void* obj = ((void* (*)(void*))VFN(self, 0xB0))(self);
    if (obj) {
        igU16 m = (igU16)((igU32 (*)(void*))VFN(self, 0x8C))(self);
        igU32 h = fn_8004B34C(obj);
        igU8 tmp[0x10];
        fn_80036D40(tmp, 1, obj, h, m, b, 0, 0, c, d, e);
        ((void (*)(void*, void*, void*, igS32))VFN(self, 0xE8))(self, tmp, a, f + 1);
        fn_80036E50(tmp, -1);
    }
    return obj;
}
