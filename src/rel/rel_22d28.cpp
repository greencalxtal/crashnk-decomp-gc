// REL unit .text 0x22D28..0x22E34 (carved from auto/tu_022078).
//
// fn_1_22D28 is a constructor taking self and returning it: it installs the
// two vtables (lbl_1_data_328C then lbl_1_data_3254), clears +0x158, builds
// the sub-objects at +0x159 (fn_1_23C98) and +0x15C (fn_1_23F8C), runs the
// two SDK/engine initialisers fn_8017456C and fn_80082A2C, then fills four
// 0x54-byte slots: id -1 at +0x44, a flag at +0x48 set when SIProbe(i) is
// 0x800, and the float at lbl_1_rodata_14088 at +0x54.
//
// Reconstructed from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_022078.s); every call's arguments were
// traced in the asm. Names are local placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

struct Obj {
    void** vt;        // 0x00
    char pad04[0x154];
    u8 field158;      // 0x158
    char field159;    // 0x159
    u8 field15A;      // 0x15A
    char field15B;    // 0x15B
    char field15C[0x4]; // 0x15C
};

extern "C" {
extern char lbl_1_data_328C[];
extern char lbl_1_data_3254[];
extern float lbl_1_rodata_14088;

void fn_1_23C98(void* p);
void fn_1_23F8C(void* p);
void fn_8017456C(void);
void fn_80082A2C(void);
int SIProbe(int channel);

Obj* fn_1_22D28(Obj* self) {
    float f;
    int i;

    self->vt = (void**)lbl_1_data_328C;
    self->vt = (void**)lbl_1_data_3254;
    self->field158 = 0;
    fn_1_23C98(&self->field159);
    self->field15A = 0;
    fn_1_23F8C(self->field15C);
    fn_8017456C();
    fn_80082A2C();

    f = lbl_1_rodata_14088;
    for (i = 0; i < 4; i++) {
        int probe;
        *(int*)((char*)self + i * 0x54 + 0x44) = -1;
        probe = SIProbe(i);
        *(int*)((char*)self + i * 0x54 + 0x48) = (probe == 0x800) ? 1 : 0;
        *(float*)((char*)self + i * 0x54 + 0x54) = f;
    }
    return self;
}
} // extern "C"
