// REL unit .text 0x10AE50..0x10B3B4 (HUD: speedometer, minimap, loading):
// fn_1_10AE50 formats the HUD banner text for the current race mode and
// builds its drawable (two fn_1_13A2DC strings, a fn_800DE390 object, the
// M44 from fn_800A66FC/fn_800A6E80 and fn_1_1E4830).
// Every field offset, call argument and data symbol was read from the
// retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_10ad5c.s); engine
// callees use the signatures of their decompiled units (rel_1e4830.cpp,
// igA_800A66FC.cpp).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, offsets, virtual
// slots and data references; only register allocation and scheduling differ.

typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define S(p, o) (*(s32*)((u8*)(p) + (o)))
#define F(p, o) (*(f32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define B(p, o) (*(u8*)((u8*)(p) + (o)))
#define HREF(o) (*(s32*)((u8*)(o) + 4))
#define REL(o) do { if (o) { HREF(o) -= 1; if (!(HREF(o) & 0x7FFFFF)) fn_800590E4(o); } } while (0)
#define VT(o, slot) (*(void**)((u8*)(o) + (slot)))

extern "C" u8 lbl_1_bss_28B0[];
extern "C" u8 lbl_1_bss_4604[];
extern "C" u8 lbl_1_bss_950[];
extern "C" u8 lbl_1_data_162D8[];
extern "C" u8 lbl_1_rodata_15EE0[];
extern "C" f32 lbl_1_rodata_15F3C;
extern "C" f32 lbl_1_rodata_15F40;

extern "C" void fn_800590E4(void* p);
extern "C" void* fn_800DE390(s32 a);
extern "C" void** fn_800E02FC();
extern "C" void fn_800A66FC(void* m);
extern "C" void fn_800A6E80(void* m, f32* v);
extern "C" s32 fn_80147C6C(void* a, void* b, s32 c, s32 d);
extern "C" void fn_1_13A2DC(void* dst, void* size, void* fmt, ...);
extern "C" void fn_1_13A368(void* dst, void* fmt, s32 n);
extern "C" s32 fn_1_9F9C(void* a, void* b);
extern "C" s32 fn_1_AE5EC(s32 a);
extern "C" u8* fn_1_AE730(s32 a);
extern "C" u8* fn_1_AE760(s32 a);
extern "C" s32 fn_1_10D364(u8* a, void* b, s32 c);
extern "C" s32 fn_1_10D420(u8* a, void* b, s32 c);
extern "C" s32 fn_1_10D4D0(u8* a, void* b, s32 c);
extern "C" void fn_1_1E4830(void* self, void* font, void* text, u32 colorA, u32 colorB, void* mode);

