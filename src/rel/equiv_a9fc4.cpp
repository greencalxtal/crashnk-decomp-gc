// REL unit .text 0xA9FC4..0xAAAC0 (obstacles, hazards, track events,
// animation): the animation-sound table loader and its per-frame user.
// fn_1_A9FC4 builds the 0x14-byte record pool, fn_1_AA070 releases it,
// fn_1_AA124 loads the two animation CSVs, fn_1_AA1EC lazily creates the
// 0xCC-stride animation table and fn_1_AA354 fills it from the track's
// animation object (direction, extanim sound name, event handle, rotation
// and the optional per-entry fields), fn_1_AAA28 being the event callback.
// Every field offset, call argument and table stride was read from the
// retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_0a9fc4.s).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, offsets and
// branch structure; only register allocation and scheduling differ.

typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define S(p, o) (*(s32*)((u8*)(p) + (o)))
#define F(p, o) (*(f32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define B(p, o) (*(u8*)((u8*)(p) + (o)))
#define HREF(o) (*(s32*)((u8*)(o) + 4))

typedef void (*VFn)(void*, void*);
typedef void* (*VFnR)(void*, void*);
#define VFN(o, slot) (*(VFn*)((u8*)(o) + (slot)))
#define VFNR(o, slot) (*(VFnR*)((u8*)(o) + (slot)))

extern "C" char fn_1_ABBC8;
extern "C" void* lbl_1_bss_16CB0;
extern "C" void* lbl_1_bss_28B0;
extern "C" void* lbl_1_bss_2B3D4;
extern "C" void* lbl_1_bss_E78;
extern "C" void* lbl_1_rodata_14FD8[];
extern "C" char lbl_1_data_10938[];
extern "C" char lbl_1_data_10958[];
extern "C" char lbl_1_data_10964[];

extern "C" void fn_1_13A2DC(u8* buf, s32 n, const char* fmt, ...);
extern "C" void fn_1_179630(void* a, s32 b);
extern "C" s32 fn_1_1796E8(void* a);
extern "C" u32 fn_1_179734(void* a);
extern "C" s32 fn_1_179780(void* a, s32 b, u32 c);
extern "C" f32 fn_1_1798B0(void* a, s32 b, s32 c, void* d);
extern "C" void fn_1_179B38(void* a, s32 b, u32 c, void* d, s32 e, ...);
extern "C" u8 fn_1_179E94(void* a, s32 b, u32 c);
extern "C" s32 fn_1_68BBC(void* mgr, void* name, const char* kind, s32 a, s32 b, s32 c, s32 d, void (*cb)(void*, void*), void* e);
extern "C" void fn_1_69100(void* mgr, s32 a);
extern "C" void fn_1_6DD8(void* mgr, void* name, void** vtable, s32 a, s32 b, void* cb, void* obj, s32 c, s32 d);
extern "C" void*** fn_1_6EE4(void* mgr, void* p);
extern "C" s32 fn_1_AAAC0(void* self, void* buf);
extern "C" void* fn_1_AE5EC(s32 a);
extern "C" void fn_80006E00(void* a);
extern "C" void fn_800590E4(void*);
extern "C" void* memset(void* d, s32 c, s32 n);
extern "C" int strcmp(const char* a, const char* b);
extern "C" float cos(float x);
extern "C" float sin(float x);

extern "C" void fn_1_AA354(void* self, s32 name);
extern "C" void fn_1_AAA28(void* unused, void* entry);

extern "C" void* fn_1_A9FC4(void* self, void** arg1) {
    void* r3 = VFNR(*arg1, 0x1C)((void*)arg1, (void*)0x14);
    P(self, 0x0) = arg1;
    W(self, 0x8) = 0;
    W(self, 0xC) = 0;
    B(self, 0x10) = 0;
    if (r3 != 0) {
        void** r3b;
        P(r3, 0x0) = (void*)arg1;
        W(r3, 0x8) = 0x14;
        W(r3, 0xC) = 0;
        W(r3, 0x10) = 0;
        r3b = (void**)P(r3, 0x0);
        P(r3, 0x4) = VFNR(*r3b, 0x1C)(r3b, (void*)(W(r3, 0x8) * 0x14));
    }
    P(self, 0x4) = r3;
    return self;
}

extern "C" void* fn_1_AA070(void* self, s16 arg1) {
    if (self != 0) {
        void* h = P(self, 0x4);
        if (h != 0) {
            u32 pos;
            while ((pos = W(h, 0xC)) != W(h, 0x10))
                W(h, 0xC) = (pos + 1) % W(h, 0x8);
            {
                void** vt = (void**)P(h, 0x0);
                VFN(*vt, 0x2C)(vt, P(h, 0x4));
            }
        }
        {
            void** vt = (void**)P(h, 0x0);
            VFN(*vt, 0x2C)(vt, h);
        }
        if (arg1 > 0)
            fn_80006E00(self);
    }
    return self;
}

