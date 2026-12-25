// REL unit .text 0x1FDCF8..0x1FE4B4: matrix-object creation
// (fn_1_1FDCF8), teardown via fn_1_1FCE6C (fn_1_1FDED8) and the
// bucket-append/remove dispatch (fn_1_1FDF34). Verified against
// the retail disassembly (fn_1_1E7568 takes (obj, arg1, arg0, 0);
// fn_1_1FEEB0 takes (arg0->f60, arg1); fn_1_1FD344 takes
// (arg0->f5C, dt) with dt from the slot 0x5C stamp scaled by
// lbl_1_rodata_17568).
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments; GC/2.7 register allocation/scheduling differs.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef signed long long s64;
typedef signed short s16;
typedef float f32;
typedef double f64;

struct Rt { void** vt; u32 rc; };

struct Holder {
    void** vt;        // +0x00
    u32 rc;           // +0x04
    s16 f8;           // +0x08
    s16 fA;           // +0x0A
};

struct List {
    void** vt;        // +0x00
    u32 rc;           // +0x04
    s32 count8;       // +0x08
    s32 capC;         // +0x0C
    void** items10;   // +0x10
    u8 pad14[0x1C - 0x14];
    void* f1C;        // +0x1C
};

struct Ctx {
    u8 pad00[0x10];
    void* f10Holder;  // +0x10
    u8 pad14[0x30 - 0x14];
    s32 f30;          // +0x30
    u8 pad34[0x44 - 0x34];
    s32* arr44;       // +0x44
};

struct Self {
    void** vt;        // +0x00
    u8 pad04[0x24 - 4];
    f32 f24;          // +0x24
    f32 f28;          // +0x28
    f32 f2C;          // +0x2C
    f32 f30;          // +0x30
    f32 f34;          // +0x34
    f32 f38;          // +0x38
    f32 f3C;          // +0x3C
    f32 f40;          // +0x40
    f32 f44;          // +0x44
    f32 f48;          // +0x48
    f32 f4C;          // +0x4C
    f32 f50;          // +0x50
    f32 f54;          // +0x54
    f32 f58;          // +0x58
    Rt* f5C;          // +0x5C
    Rt* f60;          // +0x60
    Rt* f64;          // +0x64
    Rt* f68;          // +0x68
    Rt* f6C;          // +0x6C
    Rt* f70;          // +0x70
    Rt* f74;          // +0x74
    Rt* f78;          // +0x78
    Rt* f7C;          // +0x7C
    Rt* f80;          // +0x80
    u8 byte84;        // +0x84
};

struct Vt74 {
    u8 pad000[0x74];
    void (*slot74)(void* self, s32 a);        // +0x74
    void (*slot78)(void* self, s32 a);        // +0x78
};

struct Vt74x {
    u8 pad000[0x74];
    void (*slot74)(void* self, s32 a, s32 b, s32 c, s32 d); // +0x74
};

struct Vt1C {
    u8 pad000[0x1C];
    void* (*slot1C)(void* self, s32 a);       // +0x1C
};

struct Vt2C {
    u8 pad000[0x2C];
    void (*slot2C)(void* self, void* a);      // +0x2C
};

struct Vt5C {
    u8 pad000[0x5C];
    s64 (*slot5C)(void* self, void* a);       // +0x5C
};

struct Vt60 {
    u8 pad000[0x60];
    void* (*slot60)(void* self);              // +0x60
};

struct Glob730 {
    u8 pad00[0x54];
    u32 f54;   // +0x54
};

struct Pool5AA10 {
    u8 pad000[0x440];
    f32 f440;   // +0x440
    u8 byte444; // +0x444
    u8 pad445[0x448 - 0x445];
    f32 f448;   // +0x448
    u8 byte44C; // +0x44C
};

extern "C" {
void fn_800590E4(void* p);
void fn_80058A2C(void* arg0);
void fn_80058A30(void* arg0);
void fn_800282F4(void* vec, s32 n, s32 elem);
void fn_800F7BCC(void* ctx, void* list, s32 idx);
void fn_80112E94(void* a, void* b);
void* fn_1_136A10(u32 pool, s32 flag);
void* fn_1_1FCDDC(void* obj, void* poolObj);
void fn_1_1FCE6C(void* obj, s16 flag);
void fn_1_1FD344(void* obj, f32 dt);
void fn_1_1FEEB0(void* a, void* b);
void fn_1_1FF7A8(void* a, void* b);
void fn_1_1FFA4C(void* a, void* b);
void fn_1_1E7568(void* obj, void* arg1, void* arg0, s32 zero);
f32 __cvt_sll_flt(s64 v);
extern void* lbl_1_bss_56B98;
extern Pool5AA10 lbl_1_bss_5AA10;
extern Glob730* lbl_1_bss_730;
extern void* lbl_80239590;
extern f32 lbl_1_rodata_17568;
}

