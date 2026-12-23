// REL unit .text 0x1CB888-0x1CC97C (GUI: MyMenu text and HUD vertex helpers):
// fn_1_1CB888 resets a 6-word text widget, fn_1_1CB97C releases its refs,
// fn_1_1CBA88 / fn_1_1CBDD4 nudge a 6-vertex quad strip by an animated offset,
// fn_1_1CC0B0 / fn_1_1CC2B4 lay out and bind a font string, fn_1_1CC468 builds
// the 4-vertex panel object.
// Every field offset, call argument and data symbol was read from the retail
// disassembly (asm of auto/tu_1cabd0 in build/GCNE7D/main_rel/asm).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, offsets, virtual
// slots and data references; only register allocation and scheduling differ.
// Unset-register read: fn_1_1CC0B0 uses r28 as the mode for flags 0, 3 and
// 5..7, where retail leaves r28 unchanged (the caller's value). This C uses 0.

typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define NULL ((void*)0)
#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define S(p, o) (*(s32*)((u8*)(p) + (o)))
#define F(p, o) (*(f32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define HREF(o) (*(s32*)((u8*)(o) + 4))
#define REL(o) do { void* r_ = (o); if (r_) { HREF(r_) -= 1; if (!(HREF(r_) & 0x7FFFFF)) fn_800590E4(r_); } } while (0)
#define ADDREF(o) do { void* a_ = (o); if (a_) HREF(a_) += 1; } while (0)
#define VSLOT(o, slot) (*(void**)(*(u8**)(o) + (slot)))
#define POOL() P(lbl_1_bss_730, 0x58)

// Data the unit reads through symbols owned by other units.
#define DF(o) (*(f32*)(lbl_1_data_26618 + (o)))
#define DS(o) (*(s32*)(lbl_1_data_26618 + (o)))
#define TF(o) (*(f32*)(lbl_80239B10 + (o)))
// Per-kind signed scale: kinds 0 and 1 use +/-D+0xC, kinds 2 and 3 use +/-D+0x10.
#define KF(k) ((k) == 0 ? DF(0xC) : (k) == 1 ? -DF(0xC) : (k) == 2 ? DF(0x10) : -DF(0x10))

extern "C" void* lbl_1_bss_730;
extern "C" void* lbl_1_bss_84C0;
extern "C" void* lbl_1_bss_55818;
extern "C" u8 lbl_1_bss_4FD90[];
extern "C" u8 lbl_1_data_26618[];
extern "C" u8 lbl_1_data_267EC[];
extern "C" u8 lbl_80239B10[];
extern "C" f32 lbl_1_rodata_171C0;
extern "C" f32 lbl_1_rodata_171C4;
extern "C" f32 lbl_1_rodata_171C8;
extern "C" f32 lbl_1_rodata_171CC;
extern "C" f32 lbl_1_rodata_171D0;
extern "C" f32 lbl_1_rodata_17198;

extern "C" void fn_800590E4(void* p);
extern "C" void fn_80006E00(void* p);
extern "C" void fn_1_1B8EB8(void* p);
extern "C" void* fn_1_1BAB18(void* base, s32 n);
extern "C" void fn_1_1E4284(void* a, void* b, s32 c, f32 d);
extern "C" void fn_1_1E5148(void* a, void* b, f32* c, f32* d);
extern "C" void fn_1_1A2AF4(f32* a, f32* b, void* c);
extern "C" u8 fn_8005A5AC(void* obj, void* meta);
extern "C" void fn_8005B9F8(void* list, void* value);
extern "C" void* fn_80089F80(void* pool);
extern "C" void* fn_8008ABC0(void* pool);
extern "C" void* fn_8008C8E0(void* pool);
extern "C" void* fn_8009001C(void* pool);
extern "C" void* fn_800924F0(void* pool);
extern "C" void* fn_8009ACD8(void* pool);
extern "C" void fn_800A6F18(void* p, f32* v);
extern "C" void fn_800A70F4(void* p, f32* v);
extern "C" void fn_800D84A4(void* iter, ...);
extern "C" void* fn_800DE390(void* pool, s32 flag);
extern "C" void* fn_800F5AD0(void* pool);
extern "C" void* fn_80111DA8(void* pool);
extern "C" void fn_80112E94(void* a, void* b);
extern "C" void* fn_80134B3C(void* pool);
extern "C" f32 fn_80147CD8(void* self, void* text);
extern "C" unsigned long strlen(const char* s);

