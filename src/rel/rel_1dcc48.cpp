// REL unit .text 0x1DCC48..0x1DCE4C (fn_1_1DCC48): meta field setup (the
// fields init passed to fn_80057240 by vvWRippleStorage_getMetaObject).
// Registers thirteen fields from the string table at lbl_1_data_28680 (+28),
// sets the float default on fields n..n+6 and n+12, the lazily built
// lbl_80233B44 value on n+8, kind/flag words on n+9/n+10, the pooled
// lbl_1_bss_58950 value on n+11, and names fields from +240/+292/+344.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;

struct Glob {
    u8 pad00[0x34];
    void* at34;  // 0x34
};

extern "C" {
s32 fn_80056B18(void* meta, const char* name);
void fn_800566BC(void* meta, const char* name, int n);
void* fn_80056674(void* meta, s32 idx);
void fn_8003A1D4(void* field, float value);
void* fn_800575B0(void* p);
void fn_8006D7D4();
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
extern void* lbl_1_bss_549F8;
extern void* lbl_1_bss_58950;
extern Glob* lbl_802329D0;
extern u32 lbl_80233B44;
extern float lbl_1_rodata_17310;
extern char lbl_1_data_28680[];

void fn_1_1DCC48() {
    void* meta = lbl_1_bss_549F8;
    char* base = lbl_1_data_28680;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 28, 13);
    fn_8003A1D4(fn_80056674(meta, idx), lbl_1_rodata_17310);
    fn_8003A1D4(fn_80056674(meta, idx + 1), lbl_1_rodata_17310);
    fn_8003A1D4(fn_80056674(meta, idx + 2), lbl_1_rodata_17310);
    fn_8003A1D4(fn_80056674(meta, idx + 3), lbl_1_rodata_17310);
    fn_8003A1D4(fn_80056674(meta, idx + 4), lbl_1_rodata_17310);
    fn_8003A1D4(fn_80056674(meta, idx + 5), lbl_1_rodata_17310);
    fn_8003A1D4(fn_80056674(meta, idx + 6), lbl_1_rodata_17310);
    u8* field8 = (u8*)fn_80056674(meta, idx + 8);
    if (lbl_80233B44 == 0)
        fn_8006D7D4();
    *(u32*)(field8 + 0x3C) = lbl_80233B44;
    u8* field9 = (u8*)fn_80056674(meta, idx + 9);
    *(u16*)(field9 + 20) = 8;
    *(u8*)(field9 + 38) = 0;
    u8* field10 = (u8*)fn_80056674(meta, idx + 10);
    *(u16*)(field10 + 20) = 8;
    *(u8*)(field10 + 38) = 0;
    u8* field11 = (u8*)fn_80056674(meta, idx + 11);
    if (lbl_1_bss_58950 == 0)
        lbl_1_bss_58950 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(field11 + 0x38) = lbl_1_bss_58950;
    *(u8*)(field11 + 0x3C) = 0;
    u8* field12 = (u8*)fn_80056674(meta, idx + 12);
    fn_8003A1D4(field12, lbl_1_rodata_17310);
    *(u8*)(field12 + 38) = 0;
    fn_80056738(meta, base + 240, base + 292, base + 344, idx);
}
}
