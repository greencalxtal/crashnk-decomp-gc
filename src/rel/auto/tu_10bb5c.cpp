// main_rel unit .text 0x10BB5C-0x10CB94 (HUD: speedometer, minimap, loading):
// fn_1_10BB5C, the speedometer/minimap frame draw. It formats the info
// string into a 256-byte buffer, builds four quads through fn_1_10CB94
// (equiv_10cb94.cpp), feeds the render-system state through the vtable
// slots, and releases its object references in retail order.
// Every field offset, vtable slot, call argument and data symbol was read
// from the retail disassembly (asm of fn_1_10BB5C).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, offsets,
// vtable slots and refcount order; only register allocation and scheduling
// differ.

typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#ifndef NULL
#define NULL ((void*)0)
#endif

// Field access by byte offset (retail layout).
#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define S(p, o) (*(s32*)((u8*)(p) + (o)))
#define F(p, o) (*(f32*)((u8*)(p) + (o)))
#define B(p, o) (*(u8*)((u8*)(p) + (o)))
#define HREF(o) (*(s32*)((u8*)(o) + 4))

// Refcounted object release: decrement the count at +4, free when the low
// 23 bits reach zero (retail: subi/stw/clrlwi. 0x7FFFFF test).
#define REL(o) do { if ((o) != NULL) { HREF(o) -= 1; if (!(HREF(o) & 0x7FFFFF)) fn_800590E4(o); } } while (0)

// Virtual call: the function pointer is read through the object's vtable
// (word 0 of the object), at the byte offset of the retail "lwz r12, slot(r12)".
// The object expression is evaluated more than once: pass a plain variable.
#define VT(o, slot) (*(void**)((u8*)(*(void**)(o)) + (slot)))

#define C0(o, s) ((void (*)(void*))VT(o, s))((void*)(o))
#define CI(o, s, i) ((void (*)(void*, s32))VT(o, s))((void*)(o), (s32)(i))
#define CII(o, s, a, b) ((void (*)(void*, s32, s32))VT(o, s))((void*)(o), (s32)(a), (s32)(b))
#define CIII(o, s, a, b, c) ((void (*)(void*, s32, s32, s32))VT(o, s))((void*)(o), (s32)(a), (s32)(b), (s32)(c))
#define CIP(o, s, i, p) ((void (*)(void*, s32, void*))VT(o, s))((void*)(o), (s32)(i), (void*)(p))
#define CP(o, s, p) ((void (*)(void*, void*))VT(o, s))((void*)(o), (void*)(p))
#define CPI(o, s, p, i) ((void (*)(void*, void*, s32))VT(o, s))((void*)(o), (void*)(p), (s32)(i))
#define CR(o, s) ((s32 (*)(void*))VT(o, s))((void*)(o))
#define CRI(o, s, i) ((s32 (*)(void*, s32))VT(o, s))((void*)(o), (s32)(i))
#define CRP(o, s, p) ((s32 (*)(void*, void*))VT(o, s))((void*)(o), (void*)(p))

extern "C" void* lbl_1_bss_28B0;
extern "C" void* lbl_1_bss_4604;
extern "C" void* lbl_1_bss_730;
extern "C" void* lbl_1_bss_950;
extern "C" u8 lbl_1_bss_D270;
extern "C" u8 lbl_1_data_162D8[];
extern "C" u8 lbl_1_rodata_15EE0[];
extern "C" u8 lbl_802399F0[];
extern "C" f32 lbl_1_rodata_15F28;
extern "C" f32 lbl_1_rodata_15F34;
extern "C" f32 lbl_1_rodata_15F3C;

extern "C" void fn_800590E4(void* p);
extern "C" void* fn_800CC6E4(s32 a);
extern "C" void* fn_800DE390(s32 a);
extern "C" void** fn_800E02FC();
extern "C" void fn_800A786C(void* out, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);
extern "C" void GXSetDispCopySrc(u16 left, u16 top, u16 wd, u16 ht);
extern "C" void GXSetDispCopyDst(u16 wd, u16 ht);
extern "C" void fn_1_13A2DC(void* buf, s32 n, const void* fmt, ...);
extern "C" void fn_1_13A368(void* dst, const void* src, s32 size);
extern "C" s32 fn_1_AE5EC(s32 a);
extern "C" void* fn_1_F765C(s32 a);
extern "C" void fn_1_10AE50(void* out, u8* a, s32 b, void* c);
extern "C" void fn_1_10CB94(void*** arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4,
                            void** arg5, s32 arg6);

