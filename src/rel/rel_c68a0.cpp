// REL unit .text 0xC68A0..0xC696C (weapons: lazy inner object).
//
// With no inner object yet, creates one of three kinds (by the +0x40 value of
// the object at +8) from the pool at lbl_1_bss_16CB0 into +0x14, then runs the
// base update at fn_1_C325C.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c68a0.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct Sub {
    unsigned char pad0[0x40];
    int unk40;        // 0x40
};

struct Obj {
    unsigned char pad0[8];
    Sub* unk8;        // 0x08
    unsigned char padC[0x14 - 0xC];
    void* unk14;      // 0x14
};

extern "C" {
extern char lbl_1_bss_16CB0;
extern char lbl_1_data_11858;
void* fn_1_68E30(void* pool, void* desc, int a);
void fn_1_C325C(void* self);

void fn_1_C68A0(Obj* self) {
    Sub* sub = self->unk8;

    if (self->unk14 == 0) {
        switch (sub->unk40) {
        case 0:
            self->unk14 = fn_1_68E30(*(void**)&lbl_1_bss_16CB0, &lbl_1_data_11858, 1);
            break;
        case 1:
            self->unk14 = fn_1_68E30(*(void**)&lbl_1_bss_16CB0, (char*)&lbl_1_data_11858 + 8, 1);
            break;
        case 2:
            self->unk14 = fn_1_68E30(*(void**)&lbl_1_bss_16CB0, (char*)&lbl_1_data_11858 + 0x10, 1);
            break;
        }
    }
    fn_1_C325C(self);
}
}
