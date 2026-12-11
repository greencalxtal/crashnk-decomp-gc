// REL unit .text 0xD4FA8..0xD51A0 (weapons: target update and hit dispatch).
//
// fn_1_D4FA8 updates one object against another: when the second object has a
// target at +0x40 it either checks the squared distance between the two
// positions (state 5) against 900.0f and calls vtable slot 0x40 or 0x30/0x34,
// or calls slot 0x40 directly; state 0xE then clears +0xB8/+0xB9.
// fn_1_D50C4 dispatches one object through the global manager at
// lbl_1_bss_27C0: state 6 goes through the lbl_1_bss_1E6F0 interface and calls
// slot 0x2C, otherwise slot 0x30/0x34 runs and the argument is adjusted
// through fn_1_7C78C/fn_1_5739C.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0d4fa8.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;
typedef float f32;

struct Vtbl {
    u8 pad0[0x2C];
    void (*fn2C)(void*);       // 0x2C
    u8 (*fn30)(void*);         // 0x30
    void (*fn34)(void*, s32);  // 0x34
    u8 pad38[8];
    void (*fn40)(void*);       // 0x40
};

struct Obj {
    u8 pad0[4];
    Vtbl* vt;      // 0x04
};

struct Other {
    u8 pad0[0x10];
    f32 x;         // 0x10
    f32 y;         // 0x14
    f32 z;         // 0x18
    u8 pad1C[0x3C - 0x1C];
    s32 state;     // 0x3C
    u8* target;    // 0x40 (pointer to an object with x/y/z at +0x10)
    u8 pad44[0xB8 - 0x44];
    u8 b8;         // 0xB8
    u8 b9;         // 0xB9
};

struct Mgr {
    u8 pad0[0x54];
    s32 state;     // 0x54
};

extern "C" {
extern Mgr* lbl_1_bss_27C0;
extern void* lbl_1_bss_1E6F0;
extern void* lbl_1_bss_1E0A4;
extern f32 lbl_1_rodata_156E4;

s32 fn_1_7D48C(void* self);
void fn_1_7D838(void* self, s32 arg);
s32 fn_1_7C78C(void* self, s32 arg);
void fn_1_5739C(void* self, s32 delta);

void fn_1_D4FA8(Obj* self, Other* other) {
    u8* target = other->target;
    if (target != 0) {
        if (other->state == 5) {
            f32 dx = other->x - *(f32*)(target + 0x10);
            f32 dy = other->y - *(f32*)(target + 0x14);
            f32 dz = other->z - *(f32*)(target + 0x18);
            if (dz * dz + (dx * dx + dy * dy) < lbl_1_rodata_156E4) {
                self->vt->fn40(self);
            } else if (self->vt->fn30(self) != 0) {
                self->vt->fn34(self, 0);
            }
        } else {
            self->vt->fn40(self);
        }
        if (other->state == 0xE) {
            other->b8 = 0;
            other->b9 = 0;
        }
    }
}

void fn_1_D50C4(Obj* self, void* arg) {
    if (lbl_1_bss_27C0->state == 6) {
        if (fn_1_7D48C(lbl_1_bss_1E6F0) == 0xA) {
            fn_1_7D838(lbl_1_bss_1E6F0, 1);
            self->vt->fn2C(self);
        }
    } else if (self->vt->fn30(self) != 0) {
        self->vt->fn34(self, 0);
        fn_1_5739C(arg, fn_1_7C78C(lbl_1_bss_1E0A4, (s32)arg));
    }
}
}
