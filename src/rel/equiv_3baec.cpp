// REL unit .text 0x3BAEC..0x3C81C (hot census functions, front end): the
// per-frame update of the front-end screen object and its six helpers.
// fn_1_3BAEC drives the active screen: it polls the screen manager
// (lbl_1_bss_28B0 +0x180/+0x184), the four selection slots
// (lbl_1_bss_7178 through fn_1_208DC), the message stack (lbl_1_data_4248 +
// 0x608 through fn_1_4B730/fn_1_4C084), the popup queue (fn_1_3F1C4 with
// fn_1_3C81C/fn_1_3C710/fn_1_3C790/fn_1_3C5B0) and the input mask
// (fn_1_1B1AA0/fn_1_1B1A94). The helpers push and pop the screen stack and
// rebuild the option table.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md):
// - fn_1_3BAEC: same calls, vtable slots, field offsets and branch structure
//   as retail; mwcc schedules the long selection update differently.
//
// Every call argument count and every field offset below was read from the
// retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_03baec.s).

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S8(p, off) (*(s8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))
#define VFN(o, slot) ((*(void***)(o))[(slot) / 4])

extern "C" u8 lbl_1_data_4248[];
extern "C" u8 lbl_1_data_4850[];
extern "C" void* lbl_1_bss_28B0;
extern "C" void* lbl_1_bss_7178;
extern "C" void* lbl_1_bss_950;
extern "C" void* lbl_1_bss_967C;
extern "C" void* lbl_1_bss_12C5C;
extern "C" void* lbl_1_bss_4604;
extern "C" void* lbl_1_bss_46584;
extern "C" void* lbl_1_bss_1ED2C;
extern "C" void* lbl_1_bss_43CDC;
extern "C" void* lbl_1_bss_84C0;
extern "C" u32 lbl_1_bss_F08C;
extern "C" u8 lbl_1_bss_FFB4;
extern "C" u8 lbl_1_bss_FFB5;

extern "C" void fn_1_1C4D6C(void);
extern "C" u8 fn_1_1BC1E0(void);
extern "C" void fn_1_1BC1E8(void);
extern "C" void fn_1_1BBF64(void);
extern "C" void fn_1_1BBC64(void* fn, s32 arg);
extern "C" u8 fn_1_1D430C(void);
extern "C" void fn_1_1D42C4(void);
extern "C" u32 fn_1_1B1AA0(void);
extern "C" void fn_1_1B1A94(u32 mask);
extern "C" void fn_1_1B804(void* out, void* in);
extern "C" void fn_1_48BC4(u8 arg);
extern "C" void* fn_1_208DC(void* list, s32 index);
extern "C" s32 fn_1_209B0(void* list);
extern "C" void fn_1_20910(void* list, s32 arg);
extern "C" void* fn_1_4C084(void* msg);
extern "C" void fn_1_4B730(void* table, void* str);
extern "C" void* fn_1_4B4AC(void* table, s32 a, ...);
extern "C" void fn_1_3F1C4(void* self, void* msg, void* fn, s32 flag);
extern "C" void fn_1_3F080(void);
extern "C" void* fn_1_2D83C(void* obj, s32 index);
extern "C" void* fn_1_4EDC8(void* obj, s32 index);
extern "C" void fn_1_4E498(void* out, void* obj, s32 a, s32 b);
extern "C" u8 fn_1_801A8(void* obj);
extern "C" void fn_1_7F734(void* obj, void* msg, s32 flag);
extern "C" s32 fn_1_8087C(void* obj);
extern "C" void* fn_1_831A8(void* obj);
extern "C" void fn_1_831D8(void* obj, void* a, s32 b);
extern "C" s32 fn_8003D81C(void* a, void* b);
extern "C" void fn_1_103AC4(void* obj);
extern "C" void fn_1_104A24(void* obj);
extern "C" void fn_1_827A8(void* obj, s32 arg);
extern "C" void fn_1_3E710(void* self, void* msg);
extern "C" void fn_1_3C81C(u8* self);
extern "C" void fn_1_3C5B0(void);
extern "C" void fn_1_3C710(void);
extern "C" void fn_1_3C790(void);
extern "C" void fn_1_3CC7C(void);
extern "C" void fn_1_3CD24(void);

