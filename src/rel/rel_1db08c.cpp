// REL unit .text 0x1DB08C..0x1DB148 (fn_1_1DB08C): meta field setup (the
// fields init passed to fn_80057240 by fn_1_1DAED4). Registers six fields
// from the string table at lbl_1_data_281E8 (+68), sets the -1 default pair
// on fields n and n+1 through fn_80048270, the -1 value on field n+4 through
// fn_80045A94, and names fields from +172/+196/+220.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls and arguments;
// GC/2.7 rematerialises the string-table base at each use where retail
// holds it in r31 (the fields-init class of rows).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed long s32;

extern "C" {
s32 fn_80056B18(void* meta, const char* name);
void fn_800566BC(void* meta, const char* name, int n);
void* fn_80056674(void* meta, s32 idx);
void fn_80048270(void* field, s32 unused, s32 a, s32 b);
void fn_80045A94(void* field, s32 value);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
extern void* lbl_1_bss_53BAC;
extern char lbl_1_data_281E8[];

void fn_1_1DB08C() {
    void* meta = lbl_1_bss_53BAC;
    char* base = lbl_1_data_281E8;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 68, 6);
    fn_80048270(fn_80056674(meta, idx), 0, -1, -1);
    fn_80048270(fn_80056674(meta, idx + 1), 0, -1, -1);
    fn_80045A94(fn_80056674(meta, idx + 4), -1);
    fn_80056738(meta, base + 172, base + 196, base + 220, idx);
}
}
