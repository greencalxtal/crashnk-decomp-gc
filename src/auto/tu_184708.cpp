// REL unit .text 0x184708..0x185D38 (auto/tu_184708), Level data and scene
// object classes.
//
// fn_1_184708  submit a 4-float vector to the object behind
//              self->+0x28->+0x20->+0x10[arg->+0x54], slot +0x74/+0x78/+0x80.
// fn_1_1848F4  recursive search of the scene graph for a target object.
// fn_1_184BC8  per-frame update of one scene object: 64-bit time
//              interpolation, vtable submission, reference-counted link
//              fields, pending-list flush.
// fn_1_185C80  pop one 8-byte element from self's +0xF0 vector.
// fn_1_185C94  set the +0xB0 weight and submit through fn_1_184708.
// fn_1_185CC0  push an 8-byte element onto self's +0xF0 vector.
//
// Offsets, call targets and constants are verified from the retail asm; the
// names are local placeholders.

#include "fake_tgmath.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned long long u64;
typedef signed long long s64;
typedef float f32;
typedef double f64;

struct Vec {
    u8 pad00[0x8];
    s32 count;  // 0x8
    s32 cap;    // 0xC
    void** items;  // 0x10
};

struct CoreObj {
    u8 pad00[0x1C];
    Vec* f1C;  // 0x1C
};

struct Holder20 {
    u8 pad00[0x10];
    void** f10;  // 0x10
};

struct Holder {
    u8 pad00[0x20];
    Holder20* f20;  // 0x20
};

struct Vec4 {
    f32 x, y, z, w;
};

struct TVTable {
    u8 pad00[0x74];
    void (*fn74)(void*, Vec4*);  // 0x74
    void (*fn78)(void*, Vec4*);  // 0x78
    u8 pad7C[0x4];
    void (*fn80)(void*, Vec4*);  // 0x80
};

struct TObj {
    TVTable* vt;  // 0x0
};

// Generic vtable views for the calls in fn_1_184BC8.
struct VtA {
    u8 pad00[0x5C];
    u64 (*fn5C)(void*);  // 0x5C
    u8 pad60[0x14];
    void (*fn74)(void*, s64);  // 0x74
    void (*fn78)(void*);  // 0x78
    u8 pad7C[0x70];
    void (*fnEC)(void*, s64);  // 0xEC
};

struct VtB {
    u8 pad00[0x74];
    void (*fn74)(void*, s64);  // 0x74
};

// ---------------------------------------------------------------------------

#define U8(p, o) (*(u8*)((u8*)(p) + (o)))
#define S8(p, o) (*(s8*)((u8*)(p) + (o)))
#define S16(p, o) (*(s16*)((u8*)(p) + (o)))
#define U32(p, o) (*(u32*)((u8*)(p) + (o)))
#define S32(p, o) (*(s32*)((u8*)(p) + (o)))
#define F32(p, o) (*(f32*)((u8*)(p) + (o)))
#define PTR(p, o) (*(void**)((u8*)(p) + (o)))
#define ARR(p, o, t) ((t*)((u8*)(p) + (o)))

static inline s64 mk64(u32 hi, u32 lo) {
    return ((s64)(s32)hi << 32) | lo;
}

extern "C" {
// Unit functions (C linkage so the object symbol names match retail).
void fn_1_184708(void* self, void* arg);
void* fn_1_1848F4(void* obj, void* target);
s32 fn_1_184BC8(void* arg0, void* arg1, void* arg2);
void fn_1_185C80(void* self);
void fn_1_185C94(void* self, f32 value);
void fn_1_185CC0(void* self, s32 unused, s32 a, s32 b);

// DOL helpers.
u8 fn_8005A5AC(void* field, void* value);
void fn_800282F4(void* vec, s32 count, s32 size);
void fn_800590E4(void* object);
void fn_80117ADC();
void fn_801173DC(void* object, f32* value, f32 scale);
s32 fn_801362B8(void* a, void* b);
void fn_800A66FC(void* out);
void fn_800A68D8(void* m, void* p);
void fn_800A70F4(void* m, void* s, f32 t, f32 one);
void fn_800F7BCC(void* b, void* e, s32 idx);
void fn_800FD42C(void* arg, void* mat);
void fn_800FD4C4(void* arg);
void fn_8012DC70(void* obj);
void fn_8012DC94(void* a, void* b);

// MSL 64-bit helpers (same declarations as rel_184314.cpp).
f32 __cvt_sll_flt(s64 v);
u64 __cvt_dbl_usll(f32 v);
s64 __div2i(s64 a, s64 b);

// REL helpers of other units.
void fn_1_184314(void* a, void* b, void* c);
void fn_1_185C94(void* self, f32 value);
void* fn_1_E9428(void* a, s32 i);
void* fn_1_E9364();
void* fn_1_E9350(void* a, s32 i);
u32 fn_1_E9190(void* a);
u32 fn_1_E9188(void* a);
void fn_1_E9180(void* a);
u32 fn_1_E9374();

// Shared data.
extern u8 lbl_1_bss_498B0[];
extern f32 lbl_1_bss_49DB8[];
extern f32 lbl_1_rodata_16FF0;
extern f32 lbl_1_rodata_17000;
extern f32 lbl_1_rodata_17004;
extern f32 lbl_1_data_1FFB4;
extern f32 lbl_1_data_1FFB8;
extern void* lbl_80239590;
extern void* lbl_8023F728;
extern void* lbl_802408D8;
extern void* lbl_80240950;
}

