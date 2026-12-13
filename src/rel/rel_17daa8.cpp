// REL unit .text 0x17DAA8..0x17DB04 (fn_1_17DAA8): lazily builds the
// pooled value at lbl_1_bss_4975C through fn_80054328 over the name
// table at lbl_1_data_1E678 (+0x330/+0x318/+0x324, count 3) and returns
// it. Same lazy-pooled shape as the fields-init units.
//
// EQUIVALENT: same calls and arguments; GC/2.7 rematerialises the
// name-table base per use (the fields-init class, cf. rel_1db8ec).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

extern "C" u32 fn_80054328(const char* a, const char* b, const char* c, int n);
extern u32 lbl_1_bss_4975C;
extern char lbl_1_data_1E678[];

extern "C" u32 fn_1_17DAA8() {
    char* base = lbl_1_data_1E678;
    if (lbl_1_bss_4975C == 0) {
        lbl_1_bss_4975C = fn_80054328(base + 0x330, base + 0x318, base + 0x324, 3);
    }
    return lbl_1_bss_4975C;
}
