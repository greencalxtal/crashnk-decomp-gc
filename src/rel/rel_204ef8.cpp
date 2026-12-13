// REL unit .text 0x204EF8..0x206530: setup (fn_1_204EF8), list
// linking (fn_1_205334/fn_1_205390), flags (fn_1_205408/fn_1_205420),
// gated update (fn_1_205430), per-element updates
// (fn_1_205744/fn_1_205E50), spawn (fn_1_2059D4), dispatch
// (fn_1_205FD8) and stamp dispatch (fn_1_2061F8/fn_1_206398).
// Verified against the retail disassembly (fn_1_205744/fn_1_205E50
// take (arg0, elem, dt); the limit test in fn_1_205744 is >= via
// cror eq,gt,eq).
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments; GC/2.7 register allocation/scheduling differs.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef signed long long s64;
typedef unsigned long long u64;
typedef signed short s16;
typedef float f32;
typedef double f64;

struct Rt { void** vt; u32 rc; };

struct Self {
    void** vt;        // +0x00
    u8 pad04[8 - 4];
    void* f8;         // +0x08
    Rt* fC;           // +0x0C
    void* f10;        // +0x10
    void* f14;        // +0x14
    void* f18;        // +0x18
    void* f1C;        // +0x1C
    u8 byte20;        // +0x20
    u8 pad21[3];
    u32 f24;          // +0x24
    void* arr28;      // +0x28
    void* f2C;        // +0x2C
    void* f30;        // +0x30
    void* f34;        // +0x34
    void* f38;        // +0x38
    void* f3C;        // +0x3C
    void* f40;        // +0x40
    void* f44;        // +0x44
    f32 f48;          // +0x48
    u8 byte4C;        // +0x4C
    u8 byte4D;        // +0x4D
    u8 pad4E[2];
    f32 f50;          // +0x50
    f32 f54;          // +0x54
    void* f58;        // +0x58
    f32 f5C;          // +0x5C
    f32 f60;          // +0x60
    f32 f64;          // +0x64
    u32 f68;          // +0x68
    f32 f6C;          // +0x6C
    f32 f70;          // +0x70
    f32 f74;          // +0x74
    f32 f78;          // +0x78
    s32 f7C;          // +0x7C
    f32 f80;          // +0x80
    f32 f84;          // +0x84
    f32 f88;          // +0x88
    u8 byte8C;        // +0x8C
    u8 pad8D[3];
    void* f90;        // +0x90
    f32 f94;          // +0x94
    f32 f98;          // +0x98
    f32 f9C;          // +0x9C
    f32 fA0;          // +0xA0
    f32 fA4;          // +0xA4
    f32 fA8;          // +0xA8
    f32 fAC;          // +0xAC
    f32 fB0;          // +0xB0
    f32 fB4;          // +0xB4
    f32 fB8;          // +0xB8
    f32 fBC;          // +0xBC
    f32 fC0;          // +0xC0
    f32 fC4;          // +0xC4
    f32 fC8;          // +0xC8
    f32 fCC;          // +0xCC
    f32 fD0;          // +0xD0
    f32 fD4;          // +0xD4
    f32 fD8;          // +0xD8
    f32 fDC;          // +0xDC
    f32 fE0;          // +0xE0
    f32 fE4;          // +0xE4
    f32 fE8;          // +0xE8
    f32 fEC;          // +0xEC
    f32 fF0;          // +0xF0
    f32 fF4;          // +0xF4
    f32 fF8;          // +0xF8
    f32 fFC;          // +0xFC
    u32 f100;         // +0x100
    u8 pad104[0x108 - 0x104];
    s32 f108;         // +0x108
    s32 f10C;         // +0x10C
    s32 f110;         // +0x110
    f32 f114;         // +0x114
};

struct ArgEF8 {
    u32 f0;      // +0x00
    f32 f4;      // +0x04
    u32 f8;      // +0x08
    u8 byteC;    // +0x0C
    u8 pad0D[3];
    f32 f10;     // +0x10
    f32 f14;     // +0x14
    f32 f18;     // +0x18
    f32 f1C;     // +0x1C
    f32 f20;     // +0x20
    f32 f24;     // +0x24
    f32 f28;     // +0x28
    f32 f2C;     // +0x2C
    f32 f30;     // +0x30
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
    f32 f60;     // +0x60 (embedded Self follows at +0x60)
};

