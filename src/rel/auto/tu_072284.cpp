// REL unit .text 0x72284..0x73890 (cold census, Actor classes):
// fn_1_72284 registers 22 named fields through fn_1_184068 (table at
// lbl_1_data_E238). fn_1_72420 is the per-frame driver of one actor: a
// 24-way switch on action (jump table jumptable_1_data_E32C, indexed by
// action+1; actions 12 and 14 and anything outside -1..22 return 0).
// Every case is "flag != 0: setup, return 1" or "flag == 0: state loop,
// return 1". Field use: self+0x1F state (signed), self+0x20/0x21 widget
// args, self+0x8 countdown from fn_1_6C2FC, self+0xC/0x10/0x14 counters,
// self+0x1C done flag. Static data in the bss block lbl_1_bss_19A20.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md):
// - fn_1_72420: same calls, field offsets, switch targets and state machines
//   as retail; mwcc lays out the shared state-loop branches differently.
//
// Every call argument and field offset below was read from the retail
// disassembly (build/GCNE7D/main_rel/asm/auto/tu_072284.s).

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S8(p, off) (*(s8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))

extern "C" char lbl_1_data_E238[];
extern "C" char lbl_1_bss_19A20[];

extern "C" void fn_1_184068(void*, void*, s32);
extern "C" void fn_1_6C198(void*, s32, s8, s8, s32);
extern "C" void fn_1_6C1E8(void*, s32, s8, s8, s32);
extern "C" s32 fn_1_6C2FC(void*, s32);
extern "C" void fn_1_6C3D0(void*, s32);

extern "C" s32 fn_1_72284(s32 unused, void* self) {
    char* base = lbl_1_data_E238;
    fn_1_184068(self, base + 0x8, 0);
    fn_1_184068(self, base + 0x10, 1);
    fn_1_184068(self, base + 0x1C, 2);
    fn_1_184068(self, base + 0x28, 3);
    fn_1_184068(self, base + 0x38, 0xB);
    fn_1_184068(self, base + 0x40, 9);
    fn_1_184068(self, base + 0x48, 8);
    fn_1_184068(self, base + 0x58, 0xA);
    fn_1_184068(self, base + 0x68, 7);
    fn_1_184068(self, base + 0x74, 0xC);
    fn_1_184068(self, base + 0x7C, 0xD);
    fn_1_184068(self, base + 0x88, 0xE);
    fn_1_184068(self, base + 0x90, 0xF);
    fn_1_184068(self, base + 0x9C, 0x10);
    fn_1_184068(self, base + 0xA8, 0x13);
    fn_1_184068(self, base + 0xB8, 0x14);
    fn_1_184068(self, base + 0xC4, 0x16);
    fn_1_184068(self, base + 0xCC, 0x17);
    fn_1_184068(self, base + 0xD4, 4);
    fn_1_184068(self, base + 0xDC, 5);
    fn_1_184068(self, base + 0xE4, 6);
    fn_1_184068(self, base + 0xEC, 0x15);
    return 1;
}

// 6C198 / 6C1E8 with the widget args (self+0x20, self+0x21) and flag 1.
static void call198(void* self, s32 k) {
    fn_1_6C198(self, k, S8(self, 0x20), S8(self, 0x21), 1);
}

static void call1e8(void* self, s32 k) {
    fn_1_6C1E8(self, k, S8(self, 0x20), S8(self, 0x21), 1);
}

static void timer_set(void* self, s32 k) {
    S32(self, 0x8) = fn_1_6C2FC(self, k);
    S32(self, 0x10) = 0;
}

// State loops shared by the cases. st == -1 waits for the countdown
// (self+0x8) to run out, then restarts at 0 and loops again. The first
// pass always runs (retail enters with its loop flag set).
static void loop_b(void* self, s32 k) {
    s32 again = 1;
    while (again) {
        again = 0;
        s8 st = S8(self, 0x1F);
        if (st == 0) {
            call198(self, k);
            fn_1_6C3D0(self, 0);
            U8(self, 0x1C) = 1;
        } else if (st == -1 && S32(self, 0x8) <= 0) {
            S8(self, 0x1F) = 0;
            again = 1;
        }
    }
}

static void loop_c(void* self, s32 k) {
    s32 again = 1;
    while (again) {
        again = 0;
        s8 st = S8(self, 0x1F);
        if (st == 0) {
            call198(self, k);
            U8(self, 0x1C) = 1;
        } else if (st == -1 && S32(self, 0x8) <= 0) {
            S8(self, 0x1F) = 0;
            again = 1;
        }
    }
}

