// REL unit .text 0x1FEC74..0x1FFA4C: teardown (fn_1_1FEC74),
// static pool build (fn_1_1FECE8/fn_1_1FEE0C), patch slot
// setup (fn_1_1FEEB0), the Bezier patch
// builder (fn_1_1FF1F4), its driver (fn_1_1FF7A8) and the
// bucket append/remove pair (fn_1_1FFA4C). Verified against the
// retail disassembly.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments; GC/2.7 register allocation/scheduling differs.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef signed short s16;
typedef float f32;
typedef double f64;

struct Rt { void** vt; u32 rc; };

struct PoolAE68 {
    u8 pad000[0x390];
    void* f390;   // +0x390 (s32* array)
    void* f394;   // +0x394
    void* f398;   // +0x398
    void* f39C;   // +0x39C (function pointer)
};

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

struct Vt2C {
    u8 pad000[0x2C];
    void (*slot2C)(void* self, void* a);      // +0x2C
};

struct VtB4 {
    u8 pad000[0xB4];
    void* (*slotB4)(void* self, s32 a);       // +0xB4
};

struct VtE4 {
    u8 pad000[0xE4];
    void (*slotE4)(void* self, void* a);      // +0xE4
};

struct Vt90 {
    u8 pad000[0x90];
    void (*slot90)(void* self, s32 a, s32 b, s32 c); // +0x90
};

struct MixStruct {
    s32 f0;    // +0x00
    s32 f4;    // +0x04
    s32 f8;    // +0x08
    s32 fC;    // +0x0C
    s32 pad10[3];  // fn_800D84A4 clears 7 words
};

struct Self {
    void** vt;        // +0x00
    u8 pad04[8 - 4];
    void* f8arr;      // +0x08
    void* fC;         // +0x0C
    void* f10;        // +0x10
    Rt* f14;          // +0x14
    void* f18;        // +0x18
    void* f1C;        // +0x1C
};

struct Arg34 {
    u8 pad00[0x110];
    f32 f110;   // +0x110
    f32 f114;   // +0x114
};

extern "C" {
void fn_800590E4(void* p);
void fn_800282F4(void* vec, s32 n, s32 elem);
void fn_800F7BCC(void* ctx, void* list, s32 idx);
void* fn_8004E1C0();
void fn_80058A30(void* arg0);
void fn_8005B9F8(void* list, Rt* item);
void fn_80112E94(void* a, void* b);
void fn_800A66FC(f32* mat);
void fn_800A67F4(f32* out, f32* a, f32* b);
void fn_800AE774(f32* out, void* rec, f32* mat);
void fn_800D84A4(void* p);
void fn_8012AF7C(void* a, void* b, void* c);
void fn_8012E2EC(void* list, void* fn);
void* fn_1_136A10(u32 pool, s32 flag);
void* fn_1_1FCDDC(void* obj);
void fn_1_1E92BC(void* obj, MixStruct* m, s32 a);
void fn_1_1E92FC(void* obj, MixStruct* m, s32 a);
void fn_1_1E7AFC(void* self, f32* a, f32* b, void* display);
void fn_1_1E7568(void* obj, void* a, void* b, s32 zero);
void fn_1_1E933C(void* obj, s32 a);
double sin(double x);
double cos(double x);
extern PoolAE68 lbl_1_bss_5AE68;
extern void* lbl_1_bss_730;
extern u32 lbl_1_bss_56B98;
extern void* lbl_80239590;
extern char lbl_1_data_2CF10[];
extern f32 lbl_1_rodata_17574;
extern void fn_80093924();
extern void fn_80094BD8();
}

