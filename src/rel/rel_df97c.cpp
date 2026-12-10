// REL unit .text 0xDF97C..0xDFAA8 (weapons: lazy inner object by kind).
//
// With no inner object yet, allocates one of three descriptors from
// lbl_1_data_124D0 by the +0x90 kind; otherwise configures the existing one
// (0xF8-path) and updates the 0x114 float for two states.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0df97c.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

struct Sub {
    unsigned char pad0[0x40];
    u8 unk40;         // 0x40
    unsigned char pad41[0x90 - 0x41];
    int unk90;        // 0x90
};

struct Inner {
    unsigned char pad0[0x1E];
    u8 unk1E;         // 0x1E
    unsigned char pad1F[0x114 - 0x1F];
    float f114;       // 0x114
};

struct Obj {
    unsigned char pad0[8];
    Sub* unk8;        // 0x08
    unsigned char padC[0x14 - 0xC];
    Inner* unk14;     // 0x14
};

extern "C" {
extern char lbl_1_bss_16CB0;
extern char lbl_1_data_124D0;
extern float lbl_1_rodata_157E0;
extern float lbl_1_rodata_157E4;
void* fn_1_68E30(void* pool, void* desc, int a);
void fn_1_6C160(void* p, int a, int b);
void fn_1_CFA64(void* self);

void fn_1_DF97C(Obj* self) {
    Sub* o = self->unk8;
    Inner* p = self->unk14;

    if (p == 0) {
        switch (o->unk90) {
        case 1:
            self->unk14 = (Inner*)fn_1_68E30(*(void**)&lbl_1_bss_16CB0, (char*)&lbl_1_data_124D0 + 4, 0);
            return;
        case 2:
            self->unk14 = (Inner*)fn_1_68E30(*(void**)&lbl_1_bss_16CB0, (char*)&lbl_1_data_124D0 + 0x18, 0);
            return;
        case 3:
            self->unk14 = (Inner*)fn_1_68E30(*(void**)&lbl_1_bss_16CB0, (char*)&lbl_1_data_124D0 + 0x2C, 0);
            return;
        default:
            return;
        }
    }
    if (o->unk40 == 0) {
        fn_1_6C160(p, 2, 0);
        (*(Inner**)self->unk14)->f114 = lbl_1_rodata_157E0;
    } else {
        if (p->unk1E == 2)
            (*(Inner**)p)->f114 = lbl_1_rodata_157E4;
        fn_1_6C160(self->unk14, 0, 0);
    }
    fn_1_CFA64(self);
}
}
