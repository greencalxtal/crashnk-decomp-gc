// REL unit .text 0x207608..0x208E1C: register/refresh
// (fn_1_207608), teardown (fn_1_2076B4), creation (fn_1_207710),
// setup (fn_1_207BC4), list link (fn_1_207E10/fn_1_207F00), dispatch
// (fn_1_207F5C/fn_1_207FE4/fn_1_208050/fn_1_208068), timer update
// (fn_1_208078), spawn (fn_1_2088F0) and place (fn_1_2089F4).
// Verified against the retail disassembly (cror eq,lt,eq / eq,gt,eq
// in fn_1_208078 decode to step<=accumulator and remainder>=step).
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

struct ListLink {
    void* f0;    // +0x00 next
    void* f4;    // +0x04 prev
};

struct Self {
    void** vt;        // +0x00
    u8 pad04[0x1C - 4];
    u8 byte1C;        // +0x1C
    u8 pad1D[3];
    void* f20;        // +0x20
    void* f24;        // +0x24 (list head sentinel addr)
    void* f28;        // +0x28
    void* f2C;        // +0x2C
    void* f30;        // +0x30
    u32 f34;          // +0x34
    u32 f38;          // +0x38
    u8 byte3C;        // +0x3C
    u8 pad3D[0x44 - 0x3D];
    void* f44;        // +0x44
    void* f48;        // +0x48
    void* f4C;        // +0x4C
    u32 f50;          // +0x50
};

struct SelfFull {
    void** vt;        // +0x00
    u8 pad04[0x1C - 4];
    u8 byte1C;        // +0x1C
    u8 pad1D[3];
    Rt* f20;          // +0x20
    void* f24;        // +0x24
    void* f28;        // +0x28
    void* f2C;        // +0x2C
    void* f30;        // +0x30
    u32 count34;      // +0x34
    f32 f38;          // +0x38
    u8 byte3C;        // +0x3C
    u8 pad3D[0x40 - 0x3D];
    s32 f40;          // +0x40
    f32 f44;          // +0x44
    f32 f48;          // +0x48
    f32 f4C;          // +0x4C
    f32 f50;          // +0x50
    f32 f54;          // +0x54
    void* f58;        // +0x58
    f32 f5C;          // +0x5C
    f32 f60;          // +0x60
    f32 f64;          // +0x64
    f32 f68;          // +0x68
    f32 f6C;          // +0x6C
    f32 f70;          // +0x70
    f32 f74;          // +0x74
    f32 f78;          // +0x78
    s32 f7C;          // +0x7C
    void* arr80;      // +0x80
    void* f84;        // +0x84
    u32 f88;          // +0x88
    void* f8C;        // +0x8C (chunk array from fn_1_1F9FBC)
    u32 f90;          // +0x90
    void* f94;        // +0x94
    f32 f98;          // +0x98
    u8 byte9C;        // +0x9C
    u8 byte9D;        // +0x9D
    u8 pad9E[2];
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
};

struct Arg710 {
    void* f0;    // +0x00
    void* f4;    // +0x04
    u32 f8;      // +0x08
    u8 byte9;    // +0x09
    u8 byteA;    // +0x0A
    u8 byteC;    // +0x0C (also read as float word at +0xC in fn_207BC4)
    u8 byteD;    // +0x0D
    u8 byteE;    // +0x0E
    u8 pad0F[1];
    u32 f10;     // +0x10
    f32 f14;     // +0x14
    u32 f18;     // +0x18
    u32 f1C;     // +0x1C
    void* arr20; // +0x20
    u32 f24;     // +0x24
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
    f32 f60;     // +0x60
    f32 f64;     // +0x64
};

