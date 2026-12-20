// REL unit .text 0x2610DC..0x261484 (was auto/tu_2610dc.cpp). Three functions
// on one Havok object (a 2D cell tracker: x and z cell plus fraction, inverse
// extents, a flag), all with the retail vtable chain of the 0x2348C8 family.
//   fn_1_2610DC  ctor: base ctor fn_1_239B08, vtable, 1/a and 1/b, two
//                ceil(0.0) pairs (cell int + fraction), flag = 1.
//   fn_1_2611C8  destructor chain: five vtable installs, fn_1_2A6B1C(self, 1),
//                the +8 subobject destruction, vtable 3CF0, flagged finaliser
//                with 0x11 when flag > 0. Returns self.
//   fn_1_2612A8  per-step update: compares the position against the stored
//                cell in x and z, walks the groups and their elements, then
//                stores the position for each axis that moved.
//
// Layout (from the retail accesses):
//   +0x00 vtable   +0x04 pointer (finaliser argument)   +0x08..+0x1B subobject
//   +0x1C 1/a      +0x20 1/b    +0x24 x cell  +0x28 x fraction
//   +0x2C z cell   +0x30 z fraction             +0x34 flag (u8)
//
// Equivalent, not matching: retail re-tests self (and self+8) after each
// vtable store, which collapses in C; the ceil calls are on the constant 0.0
// (lbl_1_rodata_1A3C8), so their results are constant but still computed.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

struct Rel2610DCCell {
    void* vt;          // 0x00
    void* p04;         // 0x04: passed to fn_1_236F64 by the finaliser
    u8 sub08[0x14];    // 0x08..0x1B: +8 subobject
    f32 invA;          // 0x1C: 1/a
    f32 invB;          // 0x20: 1/b
    s32 x24;           // 0x24: x cell
    f32 fx28;          // 0x28: x fraction
    s32 z2C;           // 0x2C: z cell
    f32 fz30;          // 0x30: z fraction
    u8 flag34;         // 0x34
};

// arg2 of fn_1_2612A8: cell index and fraction of the new position.
struct Rel2610DCPos {
    s32 cell;          // 0x00
    f32 frac;          // 0x04
};

struct Rel2610DCElem;

// Virtual slot at +0x1C (index 7) is called with (self, 0, 1).
struct Rel2610DCElemVt {
    void* slot[7];                                   // +0x00..+0x18
    void (*v1C)(Rel2610DCElem*, s32, s32);           // +0x1C
};

struct Rel2610DCElem {
    Rel2610DCElemVt* vt; // 0x00
    u8 pad04[0x14];      // 0x04..0x17
    u8 flags18;          // 0x18: bit 0x40 selects the element for the update
};

struct Rel2610DCGroup {
    u8 pad00[0x1C];
    s32 kind1C;          // 0x1C: groups walked when == 1
    u8 pad20[4];
    s32 count24;         // 0x24
    Rel2610DCElem** items28; // 0x28
};

extern "C" {
extern char lbl_1_data_35F0C[];
extern char lbl_1_data_341F0[];
extern char lbl_1_data_33EE0[];
extern char lbl_1_data_33EC4[];
extern char lbl_1_data_33E84[];
extern char lbl_1_data_3CF0[];
extern float lbl_1_rodata_1A3C0;   // 1.0f
extern double lbl_1_rodata_1A3C8;  // 0.0 (argument of both ceil calls)
extern float lbl_1_rodata_1A3D0;   // 0.0f

void fn_1_239B08(Rel2610DCCell* self);
double ceil(double x);
void fn_1_2A6B1C(Rel2610DCCell* self, int one);
void fn_1_2321F8(void* p, int zero);
void fn_1_236F64(Rel2610DCCell* self, void* p, int n);
s32 fn_1_2AA8D8(void* container);
Rel2610DCGroup* fn_1_2AA8E0(void* container, s32 index);
u8 fn_1_2929A4(Rel2610DCElem* elem, Rel2610DCPos* pos, u32 xIn, u32 zIn, s32 zero);
}

extern "C" Rel2610DCCell* fn_1_2610DC(Rel2610DCCell* self, float a, float b) {
    float t;

    fn_1_239B08(self);
    self->vt = lbl_1_data_35F0C;
    self->invA = lbl_1_rodata_1A3C0 / a;
    self->invB = lbl_1_rodata_1A3C0 / b;

    t = (float)ceil(lbl_1_rodata_1A3C8);
    self->x24 = (s32)t;
    self->fx28 = lbl_1_rodata_1A3D0 - t;

    t = (float)ceil(lbl_1_rodata_1A3C8);
    self->z2C = (s32)t;
    self->fz30 = lbl_1_rodata_1A3D0 - t;

    self->flag34 = 1;
    return self;
}

extern "C" Rel2610DCCell* fn_1_2611C8(Rel2610DCCell* self, short flag) {
    if (self != 0) {
        self->vt = lbl_1_data_35F0C;
        self->vt = lbl_1_data_341F0;
        self->vt = lbl_1_data_33EE0;
        self->vt = lbl_1_data_33EC4;
        self->vt = lbl_1_data_33E84;
        fn_1_2A6B1C(self, 1);
        if ((u8*)self + 8 != 0) {
            fn_1_2321F8((u8*)self + 8, 0);
        }
        self->vt = lbl_1_data_3CF0;
        if (flag > 0) {
            fn_1_236F64(self, self->p04, 0x11);
        }
    }
    return self;
}

extern "C" void fn_1_2612A8(Rel2610DCCell* self, void* container, Rel2610DCPos* pos) {
    if (self->flag34 != 0) {
        f32 dx;
        f32 dz;
        u32 xIn;
        u32 zIn;
        s32 i;
        s32 n;
        s32 j;
        s32 cnt;
        Rel2610DCGroup* g;
        Rel2610DCElem* e;

        // Per axis: (cell difference as float) + (fraction difference), then
        // strictly greater than the inverse extent means the cell moved.
        dx = (f32)(pos->cell - self->x24) + (pos->frac - self->fx28);
        dz = (f32)(pos->cell - self->z2C) + (pos->frac - self->fz30);
        xIn = dx > self->invA;
        zIn = dz > self->invB;

        if (xIn != 0 || zIn != 0) {
            n = fn_1_2AA8D8(container);
            for (i = 0; i < n; i++) {
                g = fn_1_2AA8E0(container, i);
                if (g->kind1C == 1) {
                    cnt = g->count24;
                    for (j = 0; j != cnt; j++) {
                        u8 hit = 0;
                        e = g->items28[j];
                        if ((e->flags18 & 0x40) != 0) {
                            Rel2610DCPos copy = *pos;
                            if (fn_1_2929A4(e, &copy, xIn, zIn, 0) != 0) {
                                hit = 1;
                            }
                        }
                        if (hit != 0) {
                            e->vt->v1C(e, 0, 1);
                        }
                    }
                }
            }
        }

        if (xIn != 0) {
            self->x24 = pos->cell;
            self->fx28 = pos->frac;
        }
        if (zIn != 0) {
            self->z2C = pos->cell;
            self->fz30 = pos->frac;
        }
    }
}
