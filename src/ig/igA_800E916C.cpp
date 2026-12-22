// Engine unit .text 0x800E916C..0x800E94B0: texcoord-gen getter and the TEV
// stage presets and colour inputs of the GX render context (6 functions).
// Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_tex_state.h"

struct TevPreset {
    igS32 colIn[4];     // +0x00
    igS32 colBias;      // +0x10
    igS32 colScale;     // +0x14
    igS32 colReg;       // +0x18
    igS32 colOp;        // +0x1C
    igS32 alphaIn[4];   // +0x20
    igS32 alphaBias;    // +0x30
    igS32 alphaScale;   // +0x34
    igS32 alphaReg;     // +0x38
    igS32 alphaOp;      // +0x3C
    igU8 colClamp;      // +0x40
    igU8 alphaClamp;    // +0x41
};


extern "C" const TevPreset lbl_801E7600[14];

extern "C" void fn_800E916C(TexState* self, igS32 stage, igS32* mode, igS32* src) {
    igS32 s = self->genSrc[stage];
    igS32 m = self->genMode[stage];
    *mode = m;
    *src = s;
}

// Retail also accepts preset 14, one past the 14-entry table.
extern "C" void fn_800E9188(TexState* self, igS32 stage, igS32 preset) {
    if (preset < 0 || (igU32)preset > 14)
        return;
    const TevPreset* p = &lbl_801E7600[preset];
    self->setColorIn(stage, p->colIn[0], p->colIn[1], p->colIn[2], p->colIn[3]);
    self->setAlphaIn(stage, p->alphaIn[0], p->alphaIn[1], p->alphaIn[2], p->alphaIn[3]);
    self->setColorOp(stage, p->colBias, p->colScale, p->colOp, p->colClamp);
    self->setAlphaOp(stage, p->alphaBias, p->alphaScale, p->alphaOp, p->alphaClamp);
    self->setColorReg(stage, p->colReg);
    self->setAlphaReg(stage, p->alphaReg);
}

// Preset that the stage currently holds, 1 when none fits.
extern "C" igS32 fn_800E92B0(TexState* self, igS32 stage) {
    for (igS32 i = 0; i < 14; i++) {
        const TevPreset* p = &lbl_801E7600[i];
        if (self->colInA[stage] == p->colIn[0] && self->colInB[stage] == p->colIn[1] &&
            self->colInC[stage] == p->colIn[2] && self->colInD[stage] == p->colIn[3] &&
            self->alphaInA[stage] == p->alphaIn[0] && self->alphaInB[stage] == p->alphaIn[1] &&
            self->alphaInC[stage] == p->alphaIn[2] && self->alphaInD[stage] == p->alphaIn[3] &&
            self->colScale[stage] == p->colScale && self->colBias[stage] == p->colBias &&
            self->colOp[stage] == p->colOp && self->alphaScale[stage] == p->alphaScale &&
            self->alphaBias[stage] == p->alphaBias && self->alphaOp[stage] == p->alphaOp)
            return i;
    }
    return 1;
}

extern "C" void fn_800E93FC(TexState* self, igS32 stage, igS32 chan) {
    self->chan[stage] = chan;
    self->flags |= 0x40;
}

extern "C" igS32 fn_800E9414(TexState* self, igS32 stage) {
    return self->chan[stage];
}

// On stage 0 the "previous stage" inputs 3 and 7 become 13 and 14.
extern "C" void fn_800E9424(TexState* self, igS32 stage, igS32 a, igS32 b, igS32 c, igS32 d) {
    if (stage == 0) {
        if (a == 3)
            a = 13;
        if (a == 7)
            a = 14;
        if (b == 3)
            b = 13;
        if (b == 7)
            b = 14;
        if (c == 3)
            c = 13;
        if (c == 7)
            c = 14;
        if (d == 3)
            d = 13;
        if (d == 7)
            d = 14;
    }
    self->colInA[stage] = a;
    self->colInB[stage] = b;
    self->colInC[stage] = c;
    self->colInD[stage] = d;
    self->flags |= 0x40;
}