struct Table34 {
    u8 pad00[0x4C];
    u32 f4C;          // +0x4C
    void* f50;        // +0x50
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

struct VtA4s {
    u8 pad000[0xA4];
    void* (*slotA4)(void* self, void* a);      // +0xA4
};

struct VtA8 {
    u8 pad000[0xA8];
    void* (*slotA8)(void* self, u32 a);       // +0xA8
};

struct Vt64 {
    u8 pad000[0x64];
    void (*slot64)(void* self, s32 a, s32 b); // +0x64
};

struct Vt2C {
    u8 pad000[0x2C];
    u32 (*slot2C)(void* self);                // +0x2C
};

struct Elem {
    void* f0;    // +0x00 next
    void* f4;    // +0x04 prev
    f32 f8;      // +0x08
    f32 fC;      // +0x0C
    f32 f10;     // +0x10
    f32 f14;     // +0x14
    f32 f18;     // +0x18
    f32 f1C;     // +0x1C
    f32 f20;     // +0x20
    void* f24;   // +0x24 (chunk array base)
    void* f28;   // +0x28
    void* f2C;   // +0x2C
    u32 f30;     // +0x30
    void* f3C;   // +0x3C (VecObj*)
    f32 f40;     // +0x40
    f32 f44;     // +0x44
    f32 f48;     // +0x48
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
    u32 f8;
};

extern "C" {
void fn_800590E4(void* p);
void* fn_8005A648(void* self, u32 size);
s32 fn_1_1F9B34(void* table, u32 n, void* keys, s32* out);
void fn_1_207E10(SelfFull* arg0);
void fn_1_207F00(SelfFull* arg0);
void fn_8005A814(void* self, void* ptr);
void fn_8005B9F8(void* list, Rt* item);
void* fn_8005A8B4(void* self);
Rt* fn_80089F80(void* ctx);
Rt* fn_80089144(void* ctx);
Rt* fn_8008BA80(void* ctx);
Rt* fn_8008C8E0(void* ctx);
Rt* fn_8008CC54(void* ctx);
Rt* fn_800924F0(void* ctx);
Rt* fn_80098284(void* ctx);
Rt* fn_8009ACD8(void* ctx);
void* fn_800F5AD0(void* ctx);
void* fn_1_1F71A8(void* ctx);
s32 fn_1_1F9964(void* table, void* key);
void* fn_1_1F9FBC(void* table, u32 n);
void fn_80112E94(void* a, void* b);
void fn_8011CDF8(void* arg0);
void fn_8011CE18(void* arg0, u8 arg1);
void fn_800AD8E4(f32* dst, f32* src, f32* src2);
void fn_1_13A57C(f32* outSin, f32* outCos, f32 angle);
f32 fn_1_13A4BC(void* a, void* b, void* c, f32 d, f32 e, f32 f, f32 g, f32 h, f32 i);
extern u8 lbl_1_bss_5C244[];
extern void* lbl_80239590;
extern f32 lbl_1_data_2E100;
extern u8 lbl_1_rodata_17638[];
extern u8 lbl_1_rodata_1763C[];
extern u8 lbl_1_rodata_17640[];
extern u8 lbl_1_rodata_17634[];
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

static inline void call74(Rt* o, s32 a) { ((Vt74*)o->vt)->slot74(o, a); }
static inline void call78(Rt* o, s32 a) { ((Vt74*)o->vt)->slot78(o, a); }
static inline void call58(Rt* o, s16 a) { ((Vt58*)o->vt)->slot58(o, a); }

static inline f32 rand01() {
    u32 v = ((Vt2C*)*(void***)lbl_1_bss_5C244)->slot2C(lbl_1_bss_5C244);
    return (f32)v / 2147483648.0f;
}

extern "C" void fn_1_207608(SelfFull* arg0, u8 arg1) {
    if (arg0->byte1C != 0) {
        if (arg1 != 0) {
            Rt* o = arg0->f20;
            arg0->f8C = ((VtA8*)o->vt)->slotA8(o, *(u32*)((char*)arg0 + 0x84));
            fn_1_207E10(arg0);
            fn_1_207F00(arg0);
        }
    } else {
        arg0->f94 = 0;
        arg0->f8C = 0;
    }
    fn_8011CE18(arg0, arg1);
    ((Vt64*)arg0->vt)->slot64(arg0, 0x40, 1);
}

extern "C" void fn_1_2076B4(SelfFull* arg0) {
    if (*(u32*)((char*)arg0 + 0x80) != 0)
        fn_8005A814(arg0, *(void***)((char*)arg0 + 0x80));
    if (*(u32*)((char*)arg0 + 0x94) != 0)
        fn_8005A814(arg0, arg0->f94);
    arg0->f20 = 0;
    fn_8011CDF8(arg0);
}

extern "C" u8 fn_1_207710(SelfFull* arg0, Arg710* arg1) {
    if (arg1->f0 == 0)
        return 0;
    if (arg1->f4 == 0) {
        Rt* sp2C = (Rt*)fn_800F5AD0(fn_8005A8B4(arg0));
        Rt* sp28 = (Rt*)fn_1_1F71A8(fn_8005A8B4(arg0));
        Rt* sp24 = fn_80089F80(fn_8005A8B4(arg0));
        Rt* sp20 = fn_80089144(fn_8005A8B4(arg0));
        Rt* sp1C = fn_80098284(fn_8005A8B4(arg0));
        Rt* sp18 = fn_8009ACD8(fn_8005A8B4(arg0));
        Rt* sp14 = fn_8008CC54(fn_8005A8B4(arg0));
        Rt* sp10 = fn_8008C8E0(fn_8005A8B4(arg0));
        Rt* spC = fn_800924F0(fn_8005A8B4(arg0));
        Rt* sp8 = fn_8008BA80(fn_8005A8B4(arg0));
        call74(spC, 0);
        call74(sp24, 1);
        call58(sp18, 0);
        call74(sp18, arg1->f8 != 0);
        call58(sp1C, 0);
        call78(sp1C, (s32)arg1->f8);
        call74(sp14, arg1->byteD);
        call74(sp10, arg1->byteC);
        if (arg1->byteE != 0) {
            call74(sp20, 1);
            call78(sp20, 1);
        } else {
            call74(sp20, 4);
            call78(sp20, 5);
        }
        call78(sp8, 0);
        void** list20 = *(void***)((char*)sp2C + 0x20);
        fn_8005B9F8(list20, sp24);
        fn_8005B9F8(list20, sp1C);
        fn_8005B9F8(list20, sp18);
        fn_8005B9F8(list20, sp14);
        fn_8005B9F8(list20, sp10);
        fn_8005B9F8(list20, sp20);
        fn_8005B9F8(list20, spC);
        fn_8005B9F8(list20, sp8);
        ((Vt64*)sp2C->vt)->slot64(sp2C, 0x40, 1);
        fn_80112E94(arg1->f0, sp2C);
        fn_80112E94(sp2C, sp28);
        fn_80112E94(sp28, arg0);
        arg0->f20 = sp28;
        releaseRef(sp8);
        releaseRef(spC);
        releaseRef(sp10);
        releaseRef(sp14);
        releaseRef(sp18);
        releaseRef(sp1C);
        releaseRef(sp20);
        releaseRef(sp24);
        releaseRef(sp28);
        releaseRef(sp2C);
    } else {
        fn_80112E94(arg1->f0, arg0);
        arg0->f20 = (Rt*)arg1->f4;
    }
    return 1;
}

extern "C" s32 fn_1_207BC4(SelfFull* arg0, Arg710* arg1) {
    if (arg1->f10 == 0 || arg0->byte1C != 0)
        return 0;
    if (fn_1_207710(arg0, arg1) == 0)
        return 0;
    s32 mult = 1;
    if ((s32)arg1->f24 > 1)
        mult = (s32)arg1->f24;
    arg0->count34 = arg1->f10;
    arg0->arr80 = fn_8005A648(arg0, arg0->count34 * 0x28);
    arg0->f8C = fn_1_1F9FBC(arg0->f20, arg0->count34 * mult);
    arg0->f84 = ((VtA4s*)arg0->f20->vt)->slotA4(arg0->f20, arg0->f8C);
    if (arg1->f1C == 0) {
        f32 key[8];
        key[0] = 0.0f;
        key[1] = 0.0f;
        key[2] = 1.0f;
        key[3] = 0.0f;
        key[4] = 1.0f;
        key[5] = 1.0f;
        key[6] = 0.0f;
        key[7] = 1.0f;
        arg0->f90 = 1;
        arg0->f94 = fn_8005A648(arg0, arg0->f90 * 4);
        *(s32*)arg0->f94 = fn_1_1F9964(arg0->f20, key);
    } else {
        arg0->f90 = arg1->f1C;
        arg0->f94 = fn_8005A648(arg0, arg0->f90 * 4);
        fn_1_1F9B34(arg0->f20, arg1->f1C, (void*)((char*)arg1 + 0x20), (s32*)arg0->f94);
    }
    arg0->f40 = *(s32*)arg0->f94;
    arg0->f88 = (u32)mult;
    arg0->f38 = arg1->f28;
    arg0->byte3C = arg1->byteE;
    arg0->f44 = arg1->f2C;
    arg0->f48 = arg1->f30;
    arg0->f4C = arg1->f34;
    arg0->f50 = arg1->f38;
    arg0->f54 = arg1->f3C;
    arg0->f58 = *(void**)((char*)arg1 + 0x40);
    arg0->f5C = arg1->f44;
    arg0->f60 = arg1->f48;
    arg0->f64 = arg1->f4C;
    arg0->f68 = arg1->f50;
    arg0->f6C = arg1->f54;
    arg0->f70 = arg1->f58;
    arg0->f74 = arg1->f5C;
    arg0->f78 = arg1->f60;
    arg0->f7C = *(s32*)((char*)arg1 + 0x64);
    fn_1_207E10(arg0);
    fn_1_207F00(arg0);
    *(u32*)((char*)arg0->f20 + 0x3C) = 2;
    arg0->byte9D = 0;
    arg0->f98 = arg1->f14;
    arg0->fA0 = arg0->f98;
    arg0->byte9C = *(u8*)((char*)arg1 + 0x18);
    arg0->byte1C = 1;
    return 1;
}

extern "C" void fn_1_207E10(SelfFull* arg0) {
    for (u32 row = 0; row < arg0->count34; row++) {
        u8* rec = (u8*)arg0->arr80 + row * 0x28;
        *(void**)(rec + 0x24) = (u8*)arg0->f8C + row * arg0->f88 * 0x34;
        for (u32 col = 0; col < arg0->f88; col++) {
            u8* e = (u8*)arg0->f8C + (row * arg0->f88 + col) * 0x34;
            *(s32*)(e + 8) = arg0->f40;
            *(f32*)(e + 0x20) = 0.0f;
            *(f32*)(e + 0x28) = 1.0f;
            *(f32*)(e + 0x2C) = 0.0f;
            *(u32*)(e + 0x30) = 0xFFFFFF;
            *(f32*)(e + 0x24) = 1.0f;
        }
    }
}

extern "C" void fn_1_207F00(SelfFull* arg0) {
    u8* head24 = (u8*)arg0 + 0x24;
    u8* head2C = (u8*)arg0 + 0x2C;
    arg0->f24 = head24;
    arg0->f28 = head24;
    arg0->f2C = head2C;
    arg0->f30 = head2C;
    for (u32 i = 0; i < arg0->count34; i++) {
        u8* rec = (u8*)arg0->arr80 + i * 0x28;
        *(void**)(rec + 0) = arg0->f2C;
        *(void**)(rec + 4) = head2C;
        *(void***)((char*)arg0->f2C + 4) = (void**)rec;
        arg0->f2C = rec;
    }
}

extern "C" s32 fn_1_207F5C(SelfFull* arg0) {
    void* node = arg0->f24;
    while ((void*)node != (void*)((char*)arg0 + 0x24)) {
        f32 remain = *(f32*)((char*)node + 8);
        for (u32 i = 0; i < arg0->f88; i++) {
            if (!(remain < 0.0f)) {
                Table34* ctx = (Table34*)arg0->f20;
                void* e = *(void***)((char*)node + 0x24) + i * 0x34;
                *(void***)((char*)ctx->f50 + ctx->f4C * 0x10 + 0xC) = (void**)e;
                ctx->f4C = ctx->f4C + 1;
                remain = remain - *(f32*)((char*)node + 0xC);
            }
        }
        node = *(void**)node;
    }
    return 1;
}

extern "C" s32 fn_1_207FE4(SelfFull* arg0) {
    u8* head24 = (u8*)arg0 + 0x24;
    u8* head2C = (u8*)arg0 + 0x2C;
    arg0->byte9D = 0;
    arg0->f24 = head24;
    arg0->f28 = head24;
    arg0->f2C = head2C;
    arg0->f30 = head2C;
    for (u32 i = 0; i < arg0->count34; i++) {
        u8* rec = (u8*)arg0->arr80 + i * 0x28;
        *(void**)(rec + 0) = arg0->f2C;
        *(void**)(rec + 4) = head2C;
        *(void***)((char*)arg0->f2C + 4) = (void**)rec;
        arg0->f2C = rec;
    }
    arg0->fA0 = arg0->f98;
    return 1;
}

extern "C" s32 fn_1_208050(SelfFull* arg0) {
    arg0->byte9D = 1;
    arg0->fA0 = arg0->f98;
    return 1;
}

extern "C" s32 fn_1_208068(SelfFull* arg0) {
    arg0->byte9D = 0;
    return 1;
}

static inline void moveNodeToInactive(SelfFull* arg0, Elem* node) {
    *(void**)node->f4 = node->f0;
    *(void***)((char*)node->f0 + 4) = (void**)node->f4;
    node->f0 = 0;
    node->f4 = 0;
    node->f0 = arg0->f2C;
    node->f4 = (void*)((char*)arg0 + 0x2C);
    *(void***)((char*)arg0->f2C + 4) = (void**)node;
    arg0->f2C = node;
}

static inline f32 elemStep(SelfFull* arg0, Elem* node, f32 t, bool colorPack) {
    f32 cur = node->f8 + t;
    f32 checkVal = 0.0f;
    node->f8 = cur;
    f32 v = cur;
    for (u32 i = 0; i < arg0->f88; i++) {
        u8* e = (u8*)node->f24 + i * 0x34;
        *(f32*)(e + 0xC) = node->f10 * v;
        *(f32*)(e + 0x10) = node->f14 * v;
        *(f32*)(e + 0x14) = (node->f18 * v) - (v * (arg0->f7C * v));
        f32 fv = -((node->f20 * v) - node->f1C);
        if (colorPack) {
            s32 c = (s32)(255.0f * fv);
            s32 clamped = c < 0xFF ? c : 0xFF;
            s32 masked = clamped & ~(clamped >> 31);
            *(s32*)(e + 0x30) = masked | ((masked << 0x10) | (masked << 8));
            checkVal = fv;
        } else {
            *(f32*)(e + 0x24) = fv;
            if (i == 0)
                checkVal = fv;
        }
        v = v - node->fC;
    }
    return checkVal;
}

extern "C" void fn_1_2088F0(SelfFull* arg0);

extern "C" s32 fn_1_208078(SelfFull* arg0, f32 farg0, f32 farg3) {
    f32 var_f4 = farg3;
    (void)var_f4;
    if (arg0->byte3C != 0) {
        if (arg0->byte9D != 0) {
            f32 acc = farg0;
            f32 savedA0 = arg0->fA0;
            if (!(arg0->f98 > savedA0)) {
                fn_1_2088F0(arg0);
                while (acc >= arg0->f98) {
                    Elem* node = (Elem*)arg0->f24;
                    while ((void*)node != (void*)((char*)arg0 + 0x24)) {
                        Elem* next = (Elem*)node->f0;
                        if (elemStep(arg0, node, arg0->f98, true) < 0.0f)
                            moveNodeToInactive(arg0, node);
                        node = next;
                    }
                    fn_1_2088F0(arg0);
                    acc = acc - arg0->f98;
                }
                arg0->fA0 = acc;
            } else {
                arg0->fA0 = savedA0 + farg0;
            }
            if (acc > 0.0f) {
                Elem* node = (Elem*)arg0->f24;
                while ((void*)node != (void*)((char*)arg0 + 0x24)) {
                    Elem* next = (Elem*)node->f0;
                    if (elemStep(arg0, node, acc, true) < 0.0f)
                        moveNodeToInactive(arg0, node);
                    node = next;
                }
            }
            return 1;
        }
        Elem* node = (Elem*)arg0->f24;
        while ((void*)node != (void*)((char*)arg0 + 0x24)) {
            Elem* next = (Elem*)node->f0;
            if (elemStep(arg0, node, farg0, true) < 0.0f)
                moveNodeToInactive(arg0, node);
            node = next;
        }
        return 1;
    } else if (arg0->byte9D != 0) {
        f32 acc = farg0;
        f32 savedA0 = arg0->fA0;
        if (!(arg0->f98 > savedA0)) {
            fn_1_2088F0(arg0);
            while (acc >= arg0->f98) {
                Elem* node = (Elem*)arg0->f24;
                while ((void*)node != (void*)((char*)arg0 + 0x24)) {
                    Elem* next = (Elem*)node->f0;
                    if (elemStep(arg0, node, arg0->f98, false) < 0.0f)
                        moveNodeToInactive(arg0, node);
                    node = next;
                }
                fn_1_2088F0(arg0);
                acc = acc - arg0->f98;
            }
            arg0->fA0 = acc;
        } else {
            arg0->fA0 = savedA0 + farg0;
        }
        if (acc > 0.0f) {
            Elem* node = (Elem*)arg0->f24;
            while ((void*)node != (void*)((char*)arg0 + 0x24)) {
                Elem* next = (Elem*)node->f0;
                if (elemStep(arg0, node, acc, false) < 0.0f)
                    moveNodeToInactive(arg0, node);
                node = next;
            }
        }
        return 1;
    }
    Elem* node = (Elem*)arg0->f24;
    while ((void*)node != (void*)((char*)arg0 + 0x24)) {
        Elem* next = (Elem*)node->f0;
        if (elemStep(arg0, node, farg0, false) < 0.0f)
            moveNodeToInactive(arg0, node);
        node = next;
    }
    return 1;
}

extern "C" void fn_1_2089F4(SelfFull* arg0, Elem* arg1);

extern "C" void fn_1_2088F0(SelfFull* arg0) {
    u8* head2C = (u8*)arg0 + 0x2C;
    if (arg0->f30 == head2C && arg0->f2C == head2C) {
        if (arg0->byte9C == 0) {
            Elem* e = (Elem*)arg0->f28;
            *(void**)e->f4 = e->f0;
            *(void***)((char*)e->f0 + 4) = (void**)e->f4;
            e->f0 = 0;
            e->f4 = 0;
            e->f0 = arg0->f2C;
            e->f4 = head2C;
            *(void***)((char*)arg0->f2C + 4) = (void**)e;
            arg0->f2C = e;
            return;
        }
    }
    Elem* e = (Elem*)arg0->f30;
    fn_1_2089F4(arg0, e);
    *(void**)e->f4 = e->f0;
    *(void***)((char*)e->f0 + 4) = (void**)e->f4;
    e->f0 = 0;
    e->f4 = 0;
    e->f0 = arg0->f24;
    e->f4 = (void*)((char*)arg0 + 0x24);
    *(void***)((char*)arg0->f24 + 4) = (void**)e;
    arg0->f24 = e;
}

extern "C" void fn_1_2089F4(SelfFull* arg0, Elem* arg1) {
    f32 t31 = (arg0->f70 - arg0->f6C) * rand01() + arg0->f6C;
    f32 t30 = (arg0->f78 - arg0->f74) * rand01() + arg0->f74;
    f32 t60 = (arg0->f60 - arg0->f5C) * rand01() + arg0->f5C;
    f32 t48 = (arg0->f48 - arg0->f44) * rand01() + arg0->f44;
    f32 ang1 = (*(f32*)((char*)arg0 + 0x58) - arg0->f54) * rand01() + arg0->f54;
    f32 s1, c1;
    fn_1_13A57C(&s1, &c1, ang1);
    f32 ang2 = (arg0->f50 - arg0->f4C) * rand01() + arg0->f4C;
    f32 s2, c2;
    fn_1_13A57C(&s2, &c2, ang2);
    s32 cnt = (s32)arg0->f88;
    s32 last = cnt - 1;
    f32 inv = 1.0f / (f32)cnt;
    f32 vf5 = t30 * lbl_1_data_2E100;
    f32 vf4 = t31 * lbl_1_data_2E100;
    f32 tf0 = t30 - vf5;
    f32 tf1_5 = t31 - vf4;
    if (last >= 0) {
        for (s32 k = last; k >= 0; k--) {
            u8* e = (u8*)arg1->f24 + k * 0x34;
            *(s32*)(e + 8) = arg0->f40;
            *(f32*)(e + 0x18) = vf4;
            vf4 += tf1_5 * inv;
            *(f32*)(e + 0x1C) = vf5;
            vf5 += tf0 * inv;
        }
    }
    arg1->f8 = 0.0f;
    arg1->f1C = t60;
    arg1->f20 = (arg0->f68 - arg0->f64) * rand01() + arg0->f64;
    arg1->f10 = c1 * c2 * t48;
    arg1->f14 = c1 * s2 * t48;
    arg1->f18 = s1 * t48;
    arg1->fC = arg0->f38 / (t48 * (f32)arg0->f88);
}
