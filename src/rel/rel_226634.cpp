// REL unit .text 0x226634..0x226C58: when the byte at arg0+0x2C is
// set, project the normalized vector from arg1's +0x34 chain by
// -arg0->unk34, build a four-entry float table in the descriptor
// (fn_1_1E92BC/fn_1_1E92FC) around two random coefficients from
// slot +0x54 of *lbl_1_bss_5F654, append arg0+0x40 and
// lbl_1_bss_5F5C4 to their arg1 buckets, then pop both back.

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;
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

extern s32 lbl_1_bss_58950;
extern s32 lbl_1_bss_58960;
extern void* lbl_1_bss_5F5C4;
extern void** lbl_1_bss_5F654;
extern void* lbl_80239590;
extern float lbl_80239B28[];
extern float lbl_80239B34[];
extern float lbl_1_rodata_1795C;
extern float lbl_1_rodata_17970;
extern float lbl_1_rodata_17974;
extern float lbl_1_rodata_17978;

extern "C" {
void fn_1_1E92BC(void* obj, DescLocal* local, s32 one, void* item, int zero1, int three);
void fn_1_1E92FC(void* obj, DescLocal* local, int zero, void* entry);
void fn_1_1E933C(void* obj, s32 idx);
void fn_800282F4(void* vec, s32 n, s32 elem);
u8 fn_8005A5AC(void* obj, int tag);
void fn_800AD8E4(f32* out, f32* in, void* src);
void fn_800D84A4(void* local);
void fn_800F7BCC(void* arg1, void* list, s32 idx, void* items, void* obj);
void fn_8012AF7C(void* a, void* b, void* c);
void fn_800590E4(void* p);
}

static inline f32 sqrtApprox(f32 x) {
    f64 y = __frsqrte((f64)x);
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    y = 0.5 * y * (3.0 - (f64)x * (y * y));
    return (f32)((f64)x * y);
}

