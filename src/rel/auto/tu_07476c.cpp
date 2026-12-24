// main_rel unit .text 0x7476C-0x74A6C
// fn_1_7476C registers three named fields through fn_1_184068 (cf. fn_1_739CC).
// fn_1_747D8 is a timed state machine: action 0 (widget mode 0 with a float
// parameter) and action 1 (widget mode 2 with a 1000-tick countdown at +0xC).
//
// EQUIVALENT, not matching: same calls, offsets and transitions as retail;
// mwcc orders the branches differently.

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S8(p, off) (*(s8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))

extern "C" char lbl_1_data_E4A0[];
extern "C" float lbl_1_rodata_148D0;

extern "C" void fn_1_184068(void*, void*, s32);
extern "C" void fn_1_6C198(void*, s32, s8, s8, s32);
extern "C" s32 fn_1_6C2FC(void*, s32);
extern "C" void fn_1_6C3D0(void*, s32);
extern "C" void fn_1_6C5CC(void*, f32);
extern "C" void fn_1_6C620(void*, s32);

extern "C" s32 fn_1_7476C(s32 unused, void* self) {
    char* base = lbl_1_data_E4A0;
    fn_1_184068(self, base + 0x8, 0);
    fn_1_184068(self, base + 0x14, 1);
    fn_1_184068(self, base + 0x20, 2);
    return 1;
}

// Action 0: widget mode 0 with the 0x148D0 float parameter.
static void fn_747D8_action0(void* self, u8 flag) {
    s32 again;

    if (flag != 0) {
        S8(self, 0x1F) = -1;
        fn_1_6C3D0(self, 2);
        // retail passes an unused r4 to fn_1_6C5CC (it takes only self and a float)
        fn_1_6C5CC(self, lbl_1_rodata_148D0);
        fn_1_6C198(self, 0, S8(self, 0x20), S8(self, 0x21), 1);
        S32(self, 0x8) = fn_1_6C2FC(self, 0);
        S32(self, 0x10) = 0;
    }
    if (flag == 0) {
        again = 1;
        while (again) {
            again = 0;
            if (S8(self, 0x1F) == 0) {
                fn_1_6C198(self, 1, S8(self, 0x20), S8(self, 0x21), 1);
                S32(self, 0x8) = fn_1_6C2FC(self, 1);
                S32(self, 0x10) = 0;
                S8(self, 0x1F) = -1;
            } else if (S8(self, 0x1F) == -1) {
                if (S32(self, 0x8) <= 0) {
                    S8(self, 0x1F) = 0;
                    again = 1;
                }
            }
        }
    }
}

// Action 1: widget mode 2, countdown +0xC of 1000 ticks, then state 1 flags +0x1C.
static void fn_747D8_action1(void* self, u8 flag) {
    s32 again;

    if (flag != 0) {
        S8(self, 0x1F) = -1;
        fn_1_6C3D0(self, 2);
        fn_1_6C198(self, 1, S8(self, 0x20), S8(self, 0x21), 1);
        fn_1_6C620(self, 0x3E8);
        S32(self, 0x8) = fn_1_6C2FC(self, 1);
        S32(self, 0x10) = 0;
        S32(self, 0xC) = 0x3E8;
        S32(self, 0x14) = 0;
    }
    if (flag == 0) {
        again = 1;
        while (again) {
            again = 0;
            if (S8(self, 0x1F) == -1) {
                if (S32(self, 0xC) > 0) {
                    if (S32(self, 0x8) <= 0) {
                        S8(self, 0x1F) = 0;
                        again = 1;
                    }
                } else {
                    S8(self, 0x1F) = 1;
                    again = 1;
                }
            } else if (S8(self, 0x1F) == 0) {
                fn_1_6C198(self, 1, S8(self, 0x20), S8(self, 0x21), 1);
                S32(self, 0x8) = fn_1_6C2FC(self, 1);
                S32(self, 0x10) = 0;
                S8(self, 0x1F) = -1;
            } else if (S8(self, 0x1F) == 1) {
                U8(self, 0x1C) = 1;
            }
        }
    }
}

extern "C" s32 fn_1_747D8(s32 unused, void* self, u8 flag, s8 mode, s8 action) {
    (void)unused;
    (void)mode;
    if (action == 0) {
        fn_747D8_action0(self, flag);
        return 1;
    }
    if (action == 1) {
        fn_747D8_action1(self, flag);
        return 1;
    }
    return action == -1 ? 1 : 0;
}
