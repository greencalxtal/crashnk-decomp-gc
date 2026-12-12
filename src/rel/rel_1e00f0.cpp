// REL unit .text 0x1E00F0..0x1E0264 (fn_1_1E00F0): meta field setup (the
// fields init passed to fn_80057240 by vvAlphaInterpolator_getMetaObject).
// Registers six fields from the string table at lbl_1_data_28900 (+1044),
// names field n through fn_80031D30 (+1216) and stores the fn_1_1DFDD4
// handler at +0x34, pooled lbl_80232AB0 values (flag byte 1) on n+2/n+3,
// float defaults on n+4/n+5, and names fields from +1144/+1168/+1192.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls and arguments;
// GC/2.7 rematerialises the string-table base at each use where retail
// holds it in r31 (the fields-init class of rows).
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
void* fn_80056674(void* meta, s32 idx);
void fn_80031D30(void* field, const char* name);
void fn_8003A1D4(void* field, float value);
void* fn_800575B0(void* p);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
void fn_1_1DFDD4();
extern void* lbl_1_bss_55174;
extern Glob* lbl_802329D0;
extern u32 lbl_80232AB0;
extern float lbl_1_rodata_1732C;
extern float lbl_1_rodata_17330;
extern char lbl_1_data_28900[];

void fn_1_1E00F0() {
    void* meta = lbl_1_bss_55174;
    char* base = lbl_1_data_28900;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 1044, 6);
    u8* f0 = (u8*)fn_80056674(meta, idx);
    fn_80031D30(f0, base + 1216);
    *(void**)(f0 + 0x34) = (void*)fn_1_1DFDD4;
    u8* f2 = (u8*)fn_80056674(meta, idx + 2);
    if (lbl_80232AB0 == 0)
        lbl_80232AB0 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f2 + 0x38) = lbl_80232AB0;
    *(u8*)(f2 + 0x34) = 1;
    u8* f3 = (u8*)fn_80056674(meta, idx + 3);
    if (lbl_80232AB0 == 0)
        lbl_80232AB0 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f3 + 0x38) = lbl_80232AB0;
    *(u8*)(f3 + 0x34) = 1;
    fn_8003A1D4(fn_80056674(meta, idx + 4), lbl_1_rodata_1732C);
    fn_8003A1D4(fn_80056674(meta, idx + 5), lbl_1_rodata_17330);
    fn_80056738(meta, base + 1144, base + 1168, base + 1192, idx);
}
}
