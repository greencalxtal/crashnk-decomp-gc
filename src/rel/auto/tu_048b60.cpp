// main_rel unit .text 0x48B60-0x48BC4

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

extern "C" s32 lbl_1_bss_FFA4[];

extern "C" void fn_1_48B60(s32 slot) {
    lbl_1_bss_FFA4[slot] = 1;
}

// True when no slot is in state 3.
extern "C" u8 fn_1_48B78(void) {
    u8 found = 0;
    for (s32 i = 0; i < 4; i++) {
        switch (lbl_1_bss_FFA4[i]) {
        case 0:
        case 1:
        case 2:
            break;
        case 3:
            found = 1;
            break;
        }
    }
    return !found;
}
