// Cut from the unit at 0x21B16C: only .text 0x21B16C..0x21BB64; the rest of that
// range is owned by other units.
// REL unit .text 0x21B16C..0x21BF4C: node-matrix callback
// (fn_1_21B16C, registered by fn_1_21B350), the orthonormal basis
// build (fn_1_21B3B8) and its caller (fn_1_21BB64), plus the
// +0x18 slot forwards (fn_1_21BDC4/fn_1_21BE0C), the dual
// slot-0x54 + fn_800E8744 forwards (fn_1_21BE64) and the
// fn_800E9880 store (fn_1_21BF10). Call arguments verified in
// retail registers (fn_800A67F4 is 3-arg, fn_800E8744 is 3-arg
// with the +0x24 field in r4, fn_800AD72C is 3-pointer).
// Names are local placeholders: only offsets, slots and call
// targets are verified from retail.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed long s32;
typedef float f32;
typedef double f64;

extern void* lbl_80239590;
extern char lbl_802399F0[];
extern s32 lbl_8023F720;
extern void* lbl_1_bss_5D958;

extern "C" {
void fn_800590E4(void* obj);
void fn_80093924(void);
void fn_800980E0(void);
void fn_80098118(void);
void fn_800A66FC(void* out);
void fn_800A67F4(void* out, void* a, void* b);
void fn_800A68D8(void* a, void* b);
void fn_800A6EE0(void* a, void* b);
void fn_800A6EFC(void* a, void* b);
void fn_800A8804(void* a, void* b, s32 c);
void fn_800AD72C(f32* out, f32* a, f32* b);
void fn_800AD880(f32* out, f32* mat, f32* vec);
void fn_800E8744(s32 a, s32 b, s32 c);
s32 fn_800E9880(s32 a, s32 b, s32 c);
void fn_800F77D4(void* a, void* b);
void fn_800F787C(void* a, void* b);
void fn_8012E2EC(void* list, void* fn);
s32 fn_801362B8(void* a, void* b);
void fn_801361E0(s32 a, void* b, void* fn, void** slot);
void fn_1_21A398(void);
void fn_1_21B3B8(f32* out, f32* a, f32* b);
}

extern "C" void fn_1_21BB64(void* arg0, void* arg1, void* arg2, void* arg3);

struct RefObj {
    void* vt;   // +0x00
    s32 refs;   // +0x04
};

static inline void refAssign(RefObj** slot, RefObj* val) {
    if (val != 0) {
        val->refs++;
    }
    RefObj* old = *slot;
    if (old != 0) {
        old->refs--;
        if ((old->refs & 0x7FFFFF) == 0) {
            fn_800590E4(old);
        }
    }
    *slot = val;
}

static inline void normalizeVec(f32* v) {
    f32 lenSq = v[2] * v[2] + (v[0] * v[0] + v[1] * v[1]);
    if (lenSq > 0.0f) {
        f64 y = __frsqrte((f64)lenSq);
        y = 0.5 * y * (3.0 - (f64)lenSq * (y * y));
        y = 0.5 * y * (3.0 - (f64)lenSq * (y * y));
        y = 0.5 * y * (3.0 - (f64)lenSq * (y * y));
        f32 len = (f32)((f64)lenSq * y);
        f32 inv = 1.0f / len;
        v[0] *= inv;
        v[1] *= inv;
        v[2] *= inv;
    }
}