// 0x3BAEC: per-frame update of the front-end screen object.
extern "C" void fn_1_3BAEC(u8* self) {
    void* g;
    u8 flag30;
    u8 r26;
    u8 blocked;
    s32 i;

    g = lbl_1_bss_28B0;
    if (S32(g, 0x180) == 5)
        goto end;

    fn_1_1C4D6C();
    fn_1_48BC4(fn_1_1BC1E0());
    flag30 = 0;
    g = lbl_1_bss_28B0;
    if (S32(g, 0x180) == 0 && S32(g, 0x184) == 0)
        flag30 = 1;

    fn_1_1C4D6C();
    if (fn_1_1BC1E0() == 0)
        goto L_BC84;

    r26 = 1;
    if (flag30) {
        if (fn_1_1D430C())
            r26 = 0;
    }
    blocked = 0;
    if (lbl_1_bss_FFB5 != 0 || lbl_1_bss_FFB4 != 0)
        blocked = 1;
    if (blocked)
        goto L_BC78;
    if (U8(self, 8) == 0)
        goto L_BC78;
    if (r26 == 0)
        goto L_BC78;
    if (lbl_1_bss_F08C != 0)
        goto L_BC78;
    for (i = 0; i < 4; i++) {
        void* obj;
        if (((1 << i) & fn_1_1B1AA0()) == 0)
            continue;
        obj = fn_1_208DC(lbl_1_bss_7178, i);
        if (((s32 (*)(void*, s32))VFN(obj, 0x34))(obj, 7) <= 0)
            continue;
        fn_1_4B730(lbl_1_data_4248 + 0x608,
                   fn_1_4C084(lbl_1_data_4248 + 0x610));
        fn_1_1C4D6C();
        fn_1_1BBF64();
        if (flag30) {
            fn_1_3F1C4(self, lbl_1_data_4248 + 0x61C, (void*)fn_1_3C81C, 0);
            fn_1_1D42C4();
        }
        goto end;
    }
L_BC78:
    fn_1_1C4D6C();
    fn_1_1BC1E8();
    goto end;

L_BC84: {
    u8 flag28 = 1;
    g = lbl_1_bss_28B0;
    if (S32(g, 0x180) != 0 || S32(g, 0x184) != 0)
        goto L_BEA4;
    {
        void* o = fn_1_2D83C(lbl_1_bss_967C, 0);
        if (o)
            flag28 = S32(o, 0x140) < 0;
        else
            flag28 = 0;
    }
    {
        void* p = fn_1_4EDC8(lbl_1_bss_12C5C, 0);
        if (p) {
            s8 v = S8(PTR(p, 0x3C), 0x1E);
            if (v == 0xE || v == 0x10)
                flag28 = 0;
        }
    }
    if (U8(lbl_1_bss_4604, 0x2E) != 0)
        goto L_BDB4;
    {
        void* n = lbl_1_bss_46584;
        s32 hit = 0;
        if (U8(n, 0xA4) != 0 || U8(n, 0xA5) != 0 ||
            (S32(n, 4) == 5 && U8(n, 0xA6) != 0))
            hit = 1;
        if (hit)
            goto L_BDB4;
        if (U8(n, 0xB0) != 0)
            goto L_BDB4;
    }
    {
        void* e = lbl_1_bss_1ED2C;
        if (S32(e, 0x198) > 0 || S32(e, 0x19C) != 0)
            goto L_BDB4;
    }
    goto L_BDB8;
L_BDB4:
    flag28 = 0;
L_BDB8:
    if (flag28) {
        struct {
            void* a;
            void* b;
            u32 c;
            u8 d;
        } f;
        void* p48;
        void* p4C;
        u32 p30;
        u32 p31;
        u8 p26;

        fn_1_4E498(&f, lbl_1_bss_12C5C, 0x40, 0xFF);
        p48 = f.a;
        p4C = f.b;
        p30 = f.c;
        p26 = f.d;
        p31 = p30 + 0x10000;
        goto L_BE80;
    L_BE80: {
        void* n;
        fn_1_1B804(&n, p48);
        if (n != p4C)
            goto L_BEA4;
    }
    L_BE08:
        if (S32(PTR(p4C, 8), 0x60) != 4) {
            flag28 = 0;
            goto L_BEA4;
        }
        p4C = PTR(p4C, 0);
    L_BE58: {
        void* n;
        fn_1_1B804(&n, p48);
        if (n == p4C)
            goto L_BE80;
    }
        if (p31 == 0xFFFF)
            goto L_BE80;
        if (p30 & S32(PTR(p4C, 8), 0x10))
            goto L_BE80;
        if (p26 == U8(PTR(p4C, 8), 0xC))
            goto L_BE80;
        p4C = PTR(p4C, 0);
        goto L_BE58;
    }
L_BEA4:
    if (flag28) {
        void* s = lbl_1_bss_950;
        if (U8(s, 0x369) != 0) {
            if (S32(s, 8) == 0x68 || S32(s, 8) == 0x69) {
                fn_1_3F1C4(self, lbl_1_data_4248 + 0x628,
                           (void*)fn_1_3C81C, 1);
                goto end;
            }
        }
    }
    if (((s32 (*)(void*, s32))VFN(PTR(self, 4), 0x34))(PTR(self, 4), 0x27) > 0) {
        U8(self, 0x675) = 1;
        S32(self, 0x678) = -1;
        for (i = 0; i < 4; i++) {
            void* o = fn_1_208DC(lbl_1_bss_7178, i);
            if (((s32 (*)(void*, s32))VFN(o, 0x34))(o, 0x27) > 0) {
                S32(self, 0x678) = i;
                break;
            }
        }
        if (S32(self, 0x678) == -1)
            U8(self, 0x675) = 0;
    }
    if (flag28 && U8(self, 0x675) != 0) {
        void* o;
        U8(self, 0x675) = 0;
        o = fn_1_208DC(lbl_1_bss_7178, S32(self, 0x678));
        if (((u8 (*)(void*))VFN(o, 0x2C))(o) == 0) {
            fn_1_1B1A94(1 << S32(self, 0x678));
            fn_1_3F1C4(self, lbl_1_data_4248 + 0x634, (void*)fn_1_3C81C, 1);
            S32(self, 0x678) = -1;
            goto end;
        }
        S32(self, 0x678) = -1;
    }
    if (flag28) {
        g = lbl_1_bss_28B0;
        if (S32(g, 0x180) == 0 && S32(g, 0x184) == 0 &&
            fn_1_801A8(lbl_1_bss_1ED2C)) {
            fn_1_3F080();
            fn_1_3F1C4(self, lbl_1_data_4248 + 0x644, (void*)fn_1_3C710, 0);
            goto end;
        }
    }
    if (((s32 (*)(void*, s32))VFN(PTR(self, 4), 0x34))(PTR(self, 4), 7) > 0 &&
        flag28) {
        for (i = 0; i < 4; i++) {
            void* o = fn_1_208DC(lbl_1_bss_7178, i);
            if (((s32 (*)(void*, s32))VFN(o, 0x34))(o, 7) > 0) {
                g = lbl_1_bss_28B0;
                if (S32(g, 0x180) == 0 && S32(g, 0x184) == 0)
                    fn_1_7F734(lbl_1_bss_1ED2C, lbl_1_data_4248 + 0x650, 0);
                fn_1_1B1A94(1 << i);
                fn_1_3F1C4(self, lbl_1_data_4248 + 0x660,
                           (void*)fn_1_3C81C, 1);
                goto end;
            }
        }
    }
    {
        void* e = lbl_1_bss_1ED2C;
        if (U8(e, 0x194) != 0) {
            void* k = fn_1_4C084(lbl_1_data_4248 + 0x698);
            void* o = fn_1_831A8(e);
            s32 c = fn_8003D81C(o, k);
            void* msg = c ? lbl_1_data_4248 + 0x680 : lbl_1_data_4248 + 0x668;
            fn_1_3F1C4(self, msg, (void*)fn_1_3C790, 0);
            goto end;
        }
        if (S32(e, 0x60) != -1)
            fn_1_3F1C4(self, lbl_1_data_4248 + 0x6a4, (void*)fn_1_3C5B0, 0);
    }
}
end:
    ;
}