static void loop_ns(void* self) {
    s32 again = 1;
    while (again) {
        again = 0;
        s8 st = S8(self, 0x1F);
        if (st == 0) {
            U8(self, 0x1C) = 1;
        } else if (st == -1 && S32(self, 0x8) <= 0) {
            S8(self, 0x1F) = 0;
            again = 1;
        }
    }
}

static void loop_m10(void* self) {
    s32 again = 1;
    while (again) {
        again = 0;
        s8 st = S8(self, 0x1F);
        if (st == 0) {
            fn_1_6C3D0(self, 0);
            S8(self, 0x1F) = 2;
        } else if (st == 2) {
            fn_1_6C3D0(self, 2);
            call198(self, 0);
            U8(self, 0x1C) = 1;
        } else if (st == -1 && S32(self, 0x8) <= 0) {
            S8(self, 0x1F) = 0;
            again = 1;
        }
    }
}

static void loop_m13(void* self) {
    s32 again = 1;
    while (again) {
        again = 0;
        s8 st = S8(self, 0x1F);
        if (st == 0) {
            fn_1_6C3D0(self, 0);
            call198(self, 0xE);
            S8(self, 0x1F) = 1;
        } else if (st == 2) {
            fn_1_6C3D0(self, 2);
            call198(self, 0);
            U8(self, 0x1C) = 1;
        } else if (st == -1 && S32(self, 0x8) <= 0) {
            S8(self, 0x1F) = 0;
            again = 1;
        }
    }
}

static void loop_m15(void* self) {
    char* bss = lbl_1_bss_19A20;
    s32 again = 1;
    while (again) {
        again = 0;
        s8 st = S8(self, 0x1F);
        if (st == 0) {
            call198(self, 2);
            if (S8(bss, 0x3B8) == 0) {
                S32(bss, 0x3B4) = 0xAF;
                S8(bss, 0x3B8) = 1;
            }
            S32(self, 0x8) = S32(bss, 0x3B4);
            S32(self, 0x10) = 0;
            S8(self, 0x1F) = 3;
        } else if (st == 1) {
            if (S32(self, 0xC) <= 0) {
                S8(self, 0x1F) = 4;
                again = 1;
            } else if (S32(self, 0x8) <= 0) {
                S8(self, 0x1F) = 0;
                again = 1;
            }
        } else if (st == 2) {
            call198(self, 1);
            if (S8(bss, 0x3C0) == 0) {
                S32(bss, 0x3BC) = 0xAF;
                S8(bss, 0x3C0) = 1;
            }
            S32(self, 0x8) = S32(bss, 0x3BC);
            S32(self, 0x10) = 0;
            S8(self, 0x1F) = 1;
        } else if (st == 3) {
            if (S32(self, 0xC) <= 0) {
                S8(self, 0x1F) = 4;
                again = 1;
            } else if (S32(self, 0x8) <= 0) {
                S8(self, 0x1F) = 2;
                again = 1;
            }
        } else if (st == 4) {
            U8(self, 0x1C) = 1;
        } else if (st == -1) {
            S8(self, 0x1F) = 1;
        }
    }
}

