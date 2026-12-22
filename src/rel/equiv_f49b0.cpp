// REL unit .text 0xF49B0..0xF5720 (hot census function, HUD): fn_1_F49B0,
// the per-frame HUD meter/bar update. It lazily creates the bar widgets
// through the resource manager (fn_1_F032C with the "EmptyBar",
// "MeterArrow", "CullingPlane", "GreenBar", "RedBar", "MeterFrame" and
// "BarCurve" names), holds them in refcounted handles (count at +4,
// released through fn_800590E4; name handles carry their header at -8 and
// release through fn_8006BD54), positions them with fn_800A6E80, then wires
// the green/red bars into the owned object at +0x70 and feeds the track map
// (fn_1_F5720) before the virtual teardown at vtable +0x2C.
// Every field offset, call argument and string symbol below was read from
// the retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_0f49b0.s).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, field offsets,
// handle refcount sequences and vtable slot; only register allocation and
// instruction scheduling differ.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define S(p, o) (*(s32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define HREF(o) (*(s32*)((u8*)(o) + 4))

// refcounted handle: count at +4, freed when the low 23 bits are zero
#define ADDREF(o) do { if (o) HREF(o) += 1; } while (0)
#define REL(o) do { if (o) { HREF(o) -= 1; if (!(HREF(o) & 0x7FFFFF)) fn_800590E4(o); } } while (0)
// name handle: header {data, count} 8 bytes before the pointer
#define RELNAME(o) do { if (o) { s32* h_ = (s32*)((u8*)(o) - 8); \
    s32 n_ = *((s32*)(o) - 1) - 1; h_[1] = n_; \
    if (n_ == 0) fn_8006BD54(h_[0]); } } while (0)

typedef void (*VFn)(void*, s32);
#define VFN(o, slot) (*(VFn*)((u8*)(o) + (slot)))

extern "C" void* lbl_1_bss_730;
extern "C" u32 lbl_802333A8;
extern "C" void* lbl_802408A8;
extern "C" void* lbl_802422C8;
extern "C" char lbl_1_rodata_15AE8[];
extern "C" char lbl_1_rodata_15AF4[];
extern "C" char lbl_1_rodata_15B04[];
extern "C" char lbl_1_rodata_15B10[];
extern "C" char lbl_1_rodata_15B18[];
extern "C" char lbl_1_rodata_15B24[];
extern "C" char lbl_1_rodata_15B30[];
extern "C" f32 lbl_1_rodata_15B3C;

extern "C" void* fn_801134F8(void* a, void* b);
extern "C" void fn_1_EFE38(void* a, void* b);
extern "C" void fn_1_F032C(void* out, void* a, s32 b, char* name, void* c);
extern "C" u8 fn_8005A5AC(void* a, void* b);
extern "C" void fn_800590E4(void*);
extern "C" void fn_8006BD54(s32 a);
extern "C" void fn_800A6E80(void* obj, f32* v, f32* zero, f32 w);
extern "C" void fn_80134DAC(void);
extern "C" void fn_80112030(void);
extern "C" u32 fn_80046988(s32 size);
extern "C" u32 fn_8004679C(void);
extern "C" void* fn_800468DC(u32 table, char* name, u32* tableOut);
extern "C" void fn_1_EFFB8(void* out, void* a, void* b, void* c);
extern "C" void* fn_8012DE5C(void* a);
extern "C" void fn_80112E94(void* a, void* b);
extern "C" void fn_8012DD04(void* a, void* b);
extern "C" void fn_8012DC70(void* a);
extern "C" void fn_1_F5720(void* self, void* handle, void* pos);

