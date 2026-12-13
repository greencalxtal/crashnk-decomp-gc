// REL unit .text 0x1BBC40..0x1BBC54 (fn_1_1BBC40): stores the argument into
// the global at lbl_1_bss_4EB0C and clears the word at arg+0x10.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;

extern "C" {
extern void* lbl_1_bss_4EB0C;
}

struct Obj {
    u8 pad0[0x10];
    u32 f10;  // 0x10
};

extern "C" void fn_1_1BBC40(Obj* arg0) {
    lbl_1_bss_4EB0C = arg0;
    arg0->f10 = 0;
}