// 0x3C1E8: rebuild the option table and its message for the current screen.
extern "C" void fn_1_3C1E8(u8* self) {
    s32 id = 0x6B4;
    fn_1_1C4D6C();
    if (fn_1_1BC1E0() != 0)
        return;
    U8(self, 0x674) = 1;
    {
        void* g = lbl_1_bss_28B0;
        s32 s180 = S32(g, 0x180);
        s32 s184 = S32(g, 0x184);
        if (s180 == 0) {
            if ((u32)s184 <= 6) {
                switch (s184) {
                case 0:
                    id = 0x6B8;
                    break;
                case 1:
                    id = 0x6C8;
                    break;
                case 2:
                    id = 0x6D8;
                    break;
                case 3:
                    switch (fn_1_8087C(lbl_1_bss_1ED2C)) {
                    case 0:
                        id = 0x6E8;
                        break;
                    case 1:
                        id = 0x700;
                        break;
                    case 2:
                        id = 0x718;
                        break;
                    case 3:
                        id = 0x734;
                        break;
                    }
                    break;
                case 4: {
                    s32 v = S32(g, 0x17C);
                    if (v >= 8) {
                        if (v >= 0xE)
                            id = 0x74C;
                        else if (v >= 0xB)
                            id = 0x2C4;
                        else
                            id = 0x26C;
                    } else if (v >= 5) {
                        id = 0x214;
                    } else if (v >= 2) {
                        id = 0x198;
                    } else {
                        id = 0x74C;
                    }
                    break;
                }
                case 5:
                    id = 0x758;
                    break;
                case 6:
                    id = 0x76C;
                    break;
                }
            }
        } else if (s180 == 1) {
            id = 0x77C;
        } else if (s180 == 2) {
            if (s184 == 0xA)
                id = 0x790;
            else if (s184 < 0xA && s184 >= 9)
                id = 0x784;
        } else if (s180 == 3) {
            if (s184 == 0xA) {
                id = 0x790;
            } else if (s184 >= 0xA) {
                if (s184 < 0xC)
                    id = 0x79C;
            } else if (s184 >= 9) {
                id = 0x784;
            }
        }
    }
    fn_1_4B730(lbl_1_data_4248 + 0x7AC, fn_1_4C084(lbl_1_data_4248 + id));
    fn_1_3E710(self, lbl_1_data_4248 + 0x7B8);
    fn_1_1C4D6C();
    fn_1_1BBC64((void*)fn_1_3CC7C, 0);
    {
        s32 n = fn_1_209B0(lbl_1_bss_7178);
        if (n != 1)
            S32(self, 0x670) = fn_1_209B0(lbl_1_bss_7178);
    }
    fn_1_20910(lbl_1_bss_7178, 1);
}

