// REL unit .text 0x209E20 (fn_1_209E20): meta field setup.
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
extern void* lbl_1_bss_5C5E4;
extern Glob* lbl_802329D0;
extern char lbl_1_data_2E230[];
extern void* lbl_802426B8;
extern void* lbl_80239490;
}

extern "C" void fn_1_209E20() {
    void* meta = lbl_1_bss_5C5E4;
    char* base = lbl_1_data_2E230;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0xEC, 6);
    u8* f0 = (u8*)fn_80056674(meta, idx);
    if (lbl_802426B8 == 0)
        lbl_802426B8 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f0 + 0x38) = lbl_802426B8;
    u8* f3 = (u8*)fn_80056674(meta, idx + 3);
    if (lbl_80239490 == 0)
        lbl_80239490 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f3 + 0x38) = lbl_80239490;
    *(u8*)(f3 + 0x34) = 1;
    u8* f4 = (u8*)fn_80056674(meta, idx + 4);
    if (lbl_80239490 == 0)
        lbl_80239490 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f4 + 0x38) = lbl_80239490;
    *(u8*)(f4 + 0x34) = 1;
    fn_80056738(meta, base + 0x150, base + 0x168, base + 0x180, idx);
}
