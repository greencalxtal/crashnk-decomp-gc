// main_rel unit .text 0x135E5C-0x1363D4
//
// fn_1_135E5C: per-frame state machine over lbl_1_bss_486C0 (state: +0x4C4 mode,
// +0x4CC budget, +0x4D0 phase, +0x4D4/+0x4D5 flags) and the string/object table
// lbl_1_data_188A0. The helpers fn_1_136128..fn_1_136394 pick the table entries
// from the mode word lbl_1_bss_48B88 (0, 1 or 2; other values select nothing).

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

extern "C" char lbl_1_bss_486C0[];
extern "C" char lbl_1_data_188A0[];
extern "C" char lbl_1_bss_84C0[];
extern "C" char lbl_1_bss_4FD8C[];
extern "C" char lbl_1_bss_7178[];
extern "C" char lbl_1_bss_1ED2C[];
extern "C" s32 lbl_1_bss_48B88;
extern "C" char lbl_1_bss_48B94[];
extern "C" char lbl_1_data_18A20[];
extern "C" char lbl_1_data_18A38[];
extern "C" char lbl_1_data_18AD0[];
extern "C" char lbl_1_data_18AE4[];

extern "C" void fn_1_23A28(void* p);
extern "C" void fn_1_23A54(void* p);
extern "C" void fn_1_23AC4(void* p);
extern "C" void fn_1_23AF0(void* p);
extern "C" s32 fn_1_23B28(void* p);
extern "C" s32 fn_1_23A60(void* p);
extern "C" void fn_1_49ED0(void* a0, void* a1, void* a2, void* a3, void* a4, s32 a5);
extern "C" void fn_1_4B730(void* msg, void* str);
extern "C" void fn_1_4B8D4(void* msg, s32 a);
extern "C" void* fn_1_4C084(void* msg);
extern "C" void fn_1_1A2E6C(void* a, s32 b);
extern "C" u8 fn_1_1A2EDC(u8 a, u8 b, u8 c);
extern "C" void fn_1_80114(void* sink, const char* text);

extern "C" void* fn_1_136254(void);
extern "C" void* fn_1_136294(void);
extern "C" void* fn_1_136394(void);
extern "C" void fn_1_13619C(void);
extern "C" u8 fn_1_1361F4(void);
extern "C" void fn_1_136128(void);

extern "C" void fn_1_135E5C(void) {
    char* st = lbl_1_bss_486C0;
    char* b = lbl_1_data_188A0;
    if (FLD(u8, st, 0x4D4) == 0)
        return;
    u8 r3 = fn_1_1361F4();
    s32 r29 = FLD(s32, st, 0x4C4);
    if (r29 == 0) {
        if (r3 != 0) {
            FLD(s32, st, 0x4C4) = 1;
            fn_1_13619C();
        } else {
            char* p = *(char**)lbl_1_bss_84C0;
            u32 v = FLD(u32, *(char**)(p + 0xC), 8);
            u32 cc = FLD(u32, st, 0x4CC);
            if (v > cc) {
                FLD(s32, st, 0x4C4) = 2;
                fn_1_13619C();
            } else {
                FLD(u32, st, 0x4CC) = cc - v;
            }
        }
    }
    s32 mode = FLD(s32, st, 0x4C4);
    if (r29 != mode) {
        FLD(s32, st, 0x4D0) = 0;
        return;
    }
    if (FLD(s32, st, 0x4D0) == 0) {
        char* g = *(char**)lbl_1_bss_4FD8C;
        if (FLD(s32, g, 4) != 0)
            return;
        if (mode == 0) {
            fn_1_4B730(b + 0xDC, fn_1_4C084(fn_1_136254()));
            fn_1_4B730(b + 0xEC, fn_1_4C084(b + 0xFC));
        } else if (mode == 1) {
            fn_1_4B730(b + 0xDC, fn_1_4C084(fn_1_136294()));
            fn_1_4B730(b + 0xEC, fn_1_4C084(b + 0x110));
        } else if (mode == 2) {
            fn_1_4B730(b + 0xDC, fn_1_4C084(fn_1_136394()));
            fn_1_4B730(b + 0xEC, fn_1_4C084(b + 0x110));
        }
        fn_1_4B730(b + 0x114, b + 0x124);
        fn_1_4B730(b + 0x128, b + 0x124);
        fn_1_4B730(b + 0x138, b + 0x124);
        fn_1_4B8D4(b + 0x148, 1);
        fn_1_4B730(b + 0x158, b + 0x164);
        fn_1_1A2E6C(b + 0x174, FLD(u8, st, 0x4D5));
        FLD(u8, st, 0x4D5) = 0;
        FLD(s32, st, 0x4D0) = 1;
    } else if (FLD(s32, st, 0x4D0) == 1) {
        if (mode == 0)
            fn_1_49ED0(0, fn_1_136254(), b + 0xFC, 0, 0, -1);
        else if (mode == 1)
            fn_1_49ED0(0, fn_1_136294(), b + 0x110, 0, 0, -1);
        else if (mode == 2)
            fn_1_49ED0(0, fn_1_136394(), b + 0x110, 0, 0, -1);
        FLD(s32, st, 0x4D0) = 2;
    }
}

