// REL unit .text 0x190A3C..0x190B0C (fn_1_190A3C): meta field setup.
// Registers fields from the string table at lbl_1_data_20160; same calls,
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
extern void* lbl_1_bss_4A1A0;
extern Glob* lbl_802329D0;
extern u32 lbl_1_bss_4A1A8;
extern char lbl_1_data_20160[];

void fn_1_190A3C() {
    void* meta = lbl_1_bss_4A1A0;
    char* base = lbl_1_data_20160;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0xA54, 1);
    u8* f0 = (u8*)fn_80056674(meta, idx);
    if (lbl_1_bss_4A1A8 == 0)
        lbl_1_bss_4A1A8 = (u32)fn_800575B0(lbl_802329D0->at34);
    *(u32*)(f0 + 0x38) =  lbl_1_bss_4A1A8;
    *(u32*)(f0 + 0x40) = 6;
    *(u8*)(f0 + 0x34) = 1;
    fn_80056738(meta, base + 0xA6C, base + 0xA70, base + 0xA74, idx);
}
}  // extern "C"
