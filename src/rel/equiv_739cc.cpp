// REL unit .text 0x739CC..0x73F98 (hot census function, Actor classes):
// fn_1_739CC registers six named fields through fn_1_184068; fn_1_73A68 is
// the per-frame driver of one widget/actor: a seven-way action switch whose
// cases 0 and 1 run identical state machines over self+0x1F (state),
// self+0x18 (a mode word) and self+0x8 (countdown from fn_1_6C2FC), calling
// fn_1_6C198/fn_1_6C1E8 (widget setup), fn_1_6C2FC (timer query),
// fn_1_6C3D0 (reset) and fn_1_6C054 (float parameter). Action 3 branches on
// the mode byte: 2 and -1 play the widget, anything else stops it.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md):
// - fn_1_739CC, fn_1_73A68: same calls, field offsets and state transitions
//   as retail; mwcc schedules the state-machine branches differently.
//
// Every call argument count and every field offset below was read from the
// retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_0739cc.s).

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S8(p, off) (*(s8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))

extern "C" char lbl_1_data_E3A8[];
extern "C" float lbl_1_rodata_148C8;
extern "C" float lbl_1_rodata_148CC;

extern "C" void fn_1_184068(void*, void*, s32);
extern "C" void fn_1_6C198(void*, s32, s8, s8, s32);
extern "C" void fn_1_6C1E8(void*, s32, s8, s8, s32);
extern "C" s32 fn_1_6C2FC(void*, s32);
extern "C" void fn_1_6C3D0(void*, s32);
extern "C" void fn_1_6C054(void*, float);

extern "C" s32 fn_1_739CC(s32 unused, void* self) {
    char* base = lbl_1_data_E3A8;
    fn_1_184068(self, base + 8, 0);
    fn_1_184068(self, base + 0x18, 1);
    fn_1_184068(self, base + 0x28, 2);
    fn_1_184068(self, base + 0x30, 3);
    fn_1_184068(self, base + 0x3C, 4);
    fn_1_184068(self, base + 0x48, 5);
    return 1;
}

extern "C" s32 fn_1_73A68(s32 unused, void* self, u8 flag, s8 mode, s8 action) {
    s32 again;

    switch (action) {
    case 0:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 0);
            U8(self, 0x21) = 5;
            U8(self, 0x20) = 2;
            if (S32(self, 0x18) == -1) {
                fn_1_6C198(self, 0, S8(self, 0x20), S8(self, 0x21), 1);
                S32(self, 0x18) = 0;
                fn_1_6C054(self, lbl_1_rodata_148C8);
                S8(self, 0x1F) = 1;
            } else {
                fn_1_6C198(self, 1, S8(self, 0x20), S8(self, 0x21), 1);
                fn_1_6C054(self, lbl_1_rodata_148C8);
                S32(self, 0x8) = fn_1_6C2FC(self, 1);
                S32(self, 0x10) = 0;
            }
        }
        if (flag == 0) {
            do {
                again = 0;
                switch (S8(self, 0x1F)) {
                case -1:
                    S32(self, 0x18) = 0;
                    if (S32(self, 0x8) <= 0) {
                        S8(self, 0x1F) = 0;
                        again = 1;
                    }
                    break;
                case 0:
                    S32(self, 0x18) = 0;
                    fn_1_6C198(self, 0, S8(self, 0x20), S8(self, 0x21), 1);
                    fn_1_6C054(self, lbl_1_rodata_148C8);
                    S8(self, 0x1F) = 1;
                    break;
                case 1:
                    S32(self, 0x18) = 0;
                    fn_1_6C054(self, lbl_1_rodata_148C8);
                    break;
                }
            } while (again);
        }
        return 1;

    case 1:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 0);
            U8(self, 0x21) = 5;
            U8(self, 0x20) = 2;
            if (S32(self, 0x18) == -1) {
                fn_1_6C198(self, 1, S8(self, 0x20), S8(self, 0x21), 1);
                S32(self, 0x18) = 0;
                fn_1_6C054(self, lbl_1_rodata_148C8);
                S8(self, 0x1F) = 1;
            } else {
                fn_1_6C198(self, 0, S8(self, 0x20), S8(self, 0x21), 1);
                fn_1_6C054(self, lbl_1_rodata_148C8);
                S32(self, 0x8) = fn_1_6C2FC(self, 0);
                S32(self, 0x10) = 0;
            }
        }
        if (flag == 0) {
            do {
                again = 0;
                switch (S8(self, 0x1F)) {
                case -1:
                    S32(self, 0x18) = 0;
                    if (S32(self, 0x8) <= 0) {
                        S8(self, 0x1F) = 0;
                        again = 1;
                    }
                    break;
                case 0:
                    S32(self, 0x18) = 0;
                    fn_1_6C198(self, 1, S8(self, 0x20), S8(self, 0x21), 1);
                    fn_1_6C054(self, lbl_1_rodata_148C8);
                    S8(self, 0x1F) = 1;
                    break;
                case 1:
                    S32(self, 0x18) = 0;
                    fn_1_6C054(self, lbl_1_rodata_148C8);
                    break;
                }
            } while (again);
        }
        return 1;

    case 2:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 2);
            fn_1_6C198(self, 3, S8(self, 0x20), S8(self, 0x21), 1);
            fn_1_6C054(self, lbl_1_rodata_148C8);
        }
        if (flag == 0)
            fn_1_6C054(self, lbl_1_rodata_148C8);
        return 1;

    case 3:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            switch (mode) {
            case 2:
                fn_1_6C3D0(self, 2);
                fn_1_6C198(self, 3, S8(self, 0x20), S8(self, 0x21), 1);
                break;
            case -1:
                fn_1_6C3D0(self, 2);
                fn_1_6C198(self, 3, S8(self, 0x20), S8(self, 0x21), 1);
                fn_1_6C054(self, lbl_1_rodata_148CC);
                break;
            default:
                fn_1_6C3D0(self, 2);
                fn_1_6C1E8(self, 3, S8(self, 0x20), S8(self, 0x21), 1);
                break;
            }
            U8(self, 0x1C) = 1;
        }
        return 1;

    case 4:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 2);
            fn_1_6C198(self, 4, S8(self, 0x20), S8(self, 0x21), 1);
        }
        return 1;

    case 5:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 2);
            fn_1_6C198(self, 5, S8(self, 0x20), S8(self, 0x21), 1);
        }
        return 1;

    default:
        return 0;
    }
}
