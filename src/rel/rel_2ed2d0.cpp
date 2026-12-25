// REL unit .text 0x2ED2D0..0x2EDC34 (tu_2ed2d0).
//
// A small container class plus its two bulk-append helpers and the memory
// pool glue:
//  - fn_1_2ED2D0 marks the pool busy and hands an object to fn_80007FB0;
//  - fn_1_2ED308 is the pool allocator entry (7 arguments, error reporting
//    through fn_1_2BB1B4, allocation through fn_80007EAC);
//  - fn_1_2ED510 appends n 6-byte elements, fn_1_2ED7D4 appends n 16-byte
//    elements (grow, copy, free the old buffer);
//  - fn_1_2EDACC is the destructor, fn_1_2EDBD8 the constructor.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.

typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

extern char lbl_1_bss_673E0[];
extern s8 lbl_1_bss_68AE4;
extern u32 lbl_1_bss_68AE0;
extern char lbl_1_rodata_266C0[];
extern char lbl_1_rodata_266C8[];
extern char lbl_1_data_39260[];
extern char lbl_1_data_33EC4[];
extern char lbl_1_data_33E84[];
extern char lbl_1_data_3CF0[];

extern "C" {
void fn_80007FB0(void* pool, void* object);
void* fn_80007EAC(void* pool);
void* fn_800071D4(void* dst, void* a, void* b, s32 elemSize, s32 count);
void fn_80006EF0(void* ptr, void* a, void* b, s32 c);
void exit(s32 code);

void fn_1_2D4968(s32 flags);
int fn_1_239448(const char* a, const char* b, s32 n);
void fn_1_2BB1B4(s32 flags, const char* msg, ...);
void fn_1_2C52F4(s32 a, s32 b, s32 c);
void fn_1_2C6A80(const char* what);
void fn_1_2C97EC(s32 n);
void* fn_1_2BF428(s32 n, s32 a, s32 b, s32 c);
void fn_1_2C8D4C(void* a, s32 b, s32 c, s32 d);
void fn_1_2E6870(void);
void fn_1_2E24DC(void);
void fn_1_2D40F8(void);
void fn_1_2E2034(void);

void* fn_1_236CD0(s32 size, s32 align);
void fn_1_236D24(void* ptr);
void fn_1_236F64(void* ptr, s32 size, s32 align);
void fn_1_2396A0(void* dst, void* src, s32 size);
void fn_1_2A6B1C(void* self, s32 one);
void fn_1_2321F8(void* p, s32 zero);
void fn_1_2349E8(void* self);
void fn_1_2493EC();
void fn_1_231E0C();
void fn_1_2493CC();

void fn_1_2ED2D0(void* object);
s32 fn_1_2ED308(s32 a, s32 b, s32 c, u32 d, const char* name, u32 e, s32 f);
s32 fn_1_2ED510(void* set, void* elems, s32 n);
s32 fn_1_2ED7D4(void* set, void* elems, s32 n);
void* fn_1_2EDACC(void* self, s16 flag);
void* fn_1_2EDBD8(void* self);
}

// 6-byte element.
struct Elem6 {
    u16 a;
    u16 b;
    u16 c;
};

// 16-byte element.
struct Elem16 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
};

// 6-byte element container: count at +0x20, buffer at +0x24, enabled at +0x28.
struct Set6 {
    char pad0[0x20];
    s32 count;
    u8* items;
    u8 enabled;
};

// 16-byte element container: count at +0x14, buffer at +0x18, enabled at +0x1C.
struct Set16 {
    char pad0[0x14];
    s32 count;
    u8* items;
    u8 enabled;
};

extern "C" void fn_1_2ED2D0(void* object) {
    char* base = lbl_1_bss_673E0;
    *(s32*)(base + 0xAA0) = 1;
    fn_80007FB0(base + 0x68C, object);
}

