// main_rel unit .text 0x6C918-0x6D664
//
// fn_1_6C918 (380 bytes): registers the 20 named fields of the table at
// lbl_1_data_DD38 through fn_1_184068, in retail order.
//
// fn_1_6CA94 (3024 bytes): dispatch over the selector byte (r7 + 1, cases 0..16;
// anything else returns 0). With flag != 0 a case arms its state: it writes
// +0x1F = -1, calls fn_1_6C3D0 / fn_1_6C198 / fn_1_6C2FC and stores +0x8, +0x10,
// +0x1C. With flag == 0 it runs one of the four tick loops below. The tick
// loops keep retail's state numbering (+0x1F) and timer (+0x8).
//
// Register notes: r3 is written (extsb r3, r7) before any read, so the first
// argument of both functions is a dummy. Every case returns 1 except the
// out-of-range selector, which returns 0.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;

extern "C" int fn_1_184068(void* self, void* name, int arg);
extern "C" void fn_1_6C198(void* self, s32 idx, s8 a, s8 b, s32 c);
extern "C" s32 fn_1_6C2FC(void* self, s32 idx);
extern "C" void fn_1_6C3D0(void* self, s32 idx);

extern "C" char lbl_1_data_DD38[];
extern "C" void* lbl_1_bss_3ECE4;

#define SB(p, o) (*(s8*)((u8*)(p) + (o)))
#define SW(p, o) (*(s32*)((u8*)(p) + (o)))

extern "C" s32 fn_1_6C918(s32 unused, void* self) {
    char* base = lbl_1_data_DD38;
    fn_1_184068(self, base + 0xC, 0);
    fn_1_184068(self, base + 0x14, 1);
    fn_1_184068(self, base + 0x1C, 3);
    fn_1_184068(self, base + 0x20, 2);
    fn_1_184068(self, base + 0x28, 4);
    fn_1_184068(self, base + 0x30, 5);
    fn_1_184068(self, base + 0x40, 6);
    fn_1_184068(self, base + 0x50, 7);
    fn_1_184068(self, base + 0x60, 8);
    fn_1_184068(self, base + 0x6C, 9);
    fn_1_184068(self, base + 0x74, 0xA);
    fn_1_184068(self, base + 0x84, 0xB);
    fn_1_184068(self, base + 0x94, 0xC);
    fn_1_184068(self, base + 0xA0, 0xE);
    fn_1_184068(self, base + 0xA8, 0xD);
    fn_1_184068(self, base + 0xB8, 0xF);
    fn_1_184068(self, base + 0xC8, 0x10);
    fn_1_184068(self, base + 0xD0, 0x11);
    fn_1_184068(self, base + 0xD8, 0x13);
    fn_1_184068(self, base + 0xE0, 0x12);
    return 1;
}

// Starts a 6C198 playback with the object's two parameter bytes.
static inline void play(u8* self, s32 idx) {
    fn_1_6C198(self, idx, SB(self, 0x20), SB(self, 0x21), 1);
}

// Tick loops: each pass reads the state at +0x1F; the loop repeats while a
// step sets `again`. Retail runs the same loop with r30 as the repeat flag.

// Standard: state 0 plays and marks done; state -1 waits for the timer, then restarts.
static inline void tick_std(u8* self) {
    s32 again;
    do {
        again = 0;
        s32 st = SB(self, 0x1F);
        if (st == 0) {
            play(self, 0);
            SB(self, 0x1C) = 1;
        } else if (st == -1 && SW(self, 0x8) <= 0) {
            SB(self, 0x1F) = 0;
            again = 1;
        }
    } while (again);
}

// State 0 only marks done (no playback); state -1 waits like tick_std.
static inline void tick_d(u8* self) {
    s32 again;
    do {
        again = 0;
        s32 st = SB(self, 0x1F);
        if (st == 0) {
            SB(self, 0x1C) = 1;
        } else if (st == -1 && SW(self, 0x8) <= 0) {
            SB(self, 0x1F) = 0;
            again = 1;
        }
    } while (again);
}

// State 0 plays table entry 4 and arms state 1; states -1 and 1 wait for the timer.
static inline void tick_c(u8* self) {
    s32 again;
    do {
        again = 0;
        s32 st = SB(self, 0x1F);
        if (st == 0) {
            play(self, 4);
            SW(self, 0x8) = fn_1_6C2FC(self, 4);
            SW(self, 0x10) = 0;
            SB(self, 0x1F) = 1;
        } else if ((st == -1 || st == 1) && SW(self, 0x8) <= 0) {
            SB(self, 0x1F) = 0;
            again = 1;
        }
    } while (again);
}

// Multi-step sequence: 0 plays and marks done; 1 re-arms from the bss object's
// +0x198 timer; 2 and 4 wait; 3 re-plays with entry 0xF; -1 waits, then goes to 1.
static inline void tick_f(u8* self) {
    s32 again;
    do {
        again = 0;
        s32 st = SB(self, 0x1F);
        if (st == 0) {
            play(self, 0);
            SB(self, 0x1C) = 1;
        } else if (st == 1) {
            u8* obj = (u8*)lbl_1_bss_3ECE4;
            s32 t = fn_1_6C2FC(self, 0xD);
            SW(self, 0x8) = SW(obj, 0x198) - t;
            SW(self, 0x10) = 0;
            fn_1_6C3D0(self, 0);
            play(self, 0xE);
            SB(self, 0x1F) = 2;
        } else if (st == 2) {
            if (SW(self, 0x8) <= 0) {
                SB(self, 0x1F) = 3;
                again = 1;
            }
        } else if (st == 3) {
            fn_1_6C3D0(self, 2);
            play(self, 0xF);
            SW(self, 0x8) = fn_1_6C2FC(self, 0xF);
            SW(self, 0x10) = 0;
            SB(self, 0x1F) = 4;
        } else if (st == 4) {
            if (SW(self, 0x8) <= 0) {
                SB(self, 0x1F) = 0;
                again = 1;
            }
        } else if (st == -1) {
            if (SW(self, 0x8) <= 0) {
                SB(self, 0x1F) = 1;
                again = 1;
            }
        }
    } while (again);
}

