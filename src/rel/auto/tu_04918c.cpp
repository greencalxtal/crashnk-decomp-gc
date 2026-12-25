// main_rel unit .text 0x4918C-0x49818

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define NULL 0

// Menu widgets: the value is stored, then the widget is queued for refresh
// (fn_1_9550 is Queue16::push).
extern "C" void fn_1_9550(void* queue, void* item);

struct Toggle {
    u8 unk0[4];
    u8 on;       // 0x04
    u8 value;    // 0x05
    u8 unk6[2];
    void* queue;  // 0x08
    void set(u8 v) {
        value = v;
        fn_1_9550(queue, this);
    }
};

struct Number {
    u8 unk0[8];
    s32 value;    // 0x08
    s32 unkC;
    void* queue;  // 0x10
    void set(s32 v) {
        value = v;
        fn_1_9550(queue, this);
    }
};

#define AT(p, T, off) (*(T*)((u8*)(p) + (off)))

// Character-select / race setup state at lbl_1_bss_FA88.
struct SelectState {
    u8 unk0[0x519];
    u8 unk519;       // 0x519
    u8 unk51A[2];
    s32 slots[4];    // 0x51C
    u8 unk52C;
    u8 unk52D;       // 0x52D
    u8 unk52E;       // 0x52E
    u8 unk52F;       // 0x52F
    u8 unk530;       // 0x530
    u8 unk531[3];
    s32 unk534;      // 0x534
    s32 unk538;      // 0x538
    u32 unk53C;      // 0x53C
    u8 unk540;       // 0x540
    u8 unk541;       // 0x541
    u8 unk542[6];
    void* text[8];   // 0x548
    s32 unk568;      // 0x568
    u8 unk56C;       // 0x56C
    u8 unk56D;       // 0x56D
    u8 unk56E;       // 0x56E
};

extern "C" u8 lbl_1_bss_FA88[];
extern "C" u8 lbl_1_data_98D0[];

struct Racer {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual u8 active();  // 0x2C
};

extern "C" u8 lbl_1_data_9AE0[];
extern "C" u8 lbl_1_data_9AEC[];
extern "C" u8 lbl_1_data_9B3C[];
extern "C" u8 lbl_1_data_9B48[];
extern "C" u8 lbl_1_data_9B50[];
extern "C" s32 lbl_1_data_9C1C[];
extern "C" const f32 lbl_1_rodata_143D0;
extern "C" const f32 lbl_1_rodata_143D4;
extern "C" u8 lbl_1_bss_FFB6[];
extern "C" u8 lbl_1_bss_FFC8[];
extern "C" u8 lbl_1_bss_FFC9;
extern "C" u32 lbl_1_bss_FFCC;
extern "C" u8 lbl_1_bss_FFF5[];
extern "C" s32 lbl_1_bss_FFBC[];
extern "C" void* lbl_1_bss_43CDC[];
extern "C" void* lbl_1_bss_D26C[];
extern "C" u8* lbl_1_bss_84C0[];
extern "C" u8* lbl_1_bss_7178[];

extern "C" void fn_1_1039C8(void* mgr);
extern "C" s32 fn_1_1031B8(void* mgr, void* name, void* pos, s32 a, s32 b, f32 c, f32 d);
extern "C" void fn_1_103AC4(void* obj);
extern "C" void fn_1_104958(void* self);
extern "C" void fn_1_104A24(void* self);
extern "C" void fn_1_13A2DC(char* buf, s32 n, const char* fmt, ...);
extern "C" void fn_1_49ED0(void* a0, void* a1, void* a2, void* a3, void* a4, s32 a5);
extern "C" void fn_1_1B1A94(u32 mask);
extern "C" u32 fn_1_1B1AA0(void);
extern "C" void fn_1_1A3020(void);
extern "C" void fn_1_41748(void* obj);
extern "C" void fn_1_4B730(void* msg, void* str);
extern "C" void fn_1_4B8D4(void* msg, void* str);
extern "C" s32 fn_1_4B37C(void* msg, s32 a);
extern "C" void* fn_1_4B4AC(void* msg, s32 a);
extern "C" void* fn_1_4C084(void* msg);
extern "C" void fn_1_4BC60(void* msg, s32 a);
extern "C" void fn_1_4BE4C(void* a, void* b, s32 c);
extern "C" void fn_1_4BE9C(void* a, void* b, s32 c);
extern "C" s32 fn_8003D81C(void* a, void* b);
extern "C" void fn_1_25444(void* self, s32 index, u8 enable);
extern "C" Racer* fn_1_208DC(void* list, s32 index);
extern "C" void* fn_1_1C4D6C(void);
extern "C" void fn_1_1BBF64(void* obj);

extern "C" s32 fn_1_4918C(void) {
    if (lbl_1_bss_FFB6[0]) {
        char name[0x20];
        lbl_1_bss_FFB6[0] = 0;
        fn_1_1039C8(lbl_1_bss_43CDC[0]);
        fn_1_1031B8(lbl_1_bss_43CDC[0], lbl_1_data_9AE0, NULL, 0, 0, lbl_1_rodata_143D0,
                    lbl_1_rodata_143D4);
        fn_1_104958(lbl_1_bss_43CDC[0]);
        fn_1_13A2DC(name, 0x20, (const char*)lbl_1_data_9AEC, lbl_1_bss_FFBC[0] + 1);
        fn_1_49ED0(0, name, 0, 0, 0, -1);
    }
    return 1;
}

