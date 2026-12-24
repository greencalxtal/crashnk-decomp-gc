// main_rel unit .text 0x74BFC-0x74DB8
// fn_1_74BFC: action 0 runs a timed state machine over self+0x1F (state),
// self+0x8 (countdown) with widget modes 0 and 2; action 1 starts mode 1 and,
// when not starting, calls fn_1_6C054 with the float at self+0x18 while the
// state is -1. Actions other than 0, 1 and -1 return 0.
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
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))

extern "C" void fn_1_6C054(void*, f32);
extern "C" void fn_1_6C198(void*, s32, s8, s8, s32);
extern "C" s32 fn_1_6C2FC(void*, s32);
extern "C" void fn_1_6C3D0(void*, s32);

// Action 0: flag != 0 starts widget mode 2, flag == 0 runs the state machine.
static void fn_74BFC_action0(void* self, u8 flag) {
    s32 again;

    if (flag != 0) {
        S8(self, 0x1F) = -1;
        fn_1_6C3D0(self, 2);
        fn_1_6C198(self, 0, S8(self, 0x20), S8(self, 0x21), 1);
        S32(self, 0x8) = fn_1_6C2FC(self, 0);
        S32(self, 0x10) = 0;
    }
    if (flag == 0) {
        again = 1;
        while (again) {
            again = 0;
            if (S8(self, 0x1F) == 0) {
                fn_1_6C3D0(self, 0);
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

// Action 1: flag != 0 starts widget mode 1; flag == 0 calls fn_1_6C054 once
// with the float at +0x18 when the state is -1.
static void fn_74BFC_action1(void* self, u8 flag) {
    if (flag != 0) {
        S8(self, 0x1F) = -1;
        fn_1_6C3D0(self, 2);
        fn_1_6C198(self, 1, S8(self, 0x20), S8(self, 0x21), 1);
    } else if (S8(self, 0x1F) == -1) {
        fn_1_6C054(self, F32(self, 0x18));
    }
}

extern "C" s32 fn_1_74BFC(s32 unused, void* self, u8 flag, s8 mode, s8 action) {
    (void)unused;
    (void)mode;
    if (action == 0) {
        fn_74BFC_action0(self, flag);
        return 1;
    }
    if (action == 1) {
        fn_74BFC_action1(self, flag);
        return 1;
    }
    return action == -1 ? 1 : 0;
}
