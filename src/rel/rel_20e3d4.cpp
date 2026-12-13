// REL unit .text 0x20E3D4..0x20EB60: gated setup (fn_1_20E3D4),
// switch dispatch (fn_1_X0020E4EC), forwards (fn_1_20E6E8), stamp
// update (fn_1_20E760) and the ring-buffer helpers
// (fn_1_20E8CC/fn_1_20E97C/fn_1_20EACC/fn_1_20EB2C/fn_1_20EB48).
// Verified against the retail disassembly (fn_8005A5AC takes
// (obj, meta-global value); fn_1_1F9964 takes only (table, key)).
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments; GC/2.7 register allocation/scheduling differs.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef signed long long s64;
typedef unsigned long long u64;
typedef signed short s16;
typedef float f32;

struct Rt { void** vt; u32 rc; };

struct Key {
    f32 v[8];
};

struct Table {
    void** vt;        // +0x00
    u8 pad04[0x3C - 4];
    u32 f3C;          // +0x3C
    u8 pad40[0x4C - 0x40];
    u32 f4C;          // +0x4C
    void* f50;        // +0x50
    u8 pad54[4];
    u32 f58;          // +0x58
    f32 f5C;          // +0x5C
    f32 f60;          // +0x60
    f32 f64;          // +0x64
    f32 f68;          // +0x68
    f32 f6C;          // +0x6C
    u32 f70;          // +0x70
    s32 f74;          // +0x74
    s32 f78;          // +0x78
    void* f7C;        // +0x7C
    void* f80;        // +0x80
    u32 f88;          // +0x88 (stamp hi)
    u32 f8C;          // +0x8C (stamp lo)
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

struct ArgSrc {
    u8 pad00[0x34];
    f32 f34;   // +0x34
    f32 f38;   // +0x38
    f32 f3C;   // +0x3C
    f32 f40;   // +0x40
    f32 f44;   // +0x44
    u32 f48;   // +0x48
};

struct ArgSwitch {
    u8 pad00[0x24];
    void* f24;   // +0x24 (name object for fn_8003D81C)
};

struct List1C {
    void** vt;        // +0x00
    u32 rc;           // +0x04
    s32 count8;       // +0x08
    s32 capC;         // +0x0C
    void** items10;   // +0x10
};

struct ArgList {
    u8 pad00[0x1C];
    List1C* f1C;   // +0x1C
};

struct VtA4 {
    u8 pad000[0xA4];
    void* (*slotA4)(void* self, void* a);   // +0xA4
};

struct Vt5C {
    u8 pad000[0x5C];
    s64 (*slot5C)(void* self, void* a);     // +0x5C
};

struct Ctx34 {
    u8 pad00[0x10];
    void* f10Holder;  // +0x10
    u8 pad14[0x3C - 0x14];
    void* f3C;        // +0x3C
};

struct Elem34 {
    f32 f0;    // +0x00
    f32 f4;    // +0x04
    u32 f8;    // +0x08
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

extern "C" {
void fn_1_20E8CC(Table* arg0, f32 farg0);
void fn_1_20E97C(Table* arg0, f32 farg0);
void fn_1_20EACC(Table* arg0);
void fn_1_20EB2C(Table* arg0);
void fn_1_20EB48(Table* arg0);
void fn_800590E4(void* p);
u8 fn_8005A5AC(void* obj, void* meta);
s32 fn_8003D81C(void* obj, const char* name);
void fn_80112E94(void* a, void* b);
void fn_8012DD04(void* a, void* b);
void fn_800A66FC(f32* mat);
void fn_800A67F4(f32* out, f32* a, f32* b);
void fn_800A6EFC(f32* mat, void* obj);
s32 fn_1_1F9964(void* table, Key* key);
void* fn_1_1F9FBC(void* table, u32 n);
void fn_1_1826C0(void* a, void* b);
f32 __cvt_sll_flt(s32 hi, s32 lo);
extern void* lbl_1_bss_5D224;
extern void* lbl_80239590;
extern s32 lbl_802408D8;
extern s32 lbl_802420A0;
extern f32 lbl_80239ACC[2];
extern char lbl_1_data_2EEC4[];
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

extern "C" void fn_1_20E3D4(ArgSrc* arg0, Table* arg1) {
    Table* t = arg1;
    if (t != 0 && fn_8005A5AC(t, lbl_1_bss_5D224) == 0)
        t = 0;
    if (t != 0) {
        t->f5C = arg0->f34;
        t->f60 = arg0->f38;
        t->f64 = arg0->f3C;
        t->f68 = arg0->f40;
        f32 f44v = arg0->f44;
        t->f6C = f44v;
        u32 f48v = arg0->f48;
        Key key;
        key.v[0] = 0.0f;
        key.v[1] = 0.0f;
        key.v[2] = 1.0f;
        key.v[3] = 0.0f;
        key.v[4] = 1.0f;
        key.v[5] = 1.0f;
        key.v[6] = 0.0f;
        key.v[7] = 1.0f;
        fn_1_1F9964(t, &key);
        t->f3C = 0;
        t->f70 = f48v;
        t->f7C = fn_1_1F9FBC(t, t->f70);
        t->f80 = ((VtA4*)t->vt)->slotA4(t, t->f7C);
        t->f58 = 1;
    }
}

extern "C" void fn_1_X0020E4EC(ArgSwitch* arg0, void* arg1) {
    Rt* sp8 = 0;
    if (arg1 != 0 && fn_8005A5AC(arg1, (void*)lbl_802408D8) != 0)
        sp8 = (Rt*)arg1;
    keepRef(sp8);
    if (sp8 != 0) {
        if (fn_8003D81C(arg0->f24, lbl_1_data_2EEC4) == 0) {
            Rt* spC = 0;
            if (fn_8005A5AC(sp8, (void*)lbl_802420A0) != 0)
                spC = sp8;
            keepRef(spC);
            List1C* list = *(List1C**)((char*)arg0 + 0x1C);
            s32 n = list != 0 ? list->count8 : 0;
            for (s32 i = 0; i < n; i++)
                fn_8012DD04(spC, list->items10[i]);
            releaseRef(spC);
        } else {
            List1C* list = *(List1C**)((char*)arg0 + 0x1C);
            s32 n = list != 0 ? list->count8 : 0;
            for (s32 i = 0; i < n; i++)
                fn_80112E94(sp8, list->items10[i]);
        }
    }
    releaseRef(sp8);
    Rt* var3 = 0;
    if (arg1 != 0 && fn_8005A5AC(arg1, lbl_1_bss_5D224) != 0)
        var3 = (Rt*)arg1;
    if (var3 != 0)
        fn_1_20EB48((Table*)var3);
}

extern "C" void fn_1_20E6E8(void* arg0, void* arg1) {
    Rt* var3 = 0;
    if (arg1 != 0 && fn_8005A5AC(arg1, lbl_1_bss_5D224) != 0)
        var3 = (Rt*)arg1;
    if (var3 != 0)
        fn_1_20EB2C((Table*)var3);
    fn_1_1826C0(arg0, arg1);
}

extern "C" void fn_1_20E760(Table* arg0, void* arg1) {
    f32 dt = 0.0f;
    s64 stamp = ((Vt5C*)*(void***)((char*)arg1 + 0x34))->slot5C(arg1, (void*)0);
    u32 lo = (u32)stamp;
    u32 hi = (u32)(stamp >> 32);
    u32 prevLo = arg0->f8C;
    u32 prevHi = arg0->f88;
    if ((prevLo | prevHi) != 0) {
        u64 diff = stamp - (((u64)prevHi << 32) | prevLo);
        dt = 1e-9f * __cvt_sll_flt((s32)(diff >> 32), (s32)diff);
    }
    arg0->f8C = lo;
    arg0->f88 = hi;
    Ctx34* ctx = *(Ctx34**)((char*)arg1 + 0x34);
    void** buckets = *(void***)((char*)ctx->f10Holder + 0x10);
    s32* arr44 = *(s32**)((char*)ctx + 0x44);
    void* chunk = buckets[arr44[*(u32*)((char*)lbl_80239590 + 8)]];
    s32 cidx = *(s32*)((char*)chunk + 0x18);
    void* var28;
    if (cidx >= 0) {
        var28 = *(void**)((char*)chunk + 0x10 + cidx * 4);
    } else if (*(s32*)((char*)chunk + 8) != 0) {
        var28 = *(void**)((char*)chunk + 0x10 + (*(s32*)((char*)chunk + 8) - 1) * 4);
    } else {
        var28 = *(void**)((char*)chunk + 0x14);
    }
    f32 mat[16];
    fn_800A66FC(mat);
    fn_800A67F4(mat, (f32*)((char*)var28 + 0xC), (f32*)((char*)arg1 + 0xA4));
    fn_800A6EFC(mat, (char*)arg0 + 0x94);
    if (dt < 0.0f)
        dt = -dt;
    fn_1_20E8CC(arg0, dt);
    fn_1_20E97C(arg0, dt);
    fn_1_20EACC(arg0);
}

extern "C" void fn_1_20E8CC(Table* arg0, f32 farg0) {
    s32 idx = arg0->f74;
    if (idx != -1) {
        do {
            Elem34* e = (Elem34*)((char*)arg0->f7C + idx * 0x34);
            e->f24 = e->f24 + arg0->f60 * farg0;
            f32 v = e->f24;
            if (!(v < 1.0f)) {
                v = 1.0f;
            }
            if (!(v > 0.0f)) {
                v = 0.0f;
            }
            e->f24 = v;
            e->f18 = e->f18 + arg0->f68 * farg0;
            e->f1C = e->f1C + arg0->f68 * farg0;
            idx = (idx + 1) % (s32)arg0->f70;
        } while (idx != arg0->f78);
    }
}

extern "C" void fn_1_20E97C(Table* arg0, f32 farg0) {
    arg0->f90 = arg0->f90 + farg0;
    f32 t = arg0->f90;
    if (!(t < arg0->f6C)) {
        arg0->f90 = -((arg0->f6C * (f32)(s32)(t / arg0->f6C)) - t);
        if (arg0->byteA0 == 0) {
            s32 head = arg0->f74;
            s32 tail = arg0->f78;
            if (head == -1) {
                arg0->f74 = 0;
                arg0->f78 = (arg0->f74 + 1) % (s32)arg0->f70;
            } else {
                if (tail == head)
                    arg0->f74 = (head + 1) % (s32)arg0->f70;
                arg0->f78 = (arg0->f78 + 1) % (s32)arg0->f70;
            }
            Elem34* e = (Elem34*)((char*)arg0->f7C + tail * 0x34);
            e->fC = arg0->f94;
            e->f10 = arg0->f98;
            e->f14 = arg0->f9C;
            e->f18 = arg0->f64;
            e->f1C = arg0->f64;
            e->f28 = lbl_80239ACC[0];
            e->f2C = lbl_80239ACC[1];
            e->f24 = arg0->f5C;
            e->f20 = 0.0f;
            e->f30 = 0xFFFFFF;
            e->f8 = 0.0f;
        }
    }
}

extern "C" void fn_1_20EACC(Table* arg0) {
    s32 idx = arg0->f74;
    if (idx != -1) {
        do {
            *(void***)((char*)arg0->f50 + arg0->f4C * 0x10 + 0xC) = (void**)((char*)arg0->f7C + idx * 0x34);
            arg0->f4C = arg0->f4C + 1;
            idx = (idx + 1) % (s32)arg0->f70;
        } while (idx != arg0->f78);
    }
}

extern "C" void fn_1_20EB2C(Table* arg0) {
    arg0->f74 = -1;
    arg0->f78 = 0;
    arg0->byteA0 = 1;
}

extern "C" void fn_1_20EB48(Table* arg0) {
    arg0->f74 = -1;
    arg0->f78 = 0;
    arg0->byteA0 = 0;
}