extern "C" s32 fn_1_6CA94(s32 unused, void* selfp, u32 flagIn, s32 b6, s32 sel) {
    u8* self = (u8*)selfp;
    u32 flag = (u8)flagIn;
    s8 b = (s8)b6;
    s32 k = (s8)sel + 1;

    if ((u32)k > 0x11) {
        return 0;
    }

    switch (k) {
    case 1:
        if (flag) {
            SB(self, 0x1F) = -1;
            fn_1_6C3D0(self, 2);
            play(self, 0);
            SB(self, 0x1C) = 1;
        }
        return 1;
    case 2:
        if (flag) {
            SB(self, 0x1F) = -1;
            fn_1_6C3D0(self, 2);
            play(self, 2);
            SW(self, 0x8) = fn_1_6C2FC(self, 2);
            SW(self, 0x10) = 0;
        } else {
            tick_std(self);
        }
        return 1;
    case 3:
        if (flag) {
            SB(self, 0x1F) = -1;
            fn_1_6C3D0(self, 2);
            play(self, 3);
            SB(self, 0x1C) = 1;
        }
        return 1;
    case 4:
        if (flag) {
            SB(self, 0x1F) = -1;
            play(self, 1);
            SW(self, 0x8) = fn_1_6C2FC(self, 1);
            SW(self, 0x10) = 0;
        } else {
            tick_std(self);
        }
        return 1;
    case 5:
        if (flag) {
            SB(self, 0x1F) = -1;
            fn_1_6C3D0(self, 0);
            play(self, 6);
            SW(self, 0x8) = fn_1_6C2FC(self, 6);
            SW(self, 0x10) = 0;
        } else {
            tick_c(self);
        }
        return 1;
    case 6:
        if (flag) {
            SB(self, 0x1F) = -1;
            fn_1_6C3D0(self, 0);
            play(self, 5);
            SW(self, 0x8) = fn_1_6C2FC(self, 5);
            SW(self, 0x10) = 0;
        } else {
            tick_std(self);
        }
        return 1;
    case 7:
        if (flag) {
            SB(self, 0x1F) = -1;
            fn_1_6C3D0(self, 2);
            play(self, 7);
            SW(self, 0x8) = fn_1_6C2FC(self, 7);
            SW(self, 0x10) = 0;
        } else {
            tick_d(self);
        }
        return 1;
    case 8:
        if (flag) {
            SB(self, 0x1F) = -1;
            fn_1_6C3D0(self, 2);
            play(self, 8);
            SB(self, 0x1C) = 1;
        }
        return 1;
    case 9:
        if (flag) {
            SB(self, 0x1F) = -1;
            fn_1_6C3D0(self, 0);
            play(self, 9);
            SW(self, 0x8) = fn_1_6C2FC(self, 9);
            SW(self, 0x10) = 0;
        } else {
            tick_std(self);
        }
        return 1;
    case 10:
        if (flag) {
            SB(self, 0x1F) = -1;
            if (b == -1) {
                return 1;
            }
            fn_1_6C3D0(self, 0);
            play(self, 0xB);
            SB(self, 0x1C) = 1;
        }
        return 1;
    case 11:
        if (flag) {
            SB(self, 0x1F) = -1;
            fn_1_6C3D0(self, 0);
            play(self, 0xA);
        }
        return 1;
    case 12:
        if (flag) {
            SB(self, 0x1F) = -1;
            fn_1_6C3D0(self, 0);
            play(self, 0xC);
            SW(self, 0x8) = fn_1_6C2FC(self, 0xC);
            SW(self, 0x10) = 0;
        } else {
            tick_d(self);
        }
        return 1;
    case 13:
        if (flag) {
            SB(self, 0x1F) = -1;
            fn_1_6C3D0(self, 2);
            play(self, 0xD);
            SW(self, 0x8) = fn_1_6C2FC(self, 0xD);
            SW(self, 0x10) = 0;
        } else {
            tick_f(self);
        }
        return 1;
    case 14:
        if (flag) {
            SB(self, 0x1F) = -1;
            fn_1_6C3D0(self, 0);
            play(self, 0x10);
            SB(self, 0x1C) = 1;
        }
        return 1;
    case 15:
        if (flag) {
            SB(self, 0x1F) = -1;
            fn_1_6C3D0(self, 2);
            play(self, 0x11);
            SW(self, 0x8) = fn_1_6C2FC(self, 0x11);
            SW(self, 0x10) = 0;
        } else {
            tick_d(self);
        }
        return 1;
    case 16:
        if (flag) {
            SB(self, 0x1F) = -1;
            fn_1_6C3D0(self, 2);
            play(self, 0x12);
            SW(self, 0x8) = fn_1_6C2FC(self, 0x12);
            SW(self, 0x10) = 0;
        } else {
            tick_std(self);
        }
        return 1;
    case 17:
        if (flag) {
            SB(self, 0x1F) = -1;
            fn_1_6C3D0(self, 2);
            play(self, 0x13);
            SW(self, 0x8) = fn_1_6C2FC(self, 0x13);
            SW(self, 0x10) = 0;
        } else {
            tick_d(self);
        }
        return 1;
    case 0:
        return 1;
    default:
        return 0;
    }
}