struct Elem {
    void* f0;    // +0x00 (list link next)
    void* f4;    // +0x04 (list link prev)
    u32 f8;      // +0x08
    f32 fC;      // +0x0C
    f32 f10;     // +0x10
    f32 f14;     // +0x14
    f32 f18;     // +0x18
    f32 f1C;     // +0x1C
    f32 f20;     // +0x20
    f32 f24;     // +0x24
    f32 f28;     // +0x28
    f32 f2C;     // +0x2C
    f32 f30;     // +0x30
    f32 f34;     // +0x34
    f32 f38;     // +0x38
    void* f3C;   // +0x3C
    f32 f40;     // +0x40
    f32 f44;     // +0x44
    f32 f48;     // +0x48
};

struct Table34 {
    u8 pad00[0x4C];
    u32 f4C;          // +0x4C
    void* f50;        // +0x50
};

struct Vt80 {
    u8 pad000[0x80];
    void (*slot80)(void* self);               // +0x80
    void (*slot84)(void* self, void* a);      // +0x84
};

struct VtAC {
    u8 pad000[0xAC];
    void (*slotAC)(void* self, void* a);      // +0xAC
};

struct VtA4 {
    u8 pad000[0xA4];
    void* (*slotA4)(void* self, void* a);     // +0xA4
    void* (*slotA8)(void* self, u32 a);       // +0xA8
};

struct Vt5C {
    u8 pad000[0x5C];
    s64 (*slot5C)(void* self);                // +0x5C
};

struct Vt2C {
    u8 pad000[0x2C];
    u32 (*slot2C)(void* self);                // +0x2C
};

struct Vt88 {
    u8 pad000[0x88];
    s32 (*slot88)(void* self, s32 a);         // +0x88
};