// Iterator the vertex accessor fills: w0..w8 are zeroed by the caller, count is
// the vertex count, ptr/stride are written by the first virtual call.
struct Iter {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 count;
    u8* ptr;
    s32 stride;
};

extern "C" void* fn_1_1CB888(void* self) {
    W(self, 0) = 0;
    W(self, 4) = 0;
    W(self, 8) = 0;
    P(self, 0x14) = NULL;
    P(self, 0x18) = NULL;
    W(self, 0x1C) = 0;
    P(self, 0x14) = fn_80134B3C(POOL());
    P(self, 0x18) = fn_80134B3C(POOL());
    return self;
}

extern "C" void* fn_1_1CB97C(void* self, s16 flag) {
    if (self != NULL) {
        REL(P(self, 0x14));
        P(self, 0x14) = NULL;
        REL(P(self, 0x18));
        P(self, 0x18) = NULL;
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" void fn_1_1CBA88(void* self) {
    f32 f29, f30, f31, f2, t;
    s32 k, x, sv, step2;
    u32 n6;
    s32 i, j;
    u8* vp;
    Iter it;
    void* g;
    void* q;
    void* m;
    void* rr;

    if (W(self, 0) == 0) {
        return;
    }
    if (P(self, 0x14) == NULL) {
        return;
    }
    f30 = TF(4);
    f29 = TF(8);
    g = lbl_1_bss_84C0;
    q = P(g, 8);
    sv = S(q, 8);
    k = S(self, 0xC);
    f2 = KF(k);
    S(self, 0x10) = S(self, 0x10) - sv;
    f31 = (f32)sv * f2;
    while (S(self, 0x10) < 0) {
        x = S(self, 0x10);
        k = S(self, 0xC);
        f2 = KF(k);
        f31 = (f32)x * f2 + f31;
        S(self, 0xC) = k + (k == 3 ? -3 : 1);
        k = S(self, 0xC);
        f2 = KF(k);
        f31 = (f32)(-x) * f2 + f31;
        step2 = (k >= 2) ? DS(4) : DS(0);
        S(self, 0x10) = S(self, 0x10) + step2;
    }

    m = P(self, 8);
    rr = P(m, 0xC);
    fn_800D84A4(&it, m);
    it.w0 = 0;
    it.w4 = 0;
    it.w8 = 0;
    it.count = S(rr, 0xC);
    ((void (*)(void*, void*, s32))VSLOT(rr, 0x60))(rr, &it, 0);
    n6 = (u32)S(rr, 0xC) / 6U;
    f32 base = (f32)((s32)n6 - 1) * lbl_1_rodata_171C0;
    vp = it.ptr;
    for (i = 0; i < (s32)n6; i++) {
        t = base - (f32)i;
        for (j = 0; j < 6; j++) {
            F(vp, 0) = F(vp, 0) + f31 * t;
            F(vp, 4) = F(vp, 4) + f30 * t;
            F(vp, 8) = F(vp, 8) + f29 * t;
            vp += it.stride;
        }
    }
    ((void (*)(void*, void*, s32))VSLOT(rr, 0x64))(rr, &it, 0);
}

extern "C" void fn_1_1CBDD4(void* self) {
    f32 f29, f30, f31, f2, t;
    s32 k, i, j;
    u32 n6;
    u8* vp;
    Iter it;
    void* m;
    void* rr;

    if (W(self, 0) == 0) {
        return;
    }
    if (P(self, 0x14) == NULL) {
        return;
    }
    k = S(self, 0xC);
    f31 = TF(4);
    f30 = TF(8);
    if ((k & 1) == 0) {
        f2 = KF(k);
        s32 target = (k > 1) ? DS(4) : DS(0);
        f29 = (f32)(target - S(self, 0x10)) * f2;
    } else {
        f29 = (f32)(-S(self, 0x10)) * KF(k);
    }

    m = P(self, 8);
    rr = P(m, 0xC);
    fn_800D84A4(&it, m);
    it.w0 = 0;
    it.w4 = 0;
    it.w8 = 0;
    it.count = S(rr, 0xC);
    ((void (*)(void*, void*, s32))VSLOT(rr, 0x60))(rr, &it, 0);
    n6 = (u32)S(rr, 0xC) / 6U;
    f32 base = (f32)((s32)n6 - 1) * lbl_1_rodata_171C0;
    vp = it.ptr;
    for (i = 0; i < (s32)n6; i++) {
        t = base - (f32)i;
        for (j = 0; j < 6; j++) {
            F(vp, 0) = F(vp, 0) + f29 * t;
            F(vp, 4) = F(vp, 4) + f31 * t;
            F(vp, 8) = F(vp, 8) + f30 * t;
            vp += it.stride;
        }
    }
    ((void (*)(void*, void*, s32))VSLOT(rr, 0x64))(rr, &it, 0);
}

extern "C" void fn_1_1CC0B0(void* self) {
    s32 mode = 0;   // retail leaves r28 unset for flags 0, 3, 5..7 (caller's value)
    void* a = P(self, 0);
    if (a != NULL && P(a, 0x28) != NULL) {
        f32 c4 = lbl_1_rodata_171C4;
        f32 vec1[3];
        void* b = P(a, 0x14);
        void* v = P(b, 0x30);
        vec1[0] = c4 / DF(8);
        vec1[1] = vec1[0];
        vec1[2] = c4;
        fn_800A70F4((u8*)P(v, 0x10) + 0x20, vec1);
        void* z = P(a, 0x28);
        void* buf = fn_1_1BAB18(P(z, 0x58), 0x200);
        void* w = P(v, 8);
        void* x = P(w, 0x30);
        f32 width, height;
        if (W(x, 0x28) == 0x464F4E54U) {
            fn_1_1E5148(x, buf, &width, &height);
        } else {
            width = fn_80147CD8(x, buf);
            height = F(x, 0xC);
        }
        u32 fl = W(z, 0x44) & 7;
        if (fl == 1) {
            mode = 0;
        } else if (fl == 2) {
            mode = 2;
        } else if (fl == 4) {
            mode = 1;
        }
        if (fn_8005A5AC(w, lbl_1_bss_55818) & 0xFF) {
            f32 sc = F(z, 0x40);
            f32 s8 = F(z, 0x40);
            fn_1_1A2AF4(&sc, &s8, z);
            fn_1_1E4284(w, lbl_1_data_267EC, mode, sc);
            fn_1_1E4284(w, buf, mode, sc);
        }
        fn_1_1B8EB8(buf);
        f32 val = (height * (c4 / vec1[1] - c4)) * lbl_1_rodata_171C0;
        f32 vec2[3];
        vec2[0] = lbl_1_rodata_17198;
        vec2[1] = val;
        vec2[2] = lbl_1_rodata_17198;
        fn_800A6F18((u8*)P(v, 0x10) + 0x20, vec2);
    }
    P(self, 0) = NULL;
    W(self, 8) = 0;
}

extern "C" void fn_1_1CC2B4(void* self, void* arg1) {
    if (P(self, 0) != NULL && P(self, 0) != arg1) {
        fn_1_1CC0B0(self);
    }
    if (P(arg1, 0x28) != NULL) {
        void* b = P(arg1, 0x14);
        void* v = P(b, 0x30);
        void* w = P(v, 8);
        void* t = P(P(w, 8), 0x20);
        if (S(t, 8) != 1) {
            return;
        }
        W(self, 8) = *(u32*)P(t, 0x10);
        P(self, 0) = arg1;
        f32 c4 = lbl_1_rodata_171C4;
        f32 vec2[3];
        vec2[0] = DF(8);
        vec2[1] = DF(8);
        vec2[2] = c4;
        fn_800A70F4((u8*)P(v, 0x10) + 0x20, vec2);
        void* buf = fn_1_1BAB18(P(P(arg1, 0x28), 0x58), 0x200);
        void* x = P(P(v, 8), 0x30);
        f32 wdt, hgt;
        if (W(x, 0x28) == 0x464F4E54U) {
            fn_1_1E5148(x, buf, &wdt, &hgt);
        } else {
            wdt = fn_80147CD8(x, buf);
            hgt = F(x, 0xC);
        }
        S(self, 0x14) = (s32)strlen((const char*)buf);
        fn_1_1B8EB8(buf);
        f32 val = ((-hgt) * (vec2[1] - c4)) / (lbl_1_rodata_171C8 * vec2[1]);
        f32 vec3[3];
        vec3[0] = lbl_1_rodata_17198;
        vec3[1] = val;
        vec3[2] = lbl_1_rodata_17198;
        fn_800A6F18((u8*)P(v, 0x10) + 0x20, vec3);
        if (W(self, 4) == W(self, 0)) {
            fn_1_1CBDD4(self);
        } else {
            W(self, 0xC) = 0;
            S(self, 0x10) = DS(0);
        }
    }
    W(self, 4) = W(self, 0);
}

extern "C" void* fn_1_1CC468(void* self) {
    P(self, 0) = NULL;
    W(self, 4) = 0;
    P(self, 0) = fn_800F5AD0(POOL());

    void* a1 = fn_8008ABC0(POOL());
    ((void (*)(void*, void*))VSLOT(a1, 0x74))(a1, (u8*)lbl_1_bss_4FD90 + 4);
    fn_8005B9F8(P(P(self, 0), 0x20), a1);

    void* b1 = fn_800924F0(POOL());
    ((void (*)(void*, s32))VSLOT(b1, 0x74))(b1, 0);
    fn_8005B9F8(P(P(self, 0), 0x20), b1);

    void* c1 = fn_80089F80(POOL());
    ((void (*)(void*, s32))VSLOT(c1, 0x74))(c1, 1);
    fn_8005B9F8(P(P(self, 0), 0x20), c1);

    void* d1 = fn_8008C8E0(POOL());
    ((void (*)(void*, s32))VSLOT(d1, 0x74))(d1, 0);
    fn_8005B9F8(P(P(self, 0), 0x20), d1);

    void* e1 = fn_8009ACD8(POOL());
    ((void (*)(void*, s32))VSLOT(e1, 0x74))(e1, 0);
    fn_8005B9F8(P(P(self, 0), 0x20), e1);

    void* fl = fn_80111DA8(POOL());
    fn_80112E94(P(self, 0), fl);

    s32 sp10 = 1;
    void* spc = fn_800DE390(POOL(), 1);
    ((void (*)(void*, void*, s32, s32, s32))VSLOT(spc, 0x54))(spc, &sp10, 4, 0, 0);

    Iter it2;
    fn_800D84A4(&it2);
    it2.w0 = 0;
    it2.w4 = 0;
    it2.w8 = 0;
    it2.count = 4;
    ((void (*)(void*, void*, s32))VSLOT(spc, 0x60))(spc, &it2, 0);

    u8* vp = it2.ptr;
    F(vp, 0) = TF(0);
    F(vp, 4) = TF(4);
    F(vp, 8) = TF(8);
    u8* v1 = vp + it2.stride;
    F(v1, 0) = lbl_1_rodata_17198;
    F(v1, 4) = lbl_1_rodata_171CC;
    F(v1, 8) = lbl_1_rodata_17198;
    u8* v2 = v1 + it2.stride;
    F(v2, 0) = lbl_1_rodata_171D0;
    F(v2, 4) = lbl_1_rodata_17198;
    F(v2, 8) = lbl_1_rodata_17198;
    u8* v3 = v2 + it2.stride;
    F(v3, 0) = lbl_1_rodata_171D0;
    F(v3, 4) = lbl_1_rodata_171CC;
    F(v3, 8) = lbl_1_rodata_17198;
    ((void (*)(void*, void*, s32))VSLOT(spc, 0x64))(spc, &it2, 0);

    void* g1 = fn_8009001C(POOL());
    ADDREF(spc);
    REL(P(g1, 0xC));
    P(g1, 0xC) = spc;
    ((void (*)(void*, s32, s32, s32))VSLOT(g1, 0x90))(g1, 4, 1, 0);
    ((void (*)(void*, s32, s32))VSLOT(g1, 0x94))(g1, 0, 4);
    fn_8005B9F8(P(fl, 0x20), g1);

    REL(g1);
    REL(spc);
    REL(fl);
    REL(e1);
    REL(d1);
    REL(c1);
    REL(b1);
    REL(a1);
    return self;
}
