// REL unit .text 0x19C0EC..0x19C210 (fn_1_19C0EC): meta field setup.
// Registers fields from the string table at lbl_1_data_23188; same calls,
// arguments and stores as retail (fields-init class).
//
// EQUIVALENT (fields-init class): GC/2.7 rematerialises the string-table
// base and rotates meta/base/index registers vs retail; see
// rel_17b5c0 in docs/EQUIVALENT.md.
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
u8* fn_80056674(void* meta, s32 idx);
void* fn_800575B0(void* p);
void fn_80045A94(void* field, s32 value);
void fn_80031D30(void* field, const char* name);
void fn_8003A1D4(void* field, float value);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
void fn_1_19BC50();
extern void* lbl_1_bss_4AACC;
extern Glob* lbl_802329D0;
extern u32 lbl_80242130;
extern float lbl_1_rodata_17080;
extern char lbl_1_data_23188[];

void fn_1_19C0EC() {
    void* meta = lbl_1_bss_4AACC;
    char* base = lbl_1_data_23188;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x6EC, 0x15);
    u8* f0 = (u8*)fn_80056674(meta, idx);
    fn_80031D30(f0, base + 0x998);
    *(void**)(f0 + 0x34) = (void*)fn_1_19BC50;
    fn_80045A94(fn_80056674(meta, idx + 4), -0x7BA);
    fn_8003A1D4(fn_80056674(meta, idx + 5), lbl_1_rodata_17080);
    *(u16*)((fn_80056674(meta, idx + 0xF)) + 0x14) = 8;
    u8* f1 = (u8*)fn_80056674(meta, idx + 0x14);
    if (lbl_80242130 == 0)
        lbl_80242130 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f1 + 0x38) =  lbl_80242130;
    fn_80056738(meta, base + 0x89C, base + 0x8F0, base + 0x944, idx);
}
}  // extern "C"
