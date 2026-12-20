// Engine unit .text 0x800B8BC4..0x800B8D80: two frame-swap helpers. The
// first caches the sub-object's +0x58 virtual's result into +0x40; the
// second optionally forwards that value (and its delta) to the object's own
// +0x64/+0x68 virtuals, then programs the GX present state, copies the
// display, waits for retrace and toggles the current framebuffer between
// +0x51C and +0x520. Reconstructed from the retail disassembly; every call's
// arguments were traced in the asm. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igU8 u8;
typedef igU32 u32;
typedef igS32 s32;
typedef igF32 f32;

extern "C" {
extern f32 lbl_801E7230;  // 0.0f (.rodata)
extern f32 lbl_801E7234;  // 1.0f (.rodata)
extern f32 lbl_8023A278;  // .bss float, incremented once per swap
extern void GXSetDrawSync(s32 val);
extern void GXSetZMode(s32 compare_enable, s32 func, s32 update_enable);
extern void GXSetColorUpdate(s32 update_enable);
extern void GXSetAlphaUpdate(s32 update_enable);
extern void GXCopyDisp(void* dest, s32 clear);
extern void GXDrawDone(void);
extern void VISetNextFrameBuffer(void* fb);
extern void VIFlush(void);
extern void VIWaitForRetrace(void);
}

struct SwapObj {
    u8 _00[0x34];
    void* sub;     // 0x34
    u8 flag;       // 0x38
    u8 _39[0x03];
    u32 f3C;       // 0x3C
    f32 f40;       // 0x40
    u8 _44[0x3F0 - 0x44];
    u32 f3F0;      // 0x3F0
    u32 f3F4;      // 0x3F4
    u8 _3F8[0x10];
    f32 f408;      // 0x408
    f32 f40C;      // 0x40C
    u32 f410;      // 0x410
    u8 _414[0x518 - 0x414];
    u32 f518;      // 0x518
    void* f51C;    // 0x51C
    void* f520;    // 0x520
    void* f524;    // 0x524 current framebuffer
};

// Sub-object view: vf20 (vtable +0x58) is read with an frsp on the caller
// side, so it is modelled as returning double; vf24 (+0x68) takes that
// same value.
class SubVt {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual double vf20();  // +0x58
    virtual void v21(); virtual void v22(); virtual void v23();
    virtual void vf24(double v);  // +0x68
};

// Self view: vf23 (+0x64) takes (value, value - f40), vf24 (+0x68) the value.
class SelfVt {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual void vf23(double a, double b);  // +0x64
    virtual void vf24(double v);            // +0x68
};

extern "C" s32 fn_800B8BC4(SwapObj* self) {
    self->f40 = ((SubVt*)self->sub)->vf20();
    return 1;
}

extern "C" void fn_800B8C0C(SwapObj* self) {
    f32 t = lbl_801E7230;
    if (self->flag != 0) {
        double v = ((SubVt*)self->sub)->vf20();
        t = (f32)v;
        ((SubVt*)self->sub)->vf24(v);
    }
    GXSetDrawSync(0xAB);
    if (self->flag != 0) {
        ((SelfVt*)self)->vf23(t, t - self->f40);
        ((SelfVt*)self)->vf24(t);
        self->f3C = 0;
    }
    self->f410 = 3;
    self->f3F4 = self->f3F0;
    self->f40C = self->f408;
    GXSetZMode(1, 7, 1);
    self->f518 |= 1;
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(1);
    self->f518 |= 2;
    GXCopyDisp(self->f524, 1);
    GXDrawDone();
    VISetNextFrameBuffer(self->f524);
    VIFlush();
    VIWaitForRetrace();
    if (self->f524 == self->f51C)
        self->f524 = self->f520;
    else
        self->f524 = self->f51C;
    lbl_8023A278 += lbl_801E7234;
}
