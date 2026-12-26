// REL unit .text 0x46FA4-0x479E0 (auto/tu_046fa4): the menu-state machine
// (fn_1_46FA4 dispatches on the state word at bss_950+8), its per-state
// record helpers (fn_1_47420, fn_1_4769C, fn_1_47710) and the list-row
// formatter fn_1_477E4. Offsets, calls and data read from the retail
// disassembly.
// EQUIVALENT, not matching: the big state dispatch is written as a switch
// over the same case set; the compare tree and register use differ.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define S(p, o) (*(s32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define B(p, o) (*(u8*)((u8*)(p) + (o)))

extern "C" {
    extern void* lbl_1_bss_4FD8C;
    extern void* lbl_1_bss_950;
    extern u32 lbl_1_bss_F7A0;
    extern u32 lbl_1_bss_F7A4;
    extern u8 lbl_1_bss_F130[];
    extern u8 lbl_1_bss_F7A8[];
    extern u8 lbl_1_bss_FA28[];
    extern u8 lbl_1_data_9210[];
    extern u8 lbl_1_data_95D8[];

    void fn_1_67EC(void* a);
    void fn_1_5BB8(void* a);
    void* fn_1_5B90(void* a, s32 b);
    s32 fn_1_AE5EC(s32 a);
    void fn_1_479E0(void* a, void* b);
    void* fn_1_9F9C(void* a, void* b);
    s32 fn_1_4B37C(void* a, s32 b);
    void fn_1_4B730(void* msg, void* str);
    void fn_1_4B8D4(void* msg, s32 a);
    void fn_1_4BE4C(void* a, void* b, s32 c);
    void fn_1_1A2E6C(void* a, s32 b);
    u8 fn_1_1A2EDC(u8 a, u8 b, u8 c);
    void fn_1_49ED0(void* a0, void* a1, void* a2, void* a3, void* a4, s32 a5);
    void fn_1_13A2DC(u8* buf, s32 n, u8* fmt, ...);
    void fn_1_4769C(s32 k);
    s32 fn_1_47420(s32 k);
}

