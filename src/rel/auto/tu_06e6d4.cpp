// main_rel unit .text 0x6E6D4-0x6EAE4
// fn_1_6E6D4: returns 1 when three named fields of the actor (fn_1_184068)
// all report set, else 0.
// fn_1_6E768: per-frame driver of one widget, a switch over action -1..2
// on self+0x1F (state), self+0x1C (done flag), self+0x8 (countdown from
// fn_1_6C2FC) and self+0x10/0x18. Action 0 picks one of two kinds with rand()
// when its state machine runs. Flag 0 runs the state machine.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, field offsets
// and transitions as retail; mwcc orders the state-machine branches differently.

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S8(p, off) (*(s8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))

extern "C" char lbl_1_data_DFA0[];
extern "C" float lbl_1_rodata_14888;
extern "C" float lbl_1_rodata_1488C;

extern "C" s32 fn_1_184068(void*, void*, s32);
extern "C" void fn_1_6C198(void*, s32, s8, s8, s32);
extern "C" s32 fn_1_6C2FC(void*, s32);
extern "C" void fn_1_6C3D0(void*, s32);
extern "C" void fn_1_6C054(void*, float);
extern "C" int rand();

extern "C" s32 fn_1_6E6D4(s32 unused, void* self) {
    char* base = lbl_1_data_DFA0;
    s32 a = fn_1_184068(self, base + 0xc, 0);
    s32 b = fn_1_184068(self, base + 0x14, 1);
    s32 c = fn_1_184068(self, base + 0x1c, 2);
    return ((u8)a && (u8)b && (u8)c) ? 1 : 0;
}

// Loop of action 1 and of action 2's state machine share the plain form:
// -1 counts self+0x8 down, state 0 sets self+0x1C.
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

// Loop of action 0 (retail 0x6E834): state 0 rolls rand() and starts one of
// two kinds, then drops the state to -1.
static void tick_rand(void* self) {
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
            if ((rand() & 1) == 0) {
                fn_1_6C198(self, 0, S8(self, 0x20), S8(self, 0x21), 1);
                S32(self, 0x18) = 9;
                fn_1_6C054(self, lbl_1_rodata_14888);
                S32(self, 0x8) = fn_1_6C2FC(self, 0);
            } else {
                fn_1_6C198(self, 1, S8(self, 0x20), S8(self, 0x21), 1);
                S32(self, 0x18) = 10;
                fn_1_6C054(self, lbl_1_rodata_14888);
                S32(self, 0x8) = fn_1_6C2FC(self, 1);
            }
            S32(self, 0x10) = 0;
            S8(self, 0x1F) = -1;
            break;
        }
    } while (again);
}

// Loop of action 2 (retail 0x6EA54): state 0 ends with fn_1_6C3D0(2) and
// fn_1_6C054(lbl_1_rodata_1488C) plus self+0x1C.
static void tick_action2(void* self) {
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
            fn_1_6C3D0(self, 2);
            fn_1_6C054(self, lbl_1_rodata_1488C);
            U8(self, 0x1C) = 1;
            break;
        }
    } while (again);
}

extern "C" s32 fn_1_6E768(s32 unused, void* self, u8 flag, s8 mode, s8 action) {
    switch (action) {
    case -1:
        return 1;
    case 0:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            S8(self, 0x21) = 5;
            fn_1_6C3D0(self, 0);
            fn_1_6C198(self, 0, S8(self, 0x20), S8(self, 0x21), 1);
            fn_1_6C054(self, lbl_1_rodata_14888);
            S32(self, 0x18) = 1;
            S32(self, 0x8) = fn_1_6C2FC(self, 0);
            S32(self, 0x10) = 0;
            return 1;
        }
        tick_rand(self);
        return 1;
    case 1:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 0);
            fn_1_6C198(self, 1, S8(self, 0x20), S8(self, 0x21), 1);
            S32(self, 0x8) = fn_1_6C2FC(self, 1);
            S32(self, 0x10) = 0;
            return 1;
        }
        tick_plain(self);
        return 1;
    case 2:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 0);
            fn_1_6C054(self, lbl_1_rodata_14888);
            fn_1_6C198(self, 2, S8(self, 0x20), S8(self, 0x21), 1);
            S32(self, 0x8) = fn_1_6C2FC(self, 2);
            S32(self, 0x10) = 0;
            return 1;
        }
        tick_action2(self);
        return 1;
    default:
        return 0;
    }
}
