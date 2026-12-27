// Only .text 0x205430..0x205744; the neighbours live in other units.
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
u8 fn_1_2038BC(void* self, void* args);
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

extern "C" s32 fn_1_204EF8(Self* arg0, ArgEF8* arg1);

extern "C" void fn_1_205334(Self* arg0);

extern "C" s32 fn_1_205390(Self* arg0);

extern "C" s32 fn_1_205408(Self* arg0);

extern "C" s32 fn_1_205420(Self* arg0);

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

extern "C" void fn_1_205744(Self* arg0, Elem* arg1, f32 farg0);

extern "C" void fn_1_2058D0(Self* arg0);

extern "C" void fn_1_2059D4(Self* arg0, Elem* arg1);

extern "C" void fn_1_205E50(Self* arg0, Elem* arg1, f32 farg0);

extern "C" s32 fn_1_205FD8(Self* arg0, void* arg1);

extern "C" s32 fn_1_2061F8(Self* arg0, void* arg1);

extern "C" void fn_1_206398(s32 arg0, void* arg1);
