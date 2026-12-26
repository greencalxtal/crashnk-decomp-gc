// Only .text 0x226580..0x226614; the neighbours live in other units.
// REL unit .text 0x2262A8..0x226580: fn_1_2262A8/fn_1_226304 reset
// the +0x40/+0x48 objects with an identity vector via slot +0x74;
// fn_1_226360 builds a descriptor object (fn_1_1E8B78) configured
// through slots +0x74/+0x90/+0x94, fn_1_1E92BC and fn_1_1E92FC with
// a four-entry float table, drains arg0's +0x20 list and appends it;
// fn_1_226580 validates the first list item via fn_8005A5AC.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;
typedef float f32;

extern "C" void fn_800590E4(void* p);

struct RefObj {
    void* vt;
    u32 refs;       // +0x04
};

extern "C" {
void fn_8011D09C(void* arg0);
void fn_8011CE18(void* arg0);
void* fn_8005A8B4(void* arg);
void* fn_1_1E8B78(void* arg);
void fn_800D84A4(void* local);
void fn_1_1E92BC(void* obj, void* local, s32 a, void* item, int zero1, int three);
void fn_1_1E92FC(void* obj, void* local, int zero, void* entry, f32 v);
void fn_1_1E933C(void* obj, s32 idx);
void fn_800288A4(void* list, s32 n);
void fn_8005B9F8(void* list, void* item);
void fn_800590E4(void* p);
void fn_801115F0(void* arg0);
u8 fn_8005A5AC(void* obj, int tag);
extern s32 lbl_1_bss_58950;
extern s32 lbl_1_bss_58960;
extern float lbl_1_rodata_17958;
extern float lbl_1_rodata_1795C;
}

extern "C" void fn_1_2262A8(void* arg0_);

extern "C" void fn_1_226304(void* arg0_);

struct DescLocal {
    s32 f0;         // +0x00 (frame +0x10)
    s32 stride;     // +0x04 (frame +0x14)
    s32 f8;         // +0x08 (frame +0x18)
    s32 fC;         // +0x0C (frame +0x1C)
    f32* buf;       // +0x10 (frame +0x20)
    s32 bufStride;  // +0x14 (frame +0x24)
    s32 f18;  // fn_800D84A4 clears 7 words
};

extern "C" void fn_1_226360(void* arg0_, unsigned char flag);

extern "C" void fn_1_226580(void* arg0) {
    fn_801115F0(arg0);
    char* list = *(char**)((char*)arg0 + 0x20);
    RefObj* first = *(RefObj**)(*(char**)(list + 0x10));
    RefObj* sp8 = first;
    if (first != 0) {
        first->refs++;
    }
    if (sp8 != 0) {
        fn_8005A5AC(sp8, lbl_1_bss_58950);
    }
    if (sp8 != 0) {
        sp8->refs--;
        if ((sp8->refs & 0x7FFFFF) == 0) fn_800590E4(sp8);
    }
}