extern "C" s32 fn_1_72420(s32 unused, void* self, u8 flag, s8 mode, s8 action) {
    char* bss = lbl_1_bss_19A20;

    switch (action) {
    case -1:
        break;

    case 0:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            S8(self, 0x21) = 5;
            fn_1_6C3D0(self, 0);
            S8(self, 0x20) = 2;
            call1e8(self, 0);
            U8(self, 0x1C) = 1;
        }
        break;

    case 1:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            S8(self, 0x21) = 5;
            fn_1_6C3D0(self, 2);
            S8(self, 0x20) = 1;
            if (mode == 2 || mode == 3) {
                if (S32(self, 0x8) > 0) call1e8(self, 0);
            }
            call1e8(self, 1);
            timer_set(self, 1);
        } else {
            loop_b(self, 4);
        }
        break;

    case 2:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            S8(self, 0x21) = 5;
            fn_1_6C3D0(self, 2);
            S8(self, 0x20) = 1;
            if (mode == 1 || mode == 3) {
                if (S32(self, 0x8) > 0) call1e8(self, 0);
            }
            call1e8(self, 2);
            timer_set(self, 2);
        } else {
            loop_b(self, 5);
        }
        break;

    case 3:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            S8(self, 0x21) = 5;
            fn_1_6C3D0(self, 2);
            S8(self, 0x20) = 1;
            if (mode == 1 || mode == 2) {
                if (S32(self, 0x8) > 0) call1e8(self, 0);
            }
            call1e8(self, 3);
            timer_set(self, 3);
        } else {
            loop_b(self, 6);
        }
        break;

    case 4:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 2);
            S8(self, 0x21) = 5;
            call198(self, 0xB);
            timer_set(self, 0xB);
        } else {
            loop_c(self, 0);
        }
        break;

    case 5:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            S8(self, 0x21) = 5;
            fn_1_6C3D0(self, 2);
            S8(self, 0x20) = 1;
            call1e8(self, 7);
            U8(self, 0x1C) = 1;
        }
        break;

    case 6:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            S8(self, 0x21) = 5;
            fn_1_6C3D0(self, 2);
            S8(self, 0x20) = 1;
            call1e8(self, 8);
            timer_set(self, 8);
        } else {
            loop_c(self, 9);
        }
        break;

    case 7:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 2);
            S8(self, 0x21) = 5;
            call198(self, 0xA);
            timer_set(self, 0xA);
        } else {
            loop_c(self, 0);
        }
        break;

    case 8:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            S8(self, 0x21) = 5;
            fn_1_6C3D0(self, 0);
            S8(self, 0x20) = 1;
            call198(self, 0xC);
            U8(self, 0x1C) = 1;
        }
        break;

    case 9:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 2);
            S8(self, 0x21) = 5;
            call198(self, 0xD);
            timer_set(self, 0xD);
        } else {
            loop_c(self, 0);
        }
        break;

    case 10:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 2);
            S8(self, 0x21) = 5;
            fn_1_6C3D0(self, 0);
            timer_set(self, 0xE);
            call198(self, 0xE);
        } else {
            loop_m10(self);
        }
        break;

    case 11:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 2);
            S8(self, 0x21) = 5;
            call198(self, 0x10);
            timer_set(self, 0x10);
        } else {
            loop_c(self, 0);
        }
        break;

    case 13:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 2);
            S8(self, 0x21) = 5;
            timer_set(self, 0xF);
            call198(self, 0xF);
        } else {
            loop_m13(self);
        }
        break;

    case 15:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 2);
            if (S8(bss, 0x3B0) == 0) {
                S32(bss, 0x3AC) = 0x4B0;
                S8(bss, 0x3B0) = 1;
            }
            S32(self, 0xC) = S32(bss, 0x3AC);
            S32(self, 0x14) = 0;
        } else {
            loop_m15(self);
        }
        break;

    case 16:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 2);
            call198(self, 0x13);
            timer_set(self, 0x13);
        } else {
            loop_ns(self);
        }
        break;

    case 17:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 2);
            call198(self, 0x14);
            timer_set(self, 0x14);
        } else {
            loop_c(self, 0);
        }
        break;

    case 18:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            S8(self, 0x21) = 5;
            fn_1_6C3D0(self, 2);
            S8(self, 0x20) = 1;
            if (mode == 2 || mode == 3) {
                if (S32(self, 0x8) > 0) call1e8(self, 0);
            }
            call1e8(self, 1);
            timer_set(self, 1);
        } else {
            loop_ns(self);
        }
        break;

    case 19:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            S8(self, 0x21) = 5;
            fn_1_6C3D0(self, 2);
            S8(self, 0x20) = 1;
            if (mode == 1 || mode == 3) {
                if (S32(self, 0x8) > 0) call1e8(self, 0);
            }
            call1e8(self, 2);
            timer_set(self, 2);
        } else {
            loop_ns(self);
        }
        break;

    case 20:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 0);
            call198(self, 0x15);
            timer_set(self, 0x15);
        } else {
            loop_c(self, 0);
        }
        break;

    case 21:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 2);
            call198(self, 0x16);
            timer_set(self, 0x16);
        } else {
            loop_c(self, 0);
        }
        break;

    case 22:
        if (flag != 0) {
            S8(self, 0x1F) = -1;
            fn_1_6C3D0(self, 2);
            call198(self, 0x17);
            timer_set(self, 0x17);
        } else {
            loop_c(self, 0);
        }
        break;

    default:
        return 0;
    }
    return 1;
}
