// REL unit .text 0x75AC4..0x75CD8 (auto/tu_075ac4, AI difficulty).
//
// fn_1_75AC4 and fn_1_75BA4 map the AI state of the global at lbl_1_bss_27C0
// to a small index. Both are jump tables in retail (jumptable_1_data_E5A0 and
// jumptable_1_data_E614, block addresses taken from the REL relocations); the
// block for each table entry is a constant return or a second compare on the
// field at +0x58. Written here as the same mapping with range tests.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed int s32;
typedef unsigned int u32;

extern "C" {
extern void* lbl_1_bss_27C0;

s32 fn_1_75AC4() {
    u32* g = (u32*)lbl_1_bss_27C0;
    u32 st = g[0x50 / 4];
    if (st > 0x1C) return -1;
    if (st >= 20) return (s32)st - 8;   // table 20..28 -> 12..20
    if (st >= 14) return -1;            // 14..19 -> default
    if (st >= 2) return (s32)st - 2;    // table 2..13 -> 0..11
    return -1;                          // 0, 1 -> default
}

s32 fn_1_75BA4() {
    s32* g = (s32*)lbl_1_bss_27C0;
    u32 st = (u32)g[0x54 / 4];
    s32 v = g[0x58 / 4];
    if (st > 7) return -1;
    switch (st) {
    case 0:                             // v 1..5 -> 0..4
        return (v >= 1 && v <= 5) ? v - 1 : -1;
    case 2:
        return (v == 0xB) ? 7 : 5;
    case 3:
        return 6;
    case 4:                             // v 0xC..0x11 -> 8..13
        return (v >= 0xC && v <= 0x11) ? v - 4 : -1;
    case 7:
        return 14;
    default:                            // 1, 5, 6
        return -1;
    }
}
}
