// REL unit .text 0xE4AC0..0xE56D0 (HUD): race HUD container teardown and the
// text builder that fills the HUD strings from the race state.
// fn_1_E4AC0 releases the HUD children and clears the element table,
// fn_1_E4E48 builds the position/lap/time strings and queues two text
// elements, fn_1_E5424 parses the loaded HUD layout table,
// fn_1_E55A0/fn_1_E55F0 re-bind and refresh it.
// Every field offset, call argument and data symbol was read from the
// retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_0e4ac0.s).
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

typedef void (*VFn)(void*, s32);
typedef void (*VFn1)(void*);
typedef void* (*VFnR)(void*, s32);
#define VFN(o, slot) (*(VFn*)((u8*)(o) + (slot)))
#define VFN1(o, slot) (*(VFn1*)((u8*)(o) + (slot)))
#define VFNR(o, slot) (*(VFnR*)((u8*)(o) + (slot)))

extern "C" u8 lbl_1_data_127D0[];
extern "C" u8 lbl_1_data_12B28[];
extern "C" char lbl_1_data_132D8[];
extern "C" void* lbl_1_bss_730;
extern "C" void* lbl_1_bss_28B0;
extern "C" void* lbl_1_bss_950;
extern "C" s32 lbl_1_bss_3B46C;
extern "C" s32 lbl_1_bss_4A4EC;
extern "C" u8 lbl_1_bss_E78[];

#define STR(o) ((void*)(lbl_1_data_127D0 + (o)))

extern "C" void fn_1_135970(void* a, void* b, s32 c);
extern "C" s32 fn_1_136A10(s32 a, s32 b);
extern "C" void fn_1_179630(void*** a, s32 b);
extern "C" u32 fn_1_1796E8(void*** a);
extern "C" u32 fn_1_179734(void*** a);
extern "C" void fn_1_179B38(void*** a, s32 b, s32 c, void* d, s32 e);
extern "C" void fn_1_198818(u32 a, s32 b);
extern "C" void fn_1_6DD8(void* a, void* b, s32 c, s32 d, s32 e, void* f, s32 g, s32 h, s32 i);
extern "C" void*** fn_1_6EE4(void* a, void* name);
extern "C" void fn_1_E3794();
extern "C" void fn_1_E37C4();
extern "C" void fn_1_E4400(void* a);
extern "C" void fn_1_E4A50();
extern "C" void fn_1_E73F4(void*);
extern "C" void fn_1_E55F0(void* a);
extern "C" void fn_1_E7760(void* a);
extern "C" void fn_1_E96E8(void* out, s32 a, void* b);
extern "C" void fn_1_E9AF0(s32 a, void* b);
extern "C" void fn_1_E9D88(s32 a);
extern "C" void fn_80006E00(void* a);
extern "C" s32 fn_8003D81C(void* a, void* b);
extern "C" void fn_800590E4(void* p);
extern "C" u8 fn_8005A5AC(u32 a, s32 b);
extern "C" void sprintf(void* dst, void* fmt, ...);
extern "C" s32 strcmp(void* a, void* b);
extern "C" void strcpy(void* dst, void* src);

extern "C" void* fn_1_E4AC0(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        void* p;
        s32 i;
        B(arg0, 0xC) = 0;
        p = P(arg0, 0x338);
        VFN(P(p, 4), 0x8)(p, -1);
        VFN(P(P(p, 0), 0), 0x2C)(P(p, 0), (s32)p);
        REL(P(arg0, 0x494));
        P(arg0, 0x494) = 0;
        for (i = 0; i < 0x1A; i++)
            W(arg0, 0x33C + i * 4) = 0;
        for (i = 0; i < 0x14; i++) {
            W(arg0, 0x3A4 + i * 0xC) = 0;
            W(arg0, 0x3A8 + i * 0xC) = 0;
            W(arg0, 0x3AC + i * 0xC) = 0;
        }
        for (i = 0; i < S(arg0, 0x334); i++) {
            p = P(arg0, 0x14 + i * 4);
            VFN1(P(p, 4), 0x24)(p);
        }
        S(arg0, 0x334) = 0;
        fn_1_E4400(arg0);
        fn_1_E4A50();
        REL(P(arg0, 0x570));
        REL(P(arg0, 0x56C));
        REL(P(arg0, 0x568));
        REL(P(arg0, 0x564));
        REL(P(arg0, 0x560));
        REL(P(arg0, 0x55C));
        REL(P(arg0, 0x558));
        REL(P(arg0, 0x554));
        REL(P(arg0, 0x550));
        REL(P(arg0, 0x498));
        REL(P(arg0, 0x494));
        REL(P(arg0, 0x10));
        if (arg1 > 0)
            fn_80006E00(arg0);
    }
    return arg0;
}

