// REL unit .text 0x20F50C (fn_1_20F50C): meta field setup.
// Generated from the retail call/store sequence; body shape as in rel_1df384.cpp.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls and arguments;
// GC/2.7 rematerialises the string-table base where retail holds it in a
// callee-saved register (the fields-init class of rows).

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef signed short s16;
typedef float f32;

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
void fn_8006D7D4();
void fn_80045CE0();
void fn_80045A94(void* field, s32 value);
void fn_8003A1D4(void* field, f32 value);
void fn_80071A18(void* field, s32 value);
void fn_8001F2FC(void* field, s32 n);
void fn_80031D30(void* field, const char* name);
void fn_80069550(void* field, const char* name);
void fn_800AD3B4(void* field, f32* vec);
void fn_80056B24(void* callback);
extern void* lbl_1_bss_5D3C0;
extern Glob* lbl_802329D0;
extern char lbl_1_data_2F010[];
extern void* lbl_1_bss_5D398;
extern f32 lbl_1_rodata_176E0;
}

extern "C" void fn_1_20F50C() {
    void* meta = lbl_1_bss_5D3C0;
    char* base = lbl_1_data_2F010;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x170, 4);
    u8* f0 = (u8*)fn_80056674(meta, idx);
    *(u16*)(f0 + 0x14) = 4;
    fn_8003A1D4(fn_80056674(meta, idx + 1), lbl_1_rodata_176E0);
    fn_8003A1D4(fn_80056674(meta, idx + 2), lbl_1_rodata_176E0);
    u8* f3 = (u8*)fn_80056674(meta, idx + 3);
    if (lbl_1_bss_5D398 == 0)
        lbl_1_bss_5D398 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f3 + 0x38) = lbl_1_bss_5D398;
    fn_80056738(meta, base + 0x1A0, base + 0x1B0, base + 0x1C0, idx);
}
