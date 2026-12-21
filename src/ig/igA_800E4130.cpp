// Engine unit .text 0x800E4130..0x800E46A0: render-state setters, getters and
// the two GX apply routines of one object (24 functions). The object keeps a
// scissor rect at +0x490..+0x49C, a viewport at +0x418..+0x42E, blend/color
// state at +0x474..+0x48C, alpha test bytes at +0x4A0..+0x4A3 and cull state
// at +0x4A4..+0x4AC; +0x518 is the dirty-flags word consumed by fn_800E3DC0.
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_types.h"

#define IG_MIN(a, b) ((a) < (b) ? (a) : (b))
#define IG_MAX(a, b) ((a) > (b) ? (a) : (b))

extern "C" {
extern igF32 lbl_801E74F8;
extern igU32 lbl_80212840[];
extern igU32 lbl_80212860[];
extern igU8 lbl_8023B4DA;
extern igU8 lbl_8023B4DB;
extern igU8 lbl_8023B4DC;
extern igU8 lbl_8023B4DD;

void GXSetBlendMode(bool, igU32, igU32, igU32);
void GXSetColorUpdate(bool);
void GXSetAlphaUpdate(bool);
void GXSetClipMode(bool);
void GXSetZCompLoc(bool);
void GXSetAlphaCompare(igS32, igS32, igS32, igS32, igS32);
void GXSetScissor(igS32, igS32, igS32, igS32);
}

struct Self {
    void* vtable;   // 0x00
    igU8 _04[0x60 - 0x04];
    igS32 f60;      // 0x60, render mode switched on below
    igU8 _64[0x418 - 0x64];
    igS16 f418;     // 0x418
    igS16 f41A;     // 0x41A
    igS16 f41C;     // 0x41C
    igS16 f41E;     // 0x41E
    igU8 _420[0x428 - 0x420];
    igS16 f428;     // 0x428
    igS16 f42A;     // 0x42A
    igU8 _42C[0x474 - 0x42C];
    igU8 f474;      // 0x474, blend enable (GXSetZCompLoc gets !f474)
    igU8 _475[0x478 - 0x475];
    igS32 f478;     // 0x478, blend mode index
    igF32 f47C;     // 0x47C, blend alpha
    igU8 f480;      // 0x480, blend mode passed to GXSetBlendMode
    igU8 _481[0x484 - 0x481];
    igS32 f484;     // 0x484, blend factor index
    igS32 f488;     // 0x488, blend factor index
    igU8 f48C;      // 0x48C, clip mode
    igU8 _48D[0x490 - 0x48D];
    igS32 f490;     // 0x490, scissor x
    igS32 f494;     // 0x494, scissor y
    igS32 f498;     // 0x498, scissor w
    igS32 f49C;     // 0x49C, scissor h
    igU8 f4A0;      // 0x4A0, color update source
    igU8 f4A1;      // 0x4A1, color update source
    igU8 f4A2;      // 0x4A2, color update source
    igU8 f4A3;      // 0x4A3, alpha update
    igS32 f4A4;     // 0x4A4
    igU8 f4A8;      // 0x4A8, cull enable
    igU8 _4A9[0x4AC - 0x4A9];
    igS32 f4AC;     // 0x4AC, cull mode index
    igU8 _4B0[0x518 - 0x4B0];
    igU32 dirty;    // 0x518
};

extern "C" void fn_800E4130(Self* self, igS32 a, igS32 b) {
    self->f484 = a;
    self->f488 = b;
    self->dirty |= 2;
}

extern "C" void fn_800E4148(Self* self) {
    self->dirty &= ~2u;
    GXSetBlendMode(self->f480 != 0, lbl_80212860[self->f484],
                   lbl_80212860[self->f488], 5);
    GXSetColorUpdate((self->f4A0 | self->f4A1 | (self->f4A2 != 0)) != 0);
    GXSetAlphaUpdate(self->f4A3 != 0);
}

extern "C" void fn_800E41EC(Self* self, igU32 value) {
    if (lbl_8023B4DA != 0)
        value = 0;
    self->f474 = (igU8)value;
    self->dirty |= 4;
}

extern "C" igU8 fn_800E4214(Self* self) {
    return self->f474;
}

extern "C" void fn_800E421C(Self* self, igS32 value) {
    self->f478 = value;
    self->dirty |= 4;
}

extern "C" igS32 fn_800E4230(Self* self) {
    return self->f478;
}

extern "C" void fn_800E4238(Self* self, igF32 value) {
    self->f47C = value;
    self->dirty |= 4;
}

