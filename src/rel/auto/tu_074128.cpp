// main_rel unit .text 0x74128-0x74288
// fn_1_74128: action 0 runs a timed state machine over self+0x1F (state),
// self+0x8 (countdown from fn_1_6C2FC) and self+0x20/0x21 (widget modes).
// Action -1 returns 1 without work; other actions return 0.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, same field
// offsets and state transitions as retail; mwcc orders the branches differently.

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S8(p, off) (*(s8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))

extern "C" void fn_1_6C198(void*, s32, s8, s8, s32);
extern "C" s32 fn_1_6C2FC(void*, s32);

extern "C" s32 fn_1_74128(s32 unused, void* self, u8 flag, s8 mode, s8 action) {
    s32 again;

    (void)unused;
    (void)mode;
    if (action == 0) {
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C198(self, 1, S8(self, 0x20), S8(self, 0x21), 1);
            S32(self, 0x8) = fn_1_6C2FC(self, 1);
            S32(self, 0x10) = 0;
        }
        if (flag == 0) {
            again = 1;
            while (again) {
                again = 0;
                if (S8(self, 0x1F) == 0) {
                    fn_1_6C198(self, 0, S8(self, 0x20), S8(self, 0x21), 1);
                    S32(self, 0x8) = fn_1_6C2FC(self, 0);
                    S32(self, 0x10) = 0;
                    S8(self, 0x1F) = 1;
                } else if (S8(self, 0x1F) == 1 || S8(self, 0x1F) == -1) {
                    if (S32(self, 0x8) <= 0) {
                        S8(self, 0x1F) = 0;
                        again = 1;
                    }
                }
            }
        }
        return 1;
    }
    return action == -1 ? 1 : 0;
}