// 0x3C454: leave the screen (pop the pending screen object).
extern "C" void fn_1_3C454(u8* self) {
    if (U8(self, 0x674) != 0) {
        U8(self, 0x674) = 0;
        fn_1_1C4D6C();
        if (fn_1_1BC1E0() != 0) {
            fn_1_1C4D6C();
            fn_1_1BBF64();
        }
    }
}

// 0x3C49C: enter the screen selected by the option table.
extern "C" void fn_1_3C49C(u8* self) {
    fn_1_1C4D6C();
    if (fn_1_1BC1E0() != 0) {
        fn_1_4B730(lbl_1_data_4248 + 0x608,
                   fn_1_4C084(lbl_1_data_4248 + 0x610));
        fn_1_1C4D6C();
        fn_1_1BBF64();
    }
    {
        void* g = lbl_1_bss_28B0;
        if (S32(g, 0x4C) > 1 || U8(lbl_1_bss_950, 0x369) != 0 ||
            S32(g, 0x180) == 3 || S32(g, 0x180) == 4)
            fn_1_3E710(self, lbl_1_data_4248 + 0x7E0);
        else
            fn_1_3E710(self, lbl_1_data_4248 + 0x7EC);
    }
    fn_1_1C4D6C();
    fn_1_1BBC64((void*)fn_1_3CD24, 0);
    {
        s32 n = fn_1_209B0(lbl_1_bss_7178);
        if (n != 1)
            S32(self, 0x670) = fn_1_209B0(lbl_1_bss_7178);
    }
    fn_1_20910(lbl_1_bss_7178, 1);
}

