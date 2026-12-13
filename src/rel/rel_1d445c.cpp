// REL unit .text 0x1D445C..0x1D446C (from tu_1d445c).
//
// fn_1_1D445C(self): *(u8*)(self+0x18B4) = 1; return 1.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed int s32;

extern "C" s32 fn_1_1D445C(void* self) {
    *(u8*)((char*)self + 0x18B4) = 1;
    return 1;
}
