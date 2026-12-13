// REL unit .text 0x202108..0x202960: object graph creation
// (fn_1_202108), setup (fn_1_2024D0), rand placement (fn_1_202670),
// flags (fn_1_2028E0/fn_1_202928), timer update (fn_1_202938),
// bucket dispatch (fn_1_202C54) and stamp dispatch (fn_1_202DD0).
// Verified against the retail disassembly (factory helpers take
// the fn_8005A8B4(arg0) result; rand conversions go through the
// double magic with lbl_1_rodata_175F0/175E8).
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments; GC/2.7 register allocation/scheduling differs.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef signed long long s64;
typedef signed short s16;
typedef float f32;
typedef double f64;

struct Rt { void** vt; u32 rc; };

struct List {
    void** vt;        // +0x00
    u32 rc;           // +0x04
    s32 count8;       // +0x08
    s32 capC;         // +0x0C
    void** items10;   // +0x10
};

struct Vt74 {
    u8 pad000[0x74];
    void (*slot74)(void* self, s32 a);        // +0x74
    void (*slot78)(void* self, s32 a);        // +0x78
};

struct Vt58 {
    u8 pad000[0x58];
    void (*slot58)(void* self, s16 a);        // +0x58
};

struct Vt2C {
    u8 pad000[0x2C];
    u32 (*slot2C)(void* self);                // +0x2C
};

struct Vt5C {
    u8 pad000[0x5C];
    s64 (*slot5C)(void* self);                // +0x5C
};

struct VtA4 {
    u8 pad000[0xA4];
    s32 (*slotA4)(void* self, void* a);            // +0xA4
};

struct Vt9C {
    u8 pad000[0x9C];
    void (*slot9C)(void* self, void* a);      // +0x9C
    void (*slotA0)(void* self, void* a, s32 b); // +0xA0
    void (*slotA4)(void* self, void* a);      // +0xA4
    u8 padA8[0xAC - 0xA8];
    void (*slotAC)(void* self, void* a);      // +0xAC
    u8 padB0[0xB4 - 0xB0];
    void (*slotB4)(void* self);               // +0xB4
    u8 padB8[0xBC - 0xB8];
    void (*slotBC)(void* self, void* a, f32 dt, f32 z); // +0xBC
    void (*slotC0)(void* self, void* a);      // +0xC0
};

struct Self {
    void** vt;        // +0x00
    u8 pad04[0x30 - 4];
    void* arr30;      // +0x30
    u8 pad34[0x3C - 0x34];
    u32 f3C;          // +0x3C
    u8 pad40[0x4C - 0x40];
    u32 f4C;          // +0x4C
    void* f50;        // +0x50
    u8 pad54[4];
    u32 f58;          // +0x58
    u32 f5C;          // +0x5C
    void* arr60;      // +0x60
    s32 f64;          // +0x64 (slotA4 result)
    void* f68;        // +0x68
    f32 f6C;          // +0x6C
    f32 f70;          // +0x70
    u32 f74;          // +0x74
    f32 f78;          // +0x78
    f32 f7C;          // +0x7C
    f32 f80;          // +0x80
    f32 f84;          // +0x84
    f32 f88;          // +0x88
    f32 f8C;          // +0x8C
    f32 f90;          // +0x90
    f32 f94;          // +0x94
    f32 f98;          // +0x98
    f32 f9C;          // +0x9C
    u8 byteA0;        // +0xA0
    u8 padA1[0xA4 - 0xA1];
    f32 fA4;          // +0xA4
    u8 byteA8;        // +0xA8
    u8 byteA9;        // +0xA9
    u8 byteAA;        // +0xAA
};

struct Arg108 {
    void* f0;    // +0x00
    u32 f4;      // +0x04
    u32 f8;      // +0x08
    u8 byteC;    // +0x0C
    u8 byteD;    // +0x0D
};

struct Arg4D0 {
    u8 pad00[0xC];
    u32 fC;      // +0x0C
    u8 pad10[0x34 - 0x10];
    f32 f34;     // +0x34
    f32 f38;     // +0x38
    f32 f3C;     // +0x3C
    f32 f40;     // +0x40
    f32 f44;     // +0x44
    f32 f48;     // +0x48
    f32 f4C;     // +0x4C
    f32 f50;     // +0x50
    f32 f54;     // +0x54
    f32 f58;     // +0x58
    f32 f5C;     // +0x5C
    f32 f60;     // +0x60
};

struct Rec1C {
    f32 f0;    // +0x00 (record in arr60, stride 0x1C)
    f32 f4;    // +0x04
    f32 f8;    // +0x08
    f32 fC;    // +0x0C
    f32 f10;   // +0x10
    f32 f14;   // +0x14
    void* f18; // +0x18
};