// 0x3C5B0: option chosen callback: map the selected row to the menu index.
extern "C" void fn_1_3C5B0(void) {
    void* q;
    void* item;
    fn_1_103AC4(lbl_1_bss_43CDC);
    fn_1_104A24(lbl_1_bss_43CDC);
    fn_1_20910(lbl_1_bss_7178, 0);
    q = PTR(lbl_1_bss_84C0, 4);
    U8(q, 0x3C) = 0;
    item = fn_1_4B4AC(lbl_1_data_4248 + 0x608, 0, q);
    if (fn_8003D81C(item, fn_1_4C084(lbl_1_data_4248 + 0x7F8)) == 0)
        fn_1_827A8(lbl_1_bss_1ED2C, 0);
    else if (fn_8003D81C(item, fn_1_4C084(lbl_1_data_4248 + 0x800)) == 0)
        fn_1_827A8(lbl_1_bss_1ED2C, 1);
    else if (fn_8003D81C(item, fn_1_4C084(lbl_1_data_4248 + 0x808)) == 0)
        fn_1_827A8(lbl_1_bss_1ED2C, 2);
    else if (fn_8003D81C(item, fn_1_4C084(lbl_1_data_4248 + 0x810)) == 0)
        fn_1_827A8(lbl_1_bss_1ED2C, -1);
}

// 0x3C710: cancel callback: close the popup and the option table.
extern "C" void fn_1_3C710(void) {
    fn_1_103AC4(lbl_1_bss_43CDC);
    fn_1_104A24(lbl_1_bss_43CDC);
    if (U8(lbl_1_bss_46584, 0xB0) == 0)
        fn_1_20910(lbl_1_bss_7178, 0);
    U8(PTR(lbl_1_bss_84C0, 4), 0x3C) = 0;
}

// 0x3C790: confirm callback: apply the selected row to the menu.
extern "C" void fn_1_3C790(void) {
    void* q;
    void* item;
    fn_1_103AC4(lbl_1_bss_43CDC);
    fn_1_104A24(lbl_1_bss_43CDC);
    fn_1_20910(lbl_1_bss_7178, 0);
    q = PTR(lbl_1_bss_84C0, 4);
    U8(q, 0x3C) = 0;
    item = fn_1_4B4AC(lbl_1_data_4850, 0, q);
    fn_1_831D8(lbl_1_bss_1ED2C, item, 0);
}

// ---- 0x3C81C..0x3D2A0 (same unit family) --------------------------------

extern "C" void* lbl_1_bss_C50C;
extern "C" void* lbl_1_bss_9A2C;
extern "C" void* lbl_1_bss_4AD4;
extern "C" void* lbl_1_bss_12464;
extern "C" void* lbl_1_bss_27C0;
extern "C" u8 lbl_1_bss_8904[];
extern "C" u8 lbl_1_bss_D271;

extern "C" void fn_1_110D24(void* obj);
extern "C" void fn_1_103B9C(void* obj);
extern "C" void fn_1_104860(void* obj);
extern "C" void fn_1_121C4(void* obj);
extern "C" void fn_1_30AEC(void* obj);
extern "C" void fn_1_30618(void* obj);
extern "C" void fn_1_13A54(void* obj);
extern "C" void fn_1_9550(s32 a, void* b);
extern "C" u8 fn_1_80D80(void* obj, s32 a, s32 b);
extern "C" u8 fn_1_811B8(void* obj);
extern "C" void fn_1_811DC(void* obj);
extern "C" void* fn_1_81200(void* obj);
extern "C" void fn_1_81790(void* obj);
extern "C" void fn_1_27180(void* a, ...);
extern "C" void fn_1_4CC70(void* obj, s32 a);
extern "C" void fn_1_20A74(void* obj);
extern "C" void* fn_1_1A2B38(void* msg);
extern "C" void* fn_1_4B37C(void* msg, s32 a, ...);

