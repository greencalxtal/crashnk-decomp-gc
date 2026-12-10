// REL unit .text 0xC4FA0..0xC50CC (weapons: lazy resource creation).
//
// When the handle at +0x14 is empty and the type id at +8/+0x40 is nonzero,
// creates a named resource through fn_1_68E30 (name table lbl_1_data_11700
// plus 20 bytes per type), configures it with fn_1_6C160 and finally runs
// fn_1_C325C on the object.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c4fa0.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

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
extern char lbl_1_data_11700[];
extern void* lbl_1_bss_16CB0;
void* fn_1_68E30(void* pool, char* name, int a);
void fn_1_6C160(void* resource, int a, int b);
void fn_1_C325C(void* self);

void fn_1_C4FA0(Obj* self) {
    if (self->unk14 == 0) {
        int type = self->unk8->unk40;
        if (type != 0) {
            switch (type) {
            case 1:
                self->unk14 = fn_1_68E30(lbl_1_bss_16CB0, lbl_1_data_11700, 0);
                break;
            case 2:
                self->unk14 = fn_1_68E30(lbl_1_bss_16CB0, lbl_1_data_11700 + 20, 0);
                break;
            case 3:
                self->unk14 = fn_1_68E30(lbl_1_bss_16CB0, lbl_1_data_11700 + 40, 0);
                break;
            case 4:
                self->unk14 = fn_1_68E30(lbl_1_bss_16CB0, lbl_1_data_11700 + 60, 0);
                break;
            case 5:
                self->unk14 = fn_1_68E30(lbl_1_bss_16CB0, lbl_1_data_11700 + 80, 0);
                break;
            default:
                break;
            }
            fn_1_6C160(self->unk14, 9, 0);
        }
    }
    fn_1_C325C(self);
}
}
