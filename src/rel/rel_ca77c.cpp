// REL unit .text 0xCA77C..0xCA83C (weapons: crate spawn helper).
//
// fn_1_CA77C returns one of two rodata floats depending on whether the
// global at lbl_1_bss_36DB4 yields a non-null object from fn_1_D8A7C.
// fn_1_CA7C4 checks the self float at +0x78 against the rodata threshold and
// three counters of the argument object (+0xA0, +0x90, +0x94); when all pass
// it calls fn_1_57B2C(arg, 1) and sets the byte at self+0x60.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0ca638.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;

extern "C" {
void* fn_1_D8A7C(void* p);
void fn_1_57B2C(void* p, int a);

extern void* lbl_1_bss_36DB4;
extern float lbl_1_rodata_154B8;
extern float lbl_1_rodata_154C8;

float fn_1_CA77C() {
    if (fn_1_D8A7C(lbl_1_bss_36DB4) != 0)
        return lbl_1_rodata_154C8;
    return lbl_1_rodata_154B8;
}

void fn_1_CA7C4(void* self, void* arg) {
    float limit = lbl_1_rodata_154B8;
    if (*(float*)((char*)self + 0x78) < limit)
        return;
    if (*(int*)((char*)arg + 0xA0) > 0)
        return;
    if (*(int*)((char*)arg + 0x90) > 0)
        return;
    if (*(int*)((char*)arg + 0x94) <= 0) {
        fn_1_57B2C(arg, 1);
        *(u8*)((char*)self + 0x60) = 1;
    }
}
}
