// REL unit .text 0x105ACC..0x106180 (game audio): the sound-bank object.
// fn_1_105ACC/fn_1_105C30/fn_1_1060B0 release the three 4-byte-stride handle
// arrays through the allocator at lbl_1_bss_730+0x54, fn_1_105BA4 is the
// destructor, fn_1_105D24/fn_1_105D98 search the bank tables with
// fn_80077A34, fn_1_105E38 rebuilds the parameter name (lbl_1_data_15888)
// and fn_1_105FF4 registers the bank CSV. fn_1_105FAC formats one entry name
// from the 0x1C-name table.
// Every field offset, call argument and data symbol was read from the retail
// disassembly (build/GCNE7D/main_rel/asm/auto/tu_105acc.s).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, offsets, virtual
// slots and data references; only register allocation and scheduling differ.

typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define S(p, o) (*(s32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define B(p, o) (*(u8*)((u8*)(p) + (o)))
#define HREF(o) (*(s32*)((u8*)(o) + 4))
#define ADDREF(o) do { if (o) HREF(o) += 1; } while (0)
#define REL(o) do { if (o) { HREF(o) -= 1; if (!(HREF(o) & 0x7FFFFF)) fn_800590E4(o); } } while (0)

typedef void (*VFn)(void*, void*);
#define VFN(o, slot) (*(VFn*)((u8*)(o) + (slot)))

extern "C" void* lbl_1_bss_730;
extern "C" void* lbl_1_bss_E78;
extern "C" u8 lbl_1_data_15888[];
extern "C" char lbl_1_data_15B34[];
extern "C" void* lbl_1_data_15C24[];
extern "C" char lbl_1_data_15C94[];
extern "C" u8 lbl_1_data_15CA0[];
extern "C" void fn_1_104B20(void);
extern "C" void fn_1_104B48(void);

extern "C" void fn_1_104DD4(void* a, s32 b, s32 c);
extern "C" void fn_1_106A44(void* a, s32 b);
extern "C" void* fn_1_136A10(void* a, s32 b);
extern "C" void fn_1_13A2DC(u8* buf, s32 n, const char* fmt, ...);
extern "C" void fn_1_13AE44(void* a, s32 b);
extern "C" void fn_1_213748(void* out, void* a, void* b, s32 c);
extern "C" s32 fn_1_214DD0(void* a, void* b);
extern "C" void fn_1_6DD8(void* mgr, void* name, void* a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern "C" void fn_80006E00(void* a);
extern "C" s32 fn_8003D81C(void* a, void* b, void* c);
extern "C" void fn_800590E4(void*);
extern "C" u32 fn_80077A34(void* needle, s32 base, s32 count, s32 stride, void* cmp);

extern "C" void fn_1_105ACC(void* self) {
    if (W(self, 0x2C8) != 0) {
        void** h = (void**)fn_1_136A10(P(lbl_1_bss_730, 0x54), 1);
        s32 i = S(self, 0x2CC) - 1;
        s32 off = i * 4;
        while (i >= 0) {
            void* o = *(void**)(W(self, 0x2C8) + off);
            VFN(P(o, 0xC), 0x8)(o, (void*)-1);
            VFN(*h, 0x2C)(h, *(void**)(W(self, 0x2C8) + off));
            i -= 1;
            off -= 4;
        }
        VFN(*h, 0x2C)(h, (void*)W(self, 0x2C8));
        W(self, 0x2C8) = 0;
    }
    W(self, 0x2CC) = 0;
}

extern "C" void* fn_1_105BA4(void* self, s16 arg1) {
    if (self != 0) {
        P(self, 0xC) = lbl_1_data_15CA0;
        REL(P(self, 0x4));
        if (arg1 > 0)
            fn_80006E00(self);
    }
    return self;
}

extern "C" void fn_1_105C30(void* self) {
    if (W(self, 0x2D0) != 0) {
        void** h = (void**)fn_1_136A10(P(lbl_1_bss_730, 0x54), 1);
        s32 i = S(self, 0x2D4) - 1;
        s32 off = i * 4;
        while (i >= 0) {
            VFN(*h, 0x2C)(h, *(void**)(W(self, 0x2D0) + off));
            i -= 1;
            off -= 4;
        }
        VFN(*h, 0x2C)(h, (void*)W(self, 0x2D0));
        W(self, 0x2D0) = 0;
    }
    W(self, 0x2D4) = 0;
    {
        void*** h2 = (void***)P(self, 0x2F4);
        if (h2 != 0) {
            void** vt;
            fn_1_13AE44(h2, -1);
            vt = *h2;
            VFN(*vt, 0x2C)(vt, h2);
            P(self, 0x2F4) = 0;
        }
    }
}

extern "C" u8 fn_1_105FAC(u8* buf, s32 size, s32 index, void* a, void* b);

extern "C" s32 fn_1_105D24(void* self, void* arg1) {
    u32 r;
    if (S(self, 0x2B4) <= 0)
        return -1;
    r = fn_80077A34(arg1, S(self, 0x2AC), S(self, 0x2B4), 4, fn_1_104B20);
    if (r == 0)
        return -1;
    return (s32)(r - W(self, 0x2AC)) / 4;
}

extern "C" s32 fn_1_105D98(void* self, s32 arg1, s32 arg2, s32 arg3) {
    u8 sp8[0x10];
    s32 base;
    u32 r;
    if (fn_1_105FAC(sp8, 0x10, arg1, (void*)arg2, (void*)arg3) == 0)
        return -1;
    base = S(self, 0x2B8);
    if (S(self, 0x2BC) <= 0)
        return -1;
    r = fn_80077A34(sp8, base, S(self, 0x2BC), 4, fn_1_104B48);
    if (r == 0)
        return -1;
    return (s32)(r - (u32)base) / 4;
}

extern "C" void fn_1_105E38(void* self, void* arg1) {
    u8 spC[0xA0];
    void* sp8;
    void* var;
    if (fn_8003D81C(arg1, lbl_1_data_15888 + 0x2C8, lbl_1_data_15888) == 0) {
        var = lbl_1_data_15888 + 0x2D0;
    } else if (fn_8003D81C(arg1, lbl_1_data_15888 + 0x2D8, lbl_1_data_15888) == 0) {
        var = lbl_1_data_15888 + 0x2E0;
    } else if (fn_8003D81C(arg1, lbl_1_data_15888 + 0x2E8, lbl_1_data_15888) == 0) {
        var = lbl_1_data_15888 + 0x2F0;
    } else if (fn_8003D81C(arg1, lbl_1_data_15888 + 0x2F8, lbl_1_data_15888) == 0) {
        var = lbl_1_data_15888 + 0x300;
    } else if (fn_8003D81C(arg1, lbl_1_data_15888 + 0x308, lbl_1_data_15888) == 0) {
        var = lbl_1_data_15888 + 0x310;
    } else {
        var = arg1;
    }
    fn_1_13A2DC(spC, 0xA0, (char*)lbl_1_data_15888 + 0x318, var);
    fn_1_213748(&sp8, P(self, 0x294), spC,
                fn_1_214DD0(P(P(self, 0x294), 0x14), lbl_1_data_15888 + 0x324));
    ADDREF(sp8);
    REL(P(self, 0x2D8));
    P(self, 0x2D8) = sp8;
    REL(sp8);
}

extern "C" u8 fn_1_105FAC(u8* buf, s32 size, s32 index, void* a, void* b) {
    fn_1_13A2DC(buf, size, lbl_1_data_15C94, lbl_1_data_15C24[index], a, b);
    return 1;
}

extern "C" void fn_1_105FF4(void* self) {
    void** h = (void**)fn_1_136A10(P(lbl_1_bss_730, 0x54), 1);
    s32 one = 1;
    B(self, 0x2F9) = 0;
    (void)one;
    fn_1_6DD8(lbl_1_bss_E78, lbl_1_data_15B34, h, 0, 0, 0, 0, 0, 1);
    W(self, 0x2A0) = W(lbl_1_bss_730, 0x80);
}

extern "C" void fn_1_106088(void* self) {
    fn_1_104DD4(self, 0, 1);
}

extern "C" void fn_1_1060B0(void* self) {
    if (W(self, 0x2AC) != 0) {
        void** h = (void**)fn_1_136A10(P(lbl_1_bss_730, 0x54), 1);
        s32 i = S(self, 0x2B4) - 1;
        s32 off = i * 4;
        while (i >= 0) {
            fn_1_106A44(*(void**)(W(self, 0x2B0) + off), -1);
            VFN(*h, 0x2C)(h, *(void**)(W(self, 0x2B0) + off));
            i -= 1;
            off -= 4;
        }
        VFN(*h, 0x2C)(h, (void*)W(self, 0x2AC));
        W(self, 0x2AC) = 0;
        W(self, 0x2B0) = 0;
    }
    W(self, 0x2B4) = 0;
}
