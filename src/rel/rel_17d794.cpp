// REL unit .text 0x17D794..0x17D848 (fn_1_17D794): meta field setup.
// Registers three fields from the string table at lbl_1_data_1E678 (+0x268),
// clears the byte at +0x26 of each field record, and names them from
// +0x2A0/+0x2AC/+0x2B8. Same shape as rel_1db8ec.cpp / rel_17c374.cpp.
//
// EQUIVALENT (fields-init class): GC/2.7 rematerialises the string-table
// base and rotates meta/base/index registers vs retail; same calls,
// arguments and stores (see rel_1db8ec in docs/EQUIVALENT.md).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;

extern "C" {
s32 fn_80056B18(void* meta, const char* name);
void fn_800566BC(void* meta, const char* name, int n);
u8* fn_80056674(void* meta, s32 idx);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
extern void* lbl_1_bss_49738;
extern char lbl_1_data_1E678[];

void fn_1_17D794() {
    void* meta = lbl_1_bss_49738;
    char* base = lbl_1_data_1E678;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x268, 3);
    u8* field = fn_80056674(meta, idx);
    *(u8*)(field + 0x26) = 0;
    u8* field1 = fn_80056674(meta, idx + 1);
    *(u8*)(field1 + 0x26) = 0;
    u8* field2 = fn_80056674(meta, idx + 2);
    *(u8*)(field2 + 0x26) = 0;
    fn_80056738(meta, base + 0x2A0, base + 0x2AC, base + 0x2B8, idx);
}
}