extern "C" s32 fn_1_21B16C(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* obj34 = *(char**)(arg0 + 0x34);
    s32 idx1 = *(s32*)((char*)lbl_80239590 + 8);
    s32 idx2 = *(s32*)(*(char**)(obj34 + 0x44) + idx1 * 4);
    char* node = *(char**)(*(char**)(*(char**)(obj34 + 0x10) + 0x10) + idx2 * 4);
    s32 count = *(s32*)(node + 8);
    void* var = 0;
    if (count != 0) {
        var = *(void**)(*(char**)(node + 0x10) + (count - 1) * 4);
    }
    f32 buf8[16];
    fn_800A66FC(buf8);
    f32 out88[16];
    if (var != 0) {
        fn_800A8804((char*)var + 0x0C, buf8, 0);
        buf8[4] = buf8[8];
        buf8[5] = buf8[10];
        buf8[6] = 0.0f;
        f32 buf48[16];
        fn_800A67F4(buf48, (char*)var + 0x0C, arg0 + 0xA4);
        fn_1_21BB64(arg1_, out88, buf48, arg0 + 0xA4);
    } else {
        fn_800A66FC(buf8);
        fn_1_21BB64(arg1_, out88, lbl_802399F0, arg0 + 0xA4);
    }
    char* list = *(char**)(arg0 + 0x48);
    if (*(s32*)(list + 0x14) >= *(s32*)(list + 8)) {
        fn_8012E2EC(list, (void*)&fn_80093924);
    }
    s32 oldIdx = *(s32*)(list + 0x14);
    *(s32*)(list + 0x14) = oldIdx + 1;
    RefObj* popped = *(RefObj**)(*(char**)(list + 0x10) + oldIdx * 4);
    refAssign((RefObj**)((char*)arg1_ + 0x3C), popped);
    fn_800A67F4((char*)popped + 0x0C, out88, arg0 + 0x64);
    fn_800A68D8((char*)popped + 0x0C, buf8);
    fn_800F77D4(*(void**)(arg0 + 0x34), popped);
    s32 r = fn_801362B8(arg0_, arg1_);
    fn_800F787C(*(void**)(arg0 + 0x34), popped);
    return r == 2 ? 2 : 0;
}

extern "C" void fn_1_21B350(void) {
    s32 temp = lbl_8023F720;
    if (lbl_1_bss_5D958 == 0 || (*(s32*)((char*)lbl_1_bss_5D958 + 0x24) & 4) == 0) {
        fn_1_21A398();
    }
    fn_801361E0(temp, lbl_1_bss_5D958, (void*)&fn_1_21B16C, &lbl_1_bss_5D958);
}

extern "C" void fn_1_21B3B8(f32* out, f32* arg1, f32* arg2) {
    f32 a[3];
    f32 b[3];
    a[0] = arg1[0];
    a[1] = arg1[1];
    a[2] = arg1[2];
    b[0] = arg2[0];
    b[1] = arg2[1];
    b[2] = arg2[2];
    normalizeVec(a);
    normalizeVec(b);
    f32 dot = a[2] * b[2] + (a[0] * b[0] + a[1] * b[1]);
    if (dot < 0.0f) {
        dot = -dot;
    }
    f32 d = dot - 1.0f;
    if (d < 0.0f) {
        d = -d;
    }
    f32 row0[3];
    f32 row2[3];
    if (d < 0.000001f) {
        row0[0] = 1.0f;
        row0[1] = 0.0f;
        row0[2] = 0.0f;
        f32 dot2 = a[2] * 0.0f + (a[0] * 1.0f + a[1] * 0.0f);
        if (dot2 < 0.0f) {
            dot2 = -dot2;
        }
        f32 d2 = dot2 - 1.0f;
        if (d2 < 0.0f) {
            d2 = -d2;
        }
        if (d2 < 0.000001f) {
            row2[0] = 0.0f;
            row2[1] = 0.0f;
            row2[2] = 1.0f;
            fn_800AD72C(row0, a, row2);
            normalizeVec(row0);
            fn_800AD72C(row2, row0, a);
            normalizeVec(row2);
        } else {
            fn_800AD72C(row2, row0, a);
            normalizeVec(row2);
            fn_800AD72C(row0, a, row2);
            normalizeVec(row0);
        }
    } else {
        fn_800AD72C(row0, a, b);
        normalizeVec(row0);
        fn_800AD72C(row2, row0, arg1);
        normalizeVec(row2);
    }
    out[0] = row0[0];
    out[1] = row0[1];
    out[2] = row0[2];
    out[3] = 0.0f;
    out[4] = a[0];
    out[5] = a[1];
    out[6] = a[2];
    out[7] = 0.0f;
    out[8] = row2[0];
    out[9] = row2[1];
    out[10] = row2[2];
    out[11] = 0.0f;
    out[12] = 0.0f;
    out[13] = 0.0f;
    out[14] = 0.0f;
    out[15] = 1.0f;
}

extern "C" void fn_1_21BB64(void* arg0_, void* arg1_, void* arg2_, void* arg3_);

extern "C" void fn_1_21BDC4(void* arg0_);

extern "C" void fn_1_21BE0C(void* arg0_, s32 arg1);

extern "C" void fn_1_21BE64(void* arg0_, s32 arg1);

extern "C" void fn_1_21BF10(void* arg0_, s32 arg1);
