// Engine unit .text 0x8009E4F8..0x8009E924: handler table of a scene object:
// one lazily created singleton and the forwarders that call its installed
// callbacks (17 functions).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_types.h"

extern "C" {
extern igU32 lbl_80239838;
extern char lbl_80204C60[];
igU32 fn_80054328(void* a, void* b, void* c, igS32 d);
}

struct Handlers {
    igU8 _00[0x0C];
    void (*f0C)(igS32, igS32);            // 0x0C
    void (*f10)(igS32, igS32, igS32);     // 0x10
    void (*f14)(igS32, igS32, igS32);     // 0x14
    void (*f18)(igS32, igS32, igS32);     // 0x18
    void (*f1C)(igS32, igS32, igS32);     // 0x1C
    igU8 (*f20)(void*);                   // 0x20
    void (*f24)(igS32, igS32, igS32);     // 0x24
    void (*f28)(igS32, igS32, igS32);     // 0x28
    void (*f2C)(igS32, igS32, igS32);     // 0x2C
    void (*f30)(igS32, igS32, igS32);     // 0x30
    void (*f34)(igS32, igS32);            // 0x34
    void (*f38)(igS32, igS32);            // 0x38
    void (*f3C)(igS32, igS32, igS32);     // 0x3C
    void (*f40)(igS32, igS32, igS32);     // 0x40
    void (*f44)(igS32, igS32);            // 0x44
    void (*f48)(igS32, igS32);            // 0x48
};

extern "C" igU32 fn_8009E4F8() {
    if (lbl_80239838 == 0)
        lbl_80239838 = fn_80054328(lbl_80204C60 + 0x46C, lbl_80204C60 + 0x2E4,
                                   lbl_80204C60 + 0x3A8, 0x31);
    return lbl_80239838;
}

extern "C" void fn_8009E554(Handlers* self, igS32 a, igS32 b) {
    if (self->f0C != 0)
        self->f0C(a, b);
}

extern "C" void fn_8009E58C(Handlers* self, igS32 a, igS32 b, igS32 c) {
    if (self->f10 != 0)
        self->f10(a, b, c);
}

extern "C" void fn_8009E5C8(Handlers* self, igS32 a, igS32 b, igS32 c) {
    if (self->f14 != 0)
        self->f14(a, b, c);
}

extern "C" void fn_8009E604(Handlers* self, igS32 a, igS32 b, igS32 c) {
    if (self->f18 != 0)
        self->f18(a, b, c);
}

extern "C" void fn_8009E640(Handlers* self, igS32 a, igS32 b, igS32 c) {
    if (self->f1C != 0)
        self->f1C(a, b, c);
}

extern "C" void fn_8009E67C(Handlers* self, void** arg) {
    igU8 ok = 1;
    if (self->f20 != 0)
        ok = self->f20(arg);
    if (ok != 0)
        ((void (*)(void*))(*(void***)arg)[0x5C / 4])(arg);
}

extern "C" void fn_8009E6DC(Handlers* self, igS32 a, igS32 b) {
    if (self->f44 != 0)
        self->f44(a, b);
}

extern "C" void fn_8009E714(Handlers* self, igS32 a, igS32 b) {
    if (self->f48 != 0)
        self->f48(a, b);
}

extern "C" void fn_8009E74C(Handlers* self, igS32 a, igS32 b, igS32 c) {
    if (self->f24 != 0)
        self->f24(a, b, c);
}

extern "C" void fn_8009E788(Handlers* self, igS32 a, igS32 b, igS32 c) {
    if (self->f28 != 0)
        self->f28(a, b, c);
}

extern "C" void fn_8009E7C4(Handlers* self, igS32 a, igS32 b, igS32 c) {
    if (self->f2C != 0)
        self->f2C(a, b, c);
}

extern "C" void fn_8009E800(Handlers* self, igS32 a, igS32 b, igS32 c) {
    if (self->f30 != 0)
        self->f30(a, b, c);
}

extern "C" void fn_8009E83C(Handlers* self, igS32 a, igS32 b) {
    if (self->f34 != 0)
        self->f34(a, b);
}

extern "C" void fn_8009E874(Handlers* self, igS32 a, igS32 b) {
    if (self->f38 != 0)
        self->f38(a, b);
}

extern "C" void fn_8009E8AC(Handlers* self, igS32 a, igS32 b, igS32 c) {
    if (self->f3C != 0)
        self->f3C(a, b, c);
}

extern "C" void fn_8009E8E8(Handlers* self, igS32 a, igS32 b, igS32 c) {
    if (self->f40 != 0)
        self->f40(a, b, c);
}