// ---------------------------------------------------------------------------
// .text:0x0 | 0x184708 | size: 0x1EC

void fn_1_184708(void* self, void* arg) {
    void* holder = PTR(self, 0x28);
    if (holder == 0) {
        return;
    }
    f32 w = F32(arg, 0xB0);
    void* elem = ARR(PTR(PTR(holder, 0x20), 0x10), 0, void*)[S32(arg, 0x54)];
    TObj* obj = (TObj*)(ARR(PTR(PTR(elem, 0x20), 0x10), 0, void*)[0]);

    Vec4 v;
    v.w = w;
    if (U8(arg, 0xF8) != 0) {
        v.x = F32(arg, 0xEC);
        v.y = F32(arg, 0xF0);
        v.z = F32(arg, 0xF4);
        if (U8(self, 0x34) != 0) {
            obj->vt->fn80(obj, &v);
            v.x = F32(arg, 0xEC);
            v.y = F32(arg, 0xF0);
            v.z = F32(arg, 0xF4);
            v.w = w;
            obj->vt->fn78(obj, &v);
        } else {
            obj->vt->fn74(obj, &v);
        }
        return;
    }
    v.x = lbl_1_rodata_16FF0;
    v.y = lbl_1_rodata_16FF0;
    v.z = lbl_1_rodata_16FF0;
    if (U8(self, 0x34) != 0) {
        obj->vt->fn80(obj, &v);
        v.x = lbl_1_rodata_16FF0;
        v.y = lbl_1_rodata_16FF0;
        v.z = lbl_1_rodata_16FF0;
        v.w = w;
        obj->vt->fn78(obj, &v);
    } else {
        obj->vt->fn74(obj, &v);
    }
}

// ---------------------------------------------------------------------------
// .text:0x1EC | 0x1848F4 | size: 0x2D4
//
// Four nested levels of the object tree: at each level an entry is searched
// for `target`; when it is a group (lbl_802408D8) its children are walked and
// the deepest level also descends into the scene-graph nodes returned by
// fn_1_E9350. Returns the first object equal to target, else 0.

