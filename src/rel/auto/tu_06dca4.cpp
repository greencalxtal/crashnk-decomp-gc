// main_rel unit .text 0x6DCA4-0x6DDDC
// fn_1_6DCA4: per-frame driver of one widget. Action -1 does nothing; action 0
// restarts the widget (fn_1_6C3D0 + fn_1_6C198 with kind 0) when flag is set;
// action 1 arms a countdown (fn_1_6C620) and, with flag 0, runs the state
// machine on self+0x1F: -1 counts self+0x8 down to 0, 0 sets self+0x1C.
// Actions outside -1..1 return 0.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls and field
// offsets as retail; mwcc lays out the loop branches differently.

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S8(p, off) (*(s8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))

extern "C" void fn_1_6C198(void*, s32, s8, s8, s32);
extern "C" void fn_1_6C3D0(void*, s32);
extern "C" void fn_1_6C620(void* stream, s32 a);

// Retail loop on self+0x1F: -1 waits for self+0x8 to reach 0, then drops to 0;
// state 0 sets self+0x1C and ends the loop.
static void tick_plain(void* self) {
    s32 again;
    do {
        again = 0;
        switch (S8(self, 0x1F)) {
        case -1:
            if (S32(self, 0x8) <= 0) {
                S8(self, 0x1F) = 0;
                again = 1;
            }
            break;
        case 0:
            U8(self, 0x1C) = 1;
            break;
        }
    } while (again);
}

extern "C" s32 fn_1_6DCA4(s32 unused, void* self, u8 flag, s8 mode, s8 action) {
    switch (action) {
    case -1:
        return 1;
    case 0:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 0);
            fn_1_6C198(self, 0, S8(self, 0x20), S8(self, 0x21), 1);
            U8(self, 0x1C) = 1;
        }
        return 1;
    case 1:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C620(self, 1);
            S32(self, 0x8) = 1;
            S32(self, 0x10) = 0;
            return 1;
        }
        tick_plain(self);
        return 1;
    default:
        return 0;
    }
}