extern "C" igF32 fn_800E424C(Self* self) {
    return self->f47C;
}

extern "C" void fn_800E4254(Self* self) {
    self->dirty &= ~4u;
    GXSetZCompLoc(self->f474 == 0);
    igS32 mode = (self->f474 != 0) ? (igS32)lbl_80212840[self->f478] : 7;
    GXSetAlphaCompare(mode, (igS32)(lbl_801E74F8 * self->f47C), 0, 7, 0);
}

extern "C" void fn_800E42EC(Self* self, igU32 value) {
    if (lbl_8023B4DB != 0)
        value = 0;
    self->f48C = (igU8)value;
    GXSetClipMode((igU8)value == 0);
}

extern "C" igU8 fn_800E4330(Self* self) {
    return self->f48C;
}

extern "C" void fn_800E4338(Self* self, igS32 a, igS32 b, igS32 c, igS32 d) {
    self->f490 = a;
    self->f494 = b;
    self->f498 = c;
    self->f49C = d;
    if (self->f60 == 1)
        self->dirty |= 0x10;
}

extern "C" void fn_800E4364(const Self* self, igS32* a, igS32* b, igS32* c,
                           igS32* d) {
    *a = self->f490;
    *b = self->f494;
    *c = self->f498;
    *d = self->f49C;
}

extern "C" void fn_800E4388(Self* self, igS32 mode) {
    if (self->f60 != mode) {
        self->f60 = mode;
        self->dirty |= 0x10;
    }
}

// The object is polymorphic: fn_800E43A8 dispatches through vtable slot
// 0x2E8 (retail loads r12 from 0(r3) then 744(r12) and bctrl's). The
// chain below only has to place a method at that offset for mwcc, so it
// is a run of unnamed virtuals, eight per level.
struct VtBase00 {
    virtual void v000(); virtual void v001(); virtual void v002();
    virtual void v003(); virtual void v004(); virtual void v005();
    virtual void v006(); virtual void v007();
};
struct VtBase01 : public VtBase00 {
    virtual void v008(); virtual void v009(); virtual void v010();
    virtual void v011(); virtual void v012(); virtual void v013();
    virtual void v014(); virtual void v015();
};
struct VtBase02 : public VtBase01 {
    virtual void v016(); virtual void v017(); virtual void v018();
    virtual void v019(); virtual void v020(); virtual void v021();
    virtual void v022(); virtual void v023();
};
struct VtBase03 : public VtBase02 {
    virtual void v024(); virtual void v025(); virtual void v026();
    virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031();
};
struct VtBase04 : public VtBase03 {
    virtual void v032(); virtual void v033(); virtual void v034();
    virtual void v035(); virtual void v036(); virtual void v037();
    virtual void v038(); virtual void v039();
};
struct VtBase05 : public VtBase04 {
    virtual void v040(); virtual void v041(); virtual void v042();
    virtual void v043(); virtual void v044(); virtual void v045();
    virtual void v046(); virtual void v047();
};
struct VtBase06 : public VtBase05 {
    virtual void v048(); virtual void v049(); virtual void v050();
    virtual void v051(); virtual void v052(); virtual void v053();
    virtual void v054(); virtual void v055();
};
struct VtBase07 : public VtBase06 {
    virtual void v056(); virtual void v057(); virtual void v058();
    virtual void v059(); virtual void v060(); virtual void v061();
    virtual void v062(); virtual void v063();
};
struct VtBase08 : public VtBase07 {
    virtual void v064(); virtual void v065(); virtual void v066();
    virtual void v067(); virtual void v068(); virtual void v069();
    virtual void v070(); virtual void v071();
};
struct VtBase09 : public VtBase08 {
    virtual void v072(); virtual void v073(); virtual void v074();
    virtual void v075(); virtual void v076(); virtual void v077();
    virtual void v078(); virtual void v079();
};
struct VtBase10 : public VtBase09 {
    virtual void v080(); virtual void v081(); virtual void v082();
    virtual void v083(); virtual void v084(); virtual void v085();
    virtual void v086(); virtual void v087();
};
struct VtBase11 : public VtBase10 {
    virtual void v088(); virtual void v089(); virtual void v090();
    virtual void v091(); virtual void v092(); virtual void v093();
    virtual void v094(); virtual void v095();
};
struct VtBase12 : public VtBase11 {
    virtual void v096(); virtual void v097(); virtual void v098();
    virtual void v099(); virtual void v100(); virtual void v101();
    virtual void v102(); virtual void v103();
};
struct VtBase13 : public VtBase12 {
    virtual void v104(); virtual void v105(); virtual void v106();
    virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111();
};
struct VtBase14 : public VtBase13 {
    virtual void v112(); virtual void v113(); virtual void v114();
    virtual void v115(); virtual void v116(); virtual void v117();
    virtual void v118(); virtual void v119();
};
struct VtBase15 : public VtBase14 {
    virtual void v120(); virtual void v121(); virtual void v122();
    virtual void v123(); virtual void v124(); virtual void v125();
    virtual void v126(); virtual void v127();
};
struct VtBase16 : public VtBase15 {
    virtual void v128(); virtual void v129(); virtual void v130();
    virtual void v131(); virtual void v132(); virtual void v133();
    virtual void v134(); virtual void v135();
};
struct VtBase17 : public VtBase16 {
    virtual void v136(); virtual void v137(); virtual void v138();
    virtual void v139(); virtual void v140(); virtual void v141();
    virtual void v142(); virtual void v143();
};
struct VtBase18 : public VtBase17 {
    virtual void v144(); virtual void v145(); virtual void v146();
    virtual void v147(); virtual void v148(); virtual void v149();
    virtual void v150(); virtual void v151();
};
struct VtBase19 : public VtBase18 {
    virtual void v152(); virtual void v153(); virtual void v154();
    virtual void v155(); virtual void v156(); virtual void v157();
    virtual void v158(); virtual void v159();
};
struct VtBase20 : public VtBase19 {
    virtual void v160(); virtual void v161(); virtual void v162();
    virtual void v163(); virtual void v164(); virtual void v165();
    virtual void v166(); virtual void v167();
};
struct VtBase21 : public VtBase20 {
    virtual void v168(); virtual void v169(); virtual void v170();
    virtual void v171(); virtual void v172(); virtual void v173();
    virtual void v174(); virtual void v175();
};
struct VtBase22 : public VtBase21 {
    virtual void v176(); virtual void v177(); virtual void v178();
    virtual void v179(); virtual void v180(); virtual void v181();
    virtual void v182(); virtual void v183();
};
struct RenderObject : public VtBase22 {
    virtual void setFlag(bool value);  // vtable +0x2E8
};

