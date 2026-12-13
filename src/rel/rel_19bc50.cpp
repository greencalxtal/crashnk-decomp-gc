// REL unit .text 0x19BC50..0x19BCAC (fn_1_19BC50): lazily builds and
// returns the pooled value in lbl_1_bss_4AAC8 through fn_80054328 over
// the string table at lbl_1_data_23188 (+0x6C4/+0x69C/+0x6B0, count 5).
// Same shape as fn_1_18CC30 in rel_18cb64.cpp.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;

extern "C" {
u32 fn_80054328(const char* a, const char* b, const char* c, int n);
extern u32 lbl_1_bss_4AAC8;
extern char lbl_1_data_23188[];

u32 fn_1_19BC50() {
    char* base = lbl_1_data_23188;
    if (lbl_1_bss_4AAC8 == 0)
        lbl_1_bss_4AAC8 = fn_80054328(base + 0x6C4, base + 0x69C, base + 0x6B0, 5);
    return lbl_1_bss_4AAC8;
}
}
