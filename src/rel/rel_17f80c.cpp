// REL unit .text 0x17F80C..0x17F92C (fn_1_17F80C): meta field setup.
// Registers 2 field(s) from the string table at lbl_1_data_1E678 (+0x8a4),
// stores the lazily built pooled value at +0x38 and 1 at +0x34 of each
// field record, and names them from +0x8cc/+0x8d4/+0x8dc. Same shape as
// rel_1db8ec.cpp.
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
typedef unsigned long u32;
typedef signed long s32;

struct Glob {
    u8 pad00[0x34];
    void* at34;  // 0x34
};

extern "C" {
s32 fn_80056B18(void* meta, const char* name);
void fn_800566BC(void* meta, const char* name, int n);
u8* fn_80056674(void* meta, s32 idx);
void* fn_800575B0(void* p);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
extern void* lbl_1_bss_49810;
extern u32 lbl_1_bss_4981C;
extern u32 lbl_80232AF0;
extern Glob* lbl_802329D0;
extern char lbl_1_data_1E678[];

void fn_1_17F80C() {
    void* meta = lbl_1_bss_49810;
    char* base = lbl_1_data_1E678;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x8a4, 2);
    u8* field = fn_80056674(meta, idx);
    if (lbl_1_bss_4981C == 0)
        lbl_1_bss_4981C = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(field + 0x38) = lbl_1_bss_4981C;
    *(u8*)(field + 0x34) = 1;
    u8* field1 = fn_80056674(meta, idx + 1);
    if (lbl_80232AF0 == 0)
        lbl_80232AF0 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(field1 + 0x38) = lbl_80232AF0;
    *(u8*)(field1 + 0x34) = 1;
    fn_80056738(meta, base + 0x8cc, base + 0x8d4, base + 0x8dc, idx);
}
}
