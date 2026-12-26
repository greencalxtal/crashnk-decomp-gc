// REL unit .text 0x19889C..0x1988EC: accessor of the GUI aspect singleton and
// the helper that registers a component with it. Names are placeholders:
// only offsets, symbols and callees are verified from the retail code.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;
typedef signed int s32;

struct TwinRefObj {
    u32 vtable;   // 0x00
    s32 refs;     // 0x04
};

extern "C" TwinRefObj* lbl_1_bss_4A4EC;

extern "C" void* fn_800561D8(void* a, void* b);
extern "C" void fn_1_1989C0();

extern "C" TwinRefObj* fn_1_19889C() {
    return lbl_1_bss_4A4EC;
}

extern "C" void* fn_1_1988AC(void* p) {
    fn_1_1989C0();
    return fn_800561D8(lbl_1_bss_4A4EC, p);
}