extern "C" s32 fn_1_46FA4(void)
{
    u8* r31 = lbl_1_data_9210;
    u8* g = (u8*)lbl_1_bss_4FD8C;
    if (W(g, 4) != 0) {
        return 1;
    }
    u8* r30 = (u8*)lbl_1_bss_950;
    fn_1_67EC(r30);
    s32 st = S(r30, 8);
    if ((u32)st == lbl_1_bss_F7A0) {
        return 1;
    }
    lbl_1_bss_F7A0 = (u32)st;
    switch (st) {
    case 0x01: fn_1_49ED0(r31 + 0x1A8, r31 + 0x1C0, r31 + 0x1D4, 0, 0, -1); break;
    case 0x02: fn_1_4769C(0); break;
    case 0x03: fn_1_49ED0(r31 + 0x1A8, r31 + 0x1E8, r31 + 0x1D4, 0, 0, -1); break;
    case 0x04: fn_1_49ED0(r31 + 0x1A8, r31 + 0x200, r31 + 0x1D4, 0, 0, -1); break;
    case 0x05: {
        s32 k = fn_1_4B37C(r31 + 0x218, 0);
        if (k == 2) {
            S(r30, 0xC) = 5;
        } else if (k == 1) {
            S(r30, 0xC) = 4;
            fn_1_4B8D4(r31 + 0x218, 4);
        } else {
            fn_1_4769C(0);
        }
        break;
    }
    case 0x06: fn_1_49ED0(r31 + 0x1A8, r31 + 0x228, r31 + 0x240, 0, 0, -1); break;
    case 0x07: fn_1_49ED0(r31 + 0x1A8, r31 + 0x250, r31 + 0x1D4, 0, 0, -1); break;
    case 0x08: fn_1_49ED0(r31 + 0x1A8, r31 + 0x264, r31 + 0x1D4, 0, 0, -1); break;
    case 0x09: fn_1_49ED0(r31 + 0x1A8, r31 + 0x274, 0, 0, 0, -1); break;
    case 0x65: break;
    case 0x66: fn_1_49ED0(r31 + 0x1A8, r31 + 0x284, r31 + 0x240, 0, 0, -1); break;
    case 0x67: fn_1_49ED0(r31 + 0x1A8, r31 + 0x294, r31 + 0x240, 0, 0, -1); break;
    case 0x68: fn_1_49ED0(r31 + 0x1A8, r31 + 0x2A4, 0, 0, 0, -1); break;
    case 0x69: fn_1_49ED0(r31 + 0x1A8, r31 + 0x2B8, r31 + 0x240, 0, 0, -1); break;
    case 0x6A: fn_1_49ED0(r31 + 0x1A8, r31 + 0x2CC, r31 + 0x240, 0, 0, -1); break;
    case 0x6B: fn_1_49ED0(r31 + 0x1A8, r31 + 0x2DC, r31 + 0x2F4, r31 + 0x308, 0, -1); break;
    case 0x6C: fn_1_49ED0(r31 + 0x1A8, r31 + 0x318, r31 + 0x2F4, r31 + 0x308, 0, -1); break;
    case 0x6D: fn_1_49ED0(r31 + 0x1A8, r31 + 0x32C, r31 + 0x240, 0, 0, -1); break;
    case 0x6E: fn_1_49ED0(r31 + 0x1A8, r31 + 0x340, r31 + 0x240, 0, 0, -1); break;
    case 0x6F: fn_1_49ED0(r31 + 0x1A8, r31 + 0x354, r31 + 0x240, 0, 0, -1); break;
    case 0x70: fn_1_49ED0(r31 + 0x1A8, r31 + 0x364, r31 + 0x240, 0, 0, -1); break;
    case 0x71: fn_1_49ED0(r31 + 0x1A8, r31 + 0x378, r31 + 0x240, 0, 0, -1); break;
    case 0x72: fn_1_49ED0(r31 + 0x1A8, r31 + 0x388, r31 + 0x240, 0, 0, -1); break;
    case 0x73: fn_1_49ED0(r31 + 0x1A8, r31 + 0x3A0, r31 + 0x240, 0, 0, -1); break;
    case 0x74: fn_1_49ED0(r31 + 0x1A8, r31 + 0x3B4, r31 + 0x240, 0, 0, -1); break;
    default: break;
    }
    return 1;
}

extern "C" s32 fn_1_47420(s32 k)
{
    u8* obj = (u8*)lbl_1_bss_950;
    s32 st = (s32)lbl_1_bss_F7A0;
    switch (st) {
    case 0x05: case 0x09: case 0x65: case 0x68: break;
    case 0x01: S(obj, 0xC) = 3; break;
    case 0x03: S(obj, 0xC) = 3; break;
    case 0x04: S(obj, 0xC) = 3; break;
    case 0x06: S(obj, 0xC) = 1; break;
    case 0x07: S(obj, 0xC) = 3; break;
    case 0x08: S(obj, 0xC) = 3; break;
    case 0x66: S(obj, 0xC) = 1; fn_1_4769C(1); break;
    case 0x67: S(obj, 0xC) = 1; fn_1_4769C(1); break;
    case 0x69: S(obj, 0xC) = 1; fn_1_4769C(1); break;
    case 0x6A: S(obj, 0xC) = 1; fn_1_4769C(1); break;
    case 0x6B: S(obj, 0xC) = (k == 1) ? 1 : 2; if (k != 1) { fn_1_4769C(1); } break;
    case 0x6C: S(obj, 0xC) = (k == 1) ? 1 : 2; if (k != 1) { fn_1_4769C(1); } break;
    case 0x6D: S(obj, 0xC) = 1; fn_1_4769C(1); break;
    case 0x6E: S(obj, 0xC) = 1; fn_1_4769C(1); break;
    case 0x6F: S(obj, 0xC) = 1; fn_1_4769C(1); break;
    case 0x70: S(obj, 0xC) = 1; fn_1_4769C(1); break;
    case 0x71: S(obj, 0xC) = 1; fn_1_4769C(1); break;
    case 0x72: S(obj, 0xC) = 1; fn_1_4769C(1); break;
    case 0x73: S(obj, 0xC) = 1; fn_1_4769C(1); break;
    case 0x74: S(obj, 0xC) = 1; fn_1_4769C(1); break;
    }
    return 1;
}

