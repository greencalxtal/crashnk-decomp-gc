// main_rel unit .text 0x81244-0x8195C (game progression and unlocks)
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls and stores as retail;
// struct fields go through byte offsets because the struct is not typed yet.

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

#define FIELD(T, p, off) (*(T*)((u8*)(p) + (off)))

extern u8 lbl_1_data_EA78[];
extern u8 lbl_1_data_EDA8[];
extern u8 lbl_1_data_EDB4[];
extern void* lbl_1_bss_28B0;
extern s32 lbl_1_bss_4604;
extern void* lbl_1_bss_8904;

struct Cmd81790 {
    s32 f00, f04, f08, f0C, f10, f14, f18, f1C, f20, f24, f28, f2C;
    u8 f30;
    s32 f34;
    u8 f38, f39;
    s32 f3C;
    u8 f40;
};

extern "C" {
s32 fn_8003D81C(void* a, void* b);
void fn_1_121C4(s32 obj);
void fn_1_27180(void* mgr, s32 id, struct Cmd81790* cmd, s32 a, s32 b, s32 c);
void fn_1_4B730(void* msg, void* str);
void fn_1_4B8D4(void* msg, s32 a);
void fn_1_831D8(void* a, void* b, s32 c);
void fn_1_84AC4(s32 a, s32 b);
void fn_1_84C18(s32 a);
void fn_1_85AC8(s32 a);
void fn_1_86038(s32 a);
void fn_1_868BC(s32 a);
void* memcpy(void* dst, const void* src, unsigned long n);
}

extern "C" void* fn_1_81244(u32 arg0) {
    switch (arg0) {
    case 0:
        return lbl_1_data_EA78 + 0x1C0;
    case 1:
        return lbl_1_data_EA78 + 0x1C4;
    case 2:
        return lbl_1_data_EA78 + 0x1CC;
    case 3:
        return lbl_1_data_EA78 + 0x1D0;
    case 4:
        return lbl_1_data_EA78 + 0x1D4;
    case 5:
        return lbl_1_data_EA78 + 0x1DC;
    case 6:
        return lbl_1_data_EA78 + 0x1E4;
    default:
        return 0;
    }
}

extern "C" s32 fn_1_812AC(void* arg0) {
    if (fn_8003D81C(arg0, lbl_1_data_EA78 + 0x1C0) == 0) {
        return 0;
    }
    if (fn_8003D81C(arg0, lbl_1_data_EA78 + 0x1C4) == 0) {
        return 1;
    }
    if (fn_8003D81C(arg0, lbl_1_data_EA78 + 0x1CC) == 0) {
        return 2;
    }
    if (fn_8003D81C(arg0, lbl_1_data_EA78 + 0x1D0) == 0) {
        return 3;
    }
    if (fn_8003D81C(arg0, lbl_1_data_EA78 + 0x1D4) == 0) {
        return 4;
    }
    if (fn_8003D81C(arg0, lbl_1_data_EA78 + 0x1DC) == 0) {
        return 5;
    }
    if (fn_8003D81C(arg0, lbl_1_data_EA78 + 0x1E4) == 0) {
        return 6;
    }
    return -1;
}

extern "C" void* fn_1_813A4(u32 arg0) {
    switch (arg0) {
    case 1:
        return lbl_1_data_EA78 + 0x1C4;
    case 2:
        return lbl_1_data_EA78 + 0x208;
    case 3:
        return lbl_1_data_EA78 + 0x20C;
    case 4:
        return lbl_1_data_EA78 + 0x21C;
    case 5:
        return lbl_1_data_EA78 + 0x228;
    case 6:
        return lbl_1_data_EA78 + 0x238;
    case 7:
        return lbl_1_data_EA78 + 0x244;
    case 8:
        return lbl_1_data_EA78 + 0x250;
    case 9:
        return lbl_1_data_EA78 + 0x25C;
    case 10:
        return lbl_1_data_EA78 + 0x26C;
    case 11:
        return lbl_1_data_EA78 + 0x27C;
    case 12:
        return lbl_1_data_EA78 + 0x288;
    case 13:
        return lbl_1_data_EA78 + 0x294;
    case 14:
        return lbl_1_data_EA78 + 0x29C;
    case 15:
        return lbl_1_data_EA78 + 0x2A8;
    default:
        return 0;
    }
}

extern "C" s32 fn_1_8144C(void* arg0) {
    if (fn_8003D81C(arg0, lbl_1_data_EA78 + 0x1C4) == 0) {
        return 1;
    }
    if (fn_8003D81C(arg0, lbl_1_data_EA78 + 0x208) == 0) {
        return 2;
    }
    if (fn_8003D81C(arg0, lbl_1_data_EA78 + 0x20C) == 0 || fn_8003D81C(arg0, lbl_1_data_EA78 + 0x1E4) == 0) {
        return 3;
    }
    if (fn_8003D81C(arg0, lbl_1_data_EA78 + 0x21C) == 0 || fn_8003D81C(arg0, lbl_1_data_EA78 + 0x2F4) == 0) {
        return 4;
    }
    if (fn_8003D81C(arg0, lbl_1_data_EA78 + 0x228) == 0 || fn_8003D81C(arg0, lbl_1_data_EA78 + 0x2FC) == 0) {
        return 5;
    }
    if (fn_8003D81C(arg0, lbl_1_data_EA78 + 0x238) == 0) {
        return 6;
    }
    if (fn_8003D81C(arg0, lbl_1_data_EA78 + 0x244) == 0) {
        return 7;
    }
    if (fn_8003D81C(arg0, lbl_1_data_EA78 + 0x250) == 0) {
        return 8;
    }
    if (fn_8003D81C(arg0, lbl_1_data_EA78 + 0x25C) == 0) {
        return 9;
    }
    if (fn_8003D81C(arg0, lbl_1_data_EA78 + 0x26C) == 0) {
        return 10;
    }
    if (fn_8003D81C(arg0, lbl_1_data_EA78 + 0x27C) == 0) {
        return 11;
    }
    if (fn_8003D81C(arg0, lbl_1_data_EA78 + 0x288) == 0) {
        return 12;
    }
    if (fn_8003D81C(arg0, lbl_1_data_EA78 + 0x294) == 0) {
        return 13;
    }
    if (fn_8003D81C(arg0, lbl_1_data_EA78 + 0x29C) == 0) {
        return 14;
    }
    if (fn_8003D81C(arg0, lbl_1_data_EA78 + 0x2A8) == 0) {
        return 15;
    }
    return 0;
}

