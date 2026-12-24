// ig unit .text 0x800D7320-0x800D75B4: run length (PackBits/TGA style) reader
// over a stream (+0x8) with a byte buffer (+0x14).
//   +0x18 packet count left, +0x1C run flag, +0x20 bytes per pixel,
//   +0x24 buffer position, +0x28 bytes in the buffer.
#include "ig/ig_twins.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define STREAM(self) FLD(void*, self, 8)

struct igStream {
    virtual void v8();
    virtual void vC();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void m5C();
    virtual igS32 m60(void* buf, igU32 size, igU32 count);
};

#pragma auto_inline off

extern "C" void fn_8005A814(void* self, void* block);

extern "C" void* fn_800D7320(void* self, void* result) {
    if (STREAM(self)) {
        ((igStream*)STREAM(self))->m5C();
        if (STREAM(self))
            ((igObject*)STREAM(self))->release();
        STREAM(self) = 0;
    }
    fn_8005A814(self, FLD(void*, self, 0xC));
    FLD(void*, self, 0xC) = 0;
    fn_8005A814(self, FLD(void*, self, 0x10));
    FLD(void*, self, 0x10) = 0;
    fn_8005A814(self, FLD(void*, self, 0x14));
    FLD(void*, self, 0x14) = 0;
    FLD(igS32, self, 0x18) = 0;
    FLD(igS32, self, 0x1C) = 0;
    return result;
}

/* Refills the buffer; false at end of stream. */
extern "C" bool fn_800D73E8(void* self) {
    igS32 got = ((igStream*)STREAM(self))->m60(FLD(void*, self, 0x14),
                                                                              1, 0x400);
    if (got == 0)
        return false;
    FLD(igS32, self, 0x28) = got;
    FLD(igS32, self, 0x24) = 0;
    return true;
}

/* True when the buffer is used up. */
extern "C" bool fn_800D7450(void* self) {
    return FLD(igS32, self, 0x24) >= FLD(igS32, self, 0x28);
}

extern "C" igU8 fn_800D746C(void* self) {
    if (fn_800D7450(self) && !fn_800D73E8(self))
        return 0xFF;
    return FLD(igU8*, self, 0x14)[FLD(igS32, self, 0x24)++];
}

/* Decodes the next pixel; inside a run packet `out` keeps the repeated pixel. */
extern "C" void fn_800D74CC(void* self, igU8* out) {
    if (--FLD(igS32, self, 0x18) <= 0) {
        FLD(igS32, self, 0x18) = (signed char)fn_800D746C(self);
        if (FLD(igS32, self, 0x18) & 0x80) {
            FLD(igS32, self, 0x18) = (FLD(igS32, self, 0x18) & 0x7F) + 1;
            FLD(igS32, self, 0x1C) = 1;
            for (igS32 i = 0; i < FLD(igS32, self, 0x20); i++)
                out[i] = fn_800D746C(self);
        } else {
            FLD(igS32, self, 0x18) = FLD(igS32, self, 0x18) + 1;
            FLD(igS32, self, 0x1C) = 0;
        }
    }
    if (FLD(igS32, self, 0x1C) == 0) {
        for (igS32 i = 0; i < FLD(igS32, self, 0x20); i++)
            out[i] = fn_800D746C(self);
    }
}