extern "C" void fn_1_4769C(s32 k)
{
    u8* r31 = lbl_1_bss_F130;
    fn_1_1A2EDC(0, 0, 0);
    u8 b = (u8)k;
    fn_1_4B8D4(lbl_1_data_95D8, b != 0);
    W(r31, 0x94C) = 0;
    W(r31, 0x948) = 0;
    S(r31, 0x670) = -1;
}

extern "C" void fn_1_47710(void)
{
    u8* r31 = lbl_1_data_9210;
    if (fn_1_4B37C(r31 + 0x3D4, 0) == 0) {
        return;
    }
    u8* obj = (u8*)lbl_1_bss_950;
    u32 st = W(obj, 8);
    if (st == lbl_1_bss_F7A4) {
        return;
    }
    lbl_1_bss_F7A4 = st;
    if (st != 0x68 && st != 0x69) {
        return;
    }
    fn_1_4B730(r31 + 0x3E4, r31 + 0x3F4);
    fn_1_4B730(r31 + 0x3F8, r31 + 0x3F4);
    fn_1_4B730(r31 + 0x408, r31 + 0x3F4);
    fn_1_4B730(r31 + 0x418, r31 + 0x3F4);
    fn_1_4B730(r31 + 0x428, r31 + 0x3F4);
    fn_1_4B8D4(r31 + 0x438, 1);
    fn_1_4B730(r31 + 0x448, r31 + 0x3C8);
    fn_1_1A2E6C(r31 + 0x454, 0);
}

extern "C" s32 fn_1_477E4(void)
{
    u8* r31 = lbl_1_data_9210;
    u8* r27 = (u8*)lbl_1_bss_950;
    fn_1_5BB8(r27);
    s32 r28 = 0x14;
    if (S(r27, 0x360) < 0x14) {
        r28 = S(r27, 0x360);
    }
    u8* r29 = lbl_1_bss_F7A8;
    s32 r25 = 0;
    s32 r30 = 0;
    while (r25 < r28) {
        u8* r24 = (u8*)fn_1_5B90(r27, r25);
        u8 buf28[0x20];
        fn_1_13A2DC(buf28, 0x20, r31 + 0x460, (void*)(u32)r25);
        void* r9;
        if (B(r24, 0x25) != 0) {
            r9 = fn_1_9F9C(r31 + 0x470, r31 + 0x47C);
        } else {
            r9 = fn_1_9F9C(r31 + 0x470, r31 + 0x48C);
        }
        u8* r26 = r29 + r30;
        fn_1_13A2DC(r26, 0x20, r31 + 0x49C, r24, (void*)W(r24, 0x10), (void*)W(r24, 0x14), r9);
        fn_1_4B730(buf28, r26);
        r25 += 1;
        r30 += 0x20;
    }
    if (r28 == 0) {
        void* t = fn_1_9F9C(r31 + 0x470, r31 + 0x4BC);
        fn_1_4B730(r31 + 0x4AC, t);
        r28 = 1;
    }
    fn_1_4BE4C(r31 + 0x4D0, r31 + 0x4E4, r28);
    s32 idx = fn_1_4B37C(r31 + 0x4F4, 0);
    u8* r30p = (u8*)fn_1_5B90(r27, idx);
    if (r30p != 0) {
        u8 buf8[0x20];
        s32 v = fn_1_AE5EC(S(r30p, 0x20));
        fn_1_13A2DC(buf8, 0x20, r31 + 0x500, (void*)(u32)v);
        fn_1_479E0(P(r30p, 0x18), P(r30p, 0x1C));
        void* t = fn_1_9F9C(r31 + 0x470, buf8);
        fn_1_4B730(r31 + 0x50C, t);
        fn_1_4B730(r31 + 0x518, lbl_1_bss_FA28);
        fn_1_4B8D4(r31 + 0x528, B(r30p, 0x24) != 0);
    } else {
        void* t = fn_1_9F9C(r31 + 0x470, r31 + 0x534);
        fn_1_4B730(r31 + 0x50C, t);
        t = fn_1_9F9C(r31 + 0x470, r31 + 0x534);
        fn_1_4B730(r31 + 0x518, t);
    }
    return 1;
}
