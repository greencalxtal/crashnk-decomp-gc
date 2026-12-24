// main_rel unit .text 0x498C4-0x4A418
// Front-end menu table at lbl_1_data_9B60: fn_1_498C4 and fn_1_49A10..fn_1_49C70 dispatch
// the menu entries (fn_1_49DA0 is the arg-3 variant), fn_1_49ED0 fills the entry
// strings, fn_1_4A13C word-wraps a message into lbl_1_bss_104DC.
// Byte offsets into the table and every callee's argument list come from the retail asm.

typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define NULL 0

extern "C" u8 lbl_1_data_9B60[];
extern "C" u8 lbl_1_bss_104DC[];
extern "C" void* lbl_1_bss_28B0;

extern "C" void* fn_1_4B4AC(void* table, s32 a);
extern "C" void* fn_1_4C084(void* msg);
extern "C" s32 fn_8003D81C(void* a, void* b);
extern "C" void fn_1_4B730(void* msg, void* str);
extern "C" void fn_1_4B8D4(void* msg, s32 a);
extern "C" s32 fn_1_4B37C(void* msg, s32 a);
extern "C" void fn_1_4BE4C(void* a, void* b, s32 c);
extern "C" void fn_1_4BE9C(void* a, void* b, s32 c);
extern "C" void* fn_1_9F9C(void* a, void* b);
extern "C" void fn_1_47420(s32 a);
extern "C" void fn_1_4845C(s32 a);
extern "C" void fn_1_46490(s32 a);
extern "C" void fn_1_48624(s32 a);
extern "C" void fn_1_49268(s32 a);
extern "C" void fn_1_1360E4(s32 a);
extern "C" s32 fn_1_46FA4(void);
extern "C" s32 fn_1_48240(void);
extern "C" s32 fn_1_462CC(void);
extern "C" s32 fn_1_48534(void);
extern "C" s32 fn_1_4918C(void);
extern "C" void fn_1_135E54(void);
extern "C" s32 fn_1_F765C(void* a, u8* b);
extern "C" f32 fn_80147CD8(s32 a, void* b);
extern "C" f32 fn_80147D58(s32 a, s16* b, u8 c);
extern "C" void fn_1_13A3B0(char* dst, const char* src, s32 max, s32 n);
extern "C" void fn_1_13A40C(void* a, void* b, s32 c);
extern "C" u8* fn_1_4A13C(u8* arg0);
extern "C" void* strstr(const void* a, const void* b);
extern "C" u32 strlen(const u8* a);

// The menu dispatch shared by fn_1_49DA0 (arg 3), fn_1_49A10 (0), fn_1_49B40 (1), fn_1_49C70 (2):
// one string table row per entry, the arg is the state value passed to the handler.
static void dispatch_entry(s32 arg) {
    u8* temp_r30 = (u8*)fn_1_4B4AC(lbl_1_data_9B60 + 0x110, 0);
    if (fn_8003D81C(temp_r30, fn_1_4C084(lbl_1_data_9B60 + 0x11C)) == 0) {
        fn_1_47420(arg);
    } else if (fn_8003D81C(temp_r30, fn_1_4C084(lbl_1_data_9B60 + 0x12C)) == 0) {
        fn_1_4845C(arg);
    } else if (fn_8003D81C(temp_r30, fn_1_4C084(lbl_1_data_9B60 + 0x138)) == 0) {
        fn_1_46490(arg);
    } else if (fn_8003D81C(temp_r30, fn_1_4C084(lbl_1_data_9B60 + 0x148)) == 0) {
        fn_1_48624(arg);
    } else if (fn_8003D81C(temp_r30, fn_1_4C084(lbl_1_data_9B60 + 0x154)) == 0) {
        fn_1_49268(arg);
    } else if (fn_8003D81C(temp_r30, lbl_1_data_9B60 + 0x160) == 0) {
        fn_1_1360E4(arg);
    }
}

