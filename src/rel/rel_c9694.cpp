// REL unit .text 0xC9694..0xC97B0 (weapons: update).
//
// When the byte at +0x40 of the object at +8 changes, stores it at +0x50,
// spawns the effect through fn_1_1031B8 (floats from lbl_1_rodata_154A0/
// 154A4) and refreshes the inner object.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c9694.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

struct Inner {
    unsigned char pad0[0x1C];
    void* unk1C;      // 0x1C
    unsigned char pad20[0xEC - 0x20];
    float fEC;        // 0xEC
    float fF0;        // 0xF0
    float fF4;        // 0xF4
    u8 unkF8;         // 0xF8
};

struct Sub {
    unsigned char pad0[0x40];
    u8 unk40;         // 0x40
};

struct Obj {
    unsigned char pad0[8];
    Sub* unk8;        // 0x08
    unsigned char padC[0x14 - 0xC];
    void* unk14;      // 0x14
    unsigned char pad18[0x50 - 0x18];
    u8 unk50;         // 0x50
};

extern "C" {
extern char lbl_1_bss_43CDC;
extern char lbl_1_data_11A48;
extern float lbl_1_rodata_154A0;
extern float lbl_1_rodata_154A4;
void fn_1_1031B8(void* pool, void* desc, int a, int b, int c, float f1, float f2);
void fn_1_184708(void* self, void* arg);
void fn_1_6C160(void* p, int a, int b);
void fn_1_C325C(void* self);

void fn_1_C9694(Obj* self) {
    Sub* s = self->unk8;
    u8 id = s->unk40;

    if (self->unk50 != id) {
        Inner* in;
        self->unk50 = id;
        fn_1_1031B8(*(void**)&lbl_1_bss_43CDC, &lbl_1_data_11A48, 0, 0, 0,
                    lbl_1_rodata_154A4, lbl_1_rodata_154A0);
        if (self->unk50 == 0) {
            in = *(Inner**)self->unk14;
            in->unkF8 = 1;
            in->fEC = lbl_1_rodata_154A0;
            in->fF0 = lbl_1_rodata_154A0;
            in->fF4 = lbl_1_rodata_154A0;
            fn_1_184708((void*)in->unk1C, in);
            fn_1_6C160(self->unk14, 3, 0);
        } else {
            in = *(Inner**)self->unk14;
            in->unkF8 = 1;
            in->fEC = lbl_1_rodata_154A0;
            in->fF0 = lbl_1_rodata_154A0;
            in->fF4 = lbl_1_rodata_154A0;
            fn_1_184708((void*)in->unk1C, in);
            fn_1_6C160(self->unk14, 0, 0);
        }
    }
    fn_1_C325C(self);
}
}
