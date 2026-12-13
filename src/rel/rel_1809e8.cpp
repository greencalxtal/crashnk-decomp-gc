// REL unit .text 0x1809E8..0x180C88 (fn_1_1809E8): meta field setup.
// Registers seven fields from the string table at lbl_1_data_1E678
// (+0xA44), storing each one's lazily built pooled value at +0x38 of
// its field record (n+3 and n+6 also set the byte at +0x34 to 1; n+6
// also clears the byte at +0x26), and names them from
// +0xAD8/+0xAF4/+0xB10. Pooled globals in order: lbl_8023EBC8,
// lbl_8023E6B0, lbl_80241C20, lbl_80232AF8, lbl_1_bss_4971C,
// lbl_8023E780, lbl_80232B18. Same shape as rel_1db8ec.cpp.
//
// EQUIVALENT (fields-init class): GC/2.7 rematerialises the string-table
// base vs retail; same calls and stores.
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
extern void* lbl_1_bss_49844;
extern void* lbl_1_bss_4971C;
extern Glob* lbl_802329D0;
extern u32 lbl_80232AF8;
extern u32 lbl_80232B18;
extern u32 lbl_8023E6B0;
extern u32 lbl_8023E780;
extern u32 lbl_8023EBC8;
extern u32 lbl_80241C20;
extern char lbl_1_data_1E678[];

void fn_1_1809E8() {
    void* meta = lbl_1_bss_49844;
    char* base = lbl_1_data_1E678;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0xA44, 7);
    u8* f0 = fn_80056674(meta, idx);
    if (lbl_8023EBC8 == 0)
        lbl_8023EBC8 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f0 + 0x38) = lbl_8023EBC8;
    u8* f1 = fn_80056674(meta, idx + 1);
    if (lbl_8023E6B0 == 0)
        lbl_8023E6B0 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f1 + 0x38) = lbl_8023E6B0;
    u8* f2 = fn_80056674(meta, idx + 2);
    if (lbl_80241C20 == 0)
        lbl_80241C20 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f2 + 0x38) = lbl_80241C20;
    u8* f3 = fn_80056674(meta, idx + 3);
    if (lbl_80232AF8 == 0)
        lbl_80232AF8 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f3 + 0x38) = lbl_80232AF8;
    *(u8*)(f3 + 0x34) = 1;
    u8* f4 = fn_80056674(meta, idx + 4);
    if (lbl_1_bss_4971C == 0)
        lbl_1_bss_4971C = fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f4 + 0x38) = (u32)lbl_1_bss_4971C;
    u8* f5 = fn_80056674(meta, idx + 5);
    if (lbl_8023E780 == 0)
        lbl_8023E780 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f5 + 0x38) = lbl_8023E780;
    u8* f6 = fn_80056674(meta, idx + 6);
    if (lbl_80232B18 == 0)
        lbl_80232B18 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f6 + 0x38) = lbl_80232B18;
    *(u8*)(f6 + 0x34) = 1;
    *(u8*)(f6 + 0x26) = 0;
    fn_80056738(meta, base + 0xAD8, base + 0xAF4, base + 0xB10, idx);
}
}
