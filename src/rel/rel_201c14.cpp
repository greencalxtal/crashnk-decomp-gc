// REL unit .text 0x201C14 (fn_1_X00201C14): meta field setup.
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
extern void* lbl_1_bss_5B998;
extern Glob* lbl_802329D0;
extern char lbl_1_data_2D460[];
extern void* lbl_80233B44;
extern f32 lbl_1_rodata_175D0;
extern f32 lbl_1_rodata_175D4;
extern f32 lbl_1_rodata_175D8;
}

extern "C" void fn_1_X00201C14() {
    void* meta = lbl_1_bss_5B998;
    char* base = lbl_1_data_2D460;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x10, 0x13);
    u8* f2 = (u8*)fn_80056674(meta, idx + 2);
    if (lbl_80233B44 == 0)
        fn_8006D7D4();
    *(void**)(f2 + 0x3C) = lbl_80233B44;
    fn_80045A94(fn_80056674(meta, idx + 3), -1);
    u8* f4 = (u8*)fn_80056674(meta, idx + 4);
    *(u16*)(f4 + 0x14) = 4;
    *(u8*)(f4 + 0x26) = 0;
    *(u8*)(f4 + 0x28) = 4;
    fn_80045A94(fn_80056674(meta, idx + 7), -1);
    fn_8003A1D4(fn_80056674(meta, idx + 8), lbl_1_rodata_175D0);
    fn_8003A1D4(fn_80056674(meta, idx + 9), lbl_1_rodata_175D4);
    f32 vec[2];
    vec[0] = lbl_1_rodata_175D8;
    vec[1] = lbl_1_rodata_175D8;
    fn_800AD3B4(fn_80056674(meta, idx + 0xA), vec);
    vec[0] = lbl_1_rodata_175D8;
    vec[1] = lbl_1_rodata_175D0;
    fn_800AD3B4(fn_80056674(meta, idx + 0xB), vec);
    vec[0] = lbl_1_rodata_175D8;
    vec[1] = lbl_1_rodata_175D0;
    fn_800AD3B4(fn_80056674(meta, idx + 0xC), vec);
    vec[0] = lbl_1_rodata_175D8;
    vec[1] = lbl_1_rodata_175D0;
    fn_800AD3B4(fn_80056674(meta, idx + 0xD), vec);
    u8* fF = (u8*)fn_80056674(meta, idx + 0xF);
    *(u8*)(fF + 0x26) = 0;
    u8* f10 = (u8*)fn_80056674(meta, idx + 0x10);
    *(u8*)(f10 + 0x26) = 0;
    u8* f11 = (u8*)fn_80056674(meta, idx + 0x11);
    *(u8*)(f11 + 0x26) = 0;
    u8* f12 = (u8*)fn_80056674(meta, idx + 0x12);
    *(u8*)(f12 + 0x26) = 0;
    fn_80056738(meta, base + 0x124, base + 0x170, base + 0x1BC, idx);
}