extern "C" s32 fn_1_1360E4(void) {
    fn_1_1A2EDC(0, 1, 1);
    fn_1_13619C();
    lbl_1_bss_48B94[0] = 0;
    return 1;
}

extern "C" void fn_1_136128(void) {
    s32 r0 = FLD(s32, lbl_1_bss_486C0, 0x4C8);
    char* p = *(char**)lbl_1_bss_7178 + 4;
    FLD(s32, lbl_1_bss_486C0, 0x4C4) = 0;
    FLD(s32, lbl_1_bss_486C0, 0x4D0) = 0;
    FLD(u8, lbl_1_bss_486C0, 0x4D4) = 1;
    FLD(u8, lbl_1_bss_486C0, 0x4D5) = 1;
    if (r0 == 2)
        fn_1_23AC4(p);
    else if (r0 == 1)
        fn_1_23A28(p);
}

extern "C" void fn_1_13619C(void) {
    s32 r0 = lbl_1_bss_48B88;
    char* p = *(char**)lbl_1_bss_7178 + 4;
    if (r0 == 2)
        fn_1_23AF0(p);
    else if (r0 == 1)
        fn_1_23A54(p);
}

extern "C" u8 fn_1_1361F4(void) {
    s32 r0 = lbl_1_bss_48B88;
    char* p = *(char**)lbl_1_bss_7178 + 4;
    if (r0 == 2)
        return (u8)fn_1_23B28(p);
    if (r0 == 1)
        return (u8)fn_1_23A60(p);
    return 0;
}

extern "C" void* fn_1_136254(void) {
    s32 r0 = lbl_1_bss_48B88;
    if (r0 == 2)
        return lbl_1_data_18A38;
    if (r0 == 1)
        return lbl_1_data_18A20;
    return 0;
}

extern "C" void* fn_1_136294(void) {
    char* b = lbl_1_data_188A0;
    s32 r0 = lbl_1_bss_48B88;
    if (r0 == 2) {
        fn_1_80114(*(void**)lbl_1_bss_1ED2C, b + 0x1C0);
        fn_1_80114(*(void**)lbl_1_bss_1ED2C, b + 0x1CC);
        fn_1_80114(*(void**)lbl_1_bss_1ED2C, b + 0x1D8);
        fn_1_80114(*(void**)lbl_1_bss_1ED2C, b + 0x1E8);
        fn_1_80114(*(void**)lbl_1_bss_1ED2C, b + 0x1F4);
        fn_1_80114(*(void**)lbl_1_bss_1ED2C, b + 0x1FC);
        fn_1_80114(*(void**)lbl_1_bss_1ED2C, b + 0x204);
        fn_1_80114(*(void**)lbl_1_bss_1ED2C, b + 0x214);
        return b + 0x220;
    }
    if (r0 == 1)
        return b + 0x1AC;
    return 0;
}

extern "C" void* fn_1_136394(void) {
    s32 r0 = lbl_1_bss_48B88;
    if (r0 == 2)
        return lbl_1_data_18AE4;
    if (r0 == 1)
        return lbl_1_data_18AD0;
    return 0;
}
