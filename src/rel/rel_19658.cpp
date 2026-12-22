// REL unit .text 0x19658..0x19824 (Camera): view selection from the pad.
//
// fn_1_19658 rebuilds the view index (bit 2: 0x135, bit 1: 0x134, bit 0: the
// per-player toggle) and hands the matching parameter block to the camera
// through its vtable slot 0x14.
// Names are local placeholders: only offsets, constants and calls are verified.

typedef unsigned char u8;
typedef int s32;
typedef float f32;

#define AT(T, p, o) (*(T*)((char*)(p) + (o)))

struct Pair {
    s32 a, b;
};

struct ViewTable {
    u8 pad00[0x30];
    u8 toggled[0x38];
    u8 dirty; // 0x68
};

typedef f32 (*AxisFn)(void*, s32);
typedef Pair (*ButtonFn)(void*, s32);
typedef void (*SetParamsFn)(void*, void*);

extern "C" {
extern void* lbl_1_bss_7178;
extern ViewTable* lbl_1_bss_1E11C;
extern char* lbl_1_bss_28B0;
extern void* lbl_1_bss_4AD4;
extern const f32 lbl_1_rodata_13E30; // 0.5

void* fn_1_20900(void* pads, s32 player);
void* fn_1_13EA0(void* cameras);
void* fn_1_150A8(void* owner, s32 a, s32 index);
}

static inline void setToggled(ViewTable* table, s32 player, u8 value) {
    if (value != table->toggled[player]) {
        table->dirty = 1;
    }
    table->toggled[player] = value;
}

static inline s32 viewIndex(void* self, u8 toggled) {
    return (AT(u8, self, 0x135) ? 4 : 0) + (AT(u8, self, 0x134) ? 2 : 0) + (toggled ? 1 : 0);
}

extern "C" void fn_1_19658(void* self) {
    void* pad = fn_1_20900(lbl_1_bss_7178, AT(s32, self, 8));
    ViewTable* table = lbl_1_bss_1E11C;
    u8 toggled = table->toggled[AT(s32, self, 8)];
    s32 oldIndex = viewIndex(self, toggled);
    u8 current = toggled;

    AT(bool, self, 0x135) = AT(s32, lbl_1_bss_28B0, 0x4C) == 2;
    AT(u8, self, 0x134) = AT(AxisFn, AT(char*, pad, 0), 0x30)(pad, 0x1E) > lbl_1_rodata_13E30;

    Pair button = AT(ButtonFn, AT(char*, pad, 0), 0x34)(pad, 0x1D);
    if (button.a > 0) {
        current = !toggled;
        setToggled(table, AT(s32, self, 8), current);
    }

    s32 index = viewIndex(self, current);
    if (oldIndex != index || AT(void*, self, 0xC) == 0) {
        void* params = fn_1_150A8(fn_1_13EA0(lbl_1_bss_4AD4), 1, index);
        AT(SetParamsFn, AT(char*, self, 4), 0x14)(self, params);
    }
}