struct Holder590 {
    u8 pad00[8];
    u32 f8;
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
void* fn_8005A648(void* self, u32 size);
void* fn_8005A8B4(void* self);
Rt* fn_800ACECC(void* ctx);
void fn_800AD8E4(f32* dst, f32* src, f32* src2);
s32 fn_1_1F9964(void* table, void* key);
void* fn_1_1F9FBC(void* table, u32 n);
u8 fn_1_2038BC(void* self);
void fn_1_205334(Self* arg0);
void fn_1_2058D0(Self* arg0);
void fn_1_2059D4(Self* arg0, Elem* arg1);
void fn_1_13A57C(f32* outSin, f32* outCos, f32 angle);
f32 fn_1_13A4BC(void* a, void* b, void* c, f32 d, f32 e, f32 f, f32 g, f32 h, f32 i);
f32 __cvt_sll_flt(s64 v);
extern u8 lbl_1_data_2DBD8[];
extern u64 lbl_1_data_2DBE8;
extern s32 lbl_1_bss_5BE20;
extern s32 lbl_1_bss_5BE24;
extern u8 lbl_1_bss_5BE0C[];
extern void* lbl_80239590;
extern f32 lbl_1_rodata_175E0;
extern u8 lbl_1_rodata_17638[];
extern u8 lbl_1_rodata_1763C[];
extern u8 lbl_1_rodata_17640[];
extern u8 lbl_1_rodata_17634[];
extern void* lbl_1_bss_56B98;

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

static inline f32 rand01() {
    u32 v = ((Vt2C*)*(void***)lbl_1_bss_5BE0C)->slot2C(lbl_1_bss_5BE0C);
    return (f32)v / 2147483648.0f;
}

extern "C" s32 fn_1_204EF8(Self* arg0, ArgEF8* arg1) {
    if (arg1->f0 == 0 || arg0->byte20 != 0)
        return 0;
    if (fn_1_2038BC((u8*)arg1 + 0x60) == 0)
        return 0;
    arg0->f24 = arg1->f0;
    arg0->arr28 = fn_8005A648(arg0, arg0->f24 * 0x4C);
    arg0->f2C = fn_1_1F9FBC(arg0->f34, arg0->f24);
    arg0->f30 = ((VtA4*)((Rt*)arg0->f34)->vt)->slotA4(arg0->f34, arg0->f2C);
    arg0->f68 = (u32)fn_1_1F9964(arg0->f34, (u8*)arg1 + 0xC);
    arg0->f5C = arg1->f2C;
    arg0->f60 = arg1->f30;
    arg0->f64 = arg1->f34;
    arg0->f6C = arg1->f44;
    arg0->f70 = arg1->f48;
    arg0->f74 = arg1->f4C;
    arg0->f78 = arg1->f50;
    arg0->f7C = *(s32*)((char*)arg1 + 0x70);
    arg0->byte8C = *(u8*)((char*)arg1 + 0x74);
    arg0->f80 = *(f32*)((char*)arg1 + 0xAC);
    arg0->f84 = *(f32*)((char*)arg1 + 0xB0);
    arg0->f88 = *(f32*)((char*)arg1 + 0xB4);
    arg0->fC4 = *(f32*)((char*)arg1 + 0x94);
    arg0->fC8 = *(f32*)((char*)arg1 + 0x98);
    arg0->fCC = *(f32*)((char*)arg1 + 0x9C);
    arg0->fD4 = *(f32*)((char*)arg1 + 0xA0);
    arg0->fD8 = *(f32*)((char*)arg1 + 0xA4);
    arg0->fDC = *(f32*)((char*)arg1 + 0xA8);
    for (s32 i = 0; i <= 2; i++) {
        f32 v = *(f32*)((char*)arg1 + i * 4 + 0xA0);
        *(f32*)((char*)arg0 + i * 4 + 0xE0) = (v != 0.0f) ? 0.0f : 1.0f;
    }
    arg0->f94 = arg1->f38;
    arg0->f98 = arg1->f3C;
    arg0->f9C = arg1->f40;
    arg0->fA0 = arg1->f54;
    arg0->fA4 = arg1->f58;
    arg0->fA8 = arg1->f5C;
    arg0->fB8 = *(f32*)((char*)arg1 + 0x88);
    arg0->fBC = *(f32*)((char*)arg1 + 0x8C);
    arg0->fC0 = *(f32*)((char*)arg1 + 0x90);
    arg0->fAC = *(f32*)((char*)arg1 + 0xB8);
    arg0->fB0 = *(f32*)((char*)arg1 + 0xBC);
    arg0->fB4 = *(f32*)((char*)arg1 + 0xC0);
    arg0->fEC = *(f32*)((char*)arg1 + 0x78);
    arg0->fF0 = *(f32*)((char*)arg1 + 0x7C);
    arg0->fF4 = *(f32*)((char*)arg1 + 0x80);
    arg0->fF8 = *(f32*)((char*)arg1 + 0x84);
    *(u32*)((char*)arg0->f34 + 0x3C) = arg0->byte8C != 0 ? 1 : 0;
    ((Vt80*)arg0->vt)->slot80(arg0);
    fn_1_205334(arg0);
    arg0->byte4D = 0;
    arg0->f48 = arg1->f4;
    arg0->f50 = arg0->f48;
    arg0->byte4C = *(u8*)((char*)arg1 + 8);
    arg0->f100 = 1;
    if (*(u8*)((char*)arg1 + 0xC8) != 0)
        arg0->f100 = arg0->f100 & 0xFFFFFFFDu;
    else
        arg0->f100 = arg0->f100 | 2;
    Rt* holder = *(Rt**)((char*)arg1 + 0xC4);
    if (holder != 0) {
        keepRef(holder);
        releaseRef(arg0->fC);
        arg0->fC = holder;
    }
    if (arg0->byte8C != 0 && arg0->fC == 0) {
        Rt* sp8 = fn_800ACECC(fn_8005A8B4(arg0));
        f32 mx1 = arg0->f6C;
        if (!(mx1 > arg0->f70))
            mx1 = arg0->f70;
        f32 mx2 = arg0->fA4;
        if (!(mx2 > arg0->fA8))
            mx2 = arg0->fA8;
        f32 v = (((arg0->fF4 / arg0->fF8) + ((arg0->fF4 - arg0->fEC) / arg0->fF0)) * mx2) + mx1;
        *(f32*)((char*)sp8 + 8) = arg0->f5C;
        *(f32*)((char*)sp8 + 0xC) = arg0->f60;
        *(f32*)((char*)sp8 + 0x10) = arg0->f64;
        if (!(v > 5.0f))
            v = 5.0f;
        *(f32*)((char*)sp8 + 0x14) = v;
        keepRef(sp8);
        releaseRef(arg0->fC);
        arg0->fC = sp8;
        releaseRef(sp8);
    }
    arg0->f10C = -1;
    arg0->f110 = -1;
    arg0->byte20 = 1;
    return 1;
}

extern "C" void fn_1_205334(Self* arg0) {
    u8* head38 = (u8*)arg0 + 0x38;
    u8* head40 = (u8*)arg0 + 0x40;
    arg0->f38 = head38;
    arg0->f3C = head38;
    arg0->f40 = head40;
    arg0->f44 = head40;
    for (u32 i = 0; i < arg0->f24; i++) {
        u8* rec = (u8*)arg0->arr28 + i * 0x4C;
        *(void**)(rec + 0) = arg0->f40;
        *(void**)(rec + 4) = head40;
        *(void***)((char*)arg0->f40 + 4) = (void**)rec;
        arg0->f40 = rec;
    }
}

extern "C" s32 fn_1_205390(Self* arg0) {
    u8* head38 = (u8*)arg0 + 0x38;
    u8* head40 = (u8*)arg0 + 0x40;
    arg0->byte4D = 0;
    arg0->f38 = head38;
    arg0->f3C = head38;
    arg0->f40 = head40;
    arg0->f44 = head40;
    for (u32 i = 0; i < arg0->f24; i++) {
        u8* rec = (u8*)arg0->arr28 + i * 0x4C;
        *(void**)(rec + 0) = arg0->f40;
        *(void**)(rec + 4) = head40;
        *(void***)((char*)arg0->f40 + 4) = (void**)rec;
        arg0->f40 = rec;
    }
    arg0->f50 = arg0->f48;
    arg0->f10C = -1;
    arg0->f110 = -1;
    return 1;
}

extern "C" s32 fn_1_205408(Self* arg0) {
    arg0->byte4D = 1;
    arg0->f50 = arg0->f48;
    return 1;
}

extern "C" s32 fn_1_205420(Self* arg0) {
    arg0->byte4D = 0;
    return 1;
}

static inline void resetElem(Elem* e) {
    e->f0 = 0;
    e->f4 = 0;
}

extern "C" void fn_1_205744(Self* arg0, Elem* arg1, f32 farg0);
extern "C" void fn_1_205E50(Self* arg0, Elem* arg1, f32 farg0);

extern "C" s32 fn_1_205430(Self* arg0, void* arg1, s32 arg2, f32 farg0) {
    s32 idx = arg2;
    if (idx == -1)
        idx = arg0->f10C + 1;
    if (arg0->f10C == idx)
        return 1;
    if (!(arg0->f100 & 2) && arg0->byte8C != 0 && arg1 != 0) {
        Ctx34* ctx = *(Ctx34**)((char*)arg1 + 0x34);
        void** buckets = *(void***)((char*)ctx->f10Holder + 0x10);
        s32* arr44 = ctx->arr44;
        void* chunk = buckets[arr44[*(u32*)((char*)lbl_80239590 + 8)]];
        s32 cidx = *(s32*)((char*)chunk + 0x18);
        void* var5;
        if (cidx >= 0) {
            var5 = *(void**)((char*)chunk + 0x10 + cidx * 4);
        } else if (*(s32*)((char*)chunk + 8) != 0) {
            var5 = *(void**)((char*)chunk + 0x10 + (*(s32*)((char*)chunk + 8) - 1) * 4);
        } else {
            var5 = *(void**)((char*)chunk + 0x14);
        }
        f32 vec[3];
        fn_800AD8E4(vec, (f32*)(*(void**)((char*)arg0 + 0x58)), (f32*)((char*)var5 + 0xC));
        f32 len2 = vec[0] * vec[0] + vec[1] * vec[1] + vec[2] * vec[2];
        f32 thr0 = *(f32*)(lbl_1_data_2DBD8 + 0);
        f32 thr1 = *(f32*)(lbl_1_data_2DBD8 + 4);
        f32 thr2 = *(f32*)(lbl_1_data_2DBD8 + 8);
        if (len2 > thr0)
            return 1;
        if (len2 > thr1) {
            arg0->f108 = arg0->f108 + 1;
            if ((u32)arg0->f108 <= 2)
                return 1;
            arg0->f108 = 0;
        } else if (len2 > thr2) {
            arg0->f108 = arg0->f108 + 1;
            if ((u32)arg0->f108 <= 1)
                return 1;
            arg0->f108 = 0;
        }
    }
    arg0->f10C = idx;
    arg0->f54 = arg0->f54 + farg0;
    if (arg0->f7C != 0 || arg0->byte8C != 0) {
        Elem* node = (Elem*)arg0->f38;
        while ((void*)node != (void*)((char*)arg0 + 0x38)) {
            Elem* next = (Elem*)node->f0;
            fn_1_205E50(arg0, node, farg0);
            node = next;
        }
        if (arg0->byte4D != 0) {
            arg0->f50 = arg0->f50 + farg0;
            if (arg0->f50 > arg0->f48) {
                s32 steps = 4;
                s32 q = (s32)(arg0->f50 / arg0->f48);
                if (q <= 4)
                    steps = q;
                arg0->f50 = 0.0f;
                for (s32 s = steps; s != 0; s--)
                    fn_1_2058D0(arg0);
            }
        }
    } else {
        Elem* node = (Elem*)arg0->f38;
        while ((void*)node != (void*)((char*)arg0 + 0x38)) {
            Elem* next = (Elem*)node->f0;
            fn_1_205744(arg0, node, farg0);
            node = next;
        }
        if (arg0->byte4D != 0) {
            arg0->f50 = arg0->f50 + farg0;
            if (arg0->f50 > arg0->f48) {
                s32 steps = 4;
                s32 q = (s32)(arg0->f50 / arg0->f48);
                if (q <= 4)
                    steps = q;
                arg0->f50 = 0.0f;
                for (s32 s = steps; s != 0; s--)
                    fn_1_2058D0(arg0);
            }
        }
    }
    return 1;
}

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
    void* f30;   // +0x30
};