extern "C" void fn_1_226634(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    if (*(u8*)(arg0 + 0x2C) == 0) {
        return;
    }
    f32 vec[3] = {0.0f, 0.0f, 0.0f};
    char* obj34 = *(char**)(arg1 + 0x34);
    s32 idx1 = *(s32*)((char*)lbl_80239590 + 8);
    char* innerList = *(char**)(obj34 + 0x44);
    void** itemsBase = *(void***)(*(char**)(obj34 + 0x10) + 0x10);
    s32 idx2 = *(s32*)(innerList + idx1 * 4);
    char* node = (char*)itemsBase[idx2];
    s32 sel = *(s32*)(node + 0x18);
    char* var;
    if (sel >= 0) {
        var = *(char**)(*(char**)(node + 0x10) + sel * 4);
    } else if (*(s32*)(node + 8) != 0) {
        var = *(char**)(*(char**)(node + 0x10) + (*(s32*)(node + 8) - 1) * 4);
    } else {
        var = *(char**)(node + 0x14);
    }
    fn_800AD8E4(vec, vec, var + 0xC);
    f32 lenSq = vec[2] * vec[2] + vec[0] * vec[0] + vec[1] * vec[1];
    f32 len = lenSq;
    if (lenSq > 0.0f) {
        len = sqrtApprox(lenSq);
    }
    f32 neg34 = -*(f32*)(arg0 + 0x34);
    f32 inv = 1.0f / len;
    vec[0] += neg34 * (vec[0] * inv);
    vec[1] += neg34 * (vec[1] * inv);
    vec[2] += neg34 * (vec[2] * inv);
    void* validated = *(void**)(*(char**)(arg0 + 0x20) + 0x10);
    if (validated == 0 || fn_8005A5AC(validated, lbl_1_bss_58950) == 0) {
        validated = 0;
    }
    DescLocal local;
    fn_800D84A4(&local);
    local.stride = 3;
    local.f0 = 0;
    local.f8 = 0;
    void* item = *(void**)((char*)validated + lbl_1_bss_58960 * 4 + 0x34);
    local.fC = *(s32*)((char*)item + 0xC);
    fn_1_1E92BC(validated, &local, 1, item, 0, 3);
    f32 rand1 = (f32)(((u32 (**)(void*))*(void**)*lbl_1_bss_5F654)[0x54 / 4](*lbl_1_bss_5F654)) / 4294967296.0f;
    f32 f30v = *(f32*)(arg0 + 0x30);
    f32 coeffA = 2.0f * rand1 - 1.0f;
    f32 termA = f30v * ((*(f32*)(arg0 + 0x38) * coeffA) + 1.0f);
    f32 rand2 = (f32)(((u32 (**)(void*))*(void**)*lbl_1_bss_5F654)[0x54 / 4](*lbl_1_bss_5F654)) / 4294967296.0f;
    f32 coeffB = 2.0f * rand2 - 1.0f;
    f32 termB = f30v * ((*(f32*)(arg0 + 0x38) * coeffB) + 1.0f);
    f32 negTermA = -termA;
    f32 negTermB = -termB;
    f32* buf = local.buf;
    s32 bstride = local.bufStride;
    *(f32*)((char*)buf + 0) = termB * lbl_80239B34[0] + vec[0];
    *(f32*)((char*)buf + 4) = termB * lbl_80239B34[1] + vec[1];
    *(f32*)((char*)buf + 8) = termB * lbl_80239B34[2] + vec[2];
    *(f32*)((char*)buf + bstride + 0) = negTermA * lbl_80239B28[0] + vec[0];
    *(f32*)((char*)buf + bstride + 4) = negTermA * lbl_80239B28[1] + vec[1];
    *(f32*)((char*)buf + bstride + 8) = negTermA * lbl_80239B28[2] + vec[2];
    *(f32*)((char*)buf + bstride * 2 + 0) = termA * lbl_80239B28[0] + vec[0];
    *(f32*)((char*)buf + bstride * 2 + 4) = termA * lbl_80239B28[1] + vec[1];
    *(f32*)((char*)buf + bstride * 2 + 8) = termA * lbl_80239B28[2] + vec[2];
    *(f32*)((char*)buf + bstride * 3 + 0) = negTermB * lbl_80239B34[0] + vec[0];
    *(f32*)((char*)buf + bstride * 3 + 4) = negTermB * lbl_80239B34[1] + vec[1];
    *(f32*)((char*)buf + bstride * 3 + 8) = negTermB * lbl_80239B34[2] + vec[2];
    fn_1_1E92FC(validated, &local, 0, (char*)buf + bstride * 3);
    void* obj40 = *(void**)(arg0 + 0x40);
    s32 idxA = *(s16*)((char*)obj40 + 0xA) + *(s32*)(*(char**)(arg1 + 0x44) + *(s16*)((char*)obj40 + 8) * 4);
    List* listA = *(List**)(*(char**)(arg1 + 0x10) + idxA * 4);
    s32 countA = listA->count;
    if (countA < listA->cap) {
        listA->count++;
    } else {
        fn_800282F4(listA, countA + 1, 4);
    }
    listA->items[countA] = obj40;
    fn_800F7BCC(arg1_, listA, idxA, listA->items, obj40);
    void* globalObj = lbl_1_bss_5F5C4;
    s32 idxB = *(s16*)((char*)globalObj + 0xA) + *(s32*)(*(char**)(arg1 + 0x44) + *(s16*)((char*)globalObj + 8) * 4);
    List* listB = *(List**)(*(char**)(arg1 + 0x10) + idxB * 4);
    s32 countB = listB->count;
    if (countB < listB->cap) {
        listB->count++;
    } else {
        fn_800282F4(listB, countB + 1, 4);
    }
    listB->items[countB] = globalObj;
    fn_800F7BCC(arg1_, listB, idxB, listB->items, globalObj);
    fn_8012AF7C(*(void**)(arg1 + 0x44), arg0_, arg1_);
    {
        s32 idxP = *(s16*)((char*)globalObj + 0xA) + *(s32*)(*(char**)(arg1 + 0x44) + *(s16*)((char*)globalObj + 8) * 4);
        List* listP = *(List**)(*(char**)(arg1 + 0x10) + idxP * 4);
        void* (*cb)(void*, void*) = *(void* (**)(void*, void*))((char*)listP + 0x1C);
        if (cb != 0) {
            cb(listP->items[listP->count - 1], *(void**)(arg1 + 0x30));
        }
        s32 oldCount = listP->count;
        listP->count = oldCount - 1;
        fn_800F7BCC(arg1_, listP, idxP, (void*)oldCount, 0);
    }
    {
        s32 idxP = *(s16*)((char*)obj40 + 0xA) + *(s32*)(*(char**)(arg1 + 0x44) + *(s16*)((char*)obj40 + 8) * 4);
        List* listP = *(List**)(*(char**)(arg1 + 0x10) + idxP * 4);
        void* (*cb)(void*, void*) = *(void* (**)(void*, void*))((char*)listP + 0x1C);
        if (cb != 0) {
            cb(listP->items[listP->count - 1], *(void**)(arg1 + 0x30));
        }
        s32 oldCount = listP->count;
        listP->count = oldCount - 1;
        fn_800F7BCC(arg1_, listP, idxP, (void*)oldCount, 0);
    }
}
