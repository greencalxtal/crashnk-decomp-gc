// REL unit .text 0xC1604..0xC16DC (weapons: per-slot event dispatch).
//
// Tests bit `index` of the mask at +8; when set, dispatches on the index
// (9: flush the pair at +0x80 through fn_1_AEDB0 and reset it; 0: arm a
// 1000-unit timer when the argument is zero), then clears the bit in both
// the +8 and +0xC masks.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c1604.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;
typedef float f32;

struct Sub {
    unsigned char pad0[0x9C];
    u32 unk9C;        // 0x9C
    unsigned char padA0[0x168 - 0xA0];
    f32 unk168;       // 0x168
};

struct Obj {
    unsigned char pad0[4];
    Sub* unk4;        // 0x04
    u32 unk8;         // 0x08
    u32 unkC;         // 0x0C
    unsigned char pad10[0x6C - 0x10];
    u32 unk6C;        // 0x6C
    unsigned char pad70[0x80 - 0x70];
    u32 unk80;        // 0x80
    u32 unk84;        // 0x84
};

extern "C" {
extern f32 lbl_1_rodata_15328;
void fn_1_AEDB0(void* a, u32 b, u32 c);

void fn_1_C1604(Obj* self, int index, int arg) {
    u32 mask = 1u << index;

    if (self->unk8 & mask) {
        switch (index) {
        case 9:
            self->unk6C = 0;
            fn_1_AEDB0(*(void**)((char*)self->unk4 + 0x80), self->unk80,
                       self->unk84);
            self->unk80 = 0;
            self->unk84 = 0;
            self->unk4->unk168 = lbl_1_rodata_15328;
            break;
        case 0:
            if (arg == 0) {
                self->unk4->unk9C = 1000;
            }
            break;
        default:
            break;
        }
        self->unk8 &= ~mask;
        self->unkC &= ~mask;
    }
}
}