static inline void releaseRef(Rt* o) {
    if (o) {
        o->rc = o->rc - 1;
        if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

static inline void call74Seq(Self* arg0) {
    *(f32*)((char*)arg0->f60 + 0x10) = arg0->f28;
    ((Vt74*)arg0->f68->vt)->slot74(arg0->f68, 1);
    ((Vt74*)arg0->f6C->vt)->slot74(arg0->f6C, 0);
    ((Vt74*)arg0->f70->vt)->slot74(arg0->f70, 0);
    ((Vt74*)arg0->f74->vt)->slot74(arg0->f74, 1);
    ((Vt74*)arg0->f78->vt)->slot74(arg0->f78, 4);
    ((Vt74*)arg0->f78->vt)->slot78(arg0->f78, 5);
    ((Vt74x*)arg0->f7C->vt)->slot74(arg0->f7C, 1, 1, 1, 0);
    ((Vt74*)arg0->f80->vt)->slot74(arg0->f80, 0);
    Rt* v = arg0->f5C;
    *(f32*)((char*)v + 4) = arg0->f30;
    *(f32*)((char*)v + 8) = arg0->f34;
    *(f32*)((char*)v + 0xC) = arg0->f38;
    *(f32*)((char*)v + 0x10) = arg0->f3C;
    *(f32*)((char*)v + 0x14) = arg0->f40;
    *(f32*)((char*)v + 0x18) = -arg0->f44;
    *(f32*)((char*)v + 0x1C) = -arg0->f48;
    *(f32*)((char*)v + 0x20) = -arg0->f4C;
    *(f32*)((char*)v + 0x24) = arg0->f44;
    *(f32*)((char*)v + 0x28) = arg0->f48;
    *(f32*)((char*)v + 0x2C) = arg0->f4C;
}

extern "C" void fn_1_1FDCF8(Self* arg0, u8 arg1) {
    fn_80058A2C(arg0);
    if (arg1 == 0) {
        void* poolObj = fn_1_136A10(lbl_1_bss_730->f54, 1);
        void* v = ((Vt1C*)*(void***)poolObj)->slot1C(poolObj, 0x40);
        if (v != 0)
            v = fn_1_1FCDDC(v, poolObj);
        arg0->f5C = (Rt*)v;
        call74Seq(arg0);
    }
}

extern "C" void fn_1_1FDED8(Self* arg0) {
    fn_80058A30(arg0);
    Rt* o = arg0->f5C;
    if (o != 0) {
        fn_1_1FCE6C(o, -1);
        void* pool = o->vt; // +0x00 is the owning pool object
        ((Vt2C*)*(void***)pool)->slot2C(pool, o);
    }
}

static inline s32 bucketIndex(Ctx* ctx, Holder* h) {
    return h->fA + ctx->arr44[h->f8];
}

static inline List* bucketList(Ctx* ctx, s32 idx) {
    void** arr = *(void***)((char*)ctx->f10Holder + 0x10);
    return (List*)arr[idx];
}

static inline void bucketAppend(Ctx* ctx, Holder* h) {
    s32 idx = bucketIndex(ctx, h);
    List* list = bucketList(ctx, idx);
    s32 n = list->count8;
    if (n < list->capC)
        list->count8 = n + 1;
    else
        fn_800282F4(list, n + 1, 4);
    list->items10[n] = h;
    fn_800F7BCC(ctx, list, idx);
}

static inline void bucketRemove(Ctx* ctx, Holder* h) {
    s32 idx = bucketIndex(ctx, h);
    List* list = bucketList(ctx, idx);
    void (*cb)(void*, s32) = (void (*)(void*, s32))list->f1C;
    if (cb != 0)
        cb(list->items10[list->count8 - 1], ctx->f30);
    list->count8 = list->count8 - 1;
    fn_800F7BCC(ctx, list, idx);
}

extern "C" void fn_1_1FDF34(Self* arg0, void* arg1) {
    s32 flag = 0;
    s32 flag2 = 0;
    Rt* saved = (Rt*)lbl_1_bss_56B98;
    if (arg0->byte84 != 0) {
        if (saved != 0) {
            if (*(u8*)((char*)saved + 9) == 0) {
                fn_1_1E7568(saved, arg1, arg0, 0);
                flag = 1;
                flag2 = 0;
            } else {
                flag = 0;
                flag2 = 1;
            }
        }
        if (flag != 0) {
            if (*(u8*)((char*)arg0->f60 + 0xC) == 0)
                fn_1_1FEEB0(arg0->f60, arg1);
            Ctx* ctx = *(Ctx**)((char*)arg1 + 0x34);
            void** buckets = *(void***)((char*)ctx->f10Holder + 0x10);
            s32* arr44 = ctx->arr44;
            Holder* holder = (Holder*)lbl_80239590;
            void* chunk = buckets[arr44[holder->f8]];
            s32 cidx = *(s32*)((char*)chunk + 0x18);
            void* var5;
            if (cidx >= 0) {
                var5 = *(void**)((char*)chunk + 0x10 + cidx * 4);
            } else if (*(s32*)((char*)chunk + 8) != 0) {
                var5 = *(void**)((char*)chunk + 0x10 + (*(s32*)((char*)chunk + 8) - 1) * 4);
            } else {
                var5 = *(void**)((char*)chunk + 0x14);
            }
            f32 x = *(f32*)((char*)var5 + 0x40);
            f32 y = *(f32*)((char*)var5 + 0x3C);
            f32 z = *(f32*)((char*)var5 + 0x44);
            f32 len = (z * z) + ((y * y) + (x * x));
            if (len > 0.0f) {
                f64 t = __frsqrte(len);
                t = 0.5 * t * -(((f64)len * (t * t)) - 3.0);
                t = 0.5 * t * -(((f64)len * (t * t)) - 3.0);
                len = (f32)((f64)len * (0.5 * t * -(((f64)len * (t * t)) - 3.0)));
            }
            if (!(len > arg0->f58)) {
                f32 amp;
                if (len < arg0->f50) {
                    amp = arg0->f28;
                } else if (len < arg0->f54) {
                    amp = (((arg0->f28 - arg0->f50) / (arg0->f54 - arg0->f50)) * (arg0->f2C - arg0->f28)) + arg0->f28;
                } else {
                    flag2 = 0;
                    amp = (arg0->f2C * (arg0->f58 - len)) / (arg0->f58 - arg0->f54);
                }
                *(f32*)((char*)arg0->f60 + 0x10) = amp;
                s64 stamp = ((Vt5C*)*(void***)arg1)->slot5C(arg1, arg0->f60);
                fn_1_1FD344(arg0->f5C, lbl_1_rodata_17568 * __cvt_sll_flt(stamp));
                for (s32 i = 0; i < 2; i++) {
                    u8* rec = (u8*)arg0->f60 + 8 + i * 0x1C;
                    u8* src = (u8*)arg0->f5C + 0x34 + i * 0x24;
                    *(f32*)(rec + 0) = *(f32*)(src + 0);
                    *(f32*)(rec + 4) = *(f32*)(src + 4);
                    *(f32*)(rec + 8) = *(f32*)(src + 8);
                    *(f32*)(rec + 0xC) = 1.0f;
                    *(f32*)(rec + 0x14) = *(f32*)(src + 0x1C);
                    *(f32*)(rec + 0x10) = arg0->f24;
                    if (*(u8*)(src + 0x20) != 0) {
                        f32 ratio = *(f32*)(src + 0x18) / *(f32*)((char*)arg0->f5C + 4);
                        if (lbl_1_bss_5AA10.byte444 == 0) {
                            lbl_1_bss_5AA10.byte444 = 1;
                            lbl_1_bss_5AA10.f440 = 0.1f;
                        }
                        if (lbl_1_bss_5AA10.byte44C == 0) {
                            lbl_1_bss_5AA10.byte44C = 1;
                            lbl_1_bss_5AA10.f448 = 0.7f;
                        }
                        f32 v;
                        if (ratio < lbl_1_bss_5AA10.f440) {
                            f32 d = (ratio - lbl_1_bss_5AA10.f440) / lbl_1_bss_5AA10.f440;
                            v = -((d * d) - 1.0f);
                        } else if (ratio < lbl_1_bss_5AA10.f448) {
                            v = 1.0f;
                        } else {
                            f32 d = (ratio - lbl_1_bss_5AA10.f448) / (1.0f - lbl_1_bss_5AA10.f448);
                            v = -((d * d) - 1.0f);
                        }
                        *(f32*)(rec + 0x18) = v;
                    } else {
                        *(f32*)(rec + 0x18) = 0.0f;
                    }
                }
                fn_1_1FF7A8(arg0->f60, arg1);
            }
        }
        if (flag2 != 0) {
            Ctx* ctx = *(Ctx**)((char*)arg1 + 0x34);
            bucketAppend(ctx, (Holder*)arg0->f68);
            Rt* mid;
            if (saved != 0) {
                mid = (Rt*)((Vt60*)saved->vt)->slot60(saved);
            } else {
                mid = arg0->f64;
            }
            bucketAppend(ctx, (Holder*)mid);
            bucketAppend(ctx, (Holder*)arg0->f6C);
            bucketAppend(ctx, (Holder*)arg0->f70);
            bucketAppend(ctx, (Holder*)arg0->f74);
            bucketAppend(ctx, (Holder*)arg0->f78);
            bucketAppend(ctx, (Holder*)arg0->f7C);
            bucketAppend(ctx, (Holder*)arg0->f80);
            fn_1_1FFA4C(arg0->f60, arg1);
            bucketRemove(ctx, (Holder*)arg0->f80);
            bucketRemove(ctx, (Holder*)arg0->f7C);
            bucketRemove(ctx, (Holder*)arg0->f78);
            bucketRemove(ctx, (Holder*)arg0->f74);
            bucketRemove(ctx, (Holder*)arg0->f70);
            bucketRemove(ctx, (Holder*)arg0->f6C);
            bucketRemove(ctx, (Holder*)mid);
            bucketRemove(ctx, (Holder*)arg0->f68);
        }
    }
}
