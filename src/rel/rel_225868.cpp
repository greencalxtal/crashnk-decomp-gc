// REL unit .text 0x225868..0x225F68: fn_1_225868 validates both
// arguments, returns 2 when fn_801362B8(arg0, arg1) does, else runs
// slots +0x64/+0x9C and fn_1_2259D0 then swaps the +0xC holder with
// +0x90; fn_1_2259D0 projects each arg0+0x88 entry along the
// arg1->unk34 chain vector (frsqrte normalization), gates on the
// lbl_802395D0 chain dot products, and writes the randomized
// four-entry float table through slot +0x2C of lbl_1_bss_5F638.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;
typedef float f32;
typedef double f64;

extern "C" void fn_800590E4(void* p);

struct RefObj {
    void* vt;
    u32 refs;       // +0x04
};

extern void* lbl_8023F728;
extern s32 lbl_1_bss_5F05C;
extern void* lbl_80239590;
extern void* lbl_802395D0;
extern char lbl_1_bss_5F638[];
extern float lbl_1_rodata_17944;
extern float lbl_1_rodata_17948;
extern float lbl_1_rodata_17950;
extern float lbl_1_rodata_1792C;
extern u8 lbl_1_bss_5F628;
extern void* lbl_1_bss_56B98;

extern "C" {
u8 fn_8005A5AC(void* obj, void* tag);
s32 fn_801362B8(void* arg0, void* arg1);
void fn_800590E4(void* p);
void fn_1_2259D0(void* arg0, void* arg1);
void fn_1_1E7A2C(void* globalVal, void* a, void* b, void* c, void* d, s32 e);
void fn_800AD8E4(f32* out, void* src, void* src2);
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

extern "C" s32 fn_1_225868(void* arg0_, void* arg1_) {
    if (lbl_1_bss_5F628 == 1) {
        return 0;
    }
    RefObj* var31 = 0;
    if (arg0_ != 0 && fn_8005A5AC(arg0_, lbl_8023F728) != 0) {
        var31 = (RefObj*)arg0_;
    }
    RefObj* var30 = 0;
    if (arg1_ != 0 && fn_8005A5AC(arg1_, (void*)lbl_1_bss_5F05C) != 0) {
        var30 = (RefObj*)arg1_;
    }
    if (fn_801362B8(arg0_, arg1_) == 2) {
        return 2;
    }
    ((void (**)(void*, int, int))var30->vt)[0x64 / 4](var30, 0xC, 0);
    ((void (**)(void*, void*))var30->vt)[0x9C / 4](var30, var31);
    fn_1_2259D0(var30, var31);
    ((void (**)(void*, void*, int))var30->vt)[0xA0 / 4](var30, var31, 0);
    RefObj* temp31 = *(RefObj**)((char*)var30 + 0x90);
    if (temp31 != 0) {
        temp31->refs++;
    }
    RefObj* old = *(RefObj**)((char*)var30 + 0xC);
    if (old != 0) {
        old->refs--;
        if ((old->refs & 0x7FFFFF) == 0) fn_800590E4(old);
    }
    *(void**)((char*)var30 + 0xC) = temp31;
    return 0;
}

extern "C" void fn_1_2259D0(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    f32 sp18[2];
    f32 sp14[2];
    f32 sp10v[2];
    f32 spCv[2];
    s32 e = *(s32*)(arg1 + 0x3C);
    fn_1_1E7A2C(lbl_1_bss_56B98, sp18, sp14, sp10v, spCv, e);
    char* list84 = *(char**)(arg0 + 0x84);
    s32 count84 = *(s32*)(list84 + 8);
    s32 i = 0;
    s32 byteOff = 0;
    s32 outOff = 0;
    while (i < count84) {
        char* obj34a = *(char**)(arg1 + 0x34);
        char* var = resolveChain(obj34a, lbl_80239590);
        f32 vec[3];
        fn_800AD8E4(vec, *(char**)(list84 + 0x10) + byteOff, var + 0xC);
        f32 lenSq = vec[2] * vec[2] + vec[0] * vec[0] + vec[1] * vec[1];
        f32 len = lenSq;
        if (lenSq > 0.0f) {
            len = sqrtApprox(lenSq);
        }
        f32 inv = 1.0f / len;
        f32 neg64 = -*(f32*)(arg0 + 0x64);
        vec[0] += neg64 * (vec[0] * inv);
        vec[1] += neg64 * (vec[1] * inv);
        vec[2] += neg64 * (vec[2] * inv);
        if (!(-vec[2] > *(f32*)(arg0 + 0x7C))) {
            char* obj34b = *(char**)(arg1 + 0x34);
            char* var2 = resolveChain(obj34b, lbl_802395D0);
            f32 vec2[3];
            fn_800AD8E4(vec2, vec, var2 + 0xC);
            if (!(vec2[0] < -1.0f) && !(vec2[0] > 1.0f) && !(vec2[1] < -1.0f) && !(vec2[1] > 1.0f)) {
                char* outEntry = *(char**)(arg0 + 0x88) + outOff;
                *(f32*)(outEntry + 0xC) = vec[0];
                *(f32*)(outEntry + 0x10) = vec[1];
                *(f32*)(outEntry + 0x14) = vec[2];
                f32 varF28;
                f32 varF27;
                if (*(u8*)(arg0 + 0x60) != 0) {
                    f32 two58 = 2.0f * *(f32*)(arg0 + 0x58);
                    f32 a28 = two58 / (f32)sp10v[0];
                    char* obj34c = *(char**)(arg1 + 0x34);
                    char* var4 = resolveChain(obj34c, lbl_802395D0);
                    f32 vec4[3];
                    f32 sp1C0 = 1.0f;
                    f32 sp200 = 1.0f;
                    fn_800AD8E4(&sp1C0, &sp1C0, var4 + 0xC);
                    f32 a1 = sp1C0;
                    if (a1 < 0.0f) {
                        a1 = -a1;
                    }
                    varF28 = a28 / a1;
                    f32 a2 = sp200;
                    if (a2 < 0.0f) {
                        a2 = -a2;
                    }
                    varF27 = (two58 / (f32)spCv[0]) / a2;
                    (void)vec4;
                } else {
                    varF28 = *(f32*)(arg0 + 0x58);
                    varF27 = varF28;
                }
                f32 f5C = *(f32*)(arg0 + 0x5C);
                f32 r1 = (f32)(((u32 (**)(void*))*(void**)lbl_1_bss_5F638)[0x2C / 4](lbl_1_bss_5F638));
                f32 r2 = ((f32 (**)(void*, f32, f32, f32))*(void**)lbl_1_bss_5F638)[0x2C / 4](lbl_1_bss_5F638, r1, lbl_1_rodata_17944, lbl_1_rodata_1792C);
                *(f32*)(outEntry + 0x18) = varF28 * (1.0f + ((f5C * (2.0f * (r1 / 2147483648.0f))) - f5C));
                *(f32*)(outEntry + 0x1C) = varF27 * (1.0f + ((f5C * (2.0f * (r2 / 2147483648.0f))) - f5C));
                f32 ratio = (*(f32*)(arg0 + 0x7C) + vec[2]) / (*(f32*)(arg0 + 0x7C) - *(f32*)(arg0 + 0x78));
                if (ratio >= 1.0f) {
                    ratio = 1.0f;
                }
                if (ratio <= 0.0f) {
                    ratio = 0.0f;
                }
                *(f32*)(outEntry + 0x24) = ratio;
                *(void**)(*(char**)(arg0 + 0x50) + (*(s32*)(arg0 + 0x4C) * 0x10) + 0xC) = outEntry;
                (*(s32*)(arg0 + 0x4C))++;
            }
        }
        i++;
        byteOff += 0xC;
        outOff += 0x34;
    }
}
