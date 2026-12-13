// REL unit .text 0x17B5C0..0x17B68C (fn_1_17B5C0): meta field setup.
// Registers one field from the string table at lbl_1_data_1E400 (+0x2C),
// stores the lazily built lbl_80239990 value at +0x38 and 1 at +0x34 of the
// field record, and names it from +0x3C/+0x40/+0x44. Same shape as
// rel_1db8ec.cpp / rel_1dcc48.cpp.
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
extern void* lbl_1_bss_4929C;
extern Glob* lbl_802329D0;
extern u32 lbl_80239990;
extern char lbl_1_data_1E400[];

void fn_1_17B5C0() {
    void* meta = lbl_1_bss_4929C;
    char* base = lbl_1_data_1E400;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x2C, 1);
    u8* field = fn_80056674(meta, idx);
    if (lbl_80239990 == 0)
        lbl_80239990 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(field + 0x38) = lbl_80239990;
    *(u8*)(field + 0x34) = 1;
    fn_80056738(meta, base + 0x3C, base + 0x40, base + 0x44, idx);
}
}
