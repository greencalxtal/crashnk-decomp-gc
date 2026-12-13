// REL unit .text 0x188148..0x188228 (fn_1_188148): meta field setup.
// Registers eight fields from the string table at lbl_1_data_20160 (+0x1FC),
// flags field n+5 through fn_8001F2FC, stores the lazily built
// lbl_80232AF8 value at +0x38 and 1 at +0x34 of field n+7, and names them
// from +0x280/+0x2A0/+0x2C0. Same shape as rel_1db8ec.cpp.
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
void fn_8001F2FC(void* field, s32 n);
void* fn_800575B0(void* p);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
extern void* lbl_1_bss_4A00C;
extern Glob* lbl_802329D0;
extern u32 lbl_80232AF8;
extern char lbl_1_data_20160[];

void fn_1_188148() {
    void* meta = lbl_1_bss_4A00C;
    char* base = lbl_1_data_20160;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x1FC, 8);
    fn_8001F2FC(fn_80056674(meta, idx + 5), 1);
    u8* field = fn_80056674(meta, idx + 7);
    if (lbl_80232AF8 == 0)
        lbl_80232AF8 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(field + 0x38) = lbl_80232AF8;
    *(u8*)(field + 0x34) = 1;
    fn_80056738(meta, base + 0x280, base + 0x2A0, base + 0x2C0, idx);
}
}
