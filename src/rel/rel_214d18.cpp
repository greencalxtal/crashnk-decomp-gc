// Only .text 0x214D18..0x214D3C; the neighbours live in other units.
// REL unit .text 0x2148B4..0x214D3C: list helpers over the container
// at arg0+0xC (count +8, capacity +0xC, items +0x10) and the
// recursive scale propagation fn_1_214A84 with fabs helper
// fn_1_214D18.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;
typedef float f32;

extern float lbl_1_rodata_17790;

extern "C" {
void fn_800281F0(void* vec, s32 n, s32 elem);
void fn_800282F4(void* vec, s32 n, s32 elem);
void fn_800288A4(void* vec, s32 n);
void* fn_1_E9428(void* list, s32 idx);
void* fn_1_214D3C(void* list, s32 idx);
void* fn_1_214D4C(void** listField);
s32 fn_1_E9374(void* list);
f32 fn_1_214D18(f32 v);
}

static inline f32 fabs_(f32 v) {
    u32 bits = *(u32*)&v;
    bits &= 0x7FFFFFFF;
    return *(f32*)&bits;
}

static inline u8 overThreshold(f32 delta) {
    return fabs_(delta) > lbl_1_rodata_17790;
}

struct List {
    u8 pad0[8];
    s32 count;      // +0x08
    s32 cap;        // +0x0C
    void** items;   // +0x10
};

struct Node {
    u8 pad0[0xC];
    u8 dirty;       // +0x0C
    u8 padD[3];
    f32 scale;      // +0x10
    f32 f14;        // +0x14
    List* list;     // +0x18
    f32 f1C;        // +0x1C
    f32 f20;        // +0x20
};

extern "C" void fn_1_2148B4(void* arg0, s32 arg1);

extern "C" s32 fn_1_21491C(void* arg0, u32 arg1);

extern "C" void fn_1_2149E4(void* arg0, u32 arg1);

extern "C" void fn_1_214A54(void* arg0, f32 v);

extern "C" void fn_1_214A6C(void* arg0, f32 v);

extern "C" void fn_1_214A84(void* arg0_, f32 farg0);

extern "C" f32 fn_1_214D18(f32 v) {
    return fabs_(v);
}
