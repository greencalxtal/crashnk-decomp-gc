// REL unit .text 0xD0128..0xD0728 (weapons/items): fn_1_D0128 serialises one
// item record into a bit writer (a base-relative position triple, an 8-lane
// vector, a virtual flag, the +0x8C-gated block of three base-relative
// vectors and the +0x88 timer, then the +0xC4 flag). fn_1_D0718 reports
// whether the +0x80 value is zero.
//
// Bit writes are bounded by the writer's size (+0x08) and position (+0x10);
// a field that does not fit is skipped without advancing, as in retail.
// Offsets and call targets are verified from
// build/GCNE7D/main_rel/asm/auto/tu_0d0128.s.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "rel/bitwriter.h"

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

struct V8 {
    f32 l[8];
};

struct Self {
    u8 pad0[4];
    void** vt;           // 0x04 vptr of the sub-object
    u8 pad8[8];
    f32 x10[3];          // 0x10
    u8 pad1C[0x44];
    V8 in60;             // 0x60
    s32 f80;             // 0x80
    u8 pad84[4];
    s32 f88;             // 0x88
    u8 b8C;              // 0x8C
    u8 pad8D[3];
    f32 f90[12];         // 0x90..0xBC
    u32 fC0;             // 0xC0
    u8 bC4;              // 0xC4
};

struct Game27 {
    u8 pad0[0x50];
    void* f50;           // 0x50
};

extern void* lbl_1_bss_27C0;
extern f32 lbl_1_rodata_155E4;
extern f32 lbl_1_rodata_155E8;
extern f32 lbl_1_rodata_155EC;
extern f32 lbl_1_rodata_155F0;

extern "C" void fn_1_AE61C(f32* out, void* arg);
extern "C" void fn_1_28194(void* s, f32* v, s32 bits, f32 a, f32 b);
extern "C" void fn_1_2EDA4(void* s, f32* v, s32 bits, f32 a, f32 b);
extern "C" void fn_1_AA38(void* s, u32 value, s32 bits);
extern "C" void fn_1_D0728(V8* out, V8* in);

// One base-relative vector: v - base, written through the shared float coder.
static void put_vec(BitWriter* s, const f32* v, f32 bx, f32 by, f32 bz) {
    f32 d[3];
    d[0] = v[0] - bx;
    d[1] = v[1] - by;
    d[2] = v[2] - bz;
    fn_1_28194(s, d, 0x10, lbl_1_rodata_155E4, lbl_1_rodata_155E8);
}

extern "C" void fn_1_D0128(Self* self, BitWriter* s) {
    f32 base[3];
    fn_1_AE61C(base, ((Game27*)lbl_1_bss_27C0)->f50);

    put_vec(s, self->x10, base[0], base[1], base[2]);

    V8 o;
    fn_1_D0728(&o, &self->in60);
    fn_1_2EDA4(s, o.l, 8, lbl_1_rodata_155EC, lbl_1_rodata_155F0);

    write_flag(s, ((u8(*)(void*))self->vt[0x30 / 4])(self));
    write_flag(s, self->b8C);

    if (self->b8C != 0) {
        fn_1_AA38(s, self->fC0, 0x10);

        // The x base of the three remaining vectors is lane 7 of the 8-lane
        // vector above: the retail stack slot at 0x70 holds it there.
        f32 lx = o.l[7];
        put_vec(s, &self->f90[0], lx, base[1], base[2]);
        put_vec(s, &self->f90[4], lx, base[1], base[2]);
        put_vec(s, &self->f90[8], lx, base[1], base[2]);
    }

    if (self->f88 != 0 && self->f88 < 0x3E8) {
        write_flag(s, 1);
        write_bits(s, (u32)self->f88, 12);
    } else {
        write_flag(s, 0);
    }
    write_flag(s, self->bC4);
}

extern "C" s32 fn_1_D0718(Self* self) {
    return self->f80 == 0;
}
