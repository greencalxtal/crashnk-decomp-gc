// REL unit .text 0x718A0..0x72148 (hot census functions, Actor classes):
// fn_1_718A0 registers seven named fields through fn_1_184068; fn_1_7194C is
// the per-frame driver of one widget/actor: an eleven-way action switch whose
// cases run small state machines over self+0x1F (state), self+0x8 (a countdown
// returned by fn_1_6C2FC) and self+0x10, calling fn_1_6C198/fn_1_6C2FC/
// fn_1_6C3D0 (widget setup, timer query, reset) and fn_1_6C054 (a float
// parameter, used for the fade in action 9).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md):
// - fn_1_718A0, fn_1_7194C: same calls, field offsets, state transitions and
//   float updates as retail; mwcc schedules the state-machine branches and the
//   float temporaries differently.
//
// Every call argument count and every field offset below was read from the
// retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_0718a0.s).

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S8(p, off) (*(s8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))

extern "C" char lbl_1_data_E1B0[];
extern "C" f32 lbl_1_rodata_148B8;
extern "C" f32 lbl_1_rodata_148BC;

extern "C" void fn_1_184068(void*, void*, s32);
extern "C" void fn_1_6C198(void*, s32, s8, s8, s32);
extern "C" s32 fn_1_6C2FC(void*, s32);
extern "C" void fn_1_6C3D0(void*, s32);
extern "C" void fn_1_6C054(void*, f32);

extern "C" s32 fn_1_718A0(s32 unused, void* self) {
    char* base = lbl_1_data_E1B0;
    fn_1_184068(self, base + 8, 0);
    fn_1_184068(self, base + 0x10, 1);
    fn_1_184068(self, base + 0x18, 2);
    fn_1_184068(self, base + 0x20, 3);
    fn_1_184068(self, base + 0x28, 4);
    fn_1_184068(self, base + 0x30, 5);
    fn_1_184068(self, base + 0x38, 6);
    return 1;
}

extern "C" s32 fn_1_7194C(s32 unused, void* self, u8 flag, s8 mode, s8 action) {
    s32 again;

    switch (action) {
    case -1:
        return 1;

    case 0:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            if (mode == 1) {
                U8(self, 0x1C) = 1;
            } else {
                fn_1_6C198(self, 3, S8(self, 0x20), S8(self, 0x21), 1);
                S32(self, 0x8) = fn_1_6C2FC(self, 3);
                S32(self, 0x10) = 0;
            }
        }
        if (flag == 0) {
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
                    fn_1_6C3D0(self, 0);
                    fn_1_6C198(self, 0, S8(self, 0x20), S8(self, 0x21), 1);
                    U8(self, 0x1C) = 1;
                    break;
                }
            } while (again);
        }
        return 1;

    case 1:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C198(self, 0, S8(self, 0x20), S8(self, 0x21), 1);
            U8(self, 0x1C) = 1;
        }
        return 1;

    case 2:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C198(self, 1, S8(self, 0x20), S8(self, 0x21), 1);
            S32(self, 0x8) = fn_1_6C2FC(self, 1);
            S32(self, 0x10) = 0;
        }
        if (flag == 0) {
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
                    fn_1_6C198(self, 2, S8(self, 0x20), S8(self, 0x21), 1);
                    U8(self, 0x1C) = 1;
                    break;
                }
            } while (again);
        }
        return 1;

    case 4:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 2);
            fn_1_6C198(self, 5, S8(self, 0x20), S8(self, 0x21), 1);
            S32(self, 0x8) = fn_1_6C2FC(self, 5);
            S32(self, 0x10) = 0;
        }
        if (flag == 0) {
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
                    fn_1_6C198(self, 1, S8(self, 0x20), S8(self, 0x21), 1);
                    S32(self, 0x8) = fn_1_6C2FC(self, 1);
                    S32(self, 0x10) = 0;
                    S8(self, 0x1F) = 1;
                    break;
                case 1:
                    if (S32(self, 0x8) <= 0) {
                        S8(self, 0x1F) = 2;
                        again = 1;
                    }
                    break;
                case 2:
                    U8(self, 0x1C) = 1;
                    break;
                }
            } while (again);
        }
        return 1;

    case 5:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 0);
            fn_1_6C198(self, 5, S8(self, 0x20), S8(self, 0x21), 1);
            S32(self, 0x8) = fn_1_6C2FC(self, 5);
            S32(self, 0x10) = 0;
        }
        if (flag == 0) {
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
        return 1;

    case 3:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 0);
            fn_1_6C198(self, 4, S8(self, 0x20), S8(self, 0x21), 1);
            S32(self, 0x8) = fn_1_6C2FC(self, 4);
            S32(self, 0x10) = 0;
        }
        if (flag == 0) {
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
        return 1;

    case 6:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C198(self, 0, S8(self, 0x20), S8(self, 0x21), 1);
            U8(self, 0x1C) = 1;
        }
        return 1;

    case 7:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 0);
            fn_1_6C198(self, 6, S8(self, 0x20), S8(self, 0x21), 1);
            U8(self, 0x1C) = 1;
        }
        return 1;

    case 9:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 2);
            fn_1_6C198(self, 4, S8(self, 0x20), S8(self, 0x21), 1);
            S32(self, 0x8) = fn_1_6C2FC(self, 4);
            S32(self, 0x10) = 0;
        }
        if (flag == 0) {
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
                    S32(self, 0x8) = fn_1_6C2FC(self, 4);
                    S32(self, 0x10) = 0;
                    fn_1_6C198(self, 4, S8(self, 0x20), S8(self, 0x21), 1);
                    fn_1_6C054(self, lbl_1_rodata_148B8);
                    S8(self, 0x1F) = 1;
                    break;
                case 1: {
                    s32 total = fn_1_6C2FC(self, 4);
                    f32 v = lbl_1_rodata_148B8 -
                            (f32)(s32)(total - S32(self, 0x8)) /
                                (f32)total;
                    if (!(v >= lbl_1_rodata_148BC))
                        v = lbl_1_rodata_148BC;
                    fn_1_6C054(self, v);
                    if (S32(self, 0x8) <= 0) {
                        again = 1;
                        S8(self, 0x1F) = 2;
                    }
                    break;
                }
                case 2:
                    S32(self, 0x8) = fn_1_6C2FC(self, 4);
                    S32(self, 0x10) = 0;
                    fn_1_6C198(self, 4, S8(self, 0x20), S8(self, 0x21), 1);
                    fn_1_6C054(self, lbl_1_rodata_148BC);
                    S8(self, 0x1F) = -1;
                    break;
                }
            } while (again);
        }
        return 1;

    case 8:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C198(self, 1, S8(self, 0x20), S8(self, 0x21), 1);
            S32(self, 0x8) = fn_1_6C2FC(self, 1);
            S32(self, 0x10) = 0;
        }
        if (flag == 0) {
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
        return 1;

    default:
        return 0;
    }
}