extern "C" void fn_1_10AE50(void* arg0, u8* arg1, s32 arg2, void* arg3) {
    u8 text[0x100];
    u8 sub[0x80];
    u8 head[0x20];
    void* created;
    s32 mode;
    s32 subMode;
    s32 unk17c;
    u8* strBase;
    u8 colored;
    u8* str;

    if (B(lbl_1_bss_950, 0x369) != 0) {
        mode = S(lbl_1_bss_28B0, 0x180);
        subMode = S(lbl_1_bss_28B0, 0x184);
        unk17c = S(lbl_1_bss_28B0, 0x17C);
        if (B(lbl_1_bss_28B0, 0x260) == 0) {
            strBase = lbl_1_data_162D8 + 0xE4;
            colored = 0;
        } else if (S(lbl_1_bss_28B0, 0x60) == 9) {
            strBase = lbl_1_data_162D8 + 0x10C;
            if (S(lbl_1_bss_950, 0x10) == 3)
                strBase = lbl_1_data_162D8 + 0xF8;
            colored = 0;
        } else if (B(lbl_1_bss_28B0, 0x8C) != 0) {
            strBase = lbl_1_data_162D8 + 0x124;
            colored = 1;
        } else if (mode == 7) {
            strBase = lbl_1_data_162D8 + 0x13C;
            colored = 0;
        } else {
            strBase = lbl_1_data_162D8 + 0x150;
            colored = 1;
        }
        fn_1_13A2DC(head, (void*)0x20, lbl_1_data_162D8 + 0x160, fn_1_AE5EC(unk17c));
        sub[0] = 0;
        if (mode == 4) {
            switch (subMode) {
            case 12: {
                s32 a = fn_1_10D364(arg1, sub + 0x20, 0x20);
                fn_1_13A2DC(sub, (void*)0x80, lbl_1_data_162D8 + 0x16C,
                            (void*)fn_1_10D4D0(arg1, sub + 0x60, 0x20), a);
                break;
            }
            case 13: {
                s32 a = fn_1_10D364(arg1, sub + 0x20, 0x20);
                fn_1_13A2DC(sub, (void*)0x80, lbl_1_data_162D8 + 0x16C,
                            (void*)fn_1_10D420(arg1, sub + 0x40, 0x20), a);
                break;
            }
            case 17: {
                s32 a = fn_1_10D364(arg1, sub + 0x20, 0x20);
                fn_1_13A2DC(sub, (void*)0x80, lbl_1_data_162D8 + 0x16C,
                            (void*)fn_1_10D420(arg1, sub + 0x40, 0x20), a);
                break;
            }
            case 15: {
                s32 a = fn_1_10D364(arg1, sub + 0x20, 0x20);
                s32 b = fn_1_10D420(arg1, sub + 0x40, 0x20);
                fn_1_13A2DC(sub, (void*)0x80, lbl_1_data_162D8 + 0x174,
                            (void*)fn_1_10D4D0(arg1, sub + 0x60, 0x20), b, a);
                break;
            }
            case 14: {
                s32 a = fn_1_10D364(arg1, sub + 0x20, 0x20);
                fn_1_13A2DC(sub, (void*)0x80, lbl_1_data_162D8 + 0x16C,
                            (void*)fn_1_10D420(arg1, sub + 0x40, 0x20), a);
                break;
            }
            case 16: {
                s32 a = fn_1_10D364(arg1, sub + 0x20, 0x20);
                s32 b = fn_1_10D420(arg1, sub + 0x40, 0x20);
                fn_1_13A2DC(sub, (void*)0x80, lbl_1_data_162D8 + 0x174,
                            (void*)fn_1_10D4D0(arg1, sub + 0x60, 0x20), b, a);
                break;
            }
            }
        }
        if (colored != 0) {
            s32 a = fn_1_9F9C(lbl_1_data_162D8 + 0xC4, fn_1_AE760(subMode));
            s32 b = fn_1_9F9C(lbl_1_data_162D8 + 0xC4, fn_1_AE730(mode));
            s32 c = fn_1_9F9C(lbl_1_data_162D8 + 0xC4, head);
            fn_1_13A2DC(text, (void*)0x100, lbl_1_data_162D8 + 0x180,
                        (void*)fn_1_9F9C(lbl_1_data_162D8 + 0xC4, strBase),
                        (void*)c, (void*)b, (void*)a, sub);
        } else {
            fn_1_13A2DC(text, (void*)0x100, lbl_1_data_162D8 + 0x190,
                        (void*)fn_1_9F9C(lbl_1_data_162D8 + 0xC4, strBase));
        }
        if ((s8)text[0] == 0) {
            P(arg0, 0) = 0;
        } else {
            s32 flags = 0;
            s32 a;
            s32 b;
            s32 width;
            u8 m44[0x40];
            f32 v[3];

            flags = 1;
            a = 1 | 4;
            b = a & 0xFFF0FFFF;
            flags = a;
            flags = b;
            flags = b | 0x10000;
            width = fn_80147C6C(arg3, text, b, a) * 3;
            created = fn_800DE390(arg2);
            ((void (*)(void*, s32*, s32, s32, void*))VT(P(created, 0), 0x54))(created, &flags, width, 0, fn_800E02FC());
            v[0] = F(lbl_1_rodata_15EE0, 0x30);
            v[1] = 0.5f * (F(lbl_1_rodata_15EE0, 0x24) + (f32)S(lbl_1_bss_4604, 0x38))
                   - F(lbl_1_rodata_15EE0, 0x34);
            v[2] = lbl_1_rodata_15F3C;
            fn_800A66FC(m44);
            fn_800A6E80(m44, v);
            fn_1_1E4830(arg3, created, text, S(lbl_1_rodata_15EE0, 0x38),
                        S(lbl_1_rodata_15EE0, 0x3C), m44);
            P(arg0, 0) = created;
            if (P(arg0, 0) != 0)
                HREF(P(arg0, 0)) += 1;
            REL(created);
        }
    } else {
        P(arg0, 0) = 0;
    }
}
