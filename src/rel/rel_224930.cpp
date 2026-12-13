// REL unit .text 0x224930..0x225618: bucket append/pop helpers
// (fn_1_224930), the fn_1_2259D0-style descriptor build over
// arg0+0x84 entries (fn_1_224B80), the cos-based scale clamp
// (fn_1_224EF0), the four-entry table writer (fn_1_2250AC), the
// sin/cos projection (fn_1_2250EC), and the range checks
// (fn_1_225398/fn_1_2253FC).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;
typedef signed short s16;
typedef float f32;
typedef double f64;

extern "C" void fn_800590E4(void* p);

struct RefObj {
    void* vt;
    u32 refs;       // +0x04
};

struct List {
    u8 pad0[8];
    s32 count;      // +0x08
    s32 cap;        // +0x0C
    void** items;   // +0x10
};

struct DescLocal {
    s32 f0;
    s32 stride;
    s32 f8;
    s32 fC;
    f32* buf;
    s32 bufStride;
};

extern void* lbl_1_bss_56B98;
extern s32 lbl_1_bss_58950;
extern s32 lbl_1_bss_58960;
extern char lbl_1_bss_5F108[];
extern void* lbl_80239590;
extern void* lbl_1_bss_5F5E4;
extern void* lbl_802395D0;
extern float lbl_1_rodata_178E0;
extern float lbl_1_rodata_178E8;
extern float lbl_1_rodata_178F0;
extern float lbl_1_rodata_178F4;
extern float lbl_1_rodata_178F8;
extern float lbl_1_rodata_17900;
extern float lbl_1_rodata_17908;
extern float lbl_1_rodata_17944;
extern float lbl_1_rodata_17948;
extern float lbl_1_rodata_17950;

extern "C" {
double cos(double x);
double sin(double x);
void fn_800282F4(void* vec, s32 n, s32 elem);
void fn_800590E4(void* p);
u8 fn_8005A5AC(void* obj, s32 tag);
void fn_800A21B8(void* list, void* item);
void fn_800A2254(void* list, void* src);
void fn_800AD880(f32* out, f32* in, void* src);
void fn_800AD8E4(f32* out, void* src, void* src2);
void fn_800D84A4(void* local);
void fn_800F7BCC(void* arg1, void* list, s32 idx, void* items, void* obj);
void fn_8012AF7C(void* a, void* b, void* c);
void fn_1_1E7A2C(void* globalVal, void* a, void* b, void* c, void* d, s32 e);
void fn_1_1E92BC(void* obj, DescLocal* local, s32 one, void* item, int zero1, int three);
void fn_1_1E92FC(void* obj, DescLocal* local, int zero, void* entry);
}

static inline s32 bucketIndex(char* arg1, char* obj) {
    return *(s16*)(obj + 0xA) + *(s32*)(*(char**)(arg1 + 0x44) + *(s16*)(obj + 8) * 4);
}

static inline void appendBucket(void* arg1_, char* obj) {
    char* arg1 = (char*)arg1_;
    s32 idx = bucketIndex(arg1, obj);
    List* list = *(List**)(*(char**)(arg1 + 0x10) + idx * 4);
    s32 count = list->count;
    if (count < list->cap) {
        list->count++;
    } else {
        fn_800282F4(list, count + 1, 4);
    }
    list->items[count] = obj;
    fn_800F7BCC(arg1_, list, idx, list->items, obj);
}

static inline void popBucket(void* arg1_, char* obj) {
    char* arg1 = (char*)arg1_;
    s32 idx = bucketIndex(arg1, obj);
    List* list = *(List**)(*(char**)(arg1 + 0x10) + idx * 4);
    void* (*cb)(void*, void*) = *(void* (**)(void*, void*))((char*)list + 0x1C);
    if (cb != 0) {
        cb(list->items[list->count - 1], *(void**)(arg1 + 0x30));
    }
    s32 oldCount = list->count;
    list->count = oldCount - 1;
    fn_800F7BCC(arg1_, list, idx, (void*)oldCount, 0);
}