static inline void releaseRef(Rt* o) {
    if (o) {
        o->rc = o->rc - 1;
        if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

static inline void keepRef(Rt* o) {
    if (o) o->rc = o->rc + 1;
}

struct Glob730 {
    u8 pad00[0x54];
    u32 f54;   // +0x54
};

extern "C" void fn_1_1FEC74(void* arg0) {
    u32 v = *(u32*)((char*)arg0 + 8);
    if (v != 0) {
        void* obj = fn_1_136A10(((Glob730*)lbl_1_bss_730)->f54, 1);
        ((Vt2C*)*(void***)obj)->slot2C(obj, (void*)v);
        *(u32*)((char*)arg0 + 8) = 0;
    }
    fn_80058A30(arg0);
}

extern "C" void fn_1_1FECE8() {
    PoolAE68* pool = &lbl_1_bss_5AE68;
    pool->f390 = ((VtB4*)*(void***)fn_8004E1C0())->slotB4(fn_8004E1C0(), 0x40);
    s32* var_r3 = (s32*)((VtB4*)*(void***)fn_8004E1C0())->slotB4(fn_8004E1C0(), 0xD8);
    pool->f394 = var_r3;
    s32* var_r6 = (s32*)pool->f390;
    for (s32 outer = 0; outer < 2; outer++) {
        *var_r6 = (s32)var_r3;
        s32* cur = var_r6 + 1;
        for (s32 k = 0; k < 3; k++) {
            *cur = (s32)var_r3;
            cur[1] = (s32)var_r3 + 0x48;
            var_r3 += 0x18;
            cur += 2;
        }
        *cur = cur[-1];
        var_r6 = cur + 1;
    }
    void* arr398 = ((VtB4*)*(void***)fn_8004E1C0())->slotB4(fn_8004E1C0(), 8);
    pool->f398 = arr398;
    f32 sp8 = 0.0f;
    f32 spC = 0.0f;
    ((void (*)(f32*, void*, void*))pool->f39C)(&sp8, arr398, &lbl_1_rodata_17574);
    sp8 += 1.0f;
    spC += 1.0f;
}

extern "C" void fn_1_1FEE0C() {
    PoolAE68* pool = &lbl_1_bss_5AE68;
    void* a = pool->f390;
    void* ha = fn_8004E1C0();
    ((VtE4*)*(void***)ha)->slotE4(ha, a);
    void* b = pool->f394;
    pool->f390 = 0;
    void* hb = fn_8004E1C0();
    ((VtE4*)*(void***)hb)->slotE4(hb, b);
    void* c = pool->f398;
    pool->f394 = 0;
    void* hc = fn_8004E1C0();
    ((VtE4*)*(void***)hc)->slotE4(hc, c);
    pool->f398 = 0;
    pool->f39C = 0;
}


struct Vt74x {
    u8 pad000[0x74];
    void (*slot74)(void* self, void* key, s32 a, s32 b, s32 c);  // +0x74
    u8 pad78[0x90 - 0x78];
    void (*slot90)(void* self, s32 a, s32 b, s32 c);             // +0x90
    void (*slot94)(void* self, s32 a, s32 b);                    // +0x94
    void (*slot98)(void* self, s32 idx, s32 val, void* extra);   // +0x98
};

struct Vt1C {
    u8 pad000[0x1C];
    s32 (*slot1C)(void* self, s32 a);          // +0x1C
};

static inline void call98(Self* arg0, s32 idx, s32 val, void* extra) {
    Rt* child = *(Rt**)((char*)arg0->f14 + 0xC);
    ((Vt74x*)child->vt)->slot98(child, idx, val, extra);
}

extern "C" void fn_1_1FEEB0(Self* arg0, Rt* arg1) {
    keepRef(arg1);
    releaseRef((Rt*)arg0->f1C);
    arg0->f1C = arg1;
    s32 sp8 = 0x10005;
    ((Vt74x*)arg0->f14->vt)->slot74(arg0->f14, &sp8, 0x20, 0, *(s32*)((char*)arg1 + 0x3C));
    ((Vt74x*)arg0->f14->vt)->slot90(arg0->f14, 4, 2, 0);
    for (s32 i = 0; i < 2; i++)
        ((Vt74x*)arg0->f14->vt)->slot94(arg0->f14, i, 0x10);
    for (s32 i = 0; i < 0x20; i++)
        call98(arg0, i, -1, 0);
    s32 r30 = 0;
    for (s32 r28 = 0; r28 < 2; r28++) {
        call98(arg0, r30, -0x100, 0);
        s32 k = 0;
        s32 r29 = 0;
        for (;;) {
            call98(arg0, r30 + (r29 + 1), -0x100, 0);
            k++;
            r29 += 2;
            if (k > 2)
                break;
        }
        s32 k2 = 0;
        s32 r29b = 0;
        for (; k2 < 2; k2++) {
            s32 tt = r30 + r29b;
            call98(arg0, tt, -0x100, 0);
            call98(arg0, tt + 1, -0x100, 0);
            call98(arg0, tt + 2, -0x100, 0);
            call98(arg0, tt + 7, -0x100, 0);
            call98(arg0, tt + 6, -0x100, 0);
            call98(arg0, tt + 5, -0x100, 0);
            r29b += 8;
        }
        s32 base8 = r30 + 8;
        s32 k3 = 0;
        s32 r29c = 0;
        for (;;) {
            call98(arg0, base8 + (r29c + 2), -0x100, 0);
            k3++;
            r29c += 2;
            if (k3 > 2)
                break;
        }
        call98(arg0, base8 + ((k3 * 2) + 1), -0x100, arg0->f14);
        r30 += 0x10;
    }
    fn_1_1E933C(arg0->f14, -1);
    fn_8005B9F8(*(void**)((char*)arg0->f18 + 0x20), arg0->f14);
    void* poolObj = fn_1_136A10(((Glob730*)lbl_1_bss_730)->f54, 1);
    *(s32*)((char*)arg0 + 8) = ((Vt1C*)*(void***)poolObj)->slot1C(poolObj, 0x38);
    *(u8*)((char*)arg0 + 0xC) = 1;
}

struct PatchRec {
    s32 f0;    // +0x00
    f32 f4;    // +0x04
    f32 f8;    // +0x08
    f32 fC;    // +0x0C
    f32 f10;   // +0x10
    f32 f14;   // +0x14
};

struct Arg4Obj {
    u8 pad00[0x10];
    void* arr10;   // +0x10
    u32 stride14;  // +0x14
};

struct SargObj {
    void* f0;   // +0x00
    f32 f4;     // +0x04
    f32 f8;     // +0x08
};

static inline f32 dataF32(s32 off) {
    return *(f32*)(lbl_1_data_2CF10 + off);
}

extern "C" void fn_1_1FF1F4(s32 arg1unused, s32 idx, f32* vec3, Arg4Obj* arg4, Arg4Obj* arg5, Arg4Obj* arg6,
                            f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4,
                            void* sarg1, void* sarg2, f32 sarg3) {
    (void)arg1unused;
    (void)sarg2;
    (void)sarg3;
    f32* var29 = (f32*)((u8*)arg4->arr10 + (s32)arg4->stride14 * idx * 0x10);
    f32* var28 = (f32*)((u8*)arg5->arr10 + (s32)arg5->stride14 * idx * 0x10);
    s32* var27 = (s32*)((u8*)arg6->arr10 + (s32)arg6->stride14 * idx * 0x10);
    f32 sinv = (f32)sin(farg2);
    f32 cosv = (f32)cos(farg2);
    u32 packed = ((u32)(255.0f * farg4) << 0x18) | 0xFF0000 | 0xFFFF;
    f32 sp18v[2];
    f32 sp10v[2];
    if (lbl_1_bss_56B98 != 0) {
        fn_1_1E7AFC((void*)lbl_1_bss_56B98, &sp18v[0], &sp10v[0], sarg1);
    } else {
        sp18v[0] = 0.0f;
        sp18v[1] = 0.0f;
        sp10v[0] = 0.625f;
        sp10v[1] = 0.875f;
    }
    f32 sp18 = sp18v[0];
    f32 sp1C = sp18v[1];
    f32 sp10 = sp10v[0];
    f32 sp14 = sp10v[1];
    f32 t20 = vec3[1];
    f32 t2 = vec3[0];
    f32 t18 = 2.0f * 0.0f;
    f32 t6 = 2.0f * farg0 * 0.5f;
    f32 t1 = vec3[2];
    f32 t5 = 0.0f * cosv;
    f32 t10 = 2.0f * farg1 * 0.5f;
    f32 t0 = 0.0f * sinv;
    f32 t8 = (t6 * sinv) + t5;
    f32 t9 = -((t10 * sinv) - t5);
    f32 sp3C = t20;
    f32 t7 = (t6 * cosv) - t0;
    f32 t10_2 = (t10 * cosv) + t0;
    f32 t6_2 = t7 + t9;
    f32 sp38 = t2;
    f32 t12 = t8 + t10_2;
    f32 t5_2 = sp10 - sp18;
    f32 sp34 = t18;
    f32 sp2C = t6_2;
    f32 t6_3 = sp14 - sp1C;
    f32 sp30 = t12;
    f32 t12_2 = t2 - (t6_2 * dataF32(0xBC));
    f32 sp40 = t1;
    f32 t13 = t20 - (t12 * dataF32(0xBC));
    f32 t27_2 = t1 - (t18 * dataF32(0xBC));
    f32 t30 = t12_2 + t7;
    f32 t31 = t13 + t8;
    f32 t26 = t27_2 + 0.0f;
    f32 sp20 = t30;
    f32 sp24 = t31;
    f32 t28_2 = sp18 + (0.5f * (1.0f + t12_2) * t5_2);
    f32 sp28 = t26;
    f32 t4 = 0.5f * t7 * t5_2;
    f32 t11 = 0.5f * t9 * t5_2;
    f32 t2_2 = 0.5f * -t8 * t6_3;
    f32 t29 = sp1C + (0.5f * (1.0f - t13) * t6_3);
    f32 t25 = t28_2 + t4;
    f32 t1_2 = 0.5f * -t10_2 * t6_3;
    f32 t24 = t29 + t2_2;
    f32 sp8 = t25;
    f32 spC = t24;
    f32 var_f23 = t12_2;
    f32 var_f22 = t13;
    f32 var_f21 = t27_2;
    PatchRec* mid = (PatchRec*)((char*)lbl_1_bss_5AE68.f394 + ((1 * 3 + 1) * 0x18));
    mid->f4 = t30 + (t9 * 1.0f);
    mid->f8 = t31 + (t10_2 * 1.0f);
    f32 var_f0 = t28_2;
    mid->fC = t26 + (0.0f * 1.0f);
    f32 var_f24 = t29;
    mid->f10 = t25 + (t11 * 1.0f);
    mid->f14 = t24 + (t1_2 * 1.0f);
    mid->f10 = mid->f10 + (0.5f * (farg0 * farg3) * t5_2 * ((f32*)lbl_1_bss_5AE68.f398)[0]);
    mid->f14 = mid->f14 + (0.5f * (farg1 * farg3) * t6_3 * ((f32*)lbl_1_bss_5AE68.f398)[1]);
    {
        u32 r = (packed >> 8) & 0xFF00 & ~0xFFu;
        r |= (packed >> 0x18);
        r &= ~0xFF0000u;
        r |= ((packed << 8) & 0xFF0000u);
        r &= ~0xFF000000u;
        r |= (packed << 0x18);
        mid->f0 = (s32)r;
    }
    PatchRec* var_r3 = (PatchRec*)lbl_1_bss_5AE68.f394;
    PatchRec* var_r5 = (PatchRec*)((char*)var_r3 + 0x90);
    f32 var_f19 = t12_2 + (t9 * dataF32(0xC0));
    f32 var_f6 = t13 + (t10_2 * dataF32(0xC0));
    f32 var_f17 = t27_2 + (0.0f * dataF32(0xC0));
    f32 var_f5 = t28_2 + (t11 * dataF32(0xC4));
    f32 var_f18 = t29 + (t1_2 * dataF32(0xC4));
    for (s32 k = 0; k < 3; k++) {
        var_r3->f4 = var_f23;
        var_f23 += t7;
        var_r3->f8 = var_f22;
        var_f22 += t8;
        var_r3->fC = var_f21;
        var_f21 += 0.0f;
        var_r3->f10 = var_f0;
        var_f0 += t4;
        var_r3->f14 = var_f24;
        var_f24 += t2_2;
        var_r3->f0 = -0x100;
        var_r3 = (PatchRec*)((char*)var_r3 + 0x18);
        var_r5->f4 = var_f19;
        var_f19 += t7;
        var_r5->f8 = var_f6;
        var_f6 += t8;
        var_r5->fC = var_f17;
        var_f17 += 0.0f;
        var_r5->f10 = var_f5;
        var_f5 += t4;
        var_r5->f14 = var_f18;
        var_f18 += t2_2;
        var_r5->f0 = -0x100;
        var_r5 = (PatchRec*)((char*)var_r5 + 0x18);
    }
    f32 t12_3 = t12_2 + t9;
    f32 t10_3 = t13 + t10_2;
    (void)t12_3;
    (void)t10_3;
    PatchRec* base394 = (PatchRec*)lbl_1_bss_5AE68.f394;
    *(f32*)((char*)base394 + 0x4C) = t12_3;
    f32 t7_2 = t27_2 + 0.0f;
    *(f32*)((char*)base394 + 0x50) = t10_3;
    f32 t8_2 = t28_2 + t11;
    *(f32*)((char*)base394 + 0x54) = t7_2;
    f32 t5_3 = t29 + t1_2;
    *(f32*)((char*)base394 + 0x58) = t8_2;
    *(f32*)((char*)base394 + 0x5C) = t5_3;
    *(s32*)((char*)base394 + 0x48) = -0x100;
    *(f32*)((char*)base394 + 0x7C) = t12_3 + (t7 * dataF32(0xC8));
    *(f32*)((char*)base394 + 0x80) = t10_3 + (t8 * dataF32(0xC8));
    *(f32*)((char*)base394 + 0x84) = t7_2 + (0.0f * dataF32(0xC8));
    *(f32*)((char*)base394 + 0x88) = t8_2 + (t4 * dataF32(0xCC));
    *(f32*)((char*)base394 + 0x8C) = t5_3 + (t2_2 * dataF32(0xCC));
    *(s32*)((char*)base394 + 0x78) = -0x100;
    s32** var_r5_2 = (s32**)lbl_1_bss_5AE68.f390;
    for (s32 n = 0; n < 16; n++) {
        PatchRec* src = (PatchRec*)*var_r5_2;
        var29[0] = src->f4;
        var29[1] = src->f8;
        var29[2] = src->fC;
        PatchRec* src2 = (PatchRec*)*var_r5_2;
        var28[0] = src2->f10;
        var28[1] = src2->f14;
        PatchRec* src3 = (PatchRec*)*var_r5_2;
        var_r5_2 += 1;
        *var27 = src3->f0;
        var29 = (f32*)((char*)var29 + (s32)arg4->stride14);
        var28 = (f32*)((char*)var28 + (s32)arg5->stride14);
        var27 = (s32*)((char*)var27 + (s32)arg6->stride14);
    }
    (void)sp3C;
    (void)sp38;
    (void)sp34;
    (void)sp2C;
    (void)sp30;
    (void)sp40;
    (void)sp20;
    (void)sp24;
    (void)sp28;
    (void)sp8;
    (void)spC;
}

struct Arg7A8 {
    void* f8arr;     // +0x08
    u8 pad0C[0x10 - 0x0C];
    void* f10;       // +0x10
    void* f14;       // +0x14
    u8 pad18[0x34 - 0x18];
    Ctx* f34;        // +0x34
    f32 f3C;         // +0x3C
};

extern "C" void fn_800A66FC(f32* mat);
extern "C" void fn_800A67F4(f32* out, f32* a, f32* b);
extern "C" void fn_800AE774(f32* out, void* rec, f32* mat);

extern "C" void fn_1_1FF7A8(Self* arg0, void* arg1) {
    Ctx* ctx = *(Ctx**)((char*)arg1 + 0x34);
    void** buckets = *(void***)((char*)ctx->f10Holder + 0x10);
    s32* arr44 = ctx->arr44;
    void* chunk = buckets[arr44[*(u32*)((char*)lbl_80239590 + 8)]];
    s32 cidx = *(s32*)((char*)chunk + 0x18);
    void* var_r28;
    if (cidx >= 0) {
        var_r28 = *(void**)((char*)chunk + 0x10 + cidx * 4);
    } else if (*(s32*)((char*)chunk + 8) != 0) {
        var_r28 = *(void**)((char*)chunk + 0x10 + (*(s32*)((char*)chunk + 8) - 1) * 4);
    } else {
        var_r28 = *(void**)((char*)chunk + 0x14);
    }
    f32 f110 = *(f32*)((char*)arg1 + 0x110);
    f32 f114 = *(f32*)((char*)arg1 + 0x114);
    f32 mat[16];
    fn_800A66FC(mat);
    fn_800A67F4(mat, (f32*)((char*)var_r28 + 0xC), (f32*)((char*)arg1 + 0x110));
    s32 counter = 0;
    MixStruct m50;
    fn_800D84A4(&m50);
    m50.f4 = 0;
    m50.f0 = 0;
    m50.f8 = 0;
    m50.fC = 0x20;
    fn_1_1E92BC(arg0->f14, &m50, 1);
    MixStruct m34;
    fn_800D84A4(&m34);
    m34.f4 = 3;
    m34.f0 = 0;
    m34.f8 = 0;
    m34.fC = 0x20;
    fn_1_1E92BC(arg0->f14, &m34, 1);
    MixStruct m18;
    fn_800D84A4(&m18);
    m18.f4 = 2;
    m18.f0 = 0;
    m18.f8 = 0;
    m18.fC = 0x20;
    fn_1_1E92BC(arg0->f14, &m18, 1);
    for (s32 i = 0; i < 2; i++) {
        f32 vec[4];
        u8* rec = (u8*)arg0->f8arr + i * 0x1C;
        fn_800AE774(vec, rec, mat);
        if (!(vec[3] < 0.000001f)) {
            f32 inv = 1.0f / vec[3];
            vec[3] = 1.0f;
            vec[0] *= inv;
            vec[1] *= inv;
            vec[2] *= inv;
            f32 recf10 = *(f32*)(rec + 0x10);
            fn_1_1FF1F4((s32)arg0, counter, vec, (Arg4Obj*)&m50, (Arg4Obj*)&m34, (Arg4Obj*)&m18,
                        *(f32*)((char*)arg1 + 0x3C), *(f32*)rec, inv * (f110 * recf10), inv * (f114 * recf10),
                        *(f32*)(rec + 0x14), arg0->f10, *(void**)(rec + 0x18), inv);
            counter += 1;
        }
    }
    fn_1_1E92FC(arg0->f14, &m18, 0);
    fn_1_1E92FC(arg0->f14, &m34, 0);
    fn_1_1E92FC(arg0->f14, &m50, 0);
    ((Vt90*)arg0->f14)->slot90(arg0->f14, 4, counter, 0);
}

extern "C" void fn_8012AF7C(void* a, void* b, void* c);

extern "C" void fn_1_1FFA4C(void* arg0, void* arg1) {
    Rt* list48 = *(Rt**)((char*)arg1 + 0x48);
    Ctx* ctx = *(Ctx**)((char*)arg1 + 0x34);
    if (*(s32*)((char*)list48 + 0x14) >= *(s32*)((char*)list48 + 8))
        fn_8012E2EC(list48, (void*)fn_80093924);
    s32 idx1 = *(s32*)((char*)list48 + 0x14);
    *(s32*)((char*)list48 + 0x14) = idx1 + 1;
    Rt* sp14 = (Rt*)(*(void***)((char*)list48 + 0x10))[idx1];
    keepRef(sp14);
    Rt* list60 = *(Rt**)((char*)arg1 + 0x60);
    if (*(s32*)((char*)list60 + 0x14) >= *(s32*)((char*)list60 + 8))
        fn_8012E2EC(list60, (void*)fn_80094BD8);
    s32 idx2 = *(s32*)((char*)list60 + 0x14);
    *(s32*)((char*)list60 + 0x14) = idx2 + 1;
    Rt* sp10 = (Rt*)(*(void***)((char*)list60 + 0x10))[idx2];
    keepRef(sp10);
    fn_800A66FC((f32*)((char*)sp14 + 0xC));
    fn_800A66FC((f32*)((char*)sp10 + 0xC));
    {
        Holder* h = (Holder*)sp14;
        s32 idx = h->fA + ctx->arr44[h->f8];
        List* list = (List*)(*(void***)((char*)ctx->f10Holder + 0x10))[idx];
        s32 n = list->count8;
        if (n < list->capC)
            list->count8 = n + 1;
        else
            fn_800282F4(list, n + 1, 4);
        list->items10[n] = h;
        fn_800F7BCC(ctx, list, idx);
    }
    {
        Holder* h = (Holder*)sp10;
        s32 idx = h->fA + ctx->arr44[h->f8];
        List* list = (List*)(*(void***)((char*)ctx->f10Holder + 0x10))[idx];
        s32 n = list->count8;
        if (n < list->capC)
            list->count8 = n + 1;
        else
            fn_800282F4(list, n + 1, 4);
        list->items10[n] = h;
        fn_800F7BCC(ctx, list, idx);
    }
    fn_8012AF7C(*(void**)((char*)arg1 + 0x44), *(void**)((char*)arg0 + 0x18), ctx);
    {
        Holder* h = (Holder*)sp10;
        s32 idx = h->fA + ctx->arr44[h->f8];
        List* list = (List*)(*(void***)((char*)ctx->f10Holder + 0x10))[idx];
        void (*cb)(void*, s32) = (void (*)(void*, s32))list->f1C;
        if (cb != 0)
            cb(list->items10[list->count8 - 1], ctx->f30);
        list->count8 = list->count8 - 1;
        fn_800F7BCC(ctx, list, idx);
    }
    {
        Holder* h = (Holder*)sp14;
        s32 idx = h->fA + ctx->arr44[h->f8];
        List* list = (List*)(*(void***)((char*)ctx->f10Holder + 0x10))[idx];
        void (*cb)(void*, s32) = (void (*)(void*, s32))list->f1C;
        if (cb != 0)
            cb(list->items10[list->count8 - 1], ctx->f30);
        list->count8 = list->count8 - 1;
        fn_800F7BCC(ctx, list, idx);
    }
    releaseRef(sp10);
    releaseRef(sp14);
}
