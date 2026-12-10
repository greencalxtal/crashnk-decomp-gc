// REL unit .text 0x8F94..0x901C (carved from auto/tu_008d54).
//
// Selects one of 0x80-entry slots: stores the index in lbl_1_data_1B38 and
// clears four parallel 0x80-word arrays at lbl_1_bss_F18 + 0x08/0x608/0xC08/
// 0x1208, offset by index * 0x200.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_008d54.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

extern "C" {
extern u8 lbl_1_bss_F18[];
extern u32 lbl_1_data_1B38;

void fn_1_8F94(u32 index) {
    u32* a;
    u32* b;
    u32* c;
    u32* d;
    u32 offset;

    lbl_1_data_1B38 = index;
    offset = index << 9;
    a = (u32*)(lbl_1_bss_F18 + 0x08 + offset);
    b = (u32*)(lbl_1_bss_F18 + 0x608 + offset);
    c = (u32*)(lbl_1_bss_F18 + 0xC08 + offset);
    d = (u32*)(lbl_1_bss_F18 + 0x1208 + offset);
    for (u32 i = 0; i < 0x80; i++) {
        a[i] = 0;
        b[i] = 0;
        c[i] = 0;
        d[i] = 0;
    }
}
}
