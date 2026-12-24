// main_rel unit .text 0x6DF18-0x6E598
// fn_1_6DF18: registers four named fields of the actor through fn_1_184068.
// fn_1_6DF94: per-frame driver of one widget, a seven-way action switch
// (action -1..5) over self+0x1F (state), self+0x1C (done flag), self+0x8
// (countdown from fn_1_6C2FC) and self+0x10. Action 5 with mode 3 computes a
// ratio with fn_1_6C238 and fn_1_6C2FC. Flag 0 runs the state machine.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, field offsets
// and transitions as retail; the mode-3 ratio uses float casts where retail
// does the int-to-float conversion through a magic double.

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S8(p, off) (*(s8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))

extern "C" char lbl_1_data_DF38[];
extern "C" float lbl_1_rodata_14878;
extern "C" float lbl_1_rodata_1487C;
extern "C" float lbl_1_rodata_14888;

extern "C" void fn_1_184068(void*, void*, s32);
extern "C" void fn_1_6C198(void*, s32, s8, s8, s32);
extern "C" s32 fn_1_6C2FC(void*, s32);
extern "C" void fn_1_6C3D0(void*, s32);
extern "C" void fn_1_6C054(void*, float);
extern "C" float fn_1_6C238(void*);

extern "C" s32 fn_1_6DF18(s32 unused, void* self) {
    char* base = lbl_1_data_DF38;
    fn_1_184068(self, base + 8, 0);
    fn_1_184068(self, base + 0x10, 1);
    fn_1_184068(self, base + 0x18, 2);
    fn_1_184068(self, base + 0x20, 3);
    return 1;
}

// Loop of cases 0 and 2 (retail 0x6E148 and 0x6E1E8 family): -1 counts
// self+0x8 down, state 0 sets self+0x1C.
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

// Loop of case 3 (retail 0x6E1E8): a four-state chain ending with a
// fn_1_6C198 call and self+0x1C.
static void tick_case3(void* self) {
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
            fn_1_6C198(self, 0, S8(self, 0x20), S8(self, 0x21), 1);
            U8(self, 0x1C) = 1;
            break;
        }
    } while (again);
}

// Loop of case 4 (retail 0x6E34C): -1 counts down, state 0 plays kind 0 and 1.
static void tick_case4(void* self) {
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
            fn_1_6C198(self, 0, S8(self, 0x20), S8(self, 0x21), 1);
            U8(self, 0x1C) = 1;
            break;
        }
    } while (again);
}

// Loop of case 5 (retail 0x6E498): -1 with a positive countdown computes
// the ratio countdown / fn_1_6C2FC(self, 3) and feeds it to fn_1_6C054.
static void tick_case5(void* self) {
    s32 again;
    do {
        again = 0;
        switch (S8(self, 0x1F)) {
        case -1:
            if (S32(self, 0x8) <= 0) {
                S8(self, 0x1F) = 0;
                again = 1;
            } else {
                s32 t = fn_1_6C2FC(self, 3);
                float ratio = (float)S32(self, 0x8) / (float)t;
                fn_1_6C054(self, ratio);
            }
            break;
        case 0:
            fn_1_6C054(self, lbl_1_rodata_14878);
            fn_1_6C198(self, 2, S8(self, 0x20), S8(self, 0x21), 1);
            U8(self, 0x1C) = 1;
            break;
        }
    } while (again);
}

extern "C" s32 fn_1_6DF94(s32 unused, void* self, u8 flag, s8 mode, s8 action) {
    switch (action) {
    case -1:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 0);
            fn_1_6C198(self, 0, S8(self, 0x20), S8(self, 0x21), 1);
            U8(self, 0x1C) = 1;
        }
        return 1;
    case 0:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 0);
            fn_1_6C198(self, 1, S8(self, 0x20), S8(self, 0x21), 1);
            U8(self, 0x1C) = 1;
        }
        return 1;
    case 1:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 0);
            fn_1_6C198(self, 2, S8(self, 0x20), S8(self, 0x21), 1);
            fn_1_6C054(self, lbl_1_rodata_14878);
            U8(self, 0x1C) = 1;
        }
        return 1;
    case 2:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 2);
            fn_1_6C198(self, 3, S8(self, 0x20), S8(self, 0x21), 1);
            fn_1_6C054(self, lbl_1_rodata_14878);
            S32(self, 0x8) = fn_1_6C2FC(self, 3);
            S32(self, 0x10) = 0;
            return 1;
        }
        tick_plain(self);
        return 1;
    case 3:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 0);
            fn_1_6C198(self, 0, S8(self, 0x20), S8(self, 0x21), 1);
            S32(self, 0x8) = 0x729;
            S32(self, 0x10) = 0;
            return 1;
        }
        tick_case3(self);
        return 1;
    case 4:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 0);
            fn_1_6C198(self, 0, S8(self, 0x20), S8(self, 0x21), 1);
            fn_1_6C198(self, 1, S8(self, 0x20), S8(self, 0x21), 1);
            S32(self, 0x8) = fn_1_6C2FC(self, 1);
            S32(self, 0x10) = 0;
            return 1;
        }
        tick_case4(self);
        return 1;
    case 5:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 2);
            fn_1_6C198(self, 3, S8(self, 0x20), S8(self, 0x21), 1);
            if (mode == 3) {
                float v = fn_1_6C238(self);
                fn_1_6C054(self, v);
                s32 t = fn_1_6C2FC(self, 3);
                S32(self, 0x8) = (s32)(v * (float)t);
            } else {
                fn_1_6C054(self, lbl_1_rodata_1487C);
                S32(self, 0x8) = fn_1_6C2FC(self, 3);
            }
            S32(self, 0x10) = 0;
            return 1;
        }
        tick_case5(self);
        return 1;
    default:
        return 0;
    }
}