extern "C" void fn_1_F49B0(void* self, s32 arg1) {
    volatile f32 v64[3];
    void* sp60 = fn_801134F8(P(lbl_1_bss_730, 0x70), &lbl_1_bss_730);
    fn_1_EFE38(self, sp60);

    if (P(self, 0x60) == 0) {
        void* sp48;
        void* h;
        if (lbl_802422C8 == 0 || !(W(lbl_802422C8, 0x24) & 4))
            fn_80134DAC();
        fn_1_F032C(&sp48, sp60, arg1, lbl_1_rodata_15AE8, lbl_802422C8);
        h = sp48;
        if (h != 0 && fn_8005A5AC(h, lbl_802422C8) != 0) {
        } else {
            h = 0;
        }
        ADDREF(h);
        REL(P(self, 0x60));
        P(self, 0x60) = h;
        REL(sp48);
        h = P(self, 0x60);
        if (h != 0) {
            v64[0] = 0.0f;
            v64[1] = 0.0f;
            v64[2] = 1.0f;
            fn_800A6E80((u8*)h + 0x20, (f32*)v64, &lbl_1_rodata_15B3C, 0.0f);
        }
    }
    if (P(self, 0x64) == 0) {
        void* sp44;
        void* h;
        if (lbl_802422C8 == 0 || !(W(lbl_802422C8, 0x24) & 4))
            fn_80134DAC();
        fn_1_F032C(&sp44, sp60, arg1, lbl_1_rodata_15B30, lbl_802422C8);
        h = sp44;
        if (h != 0 && fn_8005A5AC(h, lbl_802422C8) != 0) {
        } else {
            h = 0;
        }
        ADDREF(h);
        REL(P(self, 0x64));
        P(self, 0x64) = h;
        REL(sp44);
    }
    if (P(self, 0x6C) == 0) {
        void* sp40;
        void* h;
        if (lbl_802422C8 == 0 || !(W(lbl_802422C8, 0x24) & 4))
            fn_80134DAC();
        fn_1_F032C(&sp40, sp60, arg1, lbl_1_rodata_15AF4, lbl_802422C8);
        h = sp40;
        if (h != 0 && fn_8005A5AC(h, lbl_802422C8) != 0) {
        } else {
            h = 0;
        }
        ADDREF(h);
        REL(P(self, 0x6C));
        P(self, 0x6C) = h;
        REL(sp40);
    }
    {
        void* old = P(self, 0x70);
        s32 eq = old == 0;
        if (eq) {
            void* src = P(lbl_1_bss_730, 0x70);
            void* sp5C;
            void* sp58;
            if (!eq)
                REL(old);
            P(self, 0x70) = fn_8012DE5C(src);
            fn_80112E94(sp60, P(self, 0x70));
            if (lbl_802422C8 == 0 || !(W(lbl_802422C8, 0x24) & 4))
                fn_80134DAC();
            {
                void* sp3C;
                fn_1_F032C(&sp3C, 0, arg1, lbl_1_rodata_15B04, lbl_802422C8);
                sp5C = sp3C;
                if (sp5C != 0 && fn_8005A5AC(sp5C, lbl_802422C8) != 0) {
                } else {
                    sp5C = 0;
                }
                ADDREF(sp5C);
                REL(sp3C);
            }
            if (sp5C != 0) {
                v64[0] = 0.0f;
                v64[1] = 0.0f;
                v64[2] = 4.0f;
                fn_800A6E80((u8*)sp5C + 0x20, (f32*)v64, &lbl_1_rodata_15B3C, 0.0f);
            }
            if (lbl_802422C8 == 0 || !(W(lbl_802422C8, 0x24) & 4))
                fn_80134DAC();
            {
                void* sp38;
                fn_1_F032C(&sp38, 0, arg1, lbl_1_rodata_15B10, lbl_802422C8);
                sp58 = sp38;
                if (sp58 != 0 && fn_8005A5AC(sp58, lbl_802422C8) != 0) {
                } else {
                    sp58 = 0;
                }
                ADDREF(sp58);
                REL(sp38);
            }
            if (sp58 != 0) {
                v64[0] = 0.0f;
                v64[1] = 0.0f;
                v64[2] = 4.0f;
                fn_800A6E80((u8*)sp58 + 0x20, (f32*)v64, &lbl_1_rodata_15B3C, 0.0f);
            }
            fn_8012DD04(P(self, 0x70), sp5C);
            fn_8012DD04(P(self, 0x70), sp58);
            fn_8012DC70(P(self, 0x70));
            REL(sp58);
            REL(sp5C);
        }
    }
    if (P(self, 0x68) == 0) {
        void* sp34;
        void* h;
        if (lbl_802422C8 == 0 || !(W(lbl_802422C8, 0x24) & 4))
            fn_80134DAC();
        fn_1_F032C(&sp34, sp60, arg1, lbl_1_rodata_15B18, lbl_802422C8);
        h = sp34;
        if (h != 0 && fn_8005A5AC(h, lbl_802422C8) != 0) {
        } else {
            h = 0;
        }
        ADDREF(h);
        REL(P(self, 0x68));
        P(self, 0x68) = h;
        REL(sp34);
        h = P(self, 0x68);
        if (h != 0) {
            v64[0] = 0.0f;
            v64[1] = 0.0f;
            v64[2] = 1.0f;
            fn_800A6E80((u8*)h + 0x20, (f32*)v64, &lbl_1_rodata_15B3C, 0.0f);
        }
    }
    if (S(self, 0x7C) == 0) {
        void* sp30;
        void* sp2C;
        void* sp28;
        void* sp24;
        void* sp54;
        if (lbl_802422C8 == 0 || !(W(lbl_802422C8, 0x24) & 4))
            fn_80134DAC();
        fn_1_F032C(&sp30, sp60, arg1, lbl_1_rodata_15B24, lbl_802422C8);
        REL(sp30);
        if (sp30 != 0) {
            void* r3;
            sp2C = sp60;
            ADDREF(sp60);
            if (lbl_1_rodata_15B24 == 0) {
                r3 = 0;
            } else {
                if (lbl_802333A8 == 0) {
                    u32 r0 = fn_80046988(0x10);
                    if (r0 != 0)
                        r0 = fn_8004679C();
                    lbl_802333A8 = r0;
                }
                r3 = fn_800468DC(lbl_802333A8, lbl_1_rodata_15B24, &lbl_802333A8);
            }
            sp28 = r3;
            if (lbl_802408A8 == 0 || !(W(lbl_802408A8, 0x24) & 4))
                fn_80112030();
            fn_1_EFFB8(&sp24, &sp2C, &sp28, lbl_802408A8);
            sp54 = sp24;
            if (sp54 != 0 && fn_8005A5AC(sp54, lbl_802408A8) != 0) {
            } else {
                sp54 = 0;
            }
            ADDREF(sp54);
            REL(sp24);
            RELNAME(sp28);
            REL(sp2C);
            if (sp54 != 0) {
                void* var_r30 = 0;
                void* sp20;
                void* sp1C;
                void* sp18;
                void* sp50;
                void* sp14;
                void* sp10;
                void* spC;
                void* sp4C;
                void* sp8;
                sp20 = sp60;
                ADDREF(sp60);
                if (lbl_1_rodata_15B24 == 0) {
                    sp1C = 0;
                } else {
                    if (lbl_802333A8 == 0) {
                        u32 r0 = fn_80046988(0x10);
                        if (r0 != 0)
                            r0 = fn_8004679C();
                        lbl_802333A8 = r0;
                    }
                    sp1C = fn_800468DC(lbl_802333A8, lbl_1_rodata_15B24, &lbl_802333A8);
                }
                if (lbl_802422C8 == 0 || !(W(lbl_802422C8, 0x24) & 4))
                    fn_80134DAC();
                fn_1_EFFB8(&sp18, &sp20, &sp1C, lbl_802422C8);
                sp50 = sp18;
                if (sp50 != 0 && fn_8005A5AC(sp50, lbl_802422C8) != 0) {
                } else {
                    sp50 = 0;
                }
                ADDREF(sp50);
                REL(sp18);
                RELNAME(sp1C);
                REL(sp20);
                if (sp50 != 0) {
                    sp14 = sp50;
                    ADDREF(sp50);
                    if (lbl_1_rodata_15B24 == 0) {
                        sp10 = 0;
                    } else {
                        if (lbl_802333A8 == 0) {
                            u32 r0 = fn_80046988(0x10);
                            if (r0 != 0)
                                r0 = fn_8004679C();
                            lbl_802333A8 = r0;
                        }
                        sp10 = fn_800468DC(lbl_802333A8, lbl_1_rodata_15B24, &lbl_802333A8);
                    }
                    if (lbl_802422C8 == 0 || !(W(lbl_802422C8, 0x24) & 4))
                        fn_80134DAC();
                    fn_1_EFFB8(&spC, &sp14, &sp10, lbl_802422C8);
                    sp4C = spC;
                    if (sp4C != 0 && fn_8005A5AC(sp4C, lbl_802422C8) != 0) {
                    } else {
                        sp4C = 0;
                    }
                    ADDREF(sp4C);
                    REL(spC);
                    RELNAME(sp10);
                    REL(sp14);
                    if (sp4C != 0)
                        var_r30 = (u8*)sp4C + 0x20;
                    REL(sp4C);
                }
                sp8 = sp54;
                ADDREF(sp54);
                fn_1_F5720(self, &sp8, var_r30);
                REL(sp8);
                REL(sp50);
            }
            REL(sp54);
        }
    }
    VFN(P(self, 0x4), 0x2C)(self, 0);
    REL(sp60);
}
