// REL unit .text 0x1DEA68..0x1DEBE8 (fn_1_1DEA68): meta field setup (the
// fields init passed to fn_80057240 by vvAlphaController_getMetaObject).
// Registers six fields from the string table at lbl_1_data_28900 (+220),
// float default on n, pooled values on n+1 (flag byte 1) and n+3, a named
// fn_1_1DE614 handler on n+4, flag 1 on n+5, names fields from
// +340/+364/+388 and registers fn_1_1DEC08 with fn_80056B24.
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
void fn_80031D30(void* field, const char* name);
void fn_8001F2FC(void* field, s32 n);
void* fn_800575B0(void* p);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
void fn_80056B24(void* callback);
void fn_1_1DE614();
void fn_1_1DEC08();
extern void* lbl_1_bss_55104;
extern void* lbl_1_bss_55120;
extern void* lbl_1_bss_55174;
extern Glob* lbl_802329D0;
extern float lbl_1_rodata_17328;
extern char lbl_1_data_28900[];

void fn_1_1DEA68() {
    void* meta = lbl_1_bss_55104;
    char* base = lbl_1_data_28900;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 220, 6);
    fn_8003A1D4(fn_80056674(meta, idx), lbl_1_rodata_17328);
    u8* f1 = (u8*)fn_80056674(meta, idx + 1);
    if (lbl_1_bss_55120 == 0)
        lbl_1_bss_55120 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f1 + 0x38) = lbl_1_bss_55120;
    *(u8*)(f1 + 0x34) = 1;
    u8* f3 = (u8*)fn_80056674(meta, idx + 3);
    if (lbl_1_bss_55174 == 0)
        lbl_1_bss_55174 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f3 + 0x38) = lbl_1_bss_55174;
    u8* f4 = (u8*)fn_80056674(meta, idx + 4);
    fn_80031D30(f4, base + 412);
    *(void**)(f4 + 0x34) = (void*)fn_1_1DE614;
    u8* f5 = (u8*)fn_80056674(meta, idx + 5);
    fn_8001F2FC(f5, 1);
    *(u8*)(f5 + 38) = 0;
    fn_80056738(meta, base + 340, base + 364, base + 388, idx);
    fn_80056B24((void*)fn_1_1DEC08);
}
}