extern "C" s32 fn_1_2ED308(s32 a, s32 b, s32 c, u32 d, const char* name, u32 e,
                          s32 f) {
    if (lbl_1_bss_68AE4 == 0) {
        lbl_1_bss_68AE0 = 1;
        lbl_1_bss_68AE4 = 1;
    }
    if (lbl_1_bss_68AE0 != 0) {
        fn_1_2D4968(f);
        lbl_1_bss_68AE0 = 0;
    }
    if (fn_1_239448(name, lbl_1_rodata_266C0, 6) != 0) {
        fn_1_2BB1B4(f, lbl_1_rodata_266C8);
        exit(1);
    }
    fn_1_2C52F4(0, e, f);
    s32 ret = (s32)fn_80007EAC(lbl_1_bss_673E0 + 0x68C);
    if (ret == 0) {
        *(s32*)(lbl_1_bss_673E0 + 0xAA0) = 0;
        fn_1_2C6A80(name);
        if (*(u32*)(lbl_1_bss_673E0 + 0x30) != 0) {
            *(s32*)(lbl_1_bss_673E0 + 0x160) = 1;
        }
        s32 x1;
        s32 x3;
        s32 x4;
        if (*(u32*)(lbl_1_bss_673E0 + 0x54) != 0) {
            x3 = a - 1;
            fn_1_2C97EC(x3);
            x1 = (s32)fn_1_2BF428(a, b, c, *(s32*)(lbl_1_bss_673E0 + 0x1EC));
            x4 = 1;
            if (d != 0) {
                fn_1_236D24((void*)c);
            }
        } else {
            x1 = c;
            x3 = a;
            x4 = (s32)d;
        }
        fn_1_2C8D4C((void*)x1, b, x3, x4);
        fn_1_2E6870();
        fn_1_2E24DC();
        if (e != 0) {
            fn_1_2D40F8();
        }
        if (*(u32*)(lbl_1_bss_673E0 + 0x1D4) != 0 &&
            *(s32*)(lbl_1_bss_673E0 + 0x1AC) == 0 &&
            *(s32*)(lbl_1_bss_673E0 + 0x1A8) == 0) {
            fn_1_2E2034();
        }
    }
    *(s32*)(lbl_1_bss_673E0 + 0xAA0) = 1;
    return ret;
}

extern "C" s32 fn_1_2ED510(void* set_, void* elems_, s32 n) {
    Set6* set = (Set6*)set_;
    u16* elems = (u16*)elems_;
    if (set->enabled == 0) {
        return -1;
    }
    u8* oldItems = set->items;
    s32 total = set->count + n;
    set->items = (u8*)fn_800071D4(fn_1_236CD0(total * 6 + 0x10, 0x12), (void*)fn_1_2493EC,
                                  (void*)fn_1_231E0C, 6, total);
    fn_1_2396A0(set->items, oldItems, set->count * 6);
    fn_80006EF0(oldItems, (void*)fn_1_231E0C, (void*)fn_1_2493CC, 0);
    for (s32 i = 0; i < n; i++) {
        u16* dst = (u16*)(set->items + set->count * 6);
        set->count++;
        dst[0] = elems[0];
        dst[1] = elems[1];
        dst[2] = elems[2];
        elems += 3;
    }
    return set->count - n;
}

extern "C" s32 fn_1_2ED7D4(void* set_, void* elems_, s32 n) {
    Set16* set = (Set16*)set_;
    u8* elems = (u8*)elems_;
    if (set->enabled == 0) {
        return -1;
    }
    s32 oldCount = set->count;
    u8* oldItems = set->items;
    s32 total = oldCount + n;
    u8* items = (u8*)fn_1_236CD0(total << 4, 0x12);
    set->items = items;
    fn_1_2396A0(items, oldItems, set->count << 4);
    if (oldItems != 0) {
        fn_1_236D24(oldItems);
    }
    for (s32 i = 0; i < n; i++) {
        s32 idx = set->count;
        f32* dst = (f32*)(set->items + (idx << 4));
        set->count = idx + 1;
        dst[0] = ((f32*)elems)[0];
        dst[1] = ((f32*)elems)[1];
        dst[2] = ((f32*)elems)[2];
        dst[3] = ((f32*)elems)[3];
        elems += 16;
    }
    return set->count - n;
}

extern "C" void* fn_1_2EDACC(void* self_, s16 flag) {
    char* self = (char*)self_;
    if (self != 0) {
        *(void**)self = lbl_1_data_39260;
        fn_1_2A6B1C(self, 1);
        if (*(u8*)(self + 0x1C) != 0) {
            fn_1_236D24(*(void**)(self + 0x18));
        }
        if (*(u8*)(self + 0x28) != 0) {
            fn_80006EF0(*(void**)(self + 0x24), (void*)fn_1_231E0C,
                        (void*)fn_1_2493CC, 0);
        }
        *(void**)self = lbl_1_data_33EC4;
        if (self != 0) {
            *(void**)self = lbl_1_data_33E84;
            fn_1_2A6B1C(self, 1);
            if (self + 8 != 0) {
                if (self + 8 != 0) {
                    if (self + 8 != 0) {
                        fn_1_2321F8(self + 8, 0);
                    }
                }
            }
            if (self != 0) {
                *(void**)self = lbl_1_data_3CF0;
            }
        }
    }
    if (flag > 0) {
        fn_1_236F64(self, *(s32*)(self + 4), 0x12);
    }
    return self;
}

extern "C" void* fn_1_2EDBD8(void* self_) {
    char* self = (char*)self_;
    fn_1_2349E8(self);
    *(void**)self = lbl_1_data_39260;
    *(s32*)(self + 0x14) = 0;
    *(s32*)(self + 0x18) = 0;
    *(s32*)(self + 0x20) = 0;
    *(s32*)(self + 0x24) = 0;
    *(u8*)(self + 0x1C) = 1;
    *(u8*)(self + 0x28) = 1;
    return self;
}
