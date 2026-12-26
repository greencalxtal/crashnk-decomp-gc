// REL unit .text 0xCF99C..0xCFD00 (weapons: crate power-up object).
//
// fn_1_CF99C is the constructor (id, table pair, size, kind byte, +0x10 = 0x10,
// +0x14 clear), fn_1_CF9D4 the deleting destructor (releases the +0x14 handle
// through fn_1_69010). fn_1_CFA64 updates the effect from the +0x8 source
// fields: a debug sector call when the world state is 6, else it feeds the
// +0x84 millisecond count (or 1.0f when negative) to fn_1_184708 and submits
// position/orientation through fn_1_6C33C, fn_1_CFB88 + fn_1_6C3A8,
// fn_1_6C4C0 and fn_1_6C0D8. fn_1_CFB88 copies the basis row and the negated
// +0x0 lane out. fn_1_CFC34 triggers the "game:crate_smash" event once when
// the +0x14 object is not in state 2 and sets its +0x114 timer.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0cf99c.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef signed short s16;
typedef signed char s8;
typedef float f32;

struct Obj {
    void* p0;      // 0x00
    void* vt4;     // 0x04
    void* p8;      // 0x08
    s8 unkC;       // 0x0C
    u8 padD[3];
    u32 b10;       // 0x10
    void* p14;     // 0x14
};

struct Src {
    u8 pad0[0xC];
    f32 fC;        // 0x0C
    f32 f10;       // 0x10
    f32 f14;       // 0x14
    u8 pad18[0x20 - 0x18];
    f32 f20;       // 0x20
    f32 f24;       // 0x24
    f32 f28;       // 0x28
    f32 f2C;       // 0x2C
    u8 pad30[0x84 - 0x30];
    s32 unk84;     // 0x84
};

struct Sub14 {
    void* p0;      // 0x00
    u8 pad4[0x1E - 4];
    s16 unk1E;     // 0x1E
};

struct Sub0 {
    u8 pad0[0x1C];
    void* p1C;     // 0x1C
    u8 pad20[0xB0 - 0x20];
    f32 fB0;       // 0xB0
};

struct World {
    u8 pad0[0x180];
    s32 unk180;    // 0x180
};

struct Vec3 {
    f32 x, y, z;
};

struct Arg14 {
    u8 pad0[0x114];
    f32 f114;      // 0x114
};

extern "C" {
extern s32 lbl_1_bss_16CB0;
extern void* lbl_1_bss_28B0;
extern s32 lbl_1_bss_43CDC;
extern char lbl_1_data_CC9C[];
extern char lbl_1_data_11E24[];
extern f32 lbl_1_rodata_155B8;
extern char lbl_1_rodata_155C0[];
extern char lbl_1_rodata_155C8[];

void fn_1_69010(s32 a, void* handle);
void fn_1_6C5CC(void* a, f32 b);
void fn_1_184708(void* a, void* b, char* c, f32 d);
void fn_1_6C33C(void* a, f32* b, f32 c, f32 d);
void fn_1_6C3A8(void* a, void* b);
void fn_1_6C4C0(void* a);
void fn_1_6C0D8(void* a);
void fn_1_6C160(void* a, s32 b, s32 c);
void fn_1_1031B8(s32 a, char* b, f32* c, s32 d, s32 e, f32 f1, f32 f2);
void fn_80006E00(void* p);

static void fn_1_CFB88(f32* out, f32* m) {
    out[0] = m[4];
    out[1] = m[5];
    out[2] = m[6];
    out[3] = -m[0];
}

void fn_1_CF99C(Obj* self, void* a1, void* a2, s8 a3) {
    self->p0 = a1;
    self->vt4 = lbl_1_data_CC9C;
    self->p8 = a2;
    self->unkC = a3;
    self->b10 = 0x10;
    self->vt4 = lbl_1_data_11E24;
    self->p14 = 0;
}

void* fn_1_CF9D4(Obj* self, s16 flag) {
    if (self != 0) {
        self->vt4 = lbl_1_data_11E24;
        if (self->p14 != 0) {
            fn_1_69010(lbl_1_bss_16CB0, (void*)self->p14);
            self->p14 = 0;
        }
        if (self != 0)
            self->vt4 = lbl_1_data_CC9C;
        if (flag > 0)
            fn_80006E00(self);
    }
    return self;
}

void fn_1_CFA64(Obj* self) {
    void* temp_r3 = self->p14;
    if (temp_r3 != 0) {
        Src* src = (Src*)self->p8;
        if (((World*)lbl_1_bss_28B0)->unk180 == 6) {
            fn_1_6C5CC(temp_r3, lbl_1_rodata_155B8);
        } else {
            s32 t = src->unk84;
            Sub0* s0 = *(Sub0**)temp_r3;
            if (t >= 0) {
                f32 ft = (f32)t;
                s0->fB0 = ft / 1000.0f;
                fn_1_184708(s0->p1C, s0, lbl_1_rodata_155C8, ft);
            } else {
                s0->fB0 = 1.0f;
                fn_1_184708(s0->p1C, s0, lbl_1_rodata_155C0, 1.0f);
            }
        }
        f32 f2 = src->fC;
        f32 f1 = src->f10;
        f32 f0 = src->f14;
        f32 sp24 = f2;
        f32 sp28 = f1;
        f32 sp2C = f0;
        fn_1_6C33C(self->p14, &sp24, f1, f2);
        f32 sp14[4];
        fn_1_CFB88(sp14, &src->f20);
        fn_1_6C3A8(self->p14, sp14);
        fn_1_6C4C0(self->p14);
        fn_1_6C0D8(self->p14);
    }
}

void fn_1_CFC34(Obj* self) {
    if (((Sub14*)self->p14)->unk1E != 2) {
        Src* src = (Src*)self->p8;
        Vec3 a, b, pos;
        a.x = src->fC;
        a.y = src->f10;
        a.z = src->f14;
        b.x = a.x;
        b.y = a.y;
        b.z = a.z;
        pos.x = (f32)(double)b.x;
        pos.y = (f32)(double)b.y;
        pos.z = (f32)(double)b.z;
        fn_1_1031B8(lbl_1_bss_43CDC, "game:crate_smash", &pos.x, 0, 0, 1.0f,
                    1.0f);
        fn_1_6C160(self->p14, 2, 0);
        (*(Arg14**)self->p14)->f114 = 5.0f;
    }
}
}
