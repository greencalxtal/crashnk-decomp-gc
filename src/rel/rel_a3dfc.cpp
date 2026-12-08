// REL unit .text 0xA3DFC..0xA3E2C: static initializer, referenced from .ctors.
//
// Copies three DOL floats into the first three words of lbl_1_bss_23F48. It is
// written as a plain function plus an explicit .ctors entry so that it keeps
// its dtk symbol name (a compiler-generated initializer would be __sinit_*).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct Vec3 {
    float x;
    float y;
    float z;
};

extern "C" float lbl_80297380;
extern "C" float lbl_80297384;
extern "C" float lbl_80297388;
extern "C" Vec3 lbl_1_bss_23F48;

extern "C" void fn_1_A3DFC() {
    // two aliases of the destination are required: with one pointer mwcc fuses
    // the address into the first store (stfsu)
    Vec3* v;
    Vec3* last;
    last = (v = &lbl_1_bss_23F48);
    v->x = lbl_80297388;
    v->y = lbl_80297384;
    last->z = lbl_80297380;
}

__declspec(section ".ctors") extern void* const fn_1_A3DFC_ctor = (void*)fn_1_A3DFC;
