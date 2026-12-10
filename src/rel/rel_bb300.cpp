// REL unit .text 0xBB300..0xBB380 (weapons: proximity test then a virtual call).
//
// For a control value in 1..0x18 or 0x18..0x1A, projects the vector at r6 onto
// the axes at +0x80..+0x88 and skips the virtual call (vtable +0x34) when the
// result reaches the threshold in lbl_1_rodata_15274.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0bb300.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef long s32;

struct Vec {
    float x;          // 0x00
    float y;          // 0x04
    float z;          // 0x08
};

struct Vtbl {
    unsigned char pad0[0x34];
    void (*fn34)(void*);  // 0x34
};

struct Obj {
    unsigned char pad0[4];
    Vtbl* vt;         // 0x04
    unsigned char pad8[0x80 - 8];
    float f80;        // 0x80
    float f84;        // 0x84
    float f88;        // 0x88
};

extern "C" {
extern float lbl_1_rodata_15274;

void fn_1_BB300(Obj* self, s32 kind, s32 unused, Vec* v) {
    float d;

    if ((kind >= 1 && kind <= 0x18) || (kind >= 0x18 && kind <= 0x1A)) {
        d = v->x * self->f80 + v->y * self->f84 + v->z * self->f88;
        if (d < lbl_1_rodata_15274)
            return;
    }
    self->vt->fn34(self);
}
}