extern "C" void fn_1_205744(Self* arg0, Elem* arg1, f32 farg0) {
    if (arg1->f8 != 0) {
        VecObj* vo = (VecObj*)arg1->f3C;
        vo->f24 = vo->f24 + arg1->f30 * farg0;
        if (!(vo->f24 < arg1->f34)) {
            arg1->f8 = 0;
            vo->f24 = arg1->f34;
        }
        f32 half = farg0 * 0.5f;
        vo->f18 = vo->f18 + arg1->f28 * farg0;
        vo->f1C = vo->f1C + arg1->f2C * farg0;
        vo->f20 = vo->f20 + arg1->f24 * farg0;
        arg1->fC = arg1->fC + arg1->f18 * farg0;
        arg1->f10 = arg1->f10 + arg1->f1C * farg0;
        arg1->f14 = arg1->f14 + arg1->f20 * farg0;
        arg1->f18 = arg1->f18 + arg1->f40 * half;
        arg1->f1C = arg1->f1C + arg1->f44 * half;
        arg1->f20 = arg1->f20 + arg1->f48 * half;
        return;
    }
    VecObj* vo = (VecObj*)arg1->f3C;
    vo->f24 = -((arg1->f38 * farg0) - vo->f24);
    if (vo->f24 < 0.0f) {
        *(void**)arg1->f4 = arg1->f0;
        *(void***)((char*)arg1->f0 + 4) = (void**)arg1->f4;
        arg1->f0 = 0;
        arg1->f4 = 0;
        arg1->f0 = arg0->f40;
        arg1->f4 = (void*)((char*)arg0 + 0x40);
        *(void***)((char*)arg0->f40 + 4) = (void**)arg1;
        arg0->f40 = arg1;
        return;
    }
    f32 half = farg0 * 0.5f;
    vo->f18 = vo->f18 + arg1->f28 * farg0;
    vo->f1C = vo->f1C + arg1->f2C * farg0;
    vo->f20 = vo->f20 + arg1->f24 * farg0;
    arg1->fC = arg1->fC + arg1->f18 * farg0;
    arg1->f10 = arg1->f10 + arg1->f1C * farg0;
    arg1->f14 = arg1->f14 + arg1->f20 * farg0;
    arg1->f18 = arg1->f18 + arg1->f40 * half;
    arg1->f1C = arg1->f1C + arg1->f44 * half;
    arg1->f20 = arg1->f20 + arg1->f48 * half;
}

