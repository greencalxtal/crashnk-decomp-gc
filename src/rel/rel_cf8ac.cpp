// REL unit .text 0xCF8AC..0xCF918 (weapons): item state copy.
// Carved from the tail of auto/tu_0cf234.cpp.
//
// fn_1_CF8AC copies the fields of the source item (r4) into the destination
// item (r3): the position triple, four floats at +0x84, the two words at
// +0x3C/+0x40, the two bytes at +0xA8/+0xA9, the word at +0xAC and the byte at
// +0xB4. Straight loads and stores, no calls.
//
// Reconstructed from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_0cf234.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef float f32;

extern "C" void fn_1_CF8AC(u8* dst, u8* src) {
    *(u32*)(dst + 0xC) = *(u32*)(src + 0x10);
    *(u32*)(dst + 0x10) = *(u32*)(src + 0x14);
    *(u32*)(dst + 0x14) = *(u32*)(src + 0x18);
    *(f32*)(dst + 0x28) = *(f32*)(src + 0x84);
    *(f32*)(dst + 0x2C) = *(f32*)(src + 0x88);
    *(f32*)(dst + 0x30) = *(f32*)(src + 0x8C);
    *(f32*)(dst + 0x34) = *(f32*)(src + 0x90);
    *(u32*)(dst + 0x24) = *(u32*)(src + 0x40);
    *(u32*)(dst + 0x20) = *(u32*)(src + 0x3C);
    *(u8*)(dst + 0x38) = *(u8*)(src + 0xA8);
    *(u8*)(dst + 0x39) = *(u8*)(src + 0xA9);
    *(u32*)(dst + 0x3C) = *(u32*)(src + 0xAC);
    *(u8*)(dst + 0x40) = *(u8*)(src + 0xB4);
}