static inline f32 sqrtApprox(f32 x) {
    f64 y = __frsqrte((f64)x);
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    return (f32)((f64)x * y);
}

static inline char* resolveChain(char* obj34, void* lblOff) {
    s32 idx1 = *(s32*)((char*)lblOff + 8);
    char* innerList = *(char**)(obj34 + 0x44);
    void** itemsBase = *(void***)(*(char**)(obj34 + 0x10) + 0x10);
    s32 idx2 = *(s32*)(innerList + idx1 * 4);
    char* node = (char*)itemsBase[idx2];
    s32 sel = *(s32*)(node + 0x18);
    if (sel >= 0) {
        return *(char**)(*(char**)(node + 0x10) + sel * 4);
    }
    if (*(s32*)(node + 8) != 0) {
        return *(char**)(*(char**)(node + 0x10) + (*(s32*)(node + 8) - 1) * 4);
    }
    return *(char**)(node + 0x14);
}

extern "C" {
void fn_1_2253FC(void* arg0);
u8 fn_1_225398(void* arg0);
void fn_1_2250EC(void* arg0, u32 arg1, s32 arg2);
}

extern "C" void fn_1_224930(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    appendBucket(arg1_, *(char**)(arg0 + 0x78));
    if (*(u8*)(arg0 + 0x7C) == 0) {
        appendBucket(arg1_, (char*)lbl_1_bss_5F5E4);
    }
    fn_8012AF7C(*(void**)(*(char**)(arg0 + 0x68) + 0x44), arg0_, arg1_);
    if (*(u8*)(arg0 + 0x7C) == 0) {
        popBucket(arg1_, (char*)lbl_1_bss_5F5E4);
    }
    popBucket(arg1_, *(char**)(arg0 + 0x78));
}

extern "C" void fn_1_224B80(void* arg0_) {
    char* arg0 = (char*)arg0_;
    fn_800A2254(*(void**)(arg0 + 0x5C), lbl_1_bss_5F108);
    if (*(u8*)(arg0 + 0x2C) == 0) {
        return;
    }
    fn_1_2253FC(arg0_);
    if (fn_1_225398(arg0_) == 0) {
        return;
    }
    fn_800A21B8(*(void**)(arg0 + 0x5C), arg0 + 0x50);
    *(s32*)(arg0 + 0x4C) = ((s32 (**)(void*))*(void**)arg0_)[0xA0 / 4](arg0_);
    void* obj78 = *(void**)(arg0 + 0x78);
    ((void (**)(void*, char*))*(void**)obj78)[0x74 / 4](obj78, arg0 + 0x40);
    void* validated = *(void**)(*(char**)(arg0 + 0x20) + 0x10);
    if (validated == 0 || fn_8005A5AC(validated, lbl_1_bss_58950) == 0) {
        validated = 0;
    }
    fn_1_2250EC(arg0_, (u32)validated, *(s32*)(arg0 + 0x30));
    char* obj68 = *(char**)(arg0 + 0x68);
    char* bucketObj = *(char**)(obj68 + 0x34);
    appendBucket(bucketObj, *(char**)(lbl_1_bss_5F108 + 0x4BC));
    appendBucket(bucketObj, *(char**)(lbl_1_bss_5F108 + 0x4CC));
    RefObj* oldC = *(RefObj**)(arg0 + 0x5C);
    if (oldC != 0) {
        oldC->refs++;
    }
    RefObj* prevC = *(RefObj**)(arg0 + 0xC);
    if (prevC != 0) {
        prevC->refs--;
        if ((prevC->refs & 0x7FFFFF) == 0) fn_800590E4(prevC);
    }
    *(void**)(arg0 + 0xC) = oldC;
    ((void (**)(void*, char*))*(void**)arg0_)[0x9C / 4](arg0_, bucketObj);
    RefObj* g4FC = *(RefObj**)(lbl_1_bss_5F108 + 0x4FC);
    if (g4FC != 0) {
        g4FC->refs++;
    }
    RefObj* prevC2 = *(RefObj**)(arg0 + 0xC);
    if (prevC2 != 0) {
        prevC2->refs--;
        if ((prevC2->refs & 0x7FFFFF) == 0) fn_800590E4(prevC2);
    }
    *(void**)(arg0 + 0xC) = g4FC;
    popBucket(bucketObj, *(char**)(lbl_1_bss_5F108 + 0x4CC));
    popBucket(bucketObj, *(char**)(lbl_1_bss_5F108 + 0x4BC));
}

