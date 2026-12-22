// REL unit .text 0xC7714..0xC77CC (weapons: update).
//
// While the byte at +0x44 of the object at +8 is set and its +0x40 float is
// below the +0x14 limit of the singleton at lbl_1_bss_3ECF0, refreshes the
// inner object's 0xF8 byte and 0xEC floats from lbl_1_rodata_15460 and scales
// it by the ratio of the two values; then runs the base update fn_1_C325C.
//
// Names are local placeholders: only offsets and call targets are verified
// from build/GCNE7D/main_rel/asm/auto/tu_0c7714.s.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

struct Inner {
    unsigned char pad0[0x1C];
    void* unk1C;      // 0x1C
    unsigned char pad20[0x40 - 0x20];
    float f40;        // 0x40
    u8 unk44;         // 0x44
    unsigned char pad45[0xEC - 0x45];
    float fEC;        // 0xEC
    float fF0;        // 0xF0
    float fF4;        // 0xF4
    u8 unkF8;         // 0xF8
};

struct Sub {
    unsigned char pad0[0x14];
    float f14;        // 0x14
};

struct Obj {
    unsigned char pad0[8];
    Inner* unk8;      // 0x08
    unsigned char padC[0x14 - 0xC];
    void* unk14;      // 0x14
};

extern "C" {
extern char lbl_1_bss_3ECF0;
extern float lbl_1_rodata_15460;
void fn_1_184708(void* self, void* arg);
void fn_1_6C5CC(void* p, float f);
void fn_1_C325C(void* self);

void fn_1_C7714(Obj* self) {
    Inner* in = self->unk8;

    if (in->unk44 != 0 && in->f40 < (*(Sub**)&lbl_1_bss_3ECF0)->f14) {
        Inner* inner = *(Inner**)self->unk14;
        float f = lbl_1_rodata_15460;
        inner->unkF8 = 1;
        inner->fEC = f;
        inner->fF0 = f;
        inner->fF4 = f;
        fn_1_184708((void*)inner->unk1C, inner);
        fn_1_6C5CC(self->unk14, in->f40 / (*(Sub**)&lbl_1_bss_3ECF0)->f14);
    }
    fn_1_C325C(self);
}
}
