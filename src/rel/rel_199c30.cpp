// REL unit .text 0x199C30..0x199CFC (fn_1_199C30): meta field setup.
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
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
extern void* lbl_1_bss_4AA30;
extern Glob* lbl_802329D0;
extern u32 lbl_802408D8;
extern char lbl_1_data_23188[];

void fn_1_199C30() {
    void* meta = lbl_1_bss_4AA30;
    char* base = lbl_1_data_23188;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x1DC, 1);
    u8* f0 = (u8*)fn_80056674(meta, idx);
    if (lbl_802408D8 == 0)
        lbl_802408D8 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f0 + 0x38) =  lbl_802408D8;
    *(u8*)(f0 + 0x34) = 1;
    fn_80056738(meta, base + 0x1EC, base + 0x1F0, base + 0x1F4, idx);
}
}  // extern "C"