extern "C" void fn_1_AA124(void) {
    u8 buf[0x100];
    char* names[2];
    u32 i;
    names[0] = (char*)lbl_1_rodata_14FD8[0];
    names[1] = (char*)lbl_1_rodata_14FD8[1];
    for (i = 0; i < 2; i++) {
        void*** r3;
        fn_1_13A2DC(buf, 0x100, names[i], fn_1_AE5EC(W(lbl_1_bss_28B0, 0x17C)));
        r3 = fn_1_6EE4(lbl_1_bss_E78, buf);
        if (r3 != 0) {
            void** r3b;
            fn_1_179630(r3, -1);
            r3b = *r3;
            VFN(*r3b, 0x2C)(r3b, r3);
        }
    }
}

extern "C" void fn_1_AA1EC(s32 arg0, void** arg1) {
    u8 name[0x100];
    if (lbl_1_bss_2B3D4 == 0) {
        void* a = VFNR(*arg1, 0x1C)((void*)arg1, (void*)0x14);
        if (a != 0) {
            void* b;
            P(a, 0x0) = (void*)arg1;
            W(a, 0x8) = 0;
            W(a, 0xC) = 0;
            B(a, 0x10) = 0;
            b = VFNR(*arg1, 0x1C)((void*)arg1, (void*)0x14);
            if (b != 0) {
                void** bb;
                P(b, 0x0) = (void*)arg1;
                W(b, 0x8) = 0x14;
                W(b, 0xC) = 0;
                W(b, 0x10) = 0;
                bb = (void**)P(b, 0x0);
                P(b, 0x4) = VFNR(*bb, 0x1C)(bb, (void*)(W(b, 0x8) * 0x14));
            }
            P(a, 0x4) = b;
        }
        lbl_1_bss_2B3D4 = a;
    }
    fn_1_AA354(lbl_1_bss_2B3D4, arg0);
    fn_1_13A2DC(name, 0x100, lbl_1_data_10938, fn_1_AE5EC(W(lbl_1_bss_28B0, 0x17C)));
    {
        s32 one = 1;
        (void)one;
        fn_1_6DD8(lbl_1_bss_E78, name, arg1, 0, 0, (void*)&fn_1_ABBC8, (void*)arg1, 0, 1);
    }
}

