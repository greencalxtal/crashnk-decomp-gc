// ig unit .text 0x8004E970-0x8004EA48: as fn_8004E890 with the 0xB4 slot, no fn_8004B34C, and the arguments shifted.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))
#define RELEASE(p) do { void* _r = (void*)(p); if (_r && !((FLD(igU32, _r, 4) -= 1) & 0x7FFFFF)) fn_800590E4((igObject*)_r); } while (0)

extern "C" void fn_80036D40(void* out, igS32 a, void* obj, igU32 h, igU32 m, igS32 p8, igS32 p9, igS32 p10, igS32 p11, igS32 p12, igS32 p13);
extern "C" void fn_80036E50(void* out, igS32 value);

extern "C" void* fn_8004E970(void* self, void* a, igS32 b, igS32 c, igS32 d, igS32 e, igS32 f, igS32 g) {
    void* obj = ((void* (*)(void*))VFN(self, 0xB4))(self);
    if (obj) {
        igU16 m = (igU16)((igU32 (*)(void*))VFN(self, 0x8C))(self);
        igU8 tmp[0x10];
        fn_80036D40(tmp, 1, obj, (igU32)a, m, c, 0, 0, d, e, f);
        ((void (*)(void*, void*, igS32, igS32))VFN(self, 0xE8))(self, tmp, b, g + 1);
        fn_80036E50(tmp, -1);
    }
    return obj;
}