// 0x3C81C: per-frame handler of the option table (message dispatch).
extern "C" void fn_1_3C81C(u8* self) {
    void* item;
    void* q;

    fn_1_110D24(lbl_1_bss_46584);
    fn_1_103AC4(lbl_1_bss_43CDC);
    fn_1_104A24(lbl_1_bss_43CDC);
    fn_1_20910(lbl_1_bss_7178, S32(lbl_1_bss_C50C, 0x670));
    q = PTR(lbl_1_bss_84C0, 4);
    U8(q, 0x3C) = 0;
    item = fn_1_4B4AC(lbl_1_data_4248 + 0x608, 0, q);
    if (item == 0)
        goto L_CC64;
    if (fn_8003D81C(item, fn_1_4C084(lbl_1_data_4248 + 0x820)) == 0) {
        void* g = lbl_1_bss_28B0;
        if (S32(g, 0x180) == 1 && S32(g, 0x184) == 8) {
            fn_1_30AEC(lbl_1_bss_9A2C);
            goto L_CC64;
        }
        S32(g, 0x64) = S32(lbl_1_data_4248, 0x818);
        fn_1_9550(S32(g, 0x6C), (u8*)g + 0x5C);
        U8(g, 0x260) = U8(lbl_1_data_4248, 0x81C);
        fn_1_121C4(lbl_1_bss_4604);
        fn_1_103B9C(lbl_1_bss_43CDC);
        goto L_CC64;
    }
    if (fn_8003D81C(item, fn_1_4C084(lbl_1_data_4248 + 0x828)) == 0) {
        void* p = lbl_1_bss_27C0;
        S32(p, 0x128) = 0;
        fn_1_9550(S32(p, 0x130), (u8*)p + 0x120);
        goto L_CC64;
    }
    if (fn_8003D81C(item, fn_1_4C084(lbl_1_data_4248 + 0x830)) == 0) {
        void* g = lbl_1_bss_28B0;
        if (S32(g, 0x180) == 7) {
            s32 v98 = S32(g, 0x98);
            s32 v9c = S32(g, 0x9C);
            s32 vA0 = S32(g, 0xA0);
            s32 vA4 = S32(g, 0xA4);
            s32 vA8 = S32(g, 0xA8);
            s32 vAC = S32(g, 0xAC);
            s32 vB0 = S32(g, 0xB0);
            s32 vB4 = S32(g, 0xB4);
            s32 vB8 = S32(g, 0xB8);
            s32 vBC = S32(g, 0xBC);
            s32 vC0 = S32(g, 0xC0);
            s32 vC4 = S32(g, 0xC4);
            u8 vC8 = U8(g, 0xC8);
            s32 vCC = S32(g, 0xCC);
            u8 vD0 = U8(g, 0xD0);
            s32 vD4 = S32(g, 0xD4);
            void* ret = fn_1_4B37C(lbl_1_data_4248 + 0x840, 0, 0);
            (void)v9c;
            S32(g, 0xDC) = v98;
            S32(g, 0xE0) = (s32)ret;
            S32(g, 0xE4) = vA0;
            S32(g, 0xE8) = vA4;
            S32(g, 0xEC) = vA8;
            S32(g, 0xF0) = vAC;
            S32(g, 0xF4) = vB0;
            S32(g, 0xF8) = vB4;
            S32(g, 0xFC) = vB8;
            S32(g, 0x100) = vBC;
            S32(g, 0x104) = vC0;
            S32(g, 0x108) = vC4;
            U8(g, 0x10C) = vC8;
            S32(g, 0x110) = vCC;
            U8(g, 0x114) = vD0;
            U8(g, 0x115) = 0;
            S32(g, 0x118) = vD4;
            U8(g, 0x11C) = 0;
            fn_1_9550(S32(g, 0x164), (u8*)g + 0x94);
            fn_1_121C4(lbl_1_bss_4604);
        } else {
            void* b = PTR(lbl_1_bss_8904, 0);
            void* t = fn_1_4B37C(lbl_1_data_4248 + 0x840, 0, lbl_1_bss_8904);
            fn_1_27180(b, t, (u8*)g + 0x98);
        }
        fn_1_121C4(lbl_1_bss_4604);
        goto L_CC64;
    }
    if (fn_8003D81C(item, fn_1_4C084(lbl_1_data_4248 + 0x84C)) == 0) {
        u8* a = (u8*)lbl_1_bss_28B0;
        s32 buf[17];
        u8* p = (u8*)buf;
        S32(p, 0x00) = 0;
        S32(p, 0x04) = 0x1C;
        S32(p, 0x08) = 7;
        S32(p, 0x0C) = -1;
        S32(p, 0x10) = 0;
        S32(p, 0x14) = S32(a, 0xAC);
        S32(p, 0x18) = 0xA;
        S32(p, 0x1C) = 0xA;
        S32(p, 0x20) = 0xA;
        S32(p, 0x24) = 0;
        S32(p, 0x28) = 0;
        S32(p, 0x2C) = 0;
        U8(p, 0x30) = 1;
        S32(p, 0x34) = -1;
        U8(p, 0x38) = 0;
        U8(p, 0x39) = 0;
        S32(p, 0x3C) = 0;
        U8(p, 0x40) = 0;
        fn_1_27180(PTR(lbl_1_bss_8904, 0), 0x1C, buf);
        fn_1_121C4(lbl_1_bss_4604);
        goto L_CC64;
    }
    if (fn_8003D81C(item, fn_1_4C084(lbl_1_data_4248 + 0x854)) == 0) {
        fn_1_81790(lbl_1_bss_1ED2C);
        fn_1_121C4(lbl_1_bss_4604);
        fn_1_103B9C(lbl_1_bss_43CDC);
        fn_1_20A74(lbl_1_bss_7178);
    }
L_CC64:
    ;
}

