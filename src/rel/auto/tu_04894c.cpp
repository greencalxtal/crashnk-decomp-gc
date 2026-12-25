// main_rel unit .text 0x4894C-0x48A88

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

extern "C" u8* lbl_1_bss_28B0[];
extern "C" void* lbl_1_bss_7178;

extern "C" void* fn_1_20900(void* mgr, s32 index);
extern "C" void* fn_1_208DC(void* mgr, s32 index);

extern "C" void fn_1_4894C(s32 mode) {
    SelectState* state = (SelectState*)lbl_1_bss_FA88;
    u8* data = lbl_1_data_98D0;
    s32 i;

    AT(data, s32, 0xC0) = mode;
    state->unk519 = 0;
    AT(data, s32, 0xC4) = -1;
    for (i = 0; i < 4; i++) {
        state->slots[i] = 0;
    }
    if (AT(data, s32, 0xC0) != 0) {
        void* mgr = lbl_1_bss_7178;
        s32 count = AT(lbl_1_bss_28B0[0], s32, 0x4C);
        for (i = 0; i < count; i++) {
            void* racer = fn_1_20900(mgr, i);
            for (s32 j = 0; j < 4; j++) {
                if (fn_1_208DC(mgr, j) == racer) {
                    state->slots[j] = 1;
                    break;
                }
            }
        }
    } else if (AT(data, s32, 0xC8) != -1) {
        AT(data, s32, 0xC4) = AT(data, s32, 0xC8);
    }
    state->unk52D = 0;
    state->unk52E = 0;
    state->unk52F = 0;
    state->unk530 = 0;
    state->unk534 = 0;
    state->unk538 = 0;
    state->unk53C = 0;
    state->unk540 = 0;
    state->unk541 = 0;
    AT(data, s32, 0xC8) = -1;
    state->unk56C = 0;
    state->unk56D = 0;
    state->unk56E = 0;
}
