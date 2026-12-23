// Only .text 0x21A8AC..0x21A8D8; the neighbours live in other units.
// REL unit .text 0x21A684..0x21B16C: fn_1_21A684 swaps the globals at
// lbl_1_bss_5DCD4/5DCD8 with arg0's +0x24/+0x20, rewrites the flag
// word at arg1+0x44->+0xC and calls fn_801362B8(arg1, arg0);
// fn_1_21A75C/fn_1_21A910 register the "_cachedPackage" and scale
// handlers; fn_1_21A8AC stores five floats; fn_1_21A8D8 forwards to
// slot +0x90; fn_1_21A9CC lazily recomputes via fn_800A7A00, appends
// arg0's +0x34 object to its arg1 bucket and pops it back.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;
typedef signed short s16;
typedef float f32;

extern "C" void fn_800590E4(void* p);

struct RefObj {
    void* vt;
    u32 refs;       // +0x04
};

struct List {
    unsigned char pad0[8];
    s32 count;      // +0x08
    s32 cap;        // +0x0C
    void** items;   // +0x10
};

extern f32 lbl_1_bss_5DCD4;
extern s32 lbl_1_bss_5DCD8;
extern char lbl_1_bss_5DCE8[];
extern char lbl_1_bss_5D960[];
extern s32 lbl_8023F720;
extern void* lbl_802408A8;
extern void* lbl_1_bss_5D8F8;
extern void* lbl_1_bss_5D90C;
extern s32 lbl_80233850;
extern char lbl_1_data_311E0[];
extern char lbl_1_rodata_17848[];

extern "C" {
s32 fn_801362B8(void* arg1, void* arg0);
int fn_8004E1C0();
void* fn_8012C44C();
u32 fn_80056688(void* meta, const char* name);
u8 fn_8005A5AC(void* obj, int tag);
void fn_80112030(void* arg);
void fn_1_2188E8(void* arg);
void fn_1_218DF4(void* arg);
void fn_801361E0(int saved, void* globalVal, void* handler, void** globalSlot);
void fn_800590E4(void* p);
void fn_800282F4(void* vec, s32 n, s32 elem);
void fn_800A7A00(void* dst, void* src, f32 a, f32 b, f32 c, s32 d, s32 e);
void fn_800F7BCC(void* arg1, void* list, s32 idx, void* items, void* obj);
void fn_1_21A658(s32 arg0, void** arg1);
void fn_1_21A8D8(s32 arg0, void** arg1);
}

extern "C" void fn_1_21A684(void* arg0_, void* arg1_);

extern "C" void fn_1_21A75C();

extern "C" void fn_1_21A8AC(f32 f0, f32 f1, f32 f2, f32 f3, f32 f4) {
    char* base = lbl_1_bss_5DCE8;
    *(f32*)(base + 0x310) = f0;
    *(f32*)(base + 0x314) = f1;
    *(f32*)(base + 0x318) = f2;
    *(f32*)(base + 0x31C) = f3;
    *(f32*)(base + 0x320) = f4;
    (*(s32*)(base + 0x324))++;
}

extern "C" void fn_1_21A8D8(s32 arg0, void** arg1);

extern "C" void fn_1_21A910();

static inline s32 bucketIndex(char* arg1, char* obj) {
    return *(s16*)(obj + 0xA) + *(s32*)(*(char**)(arg1 + 0x44) + *(s16*)(obj + 8) * 4);
}

extern "C" s32 fn_1_21A9CC(void* arg0_, void* arg1_);
