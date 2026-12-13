// REL unit .text 0x2350BC..0x2353E8: fn_1_2350BC initialises a
// list object (fn_1_2347AC with the registry word, then the
// +0x2C list cleared); fn_1_235120 drains the list and chains
// into fn_1_234A24; fn_1_2351FC initialises a list entry;
// fn_1_235274 appends a new entry (creating the registry item
// through fn_1_23147C when missing); fn_1_23534C removes by index.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
typedef signed long s32;
typedef float f32;

extern void* lbl_1_bss_60E68;
extern s32 lbl_1_bss_60EB8;
extern char lbl_1_data_33F00[];
extern char lbl_1_data_33F30[];
extern char lbl_1_data_3CF0[];

extern "C" {
void* fn_1_2350BC(void* arg0, s32 unused, void* arg2);
void* fn_1_235120(void* arg0, s16 arg1);
void* fn_1_2351FC(void* arg0, void* arg1);
s32 fn_1_235274(void* arg0, u32 key, s32 index);
void fn_1_23534C(void* arg0, s32 arg1);
void fn_1_2347AC(void* arg0, s32 word, void* arg2);
char* fn_1_23147C(void* self, u32 key, s32 index);
void fn_1_287CB8(void* obj, int one);
void fn_1_236A84(void* listObj, s32 n, int elem);
void fn_1_236F64(void* p, u32 size, int n);
void* fn_1_236D64(int size, int align);
void* fn_1_234A24(void* arg0, s16 flag);
}

extern "C" void* fn_1_2350BC(void* arg0_, s32 unused, void* arg2) {
    char* arg0 = (char*)arg0_;
    (void)unused;
    fn_1_2347AC(arg0_, lbl_1_bss_60EB8, arg2);
    *(void**)(arg0 + 0) = lbl_1_data_33F00;
    *(void**)(arg0 + 0x2C) = 0;
    *(s32*)(arg0 + 0x30) = 0;
    *(u32*)(arg0 + 0x34) = 0x80000000;
    *(u8*)(arg0 + 0x28) = 0;
    return arg0_;
}

extern "C" void* fn_1_235120(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_33F00;
        while (*(s32*)(arg0 + 0x30) != 0) {
            fn_1_23534C(arg0_, 0);
        }
        u32 cap = *(u32*)(arg0 + 0x34);
        if ((cap & 0x80000000) == 0) {
            fn_1_236F64(*(void**)(arg0 + 0x2C), cap * 4, 4);
        }
        *(void**)(arg0 + 0x2C) = 0;
        *(s32*)(arg0 + 0x30) = 0;
        *(u32*)(arg0 + 0x34) = 0x80000000;
        if (arg0 + 0x2C != 0) {
            u32 cap2 = *(u32*)(arg0 + 0x34);
            if ((cap2 & 0x80000000) == 0) {
                fn_1_236F64(*(void**)(arg0 + 0x2C), cap2 * 4, 4);
            }
        }
        fn_1_234A24(arg0_, 0);
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(u32*)(arg0 + 4), 0x11);
        }
    }
    return arg0_;
}

extern "C" void* fn_1_2351FC(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    *(void**)(arg0 + 0) = lbl_1_data_3CF0;
    *(void**)(arg0 + 0) = lbl_1_data_33F30;
    *(f32*)(arg0 + 0x40) = 0.0f;
    *(f32*)(arg0 + 0x44) = 0.0f;
    *(f32*)(arg0 + 0x48) = 0.0f;
    *(f32*)(arg0 + 0x4C) = 0.0f;
    *(f32*)(arg0 + 0x50) = 0.0f;
    *(f32*)(arg0 + 0x54) = 0.0f;
    *(f32*)(arg0 + 0x58) = 0.0f;
    *(f32*)(arg0 + 0x5C) = 0.0f;
    *(f32*)(arg0 + 0x60) = 0.0f;
    *(f32*)(arg0 + 0x70) = 0.0f;
    *(f32*)(arg0 + 0x74) = 0.0f;
    *(f32*)(arg0 + 0x78) = 0.0f;
    *(f32*)(arg0 + 0x7C) = 0.0f;
    *(f32*)(arg0 + 0x80) = 0.0f;
    *(f32*)(arg0 + 0x84) = 0.0f;
    *(f32*)(arg0 + 0x88) = 0.0f;
    *(f32*)(arg0 + 0x8C) = 0.0f;
    *(f32*)(arg0 + 0x90) = 0.0f;
    *(void**)(arg0 + 0x94) = arg1;
    *(s32*)(arg0 + 0x98) = 0;
    return arg0_;
}

extern "C" s32 fn_1_235274(void* arg0_, u32 key, s32 index) {
    char* arg0 = (char*)arg0_;
    void* found = fn_1_23147C(lbl_1_bss_60E68, key, index);
    if (found == 0) {
        return -1;
    }
    fn_1_287CB8(found, 1);
    *(void**)((char*)found + 0x28) = arg0_;
    void* entry = fn_1_236D64(0xA0, 0);
    *(s32*)((char*)entry + 4) = 0xA0;
    void* newEntry = entry;
    if (entry != 0) {
        newEntry = fn_1_2351FC(entry, found);
    }
    s32 newCount = *(s32*)(arg0 + 0x30) + 1;
    u32 cap = *(u32*)(arg0 + 0x34) & 0x7FFFFFFF;
    if (cap < (u32)newCount) {
        fn_1_236A84(arg0 + 0x2C, newCount * 2, 4);
    }
    *(s32*)(arg0 + 0x30) = newCount;
    *(void**)(*(char**)(arg0 + 0x2C) + (newCount - 1) * 4) = newEntry;
    return newCount - 1;
}

extern "C" void fn_1_23534C(void* arg0_, s32 arg1) {
    char* arg0 = (char*)arg0_;
    s32 off = arg1 * 4;
    void* entry94 = *(void**)(*(char**)(*(char**)(arg0 + 0x2C) + off) + 0x94);
    fn_1_287CB8(entry94, 0);
    *(s32*)((char*)entry94 + 0x28) = 0;
    void* entry = *(void**)(*(char**)(arg0 + 0x2C) + off);
    if (entry != 0) {
        ((void (**)(void*, int))*(void**)entry)[8 / 4](entry, 1);
    }
    s32 newCount = *(s32*)(arg0 + 0x30) - 1;
    *(s32*)(arg0 + 0x30) = newCount;
    *(void**)(*(char**)(arg0 + 0x2C) + off) =
        *(void**)(*(char**)(arg0 + 0x2C) + newCount * 4);
}
