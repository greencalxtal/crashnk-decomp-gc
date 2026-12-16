// Engine unit .text 0x800E46A0..0x800E47C4: render-state setters and getters
// (10 functions) for one state object. Fields at +0x4A0 (4 colour bytes),
// +0x4A4, +0x4A8 (cull enable), +0x4AC (cull index), +0x4B0 (z update),
// +0x4B1 (z compare), +0x4B4 (z index) and +0x4BC; +0x518 is the dirty-flags
// word consumed by fn_800E3DC0. The two flush functions program the GX
// pipeline from those fields through tables lbl_80212888/lbl_80212890.
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

struct RenderState {
    igU8 pad0[0x4A0];
    igU8 color[4];    // +0x4A0
    igU32 field4A4;   // +0x4A4
    igU8 field4A8;    // +0x4A8
    igU8 pad4A9[3];
    igU32 field4AC;   // +0x4AC
    igU8 field4B0;    // +0x4B0
    igU8 field4B1;    // +0x4B1
    igU8 pad4B2[2];
    igU32 field4B4;   // +0x4B4
    igU8 pad4B8[4];
    igU32 field4BC;   // +0x4BC
    igU8 pad4C0[0x518 - 0x4C0];
    igU32 dirty;      // +0x518
};

extern "C" {
extern igU32 lbl_80212888[];
extern igU32 lbl_80212890[];
extern igU8 lbl_8023B4DC;
extern igU8 lbl_8023B4DD;

extern void GXSetCullMode(igU32 mode);
extern void GXSetZMode(igU32 compareEnable, igU32 func, igU32 updateEnable);

void fn_800E46A0(RenderState* self) {
    self->dirty &= ~0x20;
    GXSetCullMode(self->field4A8 != 0 ? lbl_80212888[self->field4AC] : 0);
}

igU32 fn_800E46F4(RenderState* self) {
    return self->field4AC;
}

void fn_800E46FC(RenderState* self, igU8 value) {
    if (lbl_8023B4DD != 0) {
        value = 0;
    }
    self->field4B1 = value;
    self->dirty |= 1;
}

igU8 fn_800E4724(RenderState* self) {
    return self->field4B1;
}

void fn_800E472C(RenderState* self, igU32 value) {
    self->field4B4 = value;
    self->dirty |= 1;
}

igU32 fn_800E4740(RenderState* self) {
    return self->field4B4;
}

void fn_800E4748(RenderState* self, igU8 value) {
    self->field4B0 = value;
    self->dirty |= 1;
}

igU8 fn_800E475C(RenderState* self) {
    return self->field4B0;
}

void fn_800E4764(RenderState* self) {
    self->dirty &= ~1;
    GXSetZMode(self->field4B1 ? 1 : 0, lbl_80212890[self->field4B4],
               self->field4B0 ? 1 : 0);
}

void fn_800E47BC(RenderState* self, igU32 value) {
    self->field4BC = value;
}
}
