// REL unit .text 0x1776D0..0x17771C (fn_1_1776D0): stores the second
// argument at +0 of the first, registers the pair of sub-objects at
// +0x18/+0x1C with fn_1_177CB8 alongside the pointer held in
// lbl_1_bss_49064 offset by 0x1C, and returns the first argument.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;

struct Obj {
    s32 f00;          // 0x00
    u8 pad04[0x18 - 0x04];
};

extern "C" void fn_1_177CB8(int zero, void* a, void* b, void* c);
extern void* lbl_1_bss_49064;

extern "C" Obj* fn_1_1776D0(Obj* obj, s32 value) {
    obj->f00 = value;
    fn_1_177CB8(0x10, (char*)lbl_1_bss_49064 + 0x1C, (char*)obj + 0x18, (char*)obj + 0x1C);
    return obj;
}
