// REL unit .text 0x230BE4..0x231134: fn_1_230BE4 registers arg into
// self's 0x10-stride record table at +0x68 (growing it through
// fn_1_236A84 on self+0x68 when the +0x70 capacity is short),
// building self's +0x30/+0x40 vectors on first registration;
// fn_1_230F80 removes the record whose +0 key matches its second
// argument, adjusting later records, shifting the table down and
// releasing the +0x64 object when the last record goes.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;
typedef float f32;
typedef double f64;

extern float lbl_1_bss_60E54;
extern float lbl_1_rodata_17A50;
extern float lbl_1_rodata_17A68;
extern float lbl_1_rodata_17A74;

extern "C" {
void* fn_1_230BE4(void* self, void* arg);
void fn_1_230F80(void* arg0, void* arg1);
s32 fn_1_2311D8(void* self, void* key);
void fn_1_23121C(void* ignored, void* obj);
s32 fn_1_231290(void* self, u32 key);
char* fn_1_23147C(void* self, u32 key, int index);
void fn_1_2315E0(void* self, void* arg, void* f24, void* f28, void* f2C);
void fn_1_2327BC(void* obj, void* arg);
void fn_1_23293C(void* obj, void* arg1);
void fn_1_234BA8(void* obj, void* entry);
void fn_1_236A84(void* listObj, s32 n, int elem);
void fn_1_23C72C(void* a, void* b, void* c, void* d);
void fn_1_23C880(void* a, void* b);
f32 fn_1_27B1F8(void* p);
void fn_1_2921D8(void* item, void* value);
void fn_1_293F64(void* a, void* b);
void fn_1_2AA8AC(void* obj, f32* vec);
char* fn_1_2AA8D0(void* p);
void fn_1_2AADA4(void* obj, int one);
}

static inline f32 sqrtApprox(f32 x) {
    f64 y = __frsqrte((f64)x);
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    return (f32)((f64)x * y);
}

extern "C" void* fn_1_230BE4(void* self_, void* arg_) {
    char* self = (char*)self_;
    char* arg = (char*)arg_;
    if (*(u8*)(self + 4) != 0) {
        fn_1_293F64(*(void**)(arg + 0x10), *(void**)(self + 0xC));
        char* obj84 = *(char**)(*(char**)(arg + 0xC) + 0x84);
        *(f32*)(obj84 + 0x1C) = lbl_1_rodata_17A74;
        if (*(f32*)(obj84 + 0x1C) == lbl_1_bss_60E54 &&
            *(f32*)(obj84 + 0x20) == lbl_1_bss_60E54) {
            *(u8*)(obj84 + 0x34) = 0;
        }
        f32 vec[4];
        vec[0] = *(f32*)(self + 0x10);
        vec[1] = *(f32*)(self + 0x14);
        vec[2] = *(f32*)(self + 0x18);
        vec[3] = *(f32*)(self + 0x1C);
        fn_1_2AA8AC(*(void**)(arg + 0xC), vec);
    }
    fn_1_2AADA4(*(void**)(arg + 0xC), 1);
    *(f32*)(*(char**)(arg + 0x20) + 0x130) = lbl_1_rodata_17A68;
    if (*(void**)(self + 0x64) != 0) {
        s32 field24 = *(s32*)(*(char**)(*(char**)(self + 0x64) + 0x10) + 0x24);
        s32 iterCount = 0;
        char* node = *(char**)(arg + 0x10);
        while (*(s32*)(node + 0x24) != 0) {
            char* item = *(char**)*(char**)(node + 0x28);
            fn_1_23C880(arg_, item);
            fn_1_23C72C(*(void**)(self + 0x64), item, item + 0x30, item + 0x40);
            iterCount++;
        }
        s32 count = *(s32*)(self + 0x6C);
        s32 newCount = count + 1;
        u32 cap = *(u32*)(self + 0x70) & 0x7FFFFFFF;
        if (cap < (u32)newCount) {
            fn_1_236A84(self + 0x68, newCount * 2, 0x10);
        }
        *(s32*)(self + 0x6C) = newCount;
        char* entry = *(char**)(self + 0x68) + count * 0x10;
        *(void**)(entry + 0) = arg_;
        *(u8*)(entry + 4) = 0;
        *(s32*)(entry + 8) = field24;
        *(s32*)(entry + 0xC) = iterCount;
    } else {
        *(void**)(self + 0x64) = arg_;
        char* vec = fn_1_2AA8D0(*(void**)(*(char**)(self + 0x64) + 0xC));
        *(f32*)(self + 0x30) = *(f32*)(vec + 0);
        *(f32*)(self + 0x34) = *(f32*)(vec + 4);
        *(f32*)(self + 0x38) = *(f32*)(vec + 8);
        *(f32*)(self + 0x3C) = *(f32*)(vec + 0xC);
        *(f32*)(self + 0x40) = *(f32*)(self + 0x30);
        *(f32*)(self + 0x44) = *(f32*)(self + 0x34);
        *(f32*)(self + 0x48) = *(f32*)(self + 0x38);
        *(f32*)(self + 0x4C) = *(f32*)(self + 0x3C);
        f32 lenSq = *(f32*)(self + 0x40) * *(f32*)(self + 0x40) +
                    *(f32*)(self + 0x44) * *(f32*)(self + 0x44) +
                    *(f32*)(self + 0x48) * *(f32*)(self + 0x48);
        f32 len = lenSq;
        if (lenSq > lbl_1_rodata_17A50) {
            len = sqrtApprox(lenSq);
        }
        if (len != lbl_1_rodata_17A50) {
            f32 inv = lbl_1_rodata_17A68 / len;
            *(f32*)(self + 0x40) = *(f32*)(self + 0x40) * inv;
            *(f32*)(self + 0x44) = *(f32*)(self + 0x44) * inv;
            *(f32*)(self + 0x48) = *(f32*)(self + 0x48) * inv;
        }
        s32 count = *(s32*)(self + 0x6C);
        s32 newCount = count + 1;
        u32 cap = *(u32*)(self + 0x70) & 0x7FFFFFFF;
        if (cap < (u32)newCount) {
            fn_1_236A84(self + 0x68, newCount * 2, 0x10);
        }
        *(s32*)(self + 0x6C) = newCount;
        char* entry = *(char**)(self + 0x68) + count * 0x10;
        *(void**)(entry + 0) = arg_;
        *(u8*)(entry + 4) = 0;
        *(s32*)(entry + 8) = 0;
        *(s32*)(entry + 0xC) = *(s32*)(*(char**)(*(char**)(self + 0x64) + 0x10) + 0x24);
        fn_1_234BA8(*(void**)(*(char**)(self + 0x64) + 0x10), entry);
        *(f32*)(self + 0x50) = fn_1_27B1F8(*(void**)(*(char**)(self + 0x64) + 0x14));
    }
    if (*(u32*)(self + 0x20) != 0) {
        s32 n = fn_1_231290(self_, (u32)arg_);
        s32 i = 0;
        while (i < n) {
            char* item = fn_1_23147C(self_, (u32)arg_, i);
            fn_1_2921D8(item, *(void**)(self + 0x20));
            i++;
        }
    }
    fn_1_2327BC(*(void**)(self + 0x74), arg_);
    if (*(u32*)(self + 0x24) != 0) {
        fn_1_2315E0(self_, arg_, *(void**)(self + 0x24), *(void**)(self + 0x28),
                    *(void**)(self + 0x2C));
    }
    return arg_;
}

