// Engine unit .text 0x8016A864..0x8016AA54 (fn_8016A864): fills the default
// field block of a new class instance (float constants from .rodata and the
// lbl_80239B10 / lbl_80239B78 tables), then registers the fields through
// fn_8016AA54. Offsets are the retail ones; the stores keep retail order.
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_twins.h"

extern "C" {
extern float lbl_801E86A0, lbl_801E86A4, lbl_801E86A8, lbl_801E86AC;
extern float lbl_801E86B0, lbl_801E86B4, lbl_801E86B8, lbl_801E86BC;
extern float lbl_80239B10[];
extern float lbl_80239B78[];
void fn_8016AA54(void* self);
}

#define F(off, v) *(float*)(p + (off)) = (v);
#define B(off, v) *(igU8*)(p + (off)) = (v);
#define W(off, v) *(igU32*)(p + (off)) = (v);

extern "C" void* fn_8016A864(void* self) {
    char* p = (char*)self;
    W(0x00, 0)
    B(0x04, 1)
    B(0x05, 0)
    F(0x08, lbl_801E86A0)
    F(0x0C, lbl_801E86A4)
    F(0x10, lbl_801E86A0)
    F(0x14, lbl_801E86A4)
    F(0x18, lbl_801E86A4)
    F(0x1C, lbl_801E86A8)
    F(0x20, lbl_801E86A0)
    F(0x24, lbl_801E86A4)
    F(0x28, lbl_801E86A4)
    F(0x2C, lbl_801E86A0)
    F(0x30, lbl_801E86A0)
    F(0x34, lbl_801E86A4)
    F(0x38, lbl_801E86AC)
    B(0x3C, 1)
    F(0x40, lbl_801E86B0)
    B(0x44, 1)
    F(0x48, lbl_801E86B4)
    F(0x4C, lbl_801E86B8)
    F(0x50, lbl_80239B10[0])
    F(0x54, lbl_80239B10[1])
    F(0x58, lbl_80239B10[2])
    B(0x5C, 1)
    B(0x5D, 0)
    B(0x5E, 0)
    B(0x5F, 0)
    B(0x60, 0)
    F(0x64, lbl_801E86A4)
    F(0x68, lbl_801E86A4)
    F(0x6C, lbl_801E86A4)
    F(0x70, lbl_801E86A4)
    F(0x74, lbl_801E86A4)
    F(0x78, lbl_801E86A4)
    F(0x7C, lbl_801E86A4)
    F(0x80, lbl_801E86A4)
    F(0x84, lbl_80239B78[0])
    F(0x88, lbl_80239B78[1])
    F(0x8C, lbl_80239B78[2])
    F(0x90, lbl_80239B78[3])
    F(0x94, lbl_801E86BC)
    F(0x98, lbl_801E86BC)
    F(0x9C, lbl_801E86BC)
    F(0xA0, lbl_801E86A4)
    B(0xA4, 0)
    B(0xA5, 0)
    B(0xA6, 0)
    B(0xA7, 0)
    B(0xA8, 0)
    B(0xA9, 0)
    F(0xAC, lbl_801E86B4)
    F(0xB0, lbl_801E86A0)
    B(0xB4, 1)
    B(0xB5, 0)
    B(0xB6, 0)
    W(0xB8, 0x280)
    W(0xBC, 0x1C0)
    W(0xC0, 0)
    W(0xC4, -1)
    W(0xC8, -1)
    W(0xCC, -1)
    W(0xD0, -1)
    B(0xD4, 1)
    B(0xD5, 1)
    B(0xD6, 1)
    B(0xD7, 0)
    B(0xD8, 0)
    W(0xDC, 5)
    W(0xE0, 0x1E)
    B(0xE4, 0)
    W(0xE8, 0)
    W(0xEC, 0)
    fn_8016AA54(self);
    return self;
}
