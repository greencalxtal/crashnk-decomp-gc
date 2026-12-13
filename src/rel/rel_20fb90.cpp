// REL unit .text 0x20FB90..0x20FCB8: meta field setup (fn_1_20FB90) and
// the lazy pooled value accessor fn_1_20FC5C (fn_80054328 over the
// lbl_1_data_2F010 name table). Verified against the retail
// disassembly; fields body shape as in rel_1df384.cpp.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores and
// arguments; GC/2.7 rematerialises the string-table base in the fields
// function (the fields-init class of rows).

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct Glob {
    u8 pad00[0x34];
    void* at34;
};

extern "C" {
void* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void* fn_800575B0(void* p);
void* fn_80054328(const char* a, const char* b, const char* c, s32 n);
extern void* lbl_1_bss_5D3D8;
extern void* lbl_1_bss_5D3F0;
extern void* lbl_1_bss_5D430;
extern Glob* lbl_802329D0;
extern char lbl_1_data_2F010[];
}

extern "C" void fn_1_20FB90() {
    void* meta = lbl_1_bss_5D3D8;
    char* base = lbl_1_data_2F010;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x204, 1);
    u8* f0 = (u8*)fn_80056674(meta, idx);
    if (lbl_1_bss_5D430 == 0)
        lbl_1_bss_5D430 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f0 + 0x38) = lbl_1_bss_5D430;
    *(u8*)(f0 + 0x34) = 1;
    fn_80056738(meta, base + 0x214, base + 0x218, base + 0x21C, idx);
}

extern "C" void* fn_1_20FC5C() {
    if (lbl_1_bss_5D3F0 == 0)
        lbl_1_bss_5D3F0 = fn_80054328(lbl_1_data_2F010 + 0x320, lbl_1_data_2F010 + 0x2F0, lbl_1_data_2F010 + 0x308, 6);
    return lbl_1_bss_5D3F0;
}