extern "C" void fn_800E43A8(Self* self, igU32 value) {
    ((RenderObject*)self)->setFlag((igU8)value != 0);
}

extern "C" void fn_800E43E0(Self* self) {
    self->dirty &= ~0x10u;
    switch (self->f60) {
    case 1:
        GXSetScissor(IG_MAX(0, IG_MIN(self->f428 - 1, self->f490)),
                    IG_MAX(0, IG_MIN(self->f42A - 1, self->f494)),
                    IG_MAX(1, IG_MIN(self->f428 - self->f490, self->f498)),
                    IG_MAX(1, IG_MIN(self->f42A - self->f494, self->f49C)));
        break;
    case 0:
        GXSetScissor(IG_MAX(0, IG_MIN(self->f428 - 1, self->f418)),
                    IG_MAX(0, IG_MIN(self->f42A - 1, self->f41A)),
                    IG_MAX(1, IG_MIN(self->f428 - self->f418, self->f41C)),
                    IG_MAX(1, IG_MIN(self->f42A - self->f41A, self->f41E)));
        break;
    }
}

extern "C" void fn_800E45E8(Self* self, igS32 a, igS32 b, igS32 c, igS32 d) {
    self->f490 = a;
    self->f494 = b;
    self->f498 = c;
    self->f49C = d;
    self->dirty |= 0x10;
}

extern "C" void fn_800E4608(Self* self, igU8 a, igU8 b, igU8 c, igU8 d) {
    self->f4A0 = a;
    self->f4A1 = b;
    self->f4A2 = c;
    self->f4A3 = d;
    self->dirty |= 2;
}

extern "C" void fn_800E4628(const Self* self, igU8* a, igU8* b, igU8* c, igU8* d) {
    *a = self->f4A0;
    *b = self->f4A1;
    *c = self->f4A2;
    *d = self->f4A3;
}

extern "C" void fn_800E464C(Self* self, igS32 value) {
    self->f4A4 = value;
}

extern "C" igS32 fn_800E4654(Self* self) {
    return self->f4A4;
}

extern "C" void fn_800E465C(Self* self, igU32 value) {
    if (lbl_8023B4DC != 0)
        value = 0;
    self->f4A8 = (igU8)value;
    self->dirty |= 0x20;
}

extern "C" igU8 fn_800E4684(Self* self) {
    return self->f4A8;
}

extern "C" void fn_800E468C(Self* self, igS32 value) {
    self->f4AC = value;
    self->dirty |= 0x20;
}