// 0x3CC7C: leave the option screen.
extern "C" void fn_1_3CC7C(void) {
    void* c = lbl_1_bss_C50C;
    U8(c, 0x674) = 0;
    fn_1_20910(lbl_1_bss_7178, S32(c, 0x670));
    {
        void* g = lbl_1_bss_28B0;
        if (U8(g, 0x80) != 0) {
            fn_1_30618(lbl_1_bss_9A2C);
            return;
        }
    }
    U8(lbl_1_bss_4604, 0x2C) = 0;
    fn_1_13A54(lbl_1_bss_4AD4);
    fn_1_104860(lbl_1_bss_43CDC);
}

// 0x3CD24: confirm handler of the option table.
extern "C" void fn_1_3CD24(void) {
    void* item;
    s32 a;
    s32 b;

    fn_1_20910(lbl_1_bss_7178, S32(lbl_1_bss_C50C, 0x670));
    item = fn_1_4B4AC(lbl_1_data_4248 + 0x608, 0);
    if (fn_8003D81C(item, fn_1_4C084(lbl_1_data_4248 + 0x86C)) == 0) {
        void* g = lbl_1_bss_28B0;
        a = S32(g, 0x180);
        b = S32(g, 0x184);
        if (fn_1_80D80(lbl_1_bss_1ED2C, a, b)) {
            if (fn_1_811B8(lbl_1_bss_1ED2C)) {
                if (a == 0 && b != 0) {
                    fn_1_81790(lbl_1_bss_1ED2C);
                    fn_1_121C4(lbl_1_bss_4604);
                    fn_1_103B9C(lbl_1_bss_43CDC);
                    goto L_D058;
                }
                {
                    void* x = PTR(lbl_1_bss_8904, 0);
                    U8(lbl_1_bss_D271, 0) = 1;
                    if (x != 0) {
                        void* p = lbl_1_bss_27C0;
                        void* r = fn_1_81200(lbl_1_bss_1ED2C);
                        fn_1_27180(x, r, (u8*)p + 0x4C);
                        fn_1_121C4(lbl_1_bss_4604);
                        fn_1_103B9C(lbl_1_bss_43CDC);
                    }
                }
                goto L_D058;
            }
            fn_1_811DC(lbl_1_bss_1ED2C);
            {
                void* x = PTR(lbl_1_bss_8904, 0);
                if (x != 0) {
                    void* p = lbl_1_bss_27C0;
                    void* r = fn_1_81200(lbl_1_bss_1ED2C);
                    fn_1_27180(x, r, (u8*)p + 0x4C);
                    fn_1_121C4(lbl_1_bss_4604);
                    fn_1_103B9C(lbl_1_bss_43CDC);
                    goto L_D058;
                }
            }
        }
        if (a == 0 && b != 0) {
            fn_1_81790(lbl_1_bss_1ED2C);
            fn_1_121C4(lbl_1_bss_4604);
            fn_1_103B9C(lbl_1_bss_43CDC);
            goto L_D058;
        }
        S32(g, 0x64) = S32(lbl_1_data_4248, 0x860);
        fn_1_9550(S32(g, 0x6C), (u8*)g + 0x5C);
        U8(g, 0x260) = U8(lbl_1_data_4248, 0x864);
        fn_1_121C4(lbl_1_bss_4604);
        fn_1_103B9C(lbl_1_bss_43CDC);
        fn_1_4CC70(lbl_1_bss_12464, 4);
        goto L_D058;
    }
    if (fn_8003D81C(item, fn_1_4C084(lbl_1_data_4248 + 0x828)) == 0) {
        void* p = lbl_1_bss_27C0;
        S32(p, 0x128) = 0;
        fn_1_9550(S32(p, 0x130), (u8*)p + 0x120);
        goto L_D058;
    }
    {
        void* g = lbl_1_bss_28B0;
        if (U8(g, 0x80) == 0) {
            S32(g, 0x64) = S32(lbl_1_data_4248, 0x868);
            fn_1_9550(S32(g, 0x6C), (u8*)g + 0x5C);
            fn_1_121C4(lbl_1_bss_4604);
            fn_1_103B9C(lbl_1_bss_43CDC);
            fn_1_4CC70(lbl_1_bss_12464, 4);
        }
    }
L_D058:
    ;
}

