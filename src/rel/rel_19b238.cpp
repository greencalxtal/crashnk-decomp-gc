// REL unit .text 0x19B238..0x19B48C (fn_1_19B238): meta field setup.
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
void fn_80060904(void* field, void* value);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
extern void* lbl_1_bss_4AA70;
extern Glob* lbl_802329D0;
extern u32 lbl_80242738;
extern u32 lbl_1_bss_4AB24;
extern char lbl_1_data_23188[];

void fn_1_19B238() {
    void* meta = lbl_1_bss_4AA70;
    char* base = lbl_1_data_23188;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x3D4, 0xF);
    *(u16*)((fn_80056674(meta, idx)) + 0x14) = 0xC;
    u8* f0 = (u8*)fn_80056674(meta, idx + 5);
    if (lbl_80242738 == 0)
        lbl_80242738 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f0 + 0x38) =  lbl_80242738;
    u8* f1 = (u8*)fn_80056674(meta, idx + 6);
    if (lbl_80242738 == 0)
        lbl_80242738 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f1 + 0x38) =  lbl_80242738;
    *(u32*)(f1 + 0x40) = 4;
    u8* f2 = (u8*)fn_80056674(meta, idx + 7);
    if (lbl_1_bss_4AB24 == 0)
        lbl_1_bss_4AB24 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f2 + 0x38) =  lbl_1_bss_4AB24;
    *(u32*)(f2 + 0x40) = 4;
    u8* f3 = (u8*)fn_80056674(meta, idx + 8);
    if (lbl_80242738 == 0)
        lbl_80242738 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f3 + 0x38) =  lbl_80242738;
    u8* f4 = (u8*)fn_80056674(meta, idx + 9);
    if (lbl_80242738 == 0)
        lbl_80242738 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f4 + 0x38) =  lbl_80242738;
    *(u16*)((fn_80056674(meta, idx + 0xA)) + 0x14) = 0x20;
    fn_80060904(fn_80056674(meta, idx + 0xD), 0);
    fn_80045A94(fn_80056674(meta, idx + 0xE), -0x7BA);
    fn_80056738(meta, base + 0x4E8, base + 0x524, base + 0x560, idx);
}
}  // extern "C"
