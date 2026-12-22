// REL unit .text 0xCA2A4..0xCA39C (weapons: trail/smoke emitter switch).
//
// Compares +0x40 of the object at +8 with the cached +0x50; on change it
// stores the new value and switches the effect: when the new value is zero
// it resets the +0xEC..+0xF4 colour to the constant at lbl_1_rodata_154A8 and
// calls fn_1_6C160(..., 3, 0), otherwise it asks fn_1_E82DC for the colour
// object (passing the new value and -1), copies its 3 floats and calls
// fn_1_6C160(..., 0, 0). Both paths flag +0xF8 and refresh +0x1C through
// fn_1_184708, then fn_1_C325C runs for the object.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0ca2a4.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct Color {
    f32 r;         // 0x00
    f32 g;         // 0x04
    f32 b;         // 0x08
};

struct Inner {
    u8 pad0[0x1C];
    u32 unk1C;     // 0x1C
    u8 pad20[0xEC - 0x20];
    f32 r;         // 0xEC
    f32 g;         // 0xF0
    f32 b;         // 0xF4
    u8 flag;       // 0xF8
};

struct Holder {
    u8 pad0[8];
    void* inner;   // 0x08
};

struct Emitter {
    u8 pad0[8];
    Holder* holder; // 0x08
    u8 padC[0x14 - 0xC];
    Inner** inner; // 0x14
    u8 pad18[0x50 - 0x18];
    u32 unk50;     // 0x50
};

extern "C" {
extern void* lbl_1_bss_3AEC0;
extern f32 lbl_1_rodata_154A8;

void fn_1_184708(void* self, void* arg);
void fn_1_6C160(void* object, s32 a, s32 b);
Color* fn_1_E82DC(void* mgr, u32 id, s32 arg);
void fn_1_C325C(void* self);

void* fn_1_CA2A4(Emitter* self) {
    u32 next = *(u32*)((u8*)self->holder + 0x40);

    if (self->unk50 != next) {
        Inner* inner;
        self->unk50 = next;
        inner = *self->inner;
        if (self->unk50 == 0) {
            inner->flag = 1;
            inner->r = lbl_1_rodata_154A8;
            inner->g = lbl_1_rodata_154A8;
            inner->b = lbl_1_rodata_154A8;
            fn_1_184708((void*)inner->unk1C, inner);
            fn_1_6C160(self->inner, 3, 0);
        } else {
            Color* color = fn_1_E82DC(lbl_1_bss_3AEC0, self->unk50, -1);
            inner = *self->inner;
            inner->flag = 1;
            inner->r = color->r;
            inner->g = color->g;
            inner->b = color->b;
            fn_1_184708((void*)inner->unk1C, inner);
            fn_1_6C160(self->inner, 0, 0);
        }
    }
    fn_1_C325C(self);
    return self;
}
}