extern "C" void fn_1_230F80(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    s32 idx = fn_1_2311D8(arg0_, arg1);
    if (idx == -1) {
        return;
    }
    fn_1_23293C(*(void**)(arg0 + 0x74), arg1);
    s32 off = idx * 0x10;
    char* entryBase = *(char**)(arg0 + 0x68);
    void* lastItem = 0;
    s32 i = 0;
    while (i < *(s32*)(entryBase + off + 0xC)) {
        char* entry = entryBase + off;
        char* table = *(char**)(*(char**)(arg0 + 0x64) + 0x10);
        lastItem = *(void**)(*(char**)(table + 0x28) + *(s32*)(entry + 8) * 4);
        fn_1_23C880(*(void**)(arg0 + 0x64), lastItem);
        i++;
    }
    for (s32 j = idx + 1; j < *(s32*)(arg0 + 0x6C); j++) {
        char* base = *(char**)(arg0 + 0x68);
        *(s32*)(base + j * 0x10 + 8) = *(s32*)(base + j * 0x10 + 8) - *(s32*)(base + off + 0xC);
    }
    char* entryIdx = *(char**)(arg0 + 0x68) + off;
    if (*(u8*)(entryIdx + 4) != 0) {
        void* obj0 = *(void**)(arg0 + 0);
        ((void (**)(void*, void*))*(void**)obj0)[0x2C / 4](obj0, *(void**)(entryIdx + 0));
        if (lastItem != 0) {
            ((void (**)(void*, int))*(void**)lastItem)[8 / 4](lastItem, 1);
        }
    } else if (*(void**)(entryIdx + 0) != *(void**)(arg0 + 0x64)) {
        fn_1_23121C(arg0_, *(void**)(entryIdx + 0));
    }
    *(s32*)(arg0 + 0x6C) = *(s32*)(arg0 + 0x6C) - 1;
    for (s32 k = idx; k < *(s32*)(arg0 + 0x6C); k++) {
        char* base = *(char**)(arg0 + 0x68);
        char* dst = base + k * 0x10;
        char* src = base + (k + 1) * 0x10;
        *(void**)(dst + 0) = *(void**)(src + 0);
        *(u8*)(dst + 4) = *(u8*)(src + 4);
        *(s32*)(dst + 8) = *(s32*)(src + 8);
        *(s32*)(dst + 0xC) = *(s32*)(src + 0xC);
    }
    if (*(s32*)(arg0 + 0x6C) == 0) {
        fn_1_23121C(arg0_, *(void**)(arg0 + 0x64));
        *(void**)(arg0 + 0x64) = 0;
    }
}