struct VecObj {
    f32 f0;    // +0x00
    f32 f4;    // +0x04
    f32 f8;    // +0x08
    f32 fC;    // +0x0C
    f32 f10;   // +0x10
    f32 f14;   // +0x14
    f32 f18;   // +0x18
    f32 f1C;   // +0x1C
    f32 f20;   // +0x20
    f32 f24;   // +0x24
    f32 f28;   // +0x28
    f32 f2C;   // +0x2C
    u32 f30;   // +0x30
};

struct Holder590 {
    u8 pad00[8];
    u32 f8;   // +0x08
};

struct Ctx34 {
    u8 pad00[0x10];
    void* f10Holder;  // +0x10
    u8 pad14[0x30 - 0x14];
    s32 f30;          // +0x30
    u8 pad34[0x44 - 0x34];
    s32* arr44;       // +0x44
};

extern "C" {
void fn_800590E4(void* p);
void fn_8005B9F8(void* list, Rt* item);
void* fn_8005A8B4(void* self);
void* fn_800F5AD0(void* ctx);
Rt* fn_80089F80(void* ctx);
Rt* fn_80089144(void* ctx);
Rt* fn_80098284(void* ctx);
Rt* fn_8009ACD8(void* ctx);
Rt* fn_8008CC54(void* ctx);
Rt* fn_8008C8E0(void* ctx);
Rt* fn_800924F0(void* ctx);
void* fn_1_1F71A8(void* ctx);
s32 fn_1_1F9964(void* table, void* key);
void* fn_1_1F9FBC(void* table, u32 n);
void* fn_8005A648(void* self, u32 size);
void fn_800AD8E4(f32* dst, f32* src, f32* src2);
void fn_80112E94(void* a, void* b);
void fn_1_13A57C(f32* out1, f32* out2, f32 angle);
f32 __cvt_sll_flt(s64 v);
extern u8 lbl_1_bss_5B9FC[];
extern void* lbl_80239590;
extern f32 lbl_1_rodata_175E0;
extern f32 lbl_1_rodata_175E4;
extern f32 lbl_1_rodata_175E8;
extern f64 lbl_1_rodata_175F0;
extern f32 lbl_1_rodata_17600;
}

