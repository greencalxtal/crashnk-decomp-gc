// Engine unit .text 0x8009D1B4..0x8009D314: a registered table entry with a
// vtable slot at +0x34, a forwarder that passes the six cached fields plus
// two floats to fn_800B2478, and a reader that pulls seven values out of a
// virtual 0x2DC call.
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igU8 u8;
typedef igS32 s32;
typedef igU32 u32;
typedef igF32 f32;

#define VT(obj) (*(void***)(obj))

extern "C" {
extern s32 lbl_802397E8;
extern void fn_80031D30(void* obj, void* arg);
extern s32 fn_80056B18(s32 a, void* b);
extern void fn_800566BC(s32 a, void* b, s32 c);
extern void* fn_80056674(s32 a, s32 b);
extern void fn_80056738(s32 a, void* b, void* c, void* d, s32 e);
extern void fn_800B2478(s32 a, s32 b, s32 c, s32 d, s32 e,
#ifndef PORT // leftover r8 in the retail code; fn_800B2478 has no such argument
                        void* self,
#endif
                        f32 f1, f32 f2);
extern void fn_800C7FE0(void);
}

struct Obj {
    void* vt;   // 0x00
    u8 _04[0x08];
    s32 f0C;    // 0x0C
    s32 f10;    // 0x10
    s32 f14;    // 0x14
    s32 f18;    // 0x18
    u8 _1C[0x04];
    f32 f20;    // 0x20
    f32 f24;    // 0x24
    u8 _28[0x0C];
    void* f34;  // 0x34
};

struct InitData {
    u8 _00[0x1C];
    s32 f1C;
    u8 _20[0x08];
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
};

extern InitData lbl_80204868;

extern "C" void fn_8009D1B4(void) {
    s32 r29 = lbl_802397E8;
    s32 r28 = fn_80056B18(lbl_802397E8, &lbl_80204868);
    fn_800566BC(r29, &lbl_80204868.f1C, 1);
    Obj* r31 = (Obj*)fn_80056674(r29, r28);
    fn_80031D30(r31, &lbl_80204868.f34);
    r31->f34 = (void*)fn_800C7FE0;
    fn_80056738(r29, &lbl_80204868.f28, &lbl_80204868.f2C,
                &lbl_80204868.f30, r28);
}

extern "C" void fn_8009D250(Obj* self, s32 arg1) {
    fn_800B2478(arg1, self->f0C, self->f10, self->f14, self->f18,
#ifndef PORT
                self,
#endif
                self->f20, self->f24);
}

extern "C" void fn_8009D290(Obj* self, void** arg1) {
    s32 sp1C, sp18, sp14, sp10;
    f32 spC, sp8;
    ((void (*)(void*, s32*, s32*, s32*, s32*, f32*, f32*))
         VT(arg1)[0x2DC / 4])(arg1, &sp1C, &sp18, &sp14, &sp10, &spC, &sp8);
    self->f0C = sp1C;
    self->f10 = sp18;
    self->f14 = sp14;
    self->f18 = sp10;
    self->f20 = spC;
    self->f24 = sp8;
}
