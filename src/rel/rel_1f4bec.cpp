// REL unit .text 0x1F4BEC..0x1F5004: slot-0x8C forward, the
// per-particle spawn update (two random rotation angles through
// fn_1_13A57C, the composed direction scaled by the 0.1 static,
// the lerp slice factor into +0x80..+0x88, the +0x34 vec4 record
// copy and the decay loop through fn_1_1F444C), the 0xFFFF seed
// words and the +0xC release. Verified against the retail
// disassembly. Type and member names are placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments verified against the retail disassembly; GC/2.7
// register allocation/scheduling differs (see the fuzzy rows).

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct Rt {
    void** vt;
    u32 rc;
};

struct Vec4 {
    f32 x, y, z, w;
};

struct Holder8 {
    u8 pad000[0x34];
    Vec4* arr34;      // +0x34
    u8 pad38[0x7C - 0x38];
    s32 f7C;          // +0x7C
    f32 f80;          // +0x80
    f32 f84;          // +0x84
    f32 f88;          // +0x88
    f32 f8C;          // +0x8C
    s32 f90;          // +0x90
};

struct SpawnObj {
    u8 pad000[0x70];
    f32 f70;          // +0x70
    f32 f74;          // +0x74
    f32 f78;          // +0x78
    f32 f7C;          // +0x7C
    f32 f80;          // +0x80
    f32 f84;          // +0x84
    f32 f88;          // +0x88
    u8 pad8C[0x98 - 0x8C];
    f32 f98;          // +0x98
    f32 f9C;          // +0x9C
    f32 fA0;          // +0xA0
    f32 fA4;          // +0xA4
    u8 padA8[0xE0 - 0xA8];
    f32 fE0;          // +0xE0
    f32 fE4;          // +0xE4
    f32 fE8;          // +0xE8
    f32 fEC;          // +0xEC
};

struct ArgIn {
    f32 f0;           // +0x00
    f32 f4;           // +0x04
    f32 f8;           // +0x08
};

struct SelfBC {
    u8 pad00[8];
    Holder8* f8;      // +0x08
    SpawnObj* fC;     // +0x0C
    void* f10;        // +0x10
};

struct Vt8C {
    u8 pad000[0x8C];
    void (*slot8C)(void* self);               // +0x8C
};

struct VtRand {
    u8 pad000[0x2C];
    s32 (*slot2C)(void* self);                // +0x2C
};

struct RandGlob {
    void** vt;
    u32 f4;           // +0x04
    u32 f8;           // +0x08
};

static f32 lbl_1_data_2BE18 = 0.1f;

extern "C" {
void fn_800590E4(void* p);
void fn_1_13A57C(f32* outSin, f32* outCos, f32 angle);
void fn_1_1F444C(void* a, void* b, f32 c);
extern RandGlob lbl_1_bss_59A68;
}

static inline void releaseRef(Rt* p) {
    if (!p)
        return;
    p->rc = p->rc - 1;
    if ((p->rc & 0x7FFFFF) == 0)
        fn_800590E4(p);
}

static inline f32 rand01() {
    s32 v = ((VtRand*)lbl_1_bss_59A68.vt)->slot2C(&lbl_1_bss_59A68);
    return (f32)v / 2147483648.0f;
}

extern "C" void fn_1_1F4BEC(SelfBC* arg0) {
    void* obj = arg0->f10;
    if (obj != 0)
        ((Vt8C*)*(void***)obj)->slot8C(obj);
}

extern "C" void fn_1_1F4C24(SelfBC* arg0, ArgIn* arg1, s32 arg2) {
    Holder8* holder = arg0->f8;
    SpawnObj* spawn = arg0->fC;
    Vec4* rec = (Vec4*)((char*)holder->arr34 + arg2 * 0x10);
    for (u32 i = 0; i < (u32)holder->f90; i++) {
        f32 s1, c1, s2, c2;
        fn_1_13A57C(&s1, &c1, 3.1415927f * rand01() + 0.0f);
        fn_1_13A57C(&s2, &c2, 3.1415927f * rand01() + 0.0f);
        f32 t7 = 0.0f * s1;
        f32 t6 = 1.0f * c1;
        f32 t5 = 0.0f * c1;
        f32 t8 = t6 + t7;
        f32 t11 = 0.0f * s2;
        f32 t2 = t5 + 1.0f * s1;
        f32 t10 = t8 * c2;
        f32 t7_2 = t5 + t7;
        f32 t6_2 = t2 * c2;
        f32 m26 = t10 + t11;
        f32 t9 = 1.0f * s2;
        f32 t5_2 = t7_2 * c2;
        f32 m25 = t6_2 + t11;
        f32 m24 = t5_2 + t9;
        f32 scale = lbl_1_data_2BE18;
        spawn->f74 = arg1->f0 + m26 * scale;
        spawn->f78 = arg1->f4 + m25 * scale;
        spawn->f7C = arg1->f8 + m24 * scale;
        f32 lerpF = (holder->f84 - holder->f80) * rand01() + holder->f80;
        spawn->f80 = m26 * lerpF;
        spawn->f84 = m25 * lerpF;
        spawn->f88 = m24 * lerpF;
        spawn->fE0 = rec->x;
        spawn->fE4 = rec->y;
        spawn->fE8 = rec->z;
        spawn->fEC = rec->w;
        spawn->fA4 = 1.0f;
        spawn->fA0 = 1.0f;
        spawn->f9C = 1.0f;
        spawn->f98 = 1.0f;
        spawn->f70 = 0.0f;
        for (u32 j = 0; j < (u32)holder->f7C; j++) {
            spawn->f98 = spawn->f98 - holder->f8C;
            spawn->f9C = spawn->f9C - holder->f8C;
            spawn->fA0 = spawn->fA0 - holder->f8C;
            f32 oldA4 = spawn->fA4;
            spawn->fA4 = oldA4 - holder->f8C;
            fn_1_1F444C(arg0->fC, (char*)arg0->fC + 0x70, oldA4);
            spawn->f70 = spawn->f70 + holder->f88;
        }
    }
}

extern "C" void fn_1_1F4F90() {
    lbl_1_bss_59A68.f4 = 0xFFFF;
    lbl_1_bss_59A68.f8 = 0xFFFF;
}

extern "C" void fn_1_1F4FAC(SelfBC* arg0) {
    releaseRef((Rt*)arg0->fC);
    arg0->fC = 0;
}