void* fn_1_1848F4(void* obj, void* target) {
    if (fn_8005A5AC(obj, target)) {
        return obj;
    }
    if (fn_8005A5AC(obj, lbl_802408D8)) {
        Vec* v1 = ((CoreObj*)obj)->f1C;
        s32 n1 = v1 ? v1->count : 0;
        for (s32 i = 0; i < n1; i++) {
            void* a = v1->items[i];
            if (fn_8005A5AC(a, target)) {
                goto check_a;
            }
            if (!fn_8005A5AC(a, lbl_802408D8)) {
                a = 0;
                goto check_a;
            }
            {
                Vec* v2 = ((CoreObj*)a)->f1C;
                s32 n2 = v2 ? v2->count : 0;
                for (s32 j = 0; j < n2; j++) {
                    void* b = v2->items[j];
                    if (fn_8005A5AC(b, target)) {
                        goto check_b;
                    }
                    if (!fn_8005A5AC(b, lbl_802408D8)) {
                        b = 0;
                        goto check_b;
                    }
                    {
                        Vec* v3 = ((CoreObj*)b)->f1C;
                        s32 n3 = v3 ? v3->count : 0;
                        for (s32 k = 0; k < n3; k++) {
                            void* c = v3->items[k];
                            if (fn_8005A5AC(c, target)) {
                                goto check_c;
                            }
                            if (!fn_8005A5AC(c, lbl_802408D8)) {
                                c = 0;
                                goto check_c;
                            }
                            {
                                s32 n4;
                                if (fn_1_E9188((u8*)c + 0x1C) != 0) {
                                    fn_1_E9180((u8*)c + 0x1C);
                                    n4 = fn_1_E9374();
                                } else {
                                    n4 = 0;
                                }
                                for (s32 m = 0; m < n4; m++) {
                                    void* x = fn_1_E9428(((CoreObj*)c)->f1C, m);
                                    if (fn_8005A5AC(x, target)) {
                                        c = x;
                                        goto check_c;
                                    }
                                    if (fn_8005A5AC(x, fn_1_E9364())) {
                                        u32 cnt = fn_1_E9190(x);
                                        for (u32 t = 0; t < cnt; t++) {
                                            void* r = fn_1_1848F4(fn_1_E9350(x, t), target);
                                            if (r != 0) {
                                                c = r;
                                                goto check_c;
                                            }
                                        }
                                    }
                                }
                                c = 0;
                            }
                        check_c:
                            if (c != 0) {
                                b = c;
                                goto check_b;
                            }
                        }
                        b = 0;
                    }
                check_b:
                    if (b != 0) {
                        a = b;
                        goto check_a;
                    }
                }
                a = 0;
            }
        check_a:
            if (a != 0) {
                return a;
            }
        }
    }
    return 0;
}

// ---------------------------------------------------------------------------
// .text:0x4C0 | 0x184BC8 | size: 0x10B8
//
// arg0 is the owner (its +0x1C holds the object list), arg1 the object and
// arg2 the per-frame state. When the state has no active 64-bit time the
// function just forwards to fn_801362B8; otherwise it resolves the object's
// current entry, interpolates the elapsed time, submits the object through
// its vtable and maintains the reference-counted link fields and the pending
// list at arg0's +0x38.