extern "C" void fn_1_81660(void* arg0, u8 arg1) {
    if (arg1 != 0) {
        memcpy((u8*)arg0 + 0x68, (u8*)arg0 + 0xB8, 0x50);
        fn_1_4B730(lbl_1_data_EA78 + 0x304, (u8*)arg0 + 0x88);
        if (FIELD(s32, lbl_1_bss_28B0, 0x60) != 3) {
            fn_1_831D8(arg0, (u8*)arg0 + 0x88, 0);
            fn_1_4B730(lbl_1_data_EA78 + 0x310, (u8*)arg0 + 0x98);
            return;
        }
        fn_1_4B730(lbl_1_data_EA78 + 0x31C, (u8*)arg0 + 0x98);
        fn_1_4B8D4(lbl_1_data_EA78 + 0x328, FIELD(s32, arg0, 0xAC));
    }
}

// r3 is not read by retail: the argument arrives in r4
extern "C" s32 fn_1_8170C(s32 unused, s32 arg1) {
    u8 r5 = 1;
    u8 r6 = 1;
    u8 r7 = 1;
    u8 r0 = (u32)(arg1 - 0x11) <= 1U;

    if (r0 == 0 && arg1 != 0x10) {
        r7 = 0;
    }
    if (r7 == 0 && arg1 != 0xF) {
        r6 = 0;
    }
    if (r6 == 0 && arg1 != 0xE) {
        r5 = 0;
    }
    if (r5 == 0 && arg1 != 0x13) {
        return 0;
    }
    return 1;
}

extern "C" void fn_1_81790(void* arg0) {
    // 0x44-byte state block that fn_1_27180 copies
    Cmd81790 cmd;
    s32 id = FIELD(s32, arg0, 0xAC);

    cmd.f00 = 0;
    cmd.f04 = id;
    cmd.f08 = 0;
    cmd.f0C = 0;
    cmd.f10 = 0;
    cmd.f14 = 0;
    cmd.f18 = 0xA;
    cmd.f1C = 0xA;
    cmd.f20 = 0xA;
    cmd.f24 = 0;
    cmd.f28 = 0;
    cmd.f2C = 0;
    cmd.f30 = 1;
    cmd.f34 = -1;
    cmd.f38 = 0;
    cmd.f39 = 0;
    cmd.f3C = 0;
    cmd.f40 = 0;
    fn_1_27180(lbl_1_bss_8904, id, &cmd, 1, 0xA, 0);
    fn_1_121C4(lbl_1_bss_4604);
}

extern "C" void fn_1_8182C(void* arg0) {
    s32 i;
    s32 n;
    s32 count;
    void* list;

    fn_1_84C18(FIELD(s32, arg0, 0x8));
    fn_1_85AC8(FIELD(s32, arg0, 0x10));
    fn_1_86038(FIELD(s32, arg0, 0x18));
    fn_1_868BC(FIELD(s32, arg0, 0x14));

    FIELD(u8, arg0, 0x68) = 0;
    FIELD(u8, arg0, 0x98) = 0;
    FIELD(u8, arg0, 0x88) = 0;
    FIELD(s32, arg0, 0xAC) = 0xE;
    FIELD(s32, arg0, 0xA8) = -1;
    FIELD(u8, arg0, 0xB0) = 0;
    FIELD(u8, arg0, 0xB1) = 0;
    FIELD(u8, arg0, 0xB2) = 0;
    FIELD(u8, arg0, 0xB3) = 0;
    FIELD(u8, arg0, 0xB4) = 0;
    FIELD(u8, arg0, 0xB5) = 0;
    FIELD(s32, arg0, 0x60) = -1;
    FIELD(u8, arg0, 0x181) = 0;
    FIELD(u8, arg0, 0x182) = 0;
    FIELD(u8, arg0, 0x183) = 0;
    FIELD(u8, arg0, 0x184) = 0;
    FIELD(s32, arg0, 0x188) = 0;
    FIELD(s32, arg0, 0x18C) = -1;
    FIELD(s32, arg0, 0x190) = -1;
    FIELD(u8, arg0, 0x194) = 0;
    FIELD(u8, arg0, 0x195) = 0;
    FIELD(s32, arg0, 0x198) = 0;
    FIELD(s32, arg0, 0x19C) = 0;
    FIELD(u8, arg0, 0x1D4) = 0;
    FIELD(u8, arg0, 0x1F8) = 0;

    list = FIELD(void*, arg0, 0x34);
    count = FIELD(s32, list, 0xC);
    for (n = 0, i = 0; n < count; n++, i += 0x2C) {
        void* name = FIELD(void*, FIELD(void*, list, 0x8), i);
        if (fn_8003D81C(name, lbl_1_data_EDA8) == 0 || fn_8003D81C(name, lbl_1_data_EDB4) == 0) {
            fn_1_84AC4(FIELD(s32, arg0, 0x8), n);
        }
    }
}