extern "C" void fn_1_AA354(void* self, s32 name) {
    f32 sp10, sp30, sp34, sp38, sp3C, sp40, sp50, sp54, sp58, sp5C;
    s32 sp60;
    u8 spA0[0x100];
    void*** mgr = fn_1_6EE4(lbl_1_bss_E78, (void*)name);
    if (mgr != 0) {
        s32 n = fn_1_179780(mgr, 0, 0);
        s32 i, off;
        W(self, 0x8) = fn_1_1796E8(mgr) - 2;
        if (S(self, 0x8) > 0x10)
            W(self, 0x8) = 0x10;
        {
            void** vt = (void**)P(self, 0);
            P(self, 0xC) = VFNR(*vt, 0x1C)(vt, (void*)(S(self, 0x8) * 0xCC));
        }
        memset(P(self, 0xC), 0, S(self, 0x8) * 0xCC);
        sp5C = sp3C;
        i = 0;
        off = 0;
        while (i < S(self, 0x8)) {
            s32 idx = i + 2;
            u8* ent = (u8*)P(self, 0xC);
            u32 flag = 0;
            W(ent, off + 0xA4) = 0;
            W(ent, off) = 0;
            W(ent, off + 0xC8) = 0;
            W(ent, off + 0xC4) = 0;
            W(ent, off + 0xA6) = 0;
            fn_1_179B38(mgr, idx, 0, ent + off + 0x44, 0x40, ent, ent, ent);
            if (n >= 2)
                flag = 1;
            fn_1_179B38(mgr, idx, flag, ent + off + 4, 0x40);
            fn_1_13A2DC((u8*)&sp60, 0x40, lbl_1_data_10958, ent + off + 4);
            W(ent, off + 0x84) = fn_1_68BBC(lbl_1_bss_16CB0, &sp60, lbl_1_data_10964, 2, 0, 0, 1, fn_1_AAA28, (u8*)P(self, 0xC) + off);
            {
                f32 z = fn_1_1798B0(mgr, idx, flag + 3, ent);
                f32 y = fn_1_1798B0(mgr, idx, flag + 2, 0);
                u8* v = ent + off + 0x88;
                P(v, 0x0) = 0;
                P(v, 0x4) = 0;
                P(v, 0x8) = 0;
                F(v, 0x0) = fn_1_1798B0(mgr, idx, flag + 1, 0);
                F(v, 0x4) = y;
                F(v, 0x8) = z;
            }
            {
                f32 y = fn_1_1798B0(mgr, idx, flag + 6, 0);
                f32 z = fn_1_1798B0(mgr, idx, flag + 5, 0);
                f32 x = fn_1_1798B0(mgr, idx, flag + 4, 0);
                f32 len2;
                sp30 = x;
                sp34 = z;
                sp38 = y;
                len2 = y * y + (x * x + z * z);
                if (len2 > 0.0f) {
                    f64 guess = __frsqrte((f64)len2);
                    f64 g2 = 0.5 * guess * -(((f64)len2 * (guess * guess)) - 3.0);
                    f64 g3 = 0.5 * g2 * -(((f64)len2 * (g2 * g2)) - 3.0);
                    sp10 = (f32)((f64)len2 * (0.5 * g3 * -(((f64)len2 * (g3 * g3)) - 3.0)));
                    len2 = sp10;
                }
                if (len2 != 0.0f) {
                    f32 inv = 1.0f / len2;
                    sp30 *= inv;
                    sp34 *= inv;
                    sp38 *= inv;
                }
            }
            {
                f32 ang = 0.5f * fn_1_1798B0(mgr, idx, flag + 7, 0);
                u32 next = flag + 8;
                f32 c = cos(ang);
                f32 s = sin(ang);
                u8* q = ent + off + 0x94;
                sp40 = c;
                sp50 = sp30;
                sp54 = sp34;
                sp58 = sp38;
                F(q, 0x0) = sp50 * s;
                F(q, 0x4) = sp54 * s;
                F(q, 0x8) = sp58 * s;
                F(q, 0xC) = -sp40;
                if (n >= 3) {
                    *(u8*)(ent + off + 0xA5) = fn_1_179780(mgr, idx, next) != 0;
                    next += 1;
                } else {
                    *(u8*)(ent + off + 0xA5) = 0;
                }
                if (n >= 4) {
                    *(u8*)(ent + off + 0xAC) = fn_1_179780(mgr, idx, next) != 0;
                    if (S(lbl_1_bss_28B0, 0x180) != 0 || S(lbl_1_bss_28B0, 0x184) != 4)
                        *(u8*)(ent + off + 0xAC) = 0;
                    W(ent, off + 0xB0) = fn_1_179780(mgr, idx, next + 1);
                    W(ent, off + 0xB4) = (u32)(1000.0f * fn_1_1798B0(mgr, idx, next + 2, 0));
                    next += 3;
                } else {
                    W(ent, off + 0xAC) = 0;
                    W(ent, off + 0xB0) = 0;
                    W(ent, off + 0xB4) = 0;
                }
                if (n >= 5) {
                    s32 r = fn_1_179780(mgr, idx, next);
                    next += 1;
                    W(ent, off + 0xB8) = r;
                    if (S(lbl_1_bss_28B0, 0x180) != 0 || S(lbl_1_bss_28B0, 0x184) != 4)
                        W(ent, off + 0xB8) = 0;
                } else {
                    W(ent, off + 0xB8) = 0;
                }
            }
            {
                s32 o = off + 0xC0;
                void* h;
                W(ent, off + 0xBC) = -1;
                h = P(ent, o);
                if (h != 0) {
                    HREF(h) -= 1;
                    if (!(HREF(h) & 0x7FFFFF))
                        fn_800590E4(h);
                }
                P(ent, o) = 0;
            }
            if (flag < fn_1_179734(mgr) && fn_1_179E94(mgr, idx, flag) == 0) {
                fn_1_179B38(mgr, idx, flag, spA0, 0x100);
                W(ent, off + 0xBC) = fn_1_AAAC0(self, spA0);
                W(ent, off + 0xA6) = 1;
                W(ent, off + 0xA8) = 0xA;
                W(ent, (W(ent, off + 0xBC) * 0xCC) + 0xA6) = 1;
                W(ent, (W(ent, off + 0xBC) * 0xCC) + 0xA8) = 5;
            }
            i += 1;
            off += 0xCC;
        }
        fn_1_179630(mgr, -1);
        {
            void** vt = *mgr;
            VFN(*vt, 0x2C)(vt, mgr);
        }
    }
}

// Retail never reads r3 (the first argument); the entry arrives in r4.
extern "C" void fn_1_AAA28(void* unused, void* entry) {
    s32 i = 0;
    s32 off = 0;
    void* tab = lbl_1_bss_2B3D4;
    fn_1_69100(lbl_1_bss_16CB0, W(entry, 0x84));
    while (i < S(tab, 0x8)) {
        if (strcmp((char*)P(tab, 0xC) + (off + 4), (char*)entry + 4) == 0)
            *(u8*)((u8*)P(tab, 0xC) + (off + 0xA4)) = 1;
        i += 1;
        off += 0xCC;
    }
}
