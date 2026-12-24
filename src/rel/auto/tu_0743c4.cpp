// main_rel unit .text 0x743C4-0x74630
// fn_1_743C4 registers three named fields through fn_1_184068 (cf. fn_1_739CC).
// fn_1_74430 is the same timed state machine as fn_1_74128 with widget modes
// 0 and 2, plus a second action (1) that sets state 1 and flag +0x1C.
//
// EQUIVALENT, not matching: same calls, offsets and transitions as retail;
// mwcc orders the branches differently.

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S8(p, off) (*(s8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))

extern "C" char lbl_1_data_E468[];

extern "C" void fn_1_184068(void*, void*, s32);
extern "C" void fn_1_6C198(void*, s32, s8, s8, s32);
extern "C" s32 fn_1_6C2FC(void*, s32);
extern "C" void fn_1_6C3D0(void*, s32);

extern "C" s32 fn_1_743C4(s32 unused, void* self) {
    char* base = lbl_1_data_E468;
    fn_1_184068(self, base + 0x8, 1);
    fn_1_184068(self, base + 0x10, 2);
    fn_1_184068(self, base + 0x18, 0);
    return 1;
}

// Action 0: flag != 0 starts the widget, flag == 0 runs the state machine.
static void fn_74430_action0(void* self, u8 flag) {
    s32 again;

    if (flag != 0) {
        S8(self, 0x1F) = -1;
        fn_1_6C3D0(self, 0);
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
                U8(self, 0x1C) = 1;
            } else if (S8(self, 0x1F) == -1) {
                if (S32(self, 0x8) <= 0) {
                    S8(self, 0x1F) = 0;
                    again = 1;
                }
            }
        }
    }
}

// Action 1: state 0 advances to state 1, state 1 sets flag +0x1C.
static void fn_74430_action1(void* self, u8 flag) {
    s32 again;

    if (flag != 0) {
        S8(self, 0x1F) = -1;
        fn_1_6C3D0(self, 2);
        fn_1_6C198(self, 2, S8(self, 0x20), S8(self, 0x21), 1);
        S32(self, 0x8) = fn_1_6C2FC(self, 2);
        S32(self, 0x10) = 0;
    }
    if (flag == 0) {
        again = 1;
        while (again) {
            again = 0;
            if (S8(self, 0x1F) == 0) {
                S8(self, 0x1F) = 1;
            } else if (S8(self, 0x1F) == 1) {
                U8(self, 0x1C) = 1;
            } else if (S8(self, 0x1F) == -1) {
                if (S32(self, 0x8) <= 0) {
                    S8(self, 0x1F) = 0;
                    again = 1;
                }
            }
        }
    }
}

extern "C" s32 fn_1_74430(s32 unused, void* self, u8 flag, s8 mode, s8 action) {
    (void)unused;
    (void)mode;
    if (action == 0) {
        fn_74430_action0(self, flag);
        return 1;
    }
    if (action == 1) {
        fn_74430_action1(self, flag);
        return 1;
    }
    return action == -1 ? 1 : 0;
}