extern "C" s32 fn_1_49268(s32 arg) {
    u8* data = lbl_1_data_98D0;
    SelectState* state = (SelectState*)lbl_1_bss_FA88;
    if (state->unk52D) {
        state->unk52D = 0;
        state->unk56C = 0;
        fn_1_103AC4(lbl_1_bss_43CDC[0]);
        fn_1_104A24(lbl_1_bss_43CDC[0]);
        if (AT(data, s32, 0xC0) == 2) {
            fn_1_41748(lbl_1_bss_D26C[0]);
        } else {
            if (AT(data, s32, 0xC0) == 1) {
                fn_1_1B1A94(1 << state->unk534);
            } else {
                fn_1_1B1A94(state->unk53C);
            }
            if (!state->unk56E) {
                fn_1_1A3020();
            } else {
                fn_1_4B730(data + 0x180, state->text[0]);
                fn_1_4B730(data + 0x190, state->text[1]);
                fn_1_4B730(data + 0x1A0, state->text[2]);
                fn_1_4B730(data + 0x1B0, state->text[3]);
                fn_1_4B730(data + 0x1C0, state->text[4]);
                fn_1_4B730(data + 0x1D0, state->text[6]);
                fn_1_4B730(data + 0x1DC, state->text[7]);
                fn_1_4B8D4(data + 0x1EC, state->text[5]);
                fn_1_4BE4C(data + 0x174, data + 0x230, fn_1_4B37C(data + 0x1EC, 0));
                s32 value = state->unk568;
                lbl_1_data_9C1C[0] = value;
                if (value >= 0) {
                    fn_1_4BE9C(data + 0x174, data + 0x230, value);
                }
            }
        }
        if (AT(data, s32, 0xC0) != 0 && state->unk52F) {
            AT(lbl_1_bss_84C0[0], u8*, 4)[0x3C] = 0;
        }
        state->unk530 = 1;
    }
    state->unk56E = 0;
    return 1;
}

extern "C" s32 fn_1_49434(void) {
    SelectState* state = (SelectState*)lbl_1_bss_FA88;
    if (state->unk541) {
        state->unk541 = 0;
        return 1;
    }
    if (!state->unk519) {
        for (s32 i = 0; i < 4; i++) {
            state->slots[i] = 0;
        }
    }
    state->unk540 = 0;
    state->unk519 = 1;
    return 1;
}

extern "C" s32 fn_1_4949C(void) {
    SelectState* state = (SelectState*)lbl_1_bss_FA88;
    if (state->unk541) {
        return 1;
    }
    state->unk519 = state->unk540;
    return 1;
}

extern "C" s32 fn_1_494C8(void) {
    if (lbl_1_bss_FFC9) {
        return 1;
    }
    lbl_1_bss_FFC8[0] = 0;
    return 1;
}

extern "C" s32 fn_1_494F8(void) {
    if (lbl_1_bss_FFC9) {
        return 1;
    }
    lbl_1_bss_FFC8[0] = 1;
    return 1;
}

extern "C" s32 fn_1_49528(void) {
    u8* data = lbl_1_data_98D0;
    char name[8];
    if (lbl_1_bss_FFCC != 0) {
        return 0;
    }
    lbl_1_bss_FFCC = fn_1_1B1AA0();
    s32 count = fn_1_4B37C(data + 0x240, 0);
    fn_1_1B1A94(1 << (count - 1));
    fn_1_13A2DC(name, 8, (const char*)(data + 0x24C), count);
    fn_1_4B730(data + 0x254, fn_1_4C084(name));
    return 1;
}

extern "C" s32 fn_1_495D0(void) {
    u32 mask = lbl_1_bss_FFCC;
    if (mask == 0) {
        return 0;
    }
    fn_1_1B1A94(mask);
    lbl_1_bss_FFCC = 0;
    return 0;
}

extern "C" s32 fn_1_49620(void) {
    u8* data = lbl_1_data_98D0;
    s32 index = fn_1_4B37C(data + 0x240, 0) - 1;
    void* value = fn_1_4B4AC(data + 0x260, 0);
    u8 same = fn_8003D81C(fn_1_4C084(data + 0x25C), value) == 0;
    fn_1_25444(AT(lbl_1_bss_7178[0], void*, 0x71F4), index, !same);
    return 0;
}

extern "C" s32 fn_1_496B0(void) {
    s32 count = 0;
    for (s32 i = 0; i < 4; i++) {
        if (fn_1_208DC(lbl_1_bss_7178[0], i)->active()) {
            count++;
        }
    }
    fn_1_4BC60(lbl_1_data_9B3C, count > 1);
    return 1;
}

extern "C" s32 fn_1_49748(void) {
    lbl_1_bss_FFF5[0] = 1;
    return 1;
}

extern "C" s32 fn_1_49760(void) {
    SelectState* state = (SelectState*)lbl_1_bss_FA88;
    if (state->unk52D || state->unk56D) {
        state->unk56D = 0;
        return 1;
    }
    u8 ready = 1;
    for (s32 i = 0; i < 4; i++) {
        switch (state->slots[i]) {
        case 2:
        case 3:
            ready = 0;
            break;
        case 4:
            break;
        }
    }
    if (ready) {
        fn_1_4B730(lbl_1_data_9B48, fn_1_4C084(lbl_1_data_9B50));
        fn_1_1BBF64(fn_1_1C4D6C());
    }
    return 1;
}
