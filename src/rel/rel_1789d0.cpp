// REL unit .text 0x1789D0..0x178A00:
//   fn_1_1789D0 clears the word at +0 of the argument and copies the
//     halfword at lbl_1_data_1E2B0 into +4.
//   fn_1_1789E8 copies the first word and halfword at lbl_1_bss_490B8
//     into +0/+4 of the argument.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned short u16;
typedef unsigned long u32;

struct Pair {
    u32 f0;           // 0x00
    u16 f4;           // 0x04
};

extern u16 lbl_1_data_1E2B0;
extern Pair lbl_1_bss_490B8;

extern "C" void fn_1_1789D0(Pair* obj) {
    obj->f0 = 0;
    obj->f4 = lbl_1_data_1E2B0;
}

extern "C" void fn_1_1789E8(Pair* obj) {
    obj->f0 = lbl_1_bss_490B8.f0;
    obj->f4 = lbl_1_bss_490B8.f4;
}
