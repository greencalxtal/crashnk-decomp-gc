// REL unit .text 0x1877AC..0x187824 (fn_1_1877AC): meta field setup.
// Registers four fields from the string table at lbl_1_data_20160 (+0x98)
// with no per-field stores, and names them from +0xD8/+0xE8/+0xF8.
// Same shape as rel_1db8ec.cpp.
//
// EQUIVALENT (fields-init class): GC/2.7 rematerialises the string-table
// base and rotates meta/base/index registers vs retail; same calls and
// arguments (see rel_1db8ec in docs/EQUIVALENT.md).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed long s32;

extern "C" {
s32 fn_80056B18(void* meta, const char* name);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
extern void* lbl_1_bss_49FD8;
extern char lbl_1_data_20160[];

void fn_1_1877AC() {
    void* meta = lbl_1_bss_49FD8;
    char* base = lbl_1_data_20160;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x98, 4);
    fn_80056738(meta, base + 0xD8, base + 0xE8, base + 0xF8, idx);
}
}
