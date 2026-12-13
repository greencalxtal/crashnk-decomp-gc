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

extern "C" void fn_1_2262A8(void* arg0_) {
    fn_8011D09C(arg0_);
    f32 vec[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    void* obj = *(void**)((char*)arg0_ + 0x40);
    ((void (**)(void*, f32*))*(void**)obj)[0x74 / 4](obj, vec);
}

extern "C" void fn_1_226304(void* arg0_) {
    fn_8011D09C(arg0_);
    f32 vec[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    void* obj = *(void**)((char*)arg0_ + 0x48);
    ((void (**)(void*, f32*))*(void**)obj)[0x74 / 4](obj, vec);
}

struct DescLocal {
    s32 f0;         // +0x00 (frame +0x10)
    s32 stride;     // +0x04 (frame +0x14)
    s32 f8;         // +0x08 (frame +0x18)
    s32 fC;         // +0x0C (frame +0x1C)
    f32* buf;       // +0x10 (frame +0x20)
    s32 bufStride;  // +0x14 (frame +0x24)
};

extern "C" void fn_1_226360(void* arg0_) {
    char* arg0 = (char*)arg0_;
    fn_8011CE18(arg0_);
    s32 spC = 0;
    spC = 1;
    spC = 0x10001;
    fn_8005A8B4(arg0_);
    RefObj* obj = (RefObj*)fn_1_1E8B78(arg0_);
    ((void (**)(void*, s32*, int, int, int))obj->vt)[0x74 / 4](obj, &spC, 4, 0, 0);
    ((void (**)(void*, int, int, int))obj->vt)[0x90 / 4](obj, 4, 1, 0);
    ((void (**)(void*, int, int))obj->vt)[0x94 / 4](obj, 0, 4);
    DescLocal local;
    fn_800D84A4(&local);
    local.stride = 3;
    local.f0 = 0;
    local.f8 = 0;
    void* item = *(void**)((char*)obj + lbl_1_bss_58960 * 4 + 0x34);
    local.fC = *(s32*)((char*)item + 0xC);
    fn_1_1E92BC(obj, &local, 1, item, 0, 3);
    f32* buf = local.buf;
    s32 bstride = *(s32*)((char*)&local + 0x14);
    f32 v1 = lbl_1_rodata_17958;
    f32 v0 = lbl_1_rodata_1795C;
    *(f32*)((char*)buf + 0) = v1;
    *(f32*)((char*)buf + 4) = v1;
    *(f32*)((char*)buf + bstride + 0) = v0;
    *(f32*)((char*)buf + bstride + 4) = v1;
    *(f32*)((char*)buf + bstride * 2 + 0) = v1;
    *(f32*)((char*)buf + bstride * 2 + 4) = v0;
    *(f32*)((char*)buf + bstride * 3 + 0) = v0;
    *(f32*)((char*)buf + bstride * 3 + 4) = v0;
    fn_1_1E92FC(obj, &local, 0, (char*)buf + bstride * 3, v1);
    fn_1_1E933C(obj, -1);
    for (;;) {
        char* list = *(char**)(arg0 + 0x20);
        s32 count = *(s32*)(list + 8);
        if (count == 0) {
            break;
        }
        RefObj* last = *(RefObj**)(*(char**)(list + 0x10) + (count - 1) * 4);
        if (last != 0) {
            last->refs--;
            if ((last->refs & 0x7FFFFF) == 0) fn_800590E4(last);
        }
        fn_800288A4(list, count - 1);
        *(void**)(*(char**)(list + 0x10) + *(s32*)(list + 8) * 4) = 0;
    }
    fn_8005B9F8(*(void**)(arg0 + 0x20), obj);
    if (obj != 0) {
        obj->refs--;
        if ((obj->refs & 0x7FFFFF) == 0) fn_800590E4(obj);
    }
}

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
