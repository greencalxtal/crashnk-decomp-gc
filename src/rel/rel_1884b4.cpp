// REL unit .text 0x1884B4..0x188580 (fn_1_1884B4): meta field setup.
// Registers 1 field(s) from the string table at lbl_1_data_20160 (+0x2fc),
// stores the lazily built pooled value at +0x38 and 1 at +0x34 of each
// field record, and names them from +0x300/+0x304/+0x308. Same shape as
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
extern void* lbl_1_bss_4A034;
extern u32 lbl_1_bss_4A03C;
extern Glob* lbl_802329D0;
extern char lbl_1_data_20160[];

void fn_1_1884B4() {
    void* meta = lbl_1_bss_4A034;
    char* base = lbl_1_data_20160;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x2fc, 1);
    u8* field = fn_80056674(meta, idx);
    if (lbl_1_bss_4A03C == 0)
        lbl_1_bss_4A03C = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(field + 0x38) = lbl_1_bss_4A03C;
    *(u8*)(field + 0x34) = 1;
    fn_80056738(meta, base + 0x300, base + 0x304, base + 0x308, idx);
}
}