extern "C" void fn_1_2058D0(Self* arg0) {
    u8 flag = 0;
    u8* head40 = (u8*)arg0 + 0x40;
    if (arg0->f44 == head40 && arg0->f40 == head40)
        flag = 1;
    if (flag != 0) {
        if (arg0->byte4C == 0) {
            Elem* e = (Elem*)arg0->f3C;
            *(void**)e->f4 = e->f0;
            *(void***)((char*)e->f0 + 4) = (void**)e->f4;
            e->f0 = 0;
            e->f4 = 0;
            e->f0 = arg0->f40;
            e->f4 = head40;
            *(void***)((char*)arg0->f40 + 4) = (void**)e;
            arg0->f40 = e;
            return;
        }
    }
    Elem* e = (Elem*)arg0->f44;
    fn_1_2059D4(arg0, e);
    *(void**)e->f4 = e->f0;
    *(void***)((char*)e->f0 + 4) = (void**)e->f4;
    e->f0 = 0;
    e->f4 = 0;
    e->f0 = arg0->f38;
    e->f4 = (void*)((char*)arg0 + 0x38);
    *(void***)((char*)arg0->f38 + 4) = (void**)e;
    arg0->f38 = e;
}

extern "C" void fn_1_2059D4(Self* arg0, Elem* arg1) {
    f32 r1 = rand01();
    f32 t31 = (2.0f * r1) + -1.0f;
    f32 r2 = rand01();
    f32 t30 = (2.0f * r2) + -1.0f;
    f32 r3 = rand01();
    f32 t29 = (2.0f * r3) + -1.0f;
    VecObj* vo = (VecObj*)arg1->f3C;
    vo->f8 = (f32)arg0->f68;
    vo->f18 = arg0->f6C;
    vo->f1C = arg0->f70;
    vo->f24 = arg0->fEC;
    vo->f20 = arg0->f74 + (arg0->f78 - arg0->f74) * rand01();
    arg1->f8 = 1;
    vo->f30 = arg1->f3C;
    VecObj* src58 = (VecObj*)arg0->f58;
    vo->fC = src58->f0 + (t31 * arg0->f80);
    vo->f10 = src58->f4 + (t30 * arg0->f84);
    vo->f14 = src58->f8 + (t29 * arg0->f88);
    f32 t4 = src58->f4;
    f32 t5 = t29 * arg0->f88;
    f32 t6 = src58->f8;
    f32 t2_2 = t4 + (t30 * arg0->f84);
    arg1->fC = src58->f0 + (t31 * arg0->f80);
    arg1->f10 = t2_2;
    arg1->f14 = t6 + t5;
    VecObj* src90 = (VecObj*)arg0->f90;
    arg1->f18 = src90->f0;
    arg1->f1C = src90->f4;
    arg1->f20 = src90->f8;
    arg1->f18 = arg1->f18 + arg0->fAC * fn_1_13A4BC(src90, arg1->f3C, (void*)&lbl_1_rodata_17640, 10.0f * arg0->f54, t2_2, arg1->f14, t4, t5, t6);
    {
        f32 ang = (10.0f * arg0->f54) + 1.5707964f;
        arg1->f1C = arg1->f1C + arg0->fB0 * fn_1_13A4BC((void*)&lbl_1_rodata_17638, (void*)&lbl_1_rodata_17634, *(void**)&ang, 10.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    }
    {
        f32 ang = (10.0f * arg0->f54) + 3.1415927f;
        arg1->f20 = arg1->f20 + arg0->fB4 * fn_1_13A4BC((void*)&lbl_1_rodata_1763C, (void*)&lbl_1_rodata_17634, *(void**)&ang, 10.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    }
    arg1->f18 = arg1->f18 + arg0->fB8 * t31;
    arg1->f1C = arg1->f1C + arg0->fBC * t30;
    arg1->f20 = arg1->f20 + arg0->fC0 * t29;
    VecObj* srcD0 = *(VecObj**)((char*)arg0 + 0xD0);
    arg1->f40 = srcD0->f0;
    arg1->f44 = srcD0->f4;
    arg1->f48 = srcD0->f8;
    arg1->f40 = arg1->f40 * ((t31 * arg0->fD4) + arg0->fE0);
    arg1->f44 = arg1->f44 * ((t30 * arg0->fD8) + arg0->fE4);
    arg1->f48 = arg1->f48 * ((t29 * arg0->fDC) + arg0->fE8);
    arg1->f24 = arg0->fA0;
    if ((arg0->fD4 * t31) < 0.0f) {
        arg1->f24 = arg1->f24 * 1.0f;
    } else {
        arg1->f24 = arg1->f24 * -1.0f;
    }
    arg1->f28 = arg0->fA4;
    arg1->f2C = arg0->fA8;
    arg1->f30 = arg0->fF0;
    arg1->f34 = arg0->fF4;
    arg1->f38 = arg0->fF8;
}

extern "C" void fn_1_205E50(Self* arg0, Elem* arg1, f32 farg0) {
    if (arg1->f8 != 0) {
        VecObj* vo = (VecObj*)arg1->f3C;
        vo->f24 = vo->f24 + arg1->f30 * farg0;
        if (!(vo->f24 < arg1->f34)) {
            arg1->f8 = 0;
            vo->f24 = arg1->f34;
        }
        f32 half = farg0 * 0.5f;
        vo->f18 = vo->f18 + arg1->f28 * farg0;
        vo->f1C = vo->f1C + arg1->f2C * farg0;
        vo->f20 = vo->f20 + arg1->f24 * farg0;
        arg1->fC = arg1->fC + arg1->f18 * farg0;
        arg1->f10 = arg1->f10 + arg1->f1C * farg0;
        arg1->f14 = arg1->f14 + arg1->f20 * farg0;
        arg1->f18 = arg1->f18 + arg1->f40 * half;
        arg1->f1C = arg1->f1C + arg1->f44 * half;
        arg1->f20 = arg1->f20 + arg1->f48 * half;
        return;
    }
    VecObj* vo = (VecObj*)arg1->f3C;
    vo->f24 = -((arg1->f38 * farg0) - vo->f24);
    if (vo->f24 < 0.0f) {
        *(void**)arg1->f4 = arg1->f0;
        *(void***)((char*)arg1->f0 + 4) = (void**)arg1->f4;
        arg1->f0 = 0;
        arg1->f4 = 0;
        arg1->f0 = arg0->f40;
        arg1->f4 = (void*)((char*)arg0 + 0x40);
        *(void***)((char*)arg0->f40 + 4) = (void**)arg1;
        arg0->f40 = arg1;
        return;
    }
    f32 half = farg0 * 0.5f;
    vo->f18 = vo->f18 + arg1->f28 * farg0;
    vo->f1C = vo->f1C + arg1->f2C * farg0;
    vo->f20 = vo->f20 + arg1->f24 * farg0;
    arg1->fC = arg1->fC + arg1->f18 * farg0;
    arg1->f10 = arg1->f10 + arg1->f1C * farg0;
    arg1->f14 = arg1->f14 + arg1->f20 * farg0;
    arg1->f18 = arg1->f18 + arg1->f40 * half;
    arg1->f1C = arg1->f1C + arg1->f44 * half;
    arg1->f20 = arg1->f20 + arg1->f48 * half;
}

extern "C" s32 fn_1_205FD8(Self* arg0, void* arg1) {
    lbl_1_bss_5BE20 = lbl_1_bss_5BE20 + 1;
    if (arg0->byte8C != 0) {
        Elem* node = (Elem*)arg0->f38;
        while ((void*)node != (void*)((char*)arg0 + 0x38)) {
            lbl_1_bss_5BE24 = lbl_1_bss_5BE24 + 1;
            Ctx34* ctx = *(Ctx34**)((char*)arg1 + 0x34);
            void** buckets = *(void***)((char*)ctx->f10Holder + 0x10);
            s32* arr44 = ctx->arr44;
            void* chunk = buckets[arr44[*(u32*)((char*)lbl_80239590 + 8)]];
            s32 cidx = *(s32*)((char*)chunk + 0x18);
            void* var5;
            if (cidx >= 0) {
                var5 = *(void**)((char*)chunk + 0x10 + cidx * 4);
            } else if (*(s32*)((char*)chunk + 8) != 0) {
                var5 = *(void**)((char*)chunk + 0x10 + (*(s32*)((char*)chunk + 8) - 1) * 4);
            } else {
                var5 = *(void**)((char*)chunk + 0x14);
            }
            fn_800AD8E4((f32*)((char*)node->f3C + 0xC), (f32*)((char*)node + 0xC), (f32*)((char*)var5 + 0xC));
            Table34* ctx2 = (Table34*)arg0->f34;
            *(void***)((char*)ctx2->f50 + ctx2->f4C * 0x10 + 0xC) = (void**)node->f3C;
            ctx2->f4C = ctx2->f4C + 1;
            node = (Elem*)node->f0;
        }
    } else if (arg0->f7C != 0) {
        Elem* node = (Elem*)arg0->f38;
        while ((void*)node != (void*)((char*)arg0 + 0x38)) {
            lbl_1_bss_5BE24 = lbl_1_bss_5BE24 + 1;
            VecObj* src = (VecObj*)arg0->f7C;
            VecObj* vo = (VecObj*)node->f3C;
            vo->fC = vo->fC + src->f0;
            vo->f10 = vo->f10 + src->f4;
            vo->f14 = vo->f14 + src->f8;
            Table34* ctx2 = (Table34*)arg0->f34;
            *(void***)((char*)ctx2->f50 + ctx2->f4C * 0x10 + 0xC) = (void**)node->f3C;
            ctx2->f4C = ctx2->f4C + 1;
            node = (Elem*)node->f0;
        }
    } else {
        Elem* node = (Elem*)arg0->f38;
        while ((void*)node != (void*)((char*)arg0 + 0x38)) {
            lbl_1_bss_5BE24 = lbl_1_bss_5BE24 + 1;
            Table34* ctx2 = (Table34*)arg0->f34;
            *(void***)((char*)ctx2->f50 + ctx2->f4C * 0x10 + 0xC) = (void**)node->f3C;
            ctx2->f4C = ctx2->f4C + 1;
            node = (Elem*)node->f0;
        }
    }
    return 1;
}

extern "C" s32 fn_1_2061F8(Self* arg0, void* arg1) {
    if ((arg0->f100 & 1) != 0) {
        s64 stamp = ((Vt5C*)*(void***)arg1)->slot5C(arg1);
        f32 t = 0.001f * (f32)(stamp / 1000000);
        u64 prev = lbl_1_data_2DBE8;
        if (prev != (u64)stamp) {
            lbl_1_data_2DBE8 = stamp;
            lbl_1_bss_5BE20 = 0;
            lbl_1_bss_5BE24 = 0;
        }
        s32 var28 = -1;
        if (lbl_1_bss_56B98 != 0) {
            Rt* g = (Rt*)lbl_1_bss_56B98;
            var28 = *(s32*)((char*)g + 0x60);
        }
        if (arg0->fFC < 0.0f)
            arg0->fFC = t;
        f32 varf1;
        if ((s32)arg0->f110 != var28 || var28 == -1) {
            varf1 = t - arg0->fFC;
            if (!(varf1 < 0.1f))
                varf1 = 0.1f;
            if (!(varf1 > 0.0f))
                varf1 = 0.0f;
            arg0->f114 = varf1;
            arg0->fFC = t;
        } else {
            varf1 = arg0->f114;
        }
        if (!(varf1 > 0.0000005f))
            return 0;
        ((VtAC*)arg0->vt)->slotAC(arg0, arg1);
        arg0->f110 = var28;
    }
    ((Vt80*)arg0->vt)->slot84(arg0, arg1);
    return 0;
}

extern "C" void fn_1_206398(s32 arg0, void* arg1) {
    ((Vt88*)*(void***)arg1)->slot88(arg1, arg0);
}