extern "C" void fn_1_10BB5C(void* arg0, s32 arg1, u8 arg2) {
    void** sys = fn_800E02FC();
    u8 buf[0x100];
    void* rec[12];        // four 3-slot records: {handle, sys obj, DE390 obj}
    f32 mtx[16];       // 4x4, written by fn_800A786C
    f32 v40[3];
    f32 v34[3];
    f32 v28[3];
    f32 v1C[3];
    void* s18;
    void* s14 = NULL;
    void* s10 = NULL;
    void* s8 = NULL;
    u32 flags;
    void* r29;
    void* r25;
    f32 f31;
    f32 f30;
    u8 d2;
    u8 d1;
    u8 d0;
    s32 r14v;
    s32 r24;
    s32 r23;
    s32 r22;
    s32 r21;
    s32 r20;
    s32 r19;
    s32 r18;
    s32 r17;
    s32 k;
    s32 q;
    s32 r3v;

    // Info string: pick a format and fill buf (retail .L_0010BBDC block).
    r3v = S(lbl_1_bss_28B0, 0x17C);
    if (S(lbl_1_bss_28B0, 0x60) == 8 && lbl_1_bss_D270 != 0) {
        fn_1_13A368(buf, lbl_1_data_162D8 + 0x194, 0x100);
    } else if (arg2 != 0 || r3v < 2 || r3v > 0x1C || r3v == 0x1C) {
        void* o730 = (u8*)lbl_1_bss_730 + 0x98;
        s32 n = CRI(o730, 0x14, 0xD) + 1;
        fn_1_13A2DC(buf, 0x100, lbl_1_data_162D8 + 0x1A4, n);
    } else {
        fn_1_13A2DC(buf, 0x100, lbl_1_data_162D8 + 0x1BC, fn_1_AE5EC(r3v));
    }

    s18 = fn_800CC6E4(arg1);
    if ((u8)CRP(s18, 0x78, buf) == 0) {
        REL(s18);
        return;
    }

    r29 = lbl_1_bss_4604;
    f31 = (f32)S(r29, 0x34);
    f30 = (f32)S(r29, 0x38);

    // Four quads; each record's handle and DE390 slot start NULL.
    rec[0] = NULL; rec[2] = NULL;
    rec[3] = NULL; rec[5] = NULL;
    rec[6] = NULL; rec[8] = NULL;
    rec[9] = NULL; rec[11] = NULL;
    fn_1_10CB94((void***)&rec[0], 0, 0, 0x200, 0x100, (void**)s18, arg1);
    fn_1_10CB94((void***)&rec[3], 0x200, 0, 0x80, 0x100, (void**)s18, arg1);
    fn_1_10CB94((void***)&rec[6], 0, 0x100, 0x200, 0x40, (void**)s18, arg1);
    fn_1_10CB94((void***)&rec[9], 0x200, 0x100, 0x80, 0x40, (void**)s18, arg1);

    s14 = NULL;
    s10 = NULL;
    if (B(lbl_1_bss_950, 0x369) != 0) {
        flags = 1 | 4;
        s14 = fn_800DE390(arg1);
        ((void (*)(void*, void*, s32, s32, void*))VT(s14, 0x54))(s14, &flags, 4, 1, sys);

        {
            f32 dy = F(lbl_1_rodata_15EE0, 0x24);
            v40[0] = lbl_1_rodata_15F3C;
            v40[2] = lbl_1_rodata_15F3C;
            v40[1] = lbl_1_rodata_15F34 * (f30 - dy);
            ((void (*)(void*, s32, void*, f32, f32))VT(s14, 0x68))(s14, 0, v40, lbl_1_rodata_15F34, lbl_1_rodata_15F3C);
        }
        {
            f32 t = lbl_1_rodata_15F34 * (f30 - F(lbl_1_rodata_15EE0, 0x24));
            v34[0] = f31;
            v34[1] = t;
            v34[2] = lbl_1_rodata_15F3C;
            ((void (*)(void*, s32, void*, f32, f32))VT(s14, 0x68))(s14, 1, v34, t, lbl_1_rodata_15F34);
        }
        {
            f32 t = lbl_1_rodata_15F34 * (f30 + F(lbl_1_rodata_15EE0, 0x24));
            v28[0] = lbl_1_rodata_15F3C;
            v28[1] = t;
            v28[2] = lbl_1_rodata_15F3C;
            ((void (*)(void*, s32, void*, f32, f32))VT(s14, 0x68))(s14, 2, v28, lbl_1_rodata_15F34, lbl_1_rodata_15F3C);
        }
        {
            f32 t = lbl_1_rodata_15F34 * (f30 + F(lbl_1_rodata_15EE0, 0x24));
            v1C[0] = f31;
            v1C[1] = t;
            v1C[2] = lbl_1_rodata_15F3C;
            ((void (*)(void*, s32, void*, f32, f32))VT(s14, 0x68))(s14, 3, v1C, t, lbl_1_rodata_15F34);
        }
        for (k = 0; k < 4; k++) {
            CII(s14, 0x98, k, S(lbl_1_rodata_15EE0, 0x28));
        }

        r25 = fn_1_F765C(S(lbl_1_rodata_15EE0, 0x2C));
        fn_1_10AE50(&s8, (u8*)arg0, arg1, r25);
        if (s8 != NULL) {
            HREF(s8) += 1;
        }
        REL(s10);
        s10 = s8;
        REL(s8);
    }

    fn_800A786C(mtx, lbl_1_rodata_15F3C, f31, lbl_1_rodata_15F3C, f30, lbl_1_rodata_15F3C, lbl_1_rodata_15F28);
    CIP(sys, 0x31C, 0, mtx);
    CIP(sys, 0x31C, 1, lbl_802399F0);
    d2 = (u8)CR(sys, 0x358);
    CI(sys, 0x354, 0);
    d1 = (u8)CR(sys, 0x254);
    CI(sys, 0x250, 1);
    d0 = (u8)CR(sys, 0x388);
    CI(sys, 0x384, 0);
    r14v = CR(sys, 0x398);
    CI(sys, 0x394, 0);
    r24 = CR(sys, 0x3A8);
    CI(sys, 0x3A4, 0);
    r23 = CR(sys, 0x3B8);
    CI(sys, 0x3B4, 0);
    r22 = CR(sys, 0x120);
    CI(sys, 0x11C, 0);
    r21 = CRI(sys, 0x338, 0);
    CII(sys, 0x334, 0, 0);
    r20 = CRI(sys, 0x1C8, 0);
    CII(sys, 0x1C4, 0, 1);
    r19 = CRI(sys, 0x338, 1);
    CII(sys, 0x334, 1, 0);
    r18 = CRI(sys, 0x1C8, 1);
    CII(sys, 0x1C4, 1, 0);
    r17 = CRI(sys, 0x244, 0);
    CII(sys, 0x240, 0, 1);
    CI(sys, 0xE4, 0);
    CI(sys, 0xF0, 0);

    // Three passes over the quads (retail .L_0010C340).
    for (k = 0; k < 3; k++) {
        if ((u8)CR(sys, 0x2A4)) {
            CI(sys, 0x2B0, 3);
            CII(sys, 0x1C4, 0, 1);
            CI(sys, 0xF8, -1);
            for (q = 0; q < 4; q++) {
                void** o = fn_800E02FC();
                CPI(o, 0x1EC, rec[3 * q + 1], 0);
                CP(o, 0xE0, rec[3 * q + 2]);
                CIII(o, 0x10C, 4, 2, 0);
            }
            if (s14 != NULL && s10 != NULL) {
                CII(sys, 0x1C4, 0, 0);
                CP(sys, 0xE0, s14);
                CIII(sys, 0x10C, 4, 2, 0);
                CII(sys, 0x1C4, 0, 1);
                {
                    void* p1 = P(r25, 0x20);
                    void* p2 = P(p1, 0xC);
                    CII(sys, 0x1EC, S(p2, 0x24), 0);
                }
                CP(sys, 0xE0, s10);
                CIII(sys, 0x10C, 3, (u32)S(s10, 0xC) / 3u, 0);
            }
            C0(sys, 0x2A8);
        }
    }

    GXSetDispCopySrc(0, 0, (u16)S(r29, 0x34), 0x50);
    GXSetDispCopyDst((u16)S(r29, 0x34), 0x50);

    for (k = 0; k < 2; k++) {
        if ((u8)CR(sys, 0x2A4)) {
            C0(sys, 0x2A8);
        }
    }

    CI(sys, 0x354, d2);
    CI(sys, 0x250, d1);
    CI(sys, 0x384, d0);
    CI(sys, 0x394, r14v);
    CI(sys, 0x3A4, r24);
    CI(sys, 0x3B4, r23);
    CI(sys, 0x11C, r22);
    CII(sys, 0x334, 0, r21);
    CII(sys, 0x1C4, 0, r20);
    CII(sys, 0x334, 1, r19);
    CII(sys, 0x1C4, 1, r18);
    CII(sys, 0x240, 0, r17);
    CI(sys, 0xE0, 0);

    {
        void* ob = P(P(arg0, 0x18), 0x8);
        CII(ob, 0x64, 0x20, 0);
    }
    {
        void** t = fn_800E02FC();
        C0(t, 0x2AC);
    }
    for (;;) {
        void** t = fn_800E02FC();
        if ((u8)CR(t, 0x2A4) != 0) {
            break;
        }
    }
    {
        void* oc = P(P(arg0, 0xC), 0x8);
        C0(oc, 0x58);
        C0(oc, 0x5C);
    }
    {
        void** t = fn_800E02FC();
        C0(t, 0x2A8);
    }

    REL(s10);
    REL(s14);
    // Records 3..0: release the DE390 slot, then the sys slot, then the handle.
    for (k = 3; k >= 0; k--) {
        REL(rec[3 * k + 2]);
        rec[3 * k + 2] = NULL;
        {
            void** t = fn_800E02FC();
            CP(t, 0x1FC, rec[3 * k + 1]);
        }
        REL(rec[3 * k]);
        rec[3 * k] = NULL;
    }
    REL(s18);
}