extern "C" void fn_1_E4E48(void* arg0) {
    char text[0x14];
    char out[0x40];
    void* handle;
    void* mgr;
    s32 hud;
    void* root;

    root = lbl_1_bss_730;
    hud = S(root, 0x70);
    mgr = lbl_1_bss_28B0;
    fn_1_135970(P(arg0, 0x338), STR(0x8C0), hud);
    handle = 0;
    fn_1_E96E8(&handle, lbl_1_bss_3B46C, STR(0x8D4));
    if (handle != 0)
        HREF(handle) += 1;
    REL(P(arg0, 0x494));
    P(arg0, 0x494) = handle;
    REL(handle);
    fn_1_6DD8(P(lbl_1_bss_E78, 0), STR(0x8E8), fn_1_136A10(S(root, 0x54), 1), hud, hud,
              (void*)&fn_1_E37C4, 0, 0, 0);
    if (S(mgr, 0x4C) == 2)
        fn_1_E9AF0(lbl_1_bss_3B46C, STR(0x8F8));
    else if (S(mgr, 0x4C) > 2)
        fn_1_E9AF0(lbl_1_bss_3B46C, STR(0x910));

    switch (S(mgr, 0x180)) {
    case 0:
        switch (S(mgr, 0x184)) {
        case 0: strcpy(text, STR(0x928)); break;
        case 1: strcpy(text, STR(0x930)); break;
        case 2: strcpy(text, STR(0x93C)); break;
        case 3: strcpy(text, STR(0x944)); break;
        case 4: strcpy(text, STR(0x94C)); fn_1_E9D88(lbl_1_bss_3B46C); break;
        case 5: strcpy(text, STR(0x958)); break;
        case 6: strcpy(text, STR(0x964)); break;
        default: strcpy(text, STR(0x970)); break;
        }
        break;
    case 1:
        switch (S(mgr, 0x184)) {
        case 7: strcpy(text, STR(0x978)); break;
        case 8: strcpy(text, STR(0x984)); break;
        }
        break;
    case 2:
        if (S(mgr, 0x18C) != 0 || S(mgr, 0x4C) == 1)
            sprintf(text, STR(0x994), S(mgr, 0x4C));
        else
            sprintf(text, STR(0x9A0));
        break;
    case 3:
        if (S(mgr, 0x184) != 0xB)
            sprintf(text, STR(0x9B8), S(mgr, 0x4C));
        else
            sprintf(text, STR(0x9B0), S(mgr, 0x4C));
        break;
    case 4: {
        u8 paired = S(mgr, 0x18C) != 0;
        fn_1_E9D88(lbl_1_bss_3B46C);
        if (B(lbl_1_bss_950, 0x369) == 0) {
            switch (S(mgr, 0x184)) {
            case 12: sprintf(text, paired ? STR(0x9C0) : STR(0x9CC), S(mgr, 0x4C)); break;
            case 13: sprintf(text, paired ? STR(0x9DC) : STR(0x9EC), S(mgr, 0x4C)); break;
            case 14: sprintf(text, STR(0xA00), S(mgr, 0x4C)); break;
            case 15: sprintf(text, STR(0xA0C), S(mgr, 0x4C)); break;
            case 16: sprintf(text, STR(0xA00), S(mgr, 0x4C)); break;
            case 17: sprintf(text, paired ? STR(0xA18) : STR(0xA24), S(mgr, 0x4C)); break;
            }
        } else {
            switch (S(mgr, 0x184)) {
            case 12: sprintf(text, paired ? STR(0xA34) : STR(0xA40), S(mgr, 0x4C)); break;
            case 13: sprintf(text, paired ? STR(0xA50) : STR(0xA5C), S(mgr, 0x4C)); break;
            case 14: sprintf(text, STR(0xA00), S(mgr, 0x4C)); break;
            case 15: sprintf(text, STR(0xA6C), S(mgr, 0x4C)); break;
            case 16: sprintf(text, STR(0xA00), S(mgr, 0x4C)); break;
            case 17: sprintf(text, paired ? STR(0xA78) : STR(0xA84), S(mgr, 0x4C)); break;
            }
        }
        break;
    }
    case 5: strcpy(text, STR(0xA94)); break;
    case 6: strcpy(text, STR(0xA9C)); break;
    case 7: sprintf(text, STR(0xAA8), S(mgr, 0x4C)); break;
    default: strcpy(text, STR(0x970)); break;
    }
    if (B(lbl_1_bss_28B0, 0x8C) != 0)
        strcpy(text, STR(0xAB0));
    sprintf(out, STR(0xABC), STR(0xAC8), text);
    fn_1_6DD8(P(lbl_1_bss_E78, 0), out, fn_1_136A10(S(root, 0x54), 1), 0, 0,
              (void*)&fn_1_E3794, 0, 0, 0);
}