extern "C" f32 fn_1_224EF0(void* arg0_) {
    char* arg0 = (char*)arg0_;
    f32 result = lbl_1_rodata_178E8;
    if (*(u8*)(arg0 + 0x3C) != 0) {
        f32 vec[3];
        vec[0] = lbl_1_rodata_178E0;
        vec[1] = lbl_1_rodata_178E0;
        vec[2] = lbl_1_rodata_178E8;
        char* obj68 = *(char**)(arg0 + 0x68);
        char* var = resolveChain(*(char**)(obj68 + 0x34), lbl_80239590);
        fn_800AD880(vec, vec, var + 0xC);
        f32 c = (f32)cos((double)(lbl_1_rodata_178F0 * *(f32*)(arg0 + 0x38)));
        if (c < lbl_1_rodata_178F4) {
            result = result * ((vec[2] - c) / (lbl_1_rodata_178E8 - c));
            if (result <= 0.0f) {
                return 0.0f;
            }
            f32 clampv = 1.0f;
            if (result < 1.0f) {
                clampv = result;
            }
            if (clampv > 0.0f) {
                result = clampv;
            }
        }
    }
    f32 f64v = *(f32*)(arg0 + 0x64);
    f32 ratio = (f64v + *(f32*)(arg0 + 0x58)) / (f64v - *(f32*)(arg0 + 0x60));
    if (ratio >= 1.0f) {
        ratio = 1.0f;
    }
    if (ratio <= 0.0f) {
        ratio = 0.0f;
    }
    return result * ratio;
}

extern "C" void fn_1_2250AC(f32* arg0, s32 arg1, f32* arg2, f32* arg3) {
    char* base = (char*)arg0;
    char* e1 = base + arg1;
    char* e2 = e1 + arg1;
    char* e3 = e2 + arg1;
    *(f32*)(base + 0) = arg2[0];
    *(f32*)(base + 4) = arg2[1];
    *(f32*)(e1 + 0) = arg3[0];
    *(f32*)(e1 + 4) = arg2[1];
    *(f32*)(e2 + 0) = arg2[0];
    *(f32*)(e2 + 4) = arg3[1];
    *(f32*)(e3 + 0) = arg3[0];
    *(f32*)(e3 + 4) = arg3[1];
}

