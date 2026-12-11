// REL unit .text 0x1DB9B4..0x1DB9E8 (VV rendering: object reset).
//
// Type and member names are local placeholders: only offsets and call
// targets are verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef float f32;

struct Obj {
    u8 pad0[0x118];
    u32 unk118;     // 0x118
    f32 unk11C;     // 0x11C
};

extern "C" {
extern f32 lbl_1_rodata_172D0;
void fn_1_203E28(void* p, void* arg1);

void fn_1_1DB9B4(void* arg0, void* arg1) {
    *(u32*)((u8*)arg0 + 0x118) = 0;
    *(f32*)((u8*)arg0 + 0x11C) = lbl_1_rodata_172D0;
    fn_1_203E28(arg0, arg1);
}
}