// 0x3D070: option description text for (menu state, sub state).
extern "C" void fn_1_3D070(s32 unused, s32 a, s32 b) {
    s32 first = 0;
    s32 second = 0;
    (void)unused;
    switch (a) {
    case 0:
        first = 0x874;
        switch (b) {
        case 0:
            second = 0x880;
            break;
        case 1:
            second = 0x888;
            break;
        case 2:
            second = 0x894;
            break;
        case 3:
            second = 0x89C;
            break;
        case 4:
            second = 0x8A4;
            break;
        case 5:
            second = 0x8B0;
            break;
        case 6:
            second = 0x8BC;
            break;
        default:
            second = 0x894;
            break;
        }
        break;
    case 1:
        first = 0x77C;
        second = (b == 8) ? 0x8D0 : 0x8C8;
        break;
    case 2:
        first = 0x8D4;
        second = (b == 0xA) ? 0x8E4 : 0x8DC;
        break;
    case 3:
        first = 0x8E8;
        if (b == 0xA)
            second = 0x8E4;
        else if (b == 0xB)
            second = 0x8EC;
        else
            second = 0x8DC;
        break;
    case 4:
        first = 0x8FC;
        switch (b) {
        case 0xC:
            second = 0x904;
            break;
        case 0xD:
            second = 0x914;
            break;
        case 0xE:
            second = 0x92C;
            break;
        case 0xF:
            second = 0x938;
            break;
        case 0x10:
            second = 0x944;
            break;
        case 0x11:
            second = 0x920;
            break;
        default:
            second = 0x8DC;
            break;
        }
        break;
    case 5:
        first = 0x950;
        second = 0x958;
        break;
    case 6:
        first = 0x960;
        second = 0x958;
        break;
    case 7:
        first = 0x84C;
        second = 0x958;
        break;
    default:
        first = 0x970;
        second = 0x958;
        break;
    }
    fn_1_4B730(lbl_1_data_4248 + 0x978,
               fn_1_1A2B38(fn_1_4C084(lbl_1_data_4248 + first)));
    fn_1_4B730(lbl_1_data_4248 + 0x984,
               fn_1_1A2B38(fn_1_4C084(lbl_1_data_4248 + second)));
}