struct HudEntry {
    s32 unk0;
    s32 unk4;
    s32 unk8;
};

extern "C" void fn_1_E5424(void* arg0, void* path) {
    u8 field[0x14];
    u8 name[0x14];
    void*** list;
    void** item;
    HudEntry* found;
    s32 i;
    s32 j;

    list = fn_1_6EE4(P(lbl_1_bss_E78, 0), path);
    if (list == 0)
        return;
    if (fn_1_1796E8(list) < 1 || fn_1_179734(list) != 2) {
        fn_1_179630(list, -1);
        item = *list;
        VFN(P(item, 0), 0x2C)(item, (s32)list);
        return;
    }
    found = 0;
    for (i = 0; i < (s32)fn_1_1796E8(list); i++) {
        fn_1_179B38(list, i, 0, field, 0x14);
        if (field[0] == 0x5B) {
            fn_1_179B38(list, i, 1, name, 0x14);
            for (j = 0; j < 0x35; j++) {
                u32 key = W(lbl_1_data_12B28, j * 0xC);
                if (key == 0 || fn_8003D81C((void*)key, name) != 0)
                    continue;
                break;
            }
            if (j < 0x35) {
                if (found != 0)
                    found->unk8 = i - 1;
                found = (HudEntry*)(lbl_1_data_12B28 + j * 0xC);
                found->unk4 = i + 1;
            }
        }
    }
    if (found != 0)
        found->unk8 = i - 1;
    P(arg0, 4) = list;
    if (P(arg0, 8) != 0)
        fn_1_E55F0(arg0);
}

extern "C" void fn_1_E55A0(void* arg0, void* name) {
    P(arg0, 8) = fn_1_6EE4(P(lbl_1_bss_E78, 0), name);
    if (P(arg0, 4) != 0)
        fn_1_E55F0(arg0);
}

extern "C" void fn_1_E55F0(void* arg0) {
    void* handle;
    s32 i;
    s32 off;

    fn_1_E73F4(arg0);
    fn_1_E7760(arg0);
    if (B(arg0, 0x4A0) != 0) {
        handle = P(P(arg0, 0x550), 0x14);
        if (handle != 0 && fn_8005A5AC((u32)handle, lbl_1_bss_4A4EC) != 0) {
        } else {
            handle = 0;
        }
        fn_1_198818((u32)handle, 0);
        B(arg0, 0x4A0) = 0;
    }
    S(arg0, 0x590) = 0;
    off = 0;
    for (i = 0; i < S(arg0, 0x334); i++) {
        void* entry = P(arg0, 0x14 + off);
        if (strcmp((u8*)entry + 8, lbl_1_data_132D8) == 0)
            S(arg0, 0x590) = (s32)entry;
        off += 4;
    }
}
