// REL unit .text 0xC82EC..0xC8398 (weapons: update).
//
// While the float at +0x40 of the object at +8 is below the limit at +0x54 of
// the singleton at lbl_1_bss_3ECF0, refreshes the inner object's 0xF8 byte
// and 0xEC floats from lbl_1_rodata_15490 and scales it by the ratio of the
// two values; then runs the base update at fn_1_C325C.
//
// Names are local placeholders: only offsets and call targets are verified
// from build/GCNE7D/main_rel/asm/auto/tu_0c82ec.s.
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
    unsigned char pad44[0xEC - 0x44];
    float fEC;        // 0xEC
    float fF0;        // 0xF0
    float fF4;        // 0xF4
    u8 unkF8;         // 0xF8
};

struct Sub {
    unsigned char pad0[0x54];
    float f54;        // 0x54
};

struct Obj {
    unsigned char pad0[8];
    Inner* unk8;      // 0x08
    unsigned char padC[0x14 - 0xC];
    void* unk14;      // 0x14
};

extern "C" {
extern char lbl_1_bss_3ECF0;
extern float lbl_1_rodata_15490;
void fn_1_184708(void* self, void* arg);
void fn_1_6C5CC(void* p, float f);
void fn_1_C325C(void* self);

void fn_1_C82EC(Obj* self) {
    Inner* in = self->unk8;
    Sub* sub = *(Sub**)&lbl_1_bss_3ECF0;

    if (in->f40 < sub->f54) {
        Inner* inner = *(Inner**)self->unk14;
        float f = lbl_1_rodata_15490;
        inner->unkF8 = 1;
        inner->fEC = f;
        inner->fF0 = f;
        inner->fF4 = f;
        fn_1_184708((void*)inner->unk1C, inner);
        fn_1_6C5CC(self->unk14, in->f40 / (*(Sub**)&lbl_1_bss_3ECF0)->f54);
    }
    fn_1_C325C(self);
}
}