extern "C" void fn_1_2250EC(void* arg0_, u32 arg1_, s32 arg2) {
    char* arg0 = (char*)arg0_;
    s32 sp14v[4];
    s32 sp10v[2];
    s32 spCv2;
    s32 sp8v;
    void* globalVal = lbl_1_bss_56B98;
    fn_1_1E7A2C(globalVal, &sp14v[2], &sp10v[0], &spCv2, &sp8v, *(s32*)(*(char**)(arg0 + 0x68) + 0x3C));
    f32 tempF3 = 2.0f * (f32)arg2;
    f32 tempF1 = (f32)spCv2;
    DescLocal local;
    fn_800D84A4(&local);
    local.stride = 0;
    local.f0 = 0;
    local.f8 = 0;
    void* item = *(void**)((char*)arg1_ + lbl_1_bss_58960 * 4 + 0x34);
    local.fC = *(s32*)((char*)item + 0xC);
    fn_1_1E92BC((void*)arg1_, &local, 1, item, 0, 3);
    f32 f6C = *(f32*)(arg0 + 0x6C);
    f32 f70 = *(f32*)(arg0 + 0x70);
    f32 tempF31 = (tempF3 / tempF1) * 0.5f;
    f32 sum = f6C + f70;
    f32 tempF29 = (f32)sp8v / (f32)spCv2;
    f32 angle = lbl_1_rodata_17900 * sum;
    f32 tempF30 = (tempF3 / (f32)sp8v) * (0.5f * tempF29);
    f32 sinv = (f32)sin((double)angle);
    f32 cosv = (f32)cos((double)angle);
    f32 termA = tempF30 * sinv;
    f32 termB = tempF30 * cosv;
    f32 neg31 = -tempF31;
    f32 e0x = (neg31 * cosv) - termA;
    f32 e0y = ((neg31 * sinv) + termB) / tempF29;
    f32 e1x = (tempF31 * cosv) - termA;
    f32 e1y = ((tempF31 * sinv) + termB) / tempF29;
    f32* buf = local.buf;
    s32 bstride = local.bufStride;
    *(f32*)((char*)buf + 0) = e0x + f6C;
    *(f32*)((char*)buf + 4) = e0y + f70;
    *(f32*)((char*)buf + 8) = *(f32*)(arg0 + 0x74);
    *(f32*)((char*)buf + bstride + 0) = e1x + f6C;
    *(f32*)((char*)buf + bstride + 4) = e1y + f70;
    *(f32*)((char*)buf + bstride + 8) = *(f32*)(arg0 + 0x74);
    *(f32*)((char*)buf + bstride * 2 + 0) = f6C - e1x;
    *(f32*)((char*)buf + bstride * 2 + 4) = f70 - e1y;
    *(f32*)((char*)buf + bstride * 2 + 8) = *(f32*)(arg0 + 0x74);
    *(f32*)((char*)buf + bstride * 3 + 0) = f6C - e0x;
    *(f32*)((char*)buf + bstride * 3 + 4) = f70 - e0y;
    *(f32*)((char*)buf + bstride * 3 + 8) = *(f32*)(arg0 + 0x74);
    fn_1_1E92FC((void*)arg1_, &local, 0, (char*)buf + bstride);
}

extern "C" u8 fn_1_225398(void* arg0_) {
    char* arg0 = (char*)arg0_;
    f32 a = *(f32*)(arg0 + 0x6C);
    f32 b = *(f32*)(arg0 + 0x70);
    if (a < -1.0f || a > 1.0f || b < -1.0f || b > 1.0f) {
        return 0;
    }
    return -*(f32*)(arg0 + 0x58) <= *(f32*)(arg0 + 0x64);
}

extern "C" void fn_1_2253FC(void* arg0_) {
    char* arg0 = (char*)arg0_;
    *(f32*)(arg0 + 0x50) = 0.0f;
    *(f32*)(arg0 + 0x54) = 0.0f;
    *(f32*)(arg0 + 0x58) = 0.0f;
    char* obj68 = *(char**)(arg0 + 0x68);
    char* var = resolveChain(*(char**)(obj68 + 0x34), lbl_80239590);
    fn_800AD8E4((f32*)(arg0 + 0x50), (f32*)(arg0 + 0x50), var + 0xC);
    f32 x = *(f32*)(arg0 + 0x50);
    f32 y = *(f32*)(arg0 + 0x54);
    f32 z = *(f32*)(arg0 + 0x58);
    f32 lenSq = z * z + x * x + y * y;
    f32 len = lenSq;
    if (lenSq > 0.0f) {
        len = sqrtApprox(lenSq);
    }
    f32 neg34 = -*(f32*)(arg0 + 0x34);
    f32 inv = 1.0f / len;
    *(f32*)(arg0 + 0x50) = neg34 * (x * inv) + x;
    *(f32*)(arg0 + 0x54) = neg34 * (y * inv) + y;
    *(f32*)(arg0 + 0x58) = neg34 * (z * inv) + z;
    fn_800AD8E4((f32*)(arg0 + 0x6C), (f32*)(arg0 + 0x50), obj68 + 0x110);
}