// 0x498C4: query variant of the dispatch; returns the handler's result, 0 if none matched.
extern "C" s32 fn_1_498C4(void) {
    s32 var_r30 = 0;
    u8* temp_r29 = (u8*)fn_1_4B4AC(lbl_1_data_9B60 + 0x110, 0);
    if (fn_8003D81C(temp_r29, fn_1_4C084(lbl_1_data_9B60 + 0x11C)) == 0) {
        var_r30 = fn_1_46FA4();
    } else if (fn_8003D81C(temp_r29, fn_1_4C084(lbl_1_data_9B60 + 0x12C)) == 0) {
        var_r30 = fn_1_48240();
    } else if (fn_8003D81C(temp_r29, fn_1_4C084(lbl_1_data_9B60 + 0x138)) == 0) {
        var_r30 = fn_1_462CC();
    } else if (fn_8003D81C(temp_r29, fn_1_4C084(lbl_1_data_9B60 + 0x148)) == 0) {
        var_r30 = fn_1_48534();
    } else if (fn_8003D81C(temp_r29, fn_1_4C084(lbl_1_data_9B60 + 0x154)) == 0) {
        var_r30 = fn_1_4918C();
    } else if (fn_8003D81C(temp_r29, lbl_1_data_9B60 + 0x160) == 0) {
        fn_1_135E54();
    }
    fn_1_4BE4C(lbl_1_data_9B60 + 0x170, lbl_1_data_9B60 + 0x17C, fn_1_4B37C(lbl_1_data_9B60 + 0x18C, 0));
    return var_r30;
}

extern "C" s32 fn_1_49A10(void) {
    dispatch_entry(0);
    return 1;
}

extern "C" s32 fn_1_49B40(void) {
    dispatch_entry(1);
    return 1;
}

extern "C" s32 fn_1_49C70(void) {
    dispatch_entry(2);
    return 1;
}

extern "C" s32 fn_1_49DA0(void) {
    dispatch_entry(3);
    return 1;
}

// 0x49ED0: fill the entry strings of the menu table from the six arguments.
extern "C" void fn_1_49ED0(void* arg0, void* arg1, void* arg2, void* arg3, void* arg4, s32 arg5) {
    u8* base = lbl_1_data_9B60;
    u8* var_r3;
    u8* var_r28;
    u8* temp_r29;

    *(s32*)(base + 0xBC) = arg5;
    if (arg0 != NULL) {
        var_r3 = (u8*)fn_1_9F9C(base + 0x19C, arg0);
    } else {
        var_r3 = base + 0x1A8;
    }
    fn_1_4B730(base + 0x1AC, var_r3);
    if (arg1 != NULL) {
        var_r28 = (u8*)fn_1_9F9C(base + 0x19C, arg1);
    } else {
        var_r28 = base + 0x1A8;
    }
    temp_r29 = (u8*)fn_1_4C084(base + 0x138);
    if (fn_8003D81C(fn_1_4B4AC(base + 0x110, 0), temp_r29) == 0) {
        var_r28 = (u8*)fn_1_4A13C(var_r28);
    }
    fn_1_4B730(base + 0x1BC, var_r28);
    if (arg2 != NULL && arg3 != NULL && arg4 != NULL) {
        fn_1_4B730(base + 0x1CC, fn_1_9F9C(base + 0x19C, arg2));
        fn_1_4B730(base + 0x1DC, fn_1_9F9C(base + 0x19C, arg3));
        fn_1_4B730(base + 0x1EC, fn_1_9F9C(base + 0x19C, arg4));
        fn_1_4B8D4(base + 0x18C, 3);
        fn_1_4B730(base + 0x1FC, fn_1_4C084(base + 0x20C));
    } else if (arg2 != NULL && arg3 != NULL) {
        fn_1_4B730(base + 0x1CC, fn_1_9F9C(base + 0x19C, arg2));
        fn_1_4B730(base + 0x1DC, fn_1_9F9C(base + 0x19C, arg3));
        fn_1_4B8D4(base + 0x18C, 2);
        fn_1_4B730(base + 0x1FC, fn_1_4C084(base + 0x20C));
    } else if (arg2 != NULL) {
        fn_1_4B730(base + 0x1CC, fn_1_9F9C(base + 0x19C, arg2));
        fn_1_4B8D4(base + 0x18C, 1);
        fn_1_4B730(base + 0x1FC, fn_1_4C084(base + 0x20C));
    } else {
        fn_1_4B730(base + 0x1CC, fn_1_9F9C(base + 0x19C, base + 0x210));
        fn_1_4B8D4(base + 0x18C, 1);
        fn_1_4B730(base + 0x1FC, fn_1_4C084(base + 0x218));
    }
    fn_1_4BE4C(base + 0x170, base + 0x17C, fn_1_4B37C(base + 0x18C, 0));
    if (arg5 >= 0) {
        fn_1_4BE9C(base + 0x170, base + 0x17C, arg5);
    }
}

