// ig unit .text 0x80036D0C-0x80036E50: copy and the two builders of the
// 0x90-byte request record.
#include "ig/ig_types.h"
#include "string.h"

extern "C" void fn_80036E8C(void* request);

#define W(off) (*(igU32*)((igU8*)out + (off)))

extern "C" void* fn_80036D0C(void* dst, const void* src) {
    memcpy(dst, src, 0x90);
    return dst;
}

extern "C" void fn_80036D40(void* out, igS32 a, void* obj, igU32 h, igU32 m, igS32 p8, igS32 p9, igS32 p10,
                            igS32 p11, igS32 p12, igS32 p13) {
    fn_80036E8C(out);
    W(0x00) = a;
    W(0x08) = (igU32)obj;
    W(0x0C) = h;
    W(0x10) = m;
    W(0x2C) = p8;
    W(0x30) = p9;
    W(0x34) = p10;
    W(0x38) = p11;
    W(0x40) = p12;
    W(0x44) = p13;
}

extern "C" void fn_80036DC8(void* out, igS32 bit, igS32 a, igS32 b, igS32 c, igS32 d, igS32 e, igS32 f,
                            igS32 g, igS32 h) {
    fn_80036E8C(out);
    W(0x00) = 0xD;
    W(0x14) = bit;
    W(0x18) = a;
    W(0x1C) = b;
    W(0x2C) = c;
    W(0x30) = d;
    W(0x34) = e;
    W(0x38) = f;
    W(0x40) = g;
    W(0x44) = h;
}