static inline void releaseRef(Rt* o) {
    if (o) {
        o->rc = o->rc - 1;
        if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

static inline f32 rand01() {
    u32 v = ((Vt2C*)*(void***)lbl_1_bss_5B9FC)->slot2C(lbl_1_bss_5B9FC);
    return (f32)(((double)v - lbl_1_rodata_175F0) / (double)lbl_1_rodata_175E8);
}

static inline void call74(Rt* o, s32 a) { ((Vt74*)o->vt)->slot74(o, a); }
static inline void call78(Rt* o, s32 a) { ((Vt74*)o->vt)->slot78(o, a); }
static inline void call58(Rt* o, s16 a) { ((Vt58*)o->vt)->slot58(o, a); }

extern "C" u8 fn_1_202108(Self* arg0, Arg108* arg1) {
    if (arg1->f0 == 0)
        return 0;
    Rt* sp24 = (Rt*)fn_800F5AD0(fn_8005A8B4(arg0));
    Rt* sp20 = fn_80089F80(fn_8005A8B4(arg0));
    Rt* sp1C = fn_80089144(fn_8005A8B4(arg0));
    Rt* sp18 = fn_80098284(fn_8005A8B4(arg0));
    Rt* sp14 = fn_8009ACD8(fn_8005A8B4(arg0));
    Rt* sp10 = fn_8008CC54(fn_8005A8B4(arg0));
    Rt* spC = fn_8008C8E0(fn_8005A8B4(arg0));
    Rt* sp8 = fn_800924F0(fn_8005A8B4(arg0));
    call74(sp20, 1);
    call74(sp8, 0);
    call58(sp14, 0);
    call74(sp14, arg1->f4 != 0);
    call58(sp18, 0);
    call78(sp18, (s32)arg1->f4);
    call74(sp10, arg1->byteD);
    call74(spC, arg1->byteC);
    if (((u8*)&arg1->f8)[2] != 0) {
        call74(sp1C, 1);
        call78(sp1C, 1);
    } else {
        call74(sp1C, 4);
        call78(sp1C, 5);
    }
    List* list20 = *(List**)((char*)sp24 + 0x20);
    fn_8005B9F8(list20, sp20);
    fn_8005B9F8(list20, sp18);
    fn_8005B9F8(list20, sp14);
    fn_8005B9F8(list20, sp10);
    fn_8005B9F8(list20, spC);
    fn_8005B9F8(list20, sp1C);
    fn_8005B9F8(list20, sp8);
    fn_80112E94(arg1->f0, sp24);
    fn_80112E94(sp24, arg0);
    releaseRef(sp8);
    releaseRef(spC);
    releaseRef(sp10);
    releaseRef(sp14);
    releaseRef(sp18);
    releaseRef(sp1C);
    releaseRef(sp20);
    releaseRef(sp24);
    return 1;
}

extern "C" s32 fn_1_2024D0(Self* arg0, Arg4D0* arg1) {
    if (fn_1_202108(arg0, (Arg108*)arg1) == 0)
        return 0;
    arg0->f5C = arg1->fC;
    arg0->arr60 = fn_8005A648(arg0, arg0->f5C * 0x1C);
    arg0->f3C = 1;
    arg0->f74 = (u32)fn_1_1F9964(arg0->arr30, (void*)((char*)arg1 + 0x14));
    arg0->f68 = fn_1_1F9FBC(arg0, arg0->f5C);
    arg0->f64 = ((VtA4*)((Rt*)arg0->arr30)->vt)->slotA4(arg0->arr30, arg0->f68);
    arg0->f6C = arg1->f34;
    arg0->f70 = arg1->f38;
    arg0->f80 = arg1->f44;
    arg0->f84 = arg1->f48;
    arg0->f98 = arg1->f5C;
    arg0->f9C = arg1->f60;
    arg0->f88 = arg1->f4C;
    arg0->f8C = arg1->f50;
    arg0->f90 = arg1->f54;
    arg0->f94 = arg1->f58;
    arg0->f78 = arg1->f3C;
    arg0->f7C = arg1->f40;
    arg0->byteA0 = ((u8*)arg1)[0xA];
    for (u32 i = 0; i < arg0->f5C; i++) {
        u8* rec60 = (u8*)arg0->arr60 + i * 0x1C;
        u8* rec68 = (u8*)arg0->f68 + i * 0x34;
        *(void**)(rec60 + 0x18) = rec68;
        *(f32*)(rec60 + 8) = 0.0f;
        *(f32*)(rec60 + 0x14) = 0.0f;
        *(u32*)(rec68 + 8) = arg0->f74;
        *(f32*)(rec68 + 0x2C) = 0.0f;
        *(f32*)(rec68 + 0x28) = 0.0f;
    }
    arg0->f58 = 1;
    return 1;
}

extern "C" void fn_1_202670(Self* arg0) {
    f32 spC = 0.0f;
    f32 sp8 = 0.0f;
    for (u32 i = 0; i < arg0->f5C; i++) {
        f32 angle = lbl_1_rodata_175E4 * rand01() + lbl_1_rodata_175E0;
        fn_1_13A57C(&spC, &sp8, angle);
        f32 x = arg0->f88 + (arg0->f8C - arg0->f88) * rand01();
        f32 y = arg0->f90 + (arg0->f94 - arg0->f90) * rand01();
        f32 z = arg0->f98 + (arg0->f9C - arg0->f98) * rand01();
        Rec1C* rec = (Rec1C*)((char*)arg0->arr60 + i * 0x1C);
        rec->f0 = x * sp8;
        rec->f4 = x * spC;
        rec->fC = y * sp8;
        rec->f10 = y * spC;
        VecObj* vo = (VecObj*)rec->f18;
        vo->f20 = angle;
        vo->f18 = arg0->f80 * z;
        vo->f1C = arg0->f84 * z;
    }
}

extern "C" s32 fn_1_2028E0(Self* arg0) {
    arg0->fA4 = lbl_1_rodata_175E0;
    arg0->byteA8 = 1;
    arg0->byteAA = 1;
    ((Vt9C*)arg0->vt)->slotAC(arg0, &lbl_1_rodata_175E0);
    return 1;
}

extern "C" s32 fn_1_202928(Self* arg0) {
    arg0->byteA8 = 0;
    return 1;
}

extern "C" s32 fn_1_202938(Self* arg0, f32 farg0, f32 farg1) {
    if (farg1 == 0.0f && arg0->byteA8 == 0)
        ((Vt9C*)arg0->vt)->slotB4(arg0);
    if (arg0->byteA8 == 0)
        return 1;
    if (arg0->byteAA != 0) {
        arg0->fA4 = farg0;
        arg0->byteAA = 0;
    }
    f32 dt = farg0 - arg0->fA4;
    if (dt < 0.0f) {
        arg0->fA4 = farg0;
        ((Vt9C*)arg0->vt)->slotAC(arg0, arg0);
    }
    f32 adv = 0.0f;
    if (dt > 0.0f)
        adv = dt;
    if (adv < arg0->f70) {
        arg0->byteA9 = 0;
    } else {
        arg0->byteA9 = 1;
        f32 rem = adv - arg0->f70;
        if (farg1 == 0.0f) {
            f32 period = arg0->f6C;
            if (rem > period) {
                arg0->fA4 = farg0;
                rem = -((period * (f32)(s32)(rem / period)) - rem);
                ((Vt9C*)arg0->vt)->slotAC(arg0, &lbl_1_rodata_175F0);
            }
        }
        if (arg0->byteA0 != 0) {
            for (u32 i = 0; i < arg0->f5C; i++) {
                Rec1C* rec = (Rec1C*)((char*)arg0->arr60 + i * 0x1C);
                VecObj* vo = (VecObj*)rec->f18;
                vo->fC = vo->f0 + rec->fC * rem;
                vo->f10 = vo->f4 + rec->f10 * rem;
                vo->f14 = vo->f8 + rec->f14 * rem;
                vo->f24 = 1.0f;
                s32 v = (s32)(255.0f * ((arg0->f7C * rem) + arg0->f78));
                s32 clamped = v < 0xFF ? v : 0xFF;
                s32 masked = clamped & ~(clamped >> 31);
                vo->f30 = (u32)(masked | ((masked << 0x10) | (masked << 8)));
            }
        } else {
            for (u32 i = 0; i < arg0->f5C; i++) {
                Rec1C* rec = (Rec1C*)((char*)arg0->arr60 + i * 0x1C);
                VecObj* vo = (VecObj*)rec->f18;
                vo->fC = vo->f0 + rec->fC * rem;
                vo->f10 = vo->f4 + rec->f10 * rem;
                vo->f14 = vo->f8 + rec->f14 * rem;
                f32 a = (arg0->f7C * rem) + arg0->f78;
                if (!(a < 1.0f))
                    a = 1.0f;
                if (!(a > 0.0f))
                    a = 0.0f;
                vo->f24 = a;
            }
        }
    }
    return 1;
}

extern "C" s32 fn_1_202C54(Self* arg0, void* arg1) {
    if (arg0->byteA8 == 0)
        return 1;
    if (arg0->byteA9 == 0)
        return 1;
    for (u32 i = 0; i < arg0->f5C; i++) {
        f32 vec[3];
        vec[0] = 0.0f;
        vec[1] = 0.0f;
        vec[2] = 0.0f;
        Ctx34* ctx = *(Ctx34**)((char*)arg1 + 0x34);
        void** buckets = *(void***)((char*)ctx->f10Holder + 0x10);
        s32* arr44 = ctx->arr44;
        void* chunk = buckets[arr44[*(u32*)((char*)lbl_80239590 + 8)]];
        s32 cidx = *(s32*)((char*)chunk + 0x18);
        void* var4;
        if (cidx >= 0) {
            var4 = *(void**)((char*)chunk + 0x10 + cidx * 4);
        } else if (*(s32*)((char*)chunk + 8) != 0) {
            var4 = *(void**)((char*)chunk + 0x10 + (*(s32*)((char*)chunk + 8) - 1) * 4);
        } else {
            var4 = *(void**)((char*)chunk + 0x14);
        }
        fn_800AD8E4(vec, vec, (f32*)((char*)var4 + 0xC));
        Rec1C* rec = (Rec1C*)((char*)arg0->arr60 + i * 0x1C);
        VecObj* vo = (VecObj*)rec->f18;
        vo->fC = vo->fC + vec[0];
        vo->f10 = vo->f10 + vec[1];
        vo->f14 = vo->f14 + vec[2];
        *(void***)((char*)arg0->f50 + arg0->f4C * 0x10 + 0xC) = (void**)vo;
        arg0->f4C = arg0->f4C + 1;
    }
    return 1;
}

extern "C" s32 fn_1_202DD0(void* arg0, void* arg1) {
    s64 stamp = ((Vt5C*)*(void***)arg0)->slot5C(arg0);
    ((Vt9C*)*(void***)arg1)->slot9C(arg1, arg0);
    f32 dt = 0.001f * (f32)(stamp / 1000000);
    ((Vt9C*)*(void***)arg1)->slotBC(arg1, &lbl_1_rodata_175E0, dt, 0.0f);
    ((Vt9C*)*(void***)arg1)->slotC0(arg1, arg0);
    ((Vt9C*)*(void***)arg1)->slotA0(arg1, arg0, 0);
    return 0;
}
