// REL unit .text 0x1D4668..0x1D4698 (inside auto/tu_1d4598): arena allocate.
//
// The arena state is lbl_1_bss_52990: +0x14 base, +0x18 used, +0x20
// alignment. Retail aligns `arg` up to the alignment, advances `used` and
// returns the old top:
//
//     align = *(int*)(base+0x20);
//     old = *(int*)(base+0x18);
//     *(int*)(base+0x18) = old + ((arg + align) & ~align);
//     return *(int*)(base+0x14) + old;
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_bss_52990[];

int fn_1_1D4668(int arg);
}

int fn_1_1D4668(int arg) {
    char* base = lbl_1_bss_52990;
    int align = *(int*)(base + 0x20);
    int old = *(int*)(base + 0x18);
    *(int*)(base + 0x18) = old + ((arg + align) & ~align);
    return *(int*)(base + 0x14) + old;
}
