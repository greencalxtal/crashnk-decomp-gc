// main_rel unit .text 0x71520-0x71764
//
// fn_1_71520: action switch of one actor (Actor classes). Actions 0 to 2
// drive a widget: self+0x1F is the state (s8), self+0x8 the countdown, self+0x1C
// the done flag. Calls fn_1_6C198 / fn_1_6C3D0 and fn_1_6C2FC (timer query).
// r3 and the 4th argument are never read.
//
// EQUIVALENT, not matching: mwcc schedules the state-machine branches
// differently from retail; the calls, field offsets and transitions are the
// same (read from build/GCNE7D/main_rel/asm/auto/tu_071520.s).

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S8(p, off) (*(s8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))

extern "C" void fn_1_6C198(void*, s32, s8, s8, s32);
extern "C" s32 fn_1_6C2FC(void*, s32);
extern "C" void fn_1_6C3D0(void*, s32);

extern "C" s32 fn_1_71520(s32 unused, void* self, u8 flag, s32 unused2, s8 action) {
    s32 again;

    switch (action) {
    case 0:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 0);
            fn_1_6C198(self, 0, S8(self, 0x20), S8(self, 0x21), 1);
            U8(self, 0x1C) = 1;
        }
        return 1;

    case -1:
        return 1;

    case 1:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 2);
            fn_1_6C198(self, 1, S8(self, 0x20), S8(self, 0x21), 1);
            S32(self, 0x8) = fn_1_6C2FC(self, 1);
            S32(self, 0x10) = 0;
            return 1;
        }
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
        return 1;

    case 2:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 2);
            fn_1_6C198(self, 2, S8(self, 0x20), S8(self, 0x21), 1);
            S32(self, 0x8) = fn_1_6C2FC(self, 2);
            S32(self, 0x10) = 0;
            return 1;
        }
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
                fn_1_6C198(self, 0, S8(self, 0x20), S8(self, 0x21), 1);
                fn_1_6C3D0(self, 0);
                U8(self, 0x1C) = 1;
                break;
            }
        } while (again);
        return 1;

    default:
        return 0;
    }
}