s32 fn_1_184BC8(void* arg0, void* arg1, void* arg2) {
    s32 sp74;
    s32 sp70;
    void* sp10;
    void* spC;
    void* sp8;
    void* var_r18 = 0;

    if (arg2 == 0) {
        return fn_801362B8(arg1, arg0);
    }
    {
        void* list = PTR(arg0, 0x1C);
        s32 count = list ? S32(list, 0x8) : 0;
        if (count == 0) {
            return 0;
        }
    }
    s32 temp_r24 = S32(arg2, 0x54);
    if (U8(lbl_1_bss_498B0, 0x4B8) == 1 && S32(lbl_1_bss_498B0, 0x4A8) != -1 &&
        S32(arg2, 0x15C) != -1 && S32(lbl_1_bss_498B0, 0x4A8) != S32(arg2, 0x15C)) {
        if (PTR(arg0, 0x5C) == 0) {
            void* vec = PTR(arg0, 0x44);
            s32 idx = S32(vec, 0x8);
            if (idx < S32(vec, 0xC)) {
                S32(vec, 0x8) = idx + 1;
            } else {
                fn_800282F4(vec, idx + 1, 4);
            }
            ARR(PTR(vec, 0x10), 0, f32)[idx] = lbl_1_data_1FFB4;
            vec = PTR(arg0, 0x44);
            idx = S32(vec, 0x8);
            if (idx < S32(vec, 0xC)) {
                S32(vec, 0x8) = idx + 1;
            } else {
                fn_800282F4(vec, idx + 1, 4);
            }
            ARR(PTR(vec, 0x10), 0, f32)[idx] = lbl_1_data_1FFB8;
            if (lbl_80240950 == 0 || !(U32(lbl_80240950, 0x24) & 4)) {
                fn_80117ADC();
            }
            PTR(arg0, 0x5C) = fn_1_1848F4(arg0, lbl_80240950);
            void* p = PTR(PTR(arg0, 0x5C), 0x20);
            if (p != 0) {
                U32(p, 0x4) = U32(p, 0x4) + 1;
            }
            void* old = PTR(arg0, 0x40);
            if (old != 0) {
                U32(old, 0x4) = U32(old, 0x4) - 1;
                if (!(U32(old, 0x4) & 0x7FFFFF)) {
                    fn_800590E4(old);
                }
            }
            PTR(arg0, 0x40) = p;
        }
        {
            void* src = PTR(arg0, 0x44);
            void* dst = PTR(arg0, 0x5C);
            if (src != 0) {
                U32(src, 0x4) = U32(src, 0x4) + 1;
            }
            void* old = PTR(dst, 0x20);
            if (old != 0) {
                U32(old, 0x4) = U32(old, 0x4) - 1;
                if (!(U32(old, 0x4) & 0x7FFFFF)) {
                    fn_800590E4(old);
                }
            }
            PTR(dst, 0x20) = src;
        }
        fn_801173DC(PTR(arg0, 0x5C), &lbl_1_rodata_17004, -1.0f);
    } else {
        void* dst = PTR(arg0, 0x5C);
        if (dst != 0) {
            void* src = PTR(arg0, 0x40);
            if (src != 0) {
                U32(src, 0x4) = U32(src, 0x4) + 1;
            }
            void* old = PTR(dst, 0x20);
            if (old != 0) {
                U32(old, 0x4) = U32(old, 0x4) - 1;
                if (!(U32(old, 0x4) & 0x7FFFFF)) {
                    fn_800590E4(old);
                }
            }
            PTR(dst, 0x20) = src;
            fn_801173DC(PTR(arg0, 0x5C), &lbl_1_rodata_17004, -1.0f);
        }
    }
    if ((S32(lbl_1_bss_498B0, 0x4A8) != -1 && S32(arg2, 0xC8) != -1 &&
         S32(lbl_1_bss_498B0, 0x4A8) != S32(arg2, 0xC8)) ||
        (U32(arg2, 0x24) & 2) || S32(arg2, 0x20) < 0) {
        return 0;
    }
    void* var_r27;
    if (arg1 != 0 && fn_8005A5AC(arg1, lbl_8023F728)) {
        var_r27 = arg1;
    } else {
        var_r27 = 0;
    }
    S32(arg2, 0xDC) = S32(lbl_1_bss_498B0, 0x4A4);
    S32(arg2, 0xD8) = S32(lbl_1_bss_498B0, 0x4A0);
    if (((U32(lbl_1_bss_498B0, 0x4B4) ^ 0) | (U32(lbl_1_bss_498B0, 0x4B0) ^ 0)) != 0) {
        ((VtA*)PTR(var_r27, 0))->fn74(
            var_r27, mk64(U32(lbl_1_bss_498B0, 0x4B0), U32(lbl_1_bss_498B0, 0x4B4)));
    }
    u64 now = ((VtA*)PTR(arg1, 0))->fn5C(arg1);
    s32 now_hi = (s32)(now >> 32);
    u32 now_lo = (u32)now;
    if (((U32(arg2, 0xBC) | U32(arg2, 0xB8)) != 0) &&
        ((U32(arg2, 0xC4) | U32(arg2, 0xC0)) == 0)) {
        U32(arg2, 0xC4) = U32(arg2, 0x2C);
        U32(arg2, 0xC0) = U32(arg2, 0x28);
    }
    fn_1_184314(arg0, arg1, arg2);

    u32 var_r19;
    u32 var_r20;
    u32 var_r23;
    u32 var_r22;
    if (mk64(now_hi, now_lo) - mk64(U32(arg2, 0x40), U32(arg2, 0x44)) <
        mk64(U32(arg2, 0x100), U32(arg2, 0x104))) {
        var_r19 = U32(arg2, 0x48);
        var_r20 = U32(arg2, 0x4C);
    } else {
        u32 temp_r21 = U32(arg2, 0xA8);
        u32 temp_r20 = U32(arg2, 0xAC);
        var_r23 = U32(arg2, 0x28);
        var_r22 = U32(arg2, 0x2C);
        if ((temp_r21 | temp_r20) != 0) {
            if (S32(arg2, 0x58) == 2) {
                s64 v = mk64(var_r23, var_r22);
                s64 lim = mk64(temp_r21, temp_r20);
                s64 step = mk64(U32(arg2, 0x38), U32(arg2, 0x3C));
                if (lim < v - step) {
                    v = lim + step;
                }
                var_r23 = (u32)(v >> 32);
                var_r22 = (u32)v;
                {
                    void* p = PTR(arg0, 0x50);
                    if (p != 0 && (U32(arg2, 0x16C) | U32(arg2, 0x168)) != 0 &&
                        mk64(U32(arg2, 0x168), U32(arg2, 0x16C)) <
                            mk64(var_r23, var_r22)) {
                        s32 i = 0;
                        sp70 = S32(arg2, 0x170);
                        sp74 = S32(arg2, 0x174);
                        void* entry = ARR(PTR(PTR(PTR(p, 0x18), 0x20), 0x10), 0,
                                          void*)[temp_r24];
                        void* v25 = PTR(PTR(entry, 0x20), 0x18);
                        while (i < S32(v25, 0x8)) {
                            void* e = ARR(PTR(v25, 0x10), 0, void*)[i];
                            u32 part = (var_r22 << 14) | (var_r22 >> 18);
                            part = (part & ~0xFFFFC000u) | (var_r23 << 14);
                            u64 prod = __cvt_dbl_usll((f32)part * F32(e, 0x38)) << 18;
                            u32 lo = (u32)prod;
                            u32 hi = (u32)(prod >> 32);
                            u32 nlo = (u32)sp74 - lo;
                            u32 nhi = (u32)sp70 - hi - ((u32)sp74 < lo ? 1 : 0);
                            S32(e, 0x44) = (s32)nlo;
                            S32(e, 0x40) = (s32)nhi;
                            i++;
                        }
                        U32(arg2, 0x16C) = var_r22;
                        U32(arg2, 0x168) = var_r23;
                    }
                }
            }
            if (U32(arg2, 0x24) & 4) {
                u64 d = mk64(temp_r21, temp_r20) - mk64(var_r23, var_r22);
                var_r22 = (u32)d;
                var_r23 = (u32)(d >> 32);
            }
        }
        U32(arg2, 0x44) = now_lo;
        var_r20 = var_r22;
        var_r19 = var_r23;
        U32(arg2, 0x40) = (u32)now_hi;
        U32(arg2, 0x4C) = var_r22;
        U32(arg2, 0x48) = var_r23;
    }

    if ((U32(arg2, 0xB8) | U32(arg2, 0xBC)) != 0) {
        s64 elapsed =
            mk64(var_r19, var_r20) - mk64(U32(arg2, 0xC0), U32(arg2, 0xC4));
        s64 q = __div2i(elapsed, 1000000);
        s64 interval = mk64(U32(arg2, 0xB8), U32(arg2, 0xBC));
        if (interval < q) {
            U32(arg2, 0xBC) = 0;
            U32(arg2, 0xB8) = 0;
            U32(arg2, 0xC4) = 0;
            U32(arg2, 0xC0) = 0;
            fn_1_185C94(arg2, lbl_1_rodata_17000);
        } else {
            f32 iv = __cvt_sll_flt(interval);
            fn_1_185C94(arg2, 1.0f - (__cvt_sll_flt(q) / iv));
        }
        fn_1_184708(arg0, arg2);
    }

    s32 var_r14 = S32(arg2, 0x20);
    {
        void* vec = PTR(arg0, 0x58);
        if (var_r14 < S32(vec, 0x8)) {
            var_r14 = ARR(PTR(vec, 0x10), 0, s32)[var_r14];
        }
    }
    {
        s32 cur = S32(arg0, 0x24);
        if (cur != var_r14) {
            void* tab = PTR(arg0, 0x4C);
            if (tab != 0) {
                if (cur >= 0 && cur < S32(tab, 0x8)) {
                    void* e = ARR(PTR(tab, 0x10), 0, void*)[cur];
                    void* l = PTR(e, 0x8);
                    for (s32 i = 0; i < S32(l, 0x8); i++) {
                        fn_8012DC70(ARR(PTR(l, 0x10), 0, void*)[i]);
                    }
                }
                if (var_r14 >= 0) {
                    void* tab2 = PTR(arg0, 0x4C);
                    if (var_r14 < S32(tab2, 0x8)) {
                        void* e = ARR(PTR(tab2, 0x10), 0, void*)[var_r14];
                        void* l = PTR(e, 0x8);
                        for (s32 i = 0; i < S32(l, 0x8); i++) {
                            s32 item = ARR(PTR(l, 0x10), 0, s32)[i];
                            void* sub = ARR(PTR(PTR(e, 0xC), 0x10), 0, void*)[i];
                            fn_8012DC70((void*)item);
                            for (s32 j = 0; j < S32(sub, 0x8); j++) {
                                fn_8012DC94((void*)item,
                                            ARR(PTR(sub, 0x10), 0, void*)[j]);
                            }
                        }
                    }
                }
            }
            S32(arg0, 0x24) = var_r14;
        }
    }
    {
        void* vec = PTR(arg0, 0x48);
        for (s32 i = 0; i < S32(vec, 0x8); i++) {
            void* e = ARR(PTR(vec, 0x10), 0, void*)[i];
            S32(e, 0x10) = var_r14;
            void* cnt = PTR(e, 0x8);
            s32 idx = S32(e, 0x10);
            void* item;
            if (idx >= S32(cnt, 0x8)) {
                item = 0;
            } else {
                item = ARR(PTR(cnt, 0x10), 0, void*)[idx];
            }
            if (item != 0) {
                ((VtA*)PTR(item, 0))
                    ->fnEC(item, mk64(U32(arg2, 0x38), U32(arg2, 0x3C)));
            }
        }
    }
    {
        void* p = PTR(arg0, 0x50);
        if (p != 0) {
            U32(PTR(p, 0x18), 0x28) = (u32)temp_r24;
        }
    }
    {
        void* vec = PTR(arg0, 0x20);
        for (s32 i = 0; i < S32(vec, 0x8); i++) {
            void* e = ARR(PTR(vec, 0x10), 0, void*)[i];
            S32(e, 0x28) = temp_r24;
        }
    }

    u8 var_r21_4 = 1;
    if (U8(arg2, 0xFA) == 0 && U8(arg2, 0xF9) == 0) {
        var_r21_4 = 0;
    }
    if (var_r27 != 0) {
        ((VtB*)PTR(var_r27, 0))->fn74(var_r27, mk64(var_r19, var_r20));
        if (var_r21_4 != 0) {
            f32 mat[16];
            f32 scale[3];
            fn_800A66FC(mat);
            void* b = PTR(var_r27, 0x34);
            s32 idx = S32(lbl_80239590, 0x8);
            s32 off = ARR(PTR(b, 0x44), 0, s32)[idx];
            void* e = ARR(PTR(PTR(b, 0x10), 0x10), 0, void*)[off];
            void* item;
            {
                s32 n = S32(e, 0x18);
                if (n >= 0) {
                    item = ARR(PTR(e, 0x10), 0, void*)[n];
                } else {
                    s32 c = S32(e, 0x8);
                    if (c != 0) {
                        item = ARR(PTR(e, 0x10), 0, void*)[c - 1];
                    } else {
                        item = PTR(e, 0x14);
                    }
                }
            }
            if ((u8*)item + 0xC != 0) {
                void* e2 = ARR(PTR(PTR(b, 0x10), 0x10), 0, void*)[off];
                void* item2;
                {
                    s32 n = S32(e2, 0x18);
                    if (n >= 0) {
                        item2 = ARR(PTR(e2, 0x10), 0, void*)[n];
                    } else {
                        s32 c = S32(e2, 0x8);
                        if (c != 0) {
                            item2 = ARR(PTR(e2, 0x10), 0, void*)[c - 1];
                        } else {
                            item2 = PTR(e2, 0x14);
                        }
                    }
                }
                for (s32 t = 0; t < 16; t++) {
                    mat[t] = F32(item2, 0xC + t * 4);
                }
                if (U8(arg2, 0xFA) != 0) {
                    fn_800A68D8(mat, (u8*)arg2 + 0x64);
                }
                if (U8(arg2, 0xF9) != 0) {
                    f32 dx = F32(lbl_1_bss_49DB8, 0) - F32(var_r27, 0xD4);
                    f32 dy = F32(lbl_1_bss_49DB8, 4) - F32(var_r27, 0xD8);
                    f32 dz = F32(lbl_1_bss_49DB8, 8) - F32(var_r27, 0xDC);
                    if (S8(lbl_1_bss_498B0, 0x4C0) == 0) {
                        U8(lbl_1_bss_498B0, 0x4C0) = 1;
                        F32(lbl_1_bss_498B0, 0x4BC) = 60.0f;
                    }
                    if (S8(lbl_1_bss_498B0, 0x4C8) == 0) {
                        U8(lbl_1_bss_498B0, 0x4C8) = 1;
                        F32(lbl_1_bss_498B0, 0x4C4) = 1.0f;
                    }
                    if (S8(lbl_1_bss_498B0, 0x4D0) == 0) {
                        U8(lbl_1_bss_498B0, 0x4D0) = 1;
                        F32(lbl_1_bss_498B0, 0x4CC) = 1.5f;
                    }
                    f32 d2 = dz * dz + (dx * dx + dy * dy);
                    if (d2 > 0.0f) {
                        d2 = sqrtf(d2);
                    }
                    f32 d = d2;
                    if (d2 > F32(lbl_1_bss_498B0, 0x4BC)) {
                        d = F32(lbl_1_bss_498B0, 0x4BC);
                    }
                    if (d > F32(lbl_1_bss_498B0, 0x4C4)) {
                        f32 t = (F32(lbl_1_bss_498B0, 0x4CC) - 1.0f) /
                                (F32(lbl_1_bss_498B0, 0x4BC) -
                                 F32(lbl_1_bss_498B0, 0x4C4));
                        f32 f = t * d + (1.0f - t);
                        scale[0] = f;
                        scale[1] = f;
                        scale[2] = f;
                        fn_800A70F4(mat, scale, t, 1.0f);
                    }
                }
            } else {
                for (s32 t = 0; t < 16; t++) {
                    mat[t] = F32(arg2, 0x64 + t * 4);
                }
            }
            fn_800FD42C(var_r27, mat);
        }
        U32(arg2, 0x160) = U32(arg2, 0x160) + 1;
    }

    if (U8(arg0, 0x3C) == 0 && PTR(arg0, 0x38) != 0) {
        U8(arg0, 0x3C) = 1;
        void* b = PTR(var_r27, 0x34);
        void* vec = PTR(PTR(arg0, 0x38), 0x20);
        void** it = ARR(PTR(vec, 0x10), 0, void*);
        void** end = it + S32(vec, 0x8);
        for (; it < end; it++) {
            void* e = *it;
            s32 idx = S16(e, 0xA) + ARR(PTR(b, 0x44), 0, s32)[S16(e, 0x8)];
            sp10 = e;
            void* o = ARR(PTR(PTR(b, 0x10), 0x10), 0, void*)[idx];
            s32 n = S32(o, 0x8);
            if (n < S32(o, 0xC)) {
                S32(o, 0x8) = n + 1;
            } else {
                fn_800282F4(o, n + 1, 4);
            }
            void* items = PTR(o, 0x10);
            ARR(items, 0, void*)[n] = sp10;
            fn_800F7BCC(b, o, idx);
        }
    }

    u8 var_r14_2 = 0;
    if (var_r27 != 0 && (F32(arg2, 0xB0) < 1.0f || U8(arg2, 0xF8) != 0)) {
        var_r14_2 = 1;
    }
    if (var_r14_2 != 0) {
        void* b = PTR(var_r27, 0x34);
        void* entry =
            ARR(PTR(PTR(PTR(arg0, 0x28), 0x20), 0x10), 0, void*)[temp_r24];
        var_r18 = ARR(PTR(PTR(entry, 0x20), 0x10), 0, void*)[0];
        spC = var_r18;
        s32 idx = S16(var_r18, 0xA) + ARR(PTR(b, 0x44), 0, s32)[S16(var_r18, 0x8)];
        void* o = ARR(PTR(PTR(b, 0x10), 0x10), 0, void*)[idx];
        s32 n = S32(o, 0x8);
        if (n < S32(o, 0xC)) {
            S32(o, 0x8) = n + 1;
        } else {
            fn_800282F4(o, n + 1, 4);
        }
        void* items = PTR(o, 0x10);
        ARR(items, 0, void*)[n] = spC;
        fn_800F7BCC(b, o, idx);
    }
    if (U8(arg2, 0x159) == 1) {
        void* b = PTR(var_r27, 0x34);
        void* e = PTR(lbl_1_bss_498B0, 0x4AC);
        s32 idx = S16(e, 0xA) + ARR(PTR(b, 0x44), 0, s32)[S16(e, 0x8)];
        sp8 = e;
        void* o = ARR(PTR(PTR(b, 0x10), 0x10), 0, void*)[idx];
        s32 n = S32(o, 0x8);
        if (n < S32(o, 0xC)) {
            S32(o, 0x8) = n + 1;
        } else {
            fn_800282F4(o, n + 1, 4);
        }
        void* items = PTR(o, 0x10);
        ARR(items, 0, void*)[n] = sp8;
        fn_800F7BCC(b, o, idx);
    }

    s32 ret = fn_801362B8(arg1, arg0);

    if (U8(arg2, 0x159) == 1) {
        void* b = PTR(var_r27, 0x34);
        void* e = PTR(lbl_1_bss_498B0, 0x4AC);
        s32 idx = S16(e, 0xA) + ARR(PTR(b, 0x44), 0, s32)[S16(e, 0x8)];
        void* o = ARR(PTR(PTR(b, 0x10), 0x10), 0, void*)[idx];
        void (*cb)(void*, u32) = (void (*)(void*, u32))PTR(o, 0x1C);
        if (cb != 0) {
            cb(ARR(PTR(o, 0x10), 0, void*)[S32(o, 0x8) - 1], (u32)S32(b, 0x30));
        }
        s32 n = S32(o, 0x8);
        S32(o, 0x8) = n - 1;
        fn_800F7BCC(b, o, idx);
    }
    {
        void* p = PTR(arg0, 0x5C);
        if (p != 0) {
            void* src = PTR(arg0, 0x40);
            if (src != 0) {
                U32(src, 0x4) = U32(src, 0x4) + 1;
            }
            void* old = PTR(p, 0x20);
            if (old != 0) {
                U32(old, 0x4) = U32(old, 0x4) - 1;
                if (!(U32(old, 0x4) & 0x7FFFFF)) {
                    fn_800590E4(old);
                }
            }
            PTR(p, 0x20) = src;
        }
    }
    if (var_r14_2 != 0) {
        void* b = PTR(var_r27, 0x34);
        s32 idx =
            S16(var_r18, 0xA) + ARR(PTR(b, 0x44), 0, s32)[S16(var_r18, 0x8)];
        void* o = ARR(PTR(PTR(b, 0x10), 0x10), 0, void*)[idx];
        void (*cb)(void*, u32) = (void (*)(void*, u32))PTR(o, 0x1C);
        if (cb != 0) {
            cb(ARR(PTR(o, 0x10), 0, void*)[S32(o, 0x8) - 1], (u32)S32(b, 0x30));
        }
        s32 n = S32(o, 0x8);
        S32(o, 0x8) = n - 1;
        fn_800F7BCC(b, o, idx);
    }
    if (U8(arg2, 0x108) != 0 && U8(arg0, 0x3C) != 0 && PTR(arg0, 0x38) != 0) {
        U8(arg0, 0x3C) = 0;
        void* b = PTR(var_r27, 0x34);
        void* vec = PTR(PTR(arg0, 0x38), 0x20);
        void** items = ARR(PTR(vec, 0x10), 0, void*);
        void** end = items + S32(vec, 0x8);
        if (end != 0) {
            void** it = end - 1;
            while (it >= items) {
                void* e = *it;
                s32 idx = S16(e, 0xA) + ARR(PTR(b, 0x44), 0, s32)[S16(e, 0x8)];
                void* o = ARR(PTR(PTR(b, 0x10), 0x10), 0, void*)[idx];
                void (*cb)(void*, u32) = (void (*)(void*, u32))PTR(o, 0x1C);
                if (cb != 0) {
                    cb(ARR(PTR(o, 0x10), 0, void*)[S32(o, 0x8) - 1],
                       (u32)S32(b, 0x30));
                }
                s32 n = S32(o, 0x8);
                S32(o, 0x8) = n - 1;
                fn_800F7BCC(b, o, idx);
                it--;
            }
        }
    }
    if (var_r27 != 0) {
        ((VtA*)PTR(var_r27, 0))->fn78(var_r27);
        if (var_r21_4 != 0) {
            fn_800FD4C4(var_r27);
        }
    }
    if ((U32(lbl_1_bss_498B0, 0x4B4) | U32(lbl_1_bss_498B0, 0x4B0)) != 0) {
        ((VtA*)PTR(var_r27, 0))->fn78(var_r27);
    }
    return ret;
}

// ---------------------------------------------------------------------------
// .text:0x1578 | 0x185C80 | size: 0x14

void fn_1_185C80(void* self) {
    Vec* v = (Vec*)PTR(self, 0xF0);
    v->count = v->count - 1;
}

// ---------------------------------------------------------------------------
// .text:0x158C | 0x185C94 | size: 0x2C

void fn_1_185C94(void* self, f32 value) {
    F32(self, 0xB0) = value;
    fn_1_184708(PTR(self, 0x1C), self);
}

// ---------------------------------------------------------------------------
// .text:0x15B8 | 0x185CC0 | size: 0x78

void fn_1_185CC0(void* self, s32 unused, s32 a, s32 b) {
    Vec* v = (Vec*)PTR(self, 0xF0);
    s32 idx = v->count;
    if (idx < v->cap) {
        v->count = idx + 1;
    } else {
        fn_800282F4(v, idx + 1, 8);
    }
    s32* e = (s32*)v->items + idx * 2;
    e[1] = b;
    e[0] = a;
}