// 0x4A13C: word-wrap the message at arg0 into lbl_1_bss_104DC, one line per 0x1FF bytes at most.
// Spaces, newlines and "\n" escapes end a line; "<key>" tokens expand through fn_1_4B4AC.
extern "C" u8* fn_1_4A13C(u8* arg0) {
    u8* r28 = arg0;
    s32 n = 0;
    u8* r29 = NULL;
    char spC[0x40];
    s16 pair[2];
    s32 metric;
    f32 f29, f30, f31;

    if (r28 == NULL) {
        lbl_1_bss_104DC[0] = 0;
        return lbl_1_bss_104DC;
    }
    while (*r28 != 0 && n < 0x1FF) {
        if ((s8)*r28 == 0x3C) {
            u8* end = (u8*)strstr(r28 + 1, lbl_1_data_9B60 + 0x21C);
            fn_1_13A3B0(spC, (const char*)(r28 + 1), (s32)(end - (r28 + 1)) + 1, 0x40);
            r28 = end + 1;
            void* text = fn_1_4B4AC(spC, 0);
            if (text != NULL) {
                lbl_1_bss_104DC[n] = 0;
                fn_1_13A40C(lbl_1_bss_104DC, text, 0x200);
                n = (s32)strlen(lbl_1_bss_104DC);
            }
        } else {
            lbl_1_bss_104DC[n] = *r28;
            r28 += 1;
            n += 1;
        }
    }
    lbl_1_bss_104DC[n] = 0;
    f31 = 0.0f;
    f30 = f31;
    metric = fn_1_F765C(lbl_1_data_9B60 + 0x220, lbl_1_bss_104DC);
    r28 = lbl_1_bss_104DC;
    r29 = NULL;
    if (*(s32*)((u8*)lbl_1_bss_28B0 + 0x60) == 3) {
        f29 = 520.0f;
    } else {
        f29 = 400.0f;
    }
    while (*r28 != 0) {
        s8 c = (s8)*r28;
        if (c == 0x20) {
            if (f31 > f29) {
                if (r29 != NULL) {
                    *r29 = 0xA;
                    r29 = r28;
                    f31 -= f30 - fn_80147CD8(metric, lbl_1_data_9B60 + 0x228);
                    f30 = f31;
                } else {
                    f31 = 0.0f;
                    r29 = NULL;
                    *r28 = 0xA;
                    f30 = 0.0f;
                }
            } else {
                f30 = f31;
                r29 = r28;
                f31 += fn_80147CD8(metric, lbl_1_data_9B60 + 0x228);
            }
        } else if (c == 0xA) {
            if (r29 != NULL && f31 > f29) {
                *r29 = 0xA;
            }
            r29 = NULL;
            f31 = 0.0f;
            f30 = 0.0f;
        } else if (c == 0x5C && r28[1] == 0x6E) {
            if (r29 != NULL && f31 > f29) {
                *r29 = 0xA;
            }
            r29 = NULL;
            f31 = 0.0f;
            r28 += 1;
            f30 = 0.0f;
        } else {
            pair[0] = (s16)*r28;
            pair[1] = 0;
            f31 += fn_80147D58(metric, pair, *r28);
        }
        r28 += 1;
    }
    if (r29 != NULL && f31 > f29) {
        *r29 = 0xA;
    }
    return lbl_1_bss_104DC;
}
