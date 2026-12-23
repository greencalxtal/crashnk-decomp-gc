// REL unit .text 0x5BD04..0x5D324 (hot census functions, "Unidentified race
// code"): race HUD / driver-state update.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md):
// - fn_1_5BD04: same state-machine dispatch, mode-to-slot mapping, timer and
//   widget calls; mwcc lays the many chained switches and the register
//   allocation out differently.
// - fn_1_5C6FC: same mode mapping and widget enable/disable calls; the
//   conditional set is inverted in places.
// - fn_1_5CA88: same speed-based lean accumulator, quaternion reads through
//   fn_1_6C4B4 and the three-vector writes; mwcc colours the float
//   temporaries differently.
// - fn_1_5CDEC: same widget-state priority chain; the branch layout differs.
//
// Offsets, calls and arguments from the retail disassembly (tu_05b378.s).
// fn_1_6C4B4 takes one argument (rel_6c4b4.cpp); the extra float arguments
// m2c prints for it are caller register leftovers.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

static inline u8* B(void* p, u32 off) { return (u8*)p + off; }

extern "C" {
void* fn_1_4EDD8(void*, s32);
s32 fn_1_4F054(void*, u32, u32);
u8 fn_1_5B798(void*);
void fn_1_5B938(void*);
u8 fn_1_6127C(void*);
void fn_1_6C0D8(void*);
void fn_1_6C160(void*, s32, s32);
void fn_1_6C33C(void*, void*);
u32 fn_1_6C3DC(void*, s32);
void fn_1_6C43C(void*, s32);
void* fn_1_6C4B4(void*);
void fn_1_6C4C0(void*);
void fn_1_6C5CC(void*, void*, f32);
u8 fn_8005A5AC(u32 obj, s32 type);
void fn_800A211C(void*, void*, f32);
void fn_800A6EFC(void*, f32*);
void fn_800A7610(void*, f32*, f32);
void fn_8012DC28(u32, s32);
void fn_8012DCE0(u32);
}

extern s32 lbl_1_bss_12C5C;
extern void* lbl_1_bss_1ED2C;
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_3ECE4;
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_84C0;
extern void* lbl_1_bss_B834;
extern s32 lbl_802420A0;
extern f32 lbl_1_rodata_1468C;
extern f32 lbl_1_rodata_14690;
extern f32 lbl_1_rodata_146D4;

// Race mode -> group slot (0..4), from the retail switch tables.
static s32 mode_slot(s32 mode) {
    switch (mode) {
    case 1: case 2: case 3: case 14: return 0;
    case 4: case 5: case 6: case 13: return 1;
    case 10: case 11: case 12: case 15: return 2;
    case 7: case 8: case 9: case 16: return 3;
    case 17: case 18: case 19: case 20: case 21: case 22:
    case 23: case 24: case 25: case 26: return 4;
    default: return 0;
    }
}

// Race mode -> per-mode index (0..0x19), from the retail switch tables.
static s32 mode_rank(s32 mode) {
    switch (mode) {
    case 1: return 0;
    case 2: return 2;
    case 3: return 3;
    case 14: return 1;
    case 4: return 4;
    case 5: return 5;
    case 6: return 6;
    case 13: return 7;
    case 10: return 8;
    case 11: return 9;
    case 12: return 0xA;
    case 15: return 0xB;
    case 7: return 0xC;
    case 8: return 0xD;
    case 9: return 0xE;
    case 16: return 0xF;
    case 17: return 0x10;
    case 18: return 0x11;
    case 19: return 0x12;
    case 20: return 0x13;
    case 21: return 0x14;
    case 22: return 0x15;
    case 23: return 0x16;
    case 24: return 0x17;
    case 25: return 0x18;
    case 26: return 0x19;
    default: return 0;
    }
}

static void set_widget(void* w, s32 a, s32 b) { fn_1_6C160(w, a, b); }

extern "C" void fn_1_5BD04(void* self_) {
    u8* self = (u8*)self_;
    u8* src = *(u8**)B(self, 8);
    s32 r4 = (*(s32*)B(self, 0x8B0) != -1) ? 0x014FB180 : 0x01F78A40;

    void* p38 = *(void**)B(self, 0x38);
    if (p38 != 0) {
        u8* p = *(u8**)p38;
        *(u32*)B(p, 0x104) = (u32)r4;
        *(u32*)B(p, 0x100) = 0;
    }

    fn_1_6C43C(*(void**)B(self, 0x3C), *(u8*)B(src, 0xB3) != 0 ? 1 : 0);

    if (*(u32*)B(self, 0x40) != 0) {
        u32 r30 = fn_1_6C3DC(*(void**)B(self, 0x40), 0);
        if (r30 != 0 && fn_8005A5AC(r30, lbl_802420A0) != 0) {
            // keep r30
        } else {
            r30 = 0;
        }
        if (r30 != 0) {
            fn_8012DCE0(r30);
            if (fn_1_6127C(self_) == 0) {
                u8 r5 = 0;
                if (*(s32*)B(self, 0x8B0) != -1 && *(s32*)B(lbl_1_bss_B834, 0x154) == 1) {
                    r5 = 1;
                }
                fn_8012DC28(r30, r5 == 0);
            }
        }
    }

    if (*(u8*)B(self, 0x960) != 0) {
        fn_1_6C5CC(*(void**)B(self, 0x38), &lbl_1_rodata_146D4, 0.5f);
    }

    if (*(s32*)B(lbl_1_bss_28B0, 0x24C) == 0) {
        set_widget(*(void**)B(self, 0x38), 0, 0);
        fn_1_6C0D8(*(void**)B(self, 0x38));
        fn_1_6C4C0(*(void**)B(self, 0x3C));
        *(s32*)B(self, 0xC64) = 0;
        return;
    }

    if (*(s32*)B(self, 0xC9C) != 0) {
        *(s32*)B(self, 0xC9C) -= 1;
        fn_1_6C0D8(*(void**)B(self, 0x38));
        fn_1_6C4C0(*(void**)B(self, 0x3C));
        return;
    }

    void* w38 = *(void**)B(self, 0x38);
    u8 mode = *(u8*)B(self, 0xC);
    s8 state = *(s8*)B(w38, 0x1E);

    switch (mode) {
    case 23:
    case 24:
        state = 0;
        break;
    case 25:
    case 26:
        if (*(u8*)B(src, 0x9B) != 0) {
            state = 0x14;
        } else if (state == 0x14 && *(u8*)B(w38, 0x1C) != 0) {
            state = 0x14;
        } else {
            f32 steer = *(f32*)B(src, 0x4C);
            if (steer > 0.13f) {
                state = 0x12;
            } else if (steer < -0.13f) {
                state = 0x13;
            } else {
                state = 0;
            }
        }
        break;
    default: {
        u32 flags = *(u32*)B(*(void**)B(*(void**)B(self, 0x904), 8), 4);
        if ((flags & 0x40) || (flags & 0x400) || (flags & 0x1000)) {
            state = 0;
            *(s32*)B(self, 0xC64) = 0;
        } else {
            fn_1_5B938(self_);
            if (*(u8*)B(src, 0x99) == 0 && *(u8*)B(self, 0xC74) != 0) {
                if (state == 0xF && *(u8*)B(w38, 0x1C) != 0) {
                    *(u8*)B(self, 0xC74) = 0;
                } else {
                    state = 0xF;
                }
            } else {
                switch (state) {
                case 10:
                case 13:
                    if (fn_1_5B798(self_) == 0) {
                        state = 0xB;
                    } else if (state != 4 && state != 7 && (u32)(state - 0x15) > 1 &&
                               (u32)(state - 0xD) > 2 && (u32)(state - 0xA) > 1 && state != 0x11) {
                        if (mode_slot(mode) == 4 && state == 0x10) {
                            if (*(u8*)B(w38, 0x1C) != 0) {
                                goto normal;
                            }
                        } else {
                            goto normal;
                        }
                    }
                    break;
                case 4:
                case 7:
                    if (*(u8*)B(w38, 0x1C) != 0) {
normal:
                        if (state == 6 || state == 8) {
                            if (*(s32*)B(lbl_1_bss_28B0, 0x24C) < 6) state = 0;
                        } else if (*(s32*)B(lbl_1_bss_28B0, 0x24C) < 6) {
                            state = 0;
                        } else if (*(u8*)B(src, 0x42) != 0) {
                            state = 5;
                        } else if (*(u8*)B(src, 0x32) != 0) {
                            state = 3;
                        } else {
                            f32 steer = *(f32*)B(src, 0x4C);
                            if (steer > 0.13f) {
                                state = (mode_slot(mode) == 4) ? 0x12 : 1;
                            } else if (steer < -0.13f) {
                                state = (mode_slot(mode) == 4) ? 0x13 : 2;
                            } else {
                                state = 0;
                            }
                        }
                    }
                    break;
                }
            }
        }

        if (mode_slot(mode) == 4 && *(u8*)B(src, 0x34) != 0) {
            if (*(u8*)B(src, 0x35) != 0) {
                state = 0;
            } else {
                state = 0x10;
            }
        } else {
            void* p88 = *(void**)B(src, 0x88);
            u32 f = *(u32*)B(p88, 4);
            if (((f & 0x800) || ((f & 0x200000) && *(u8*)B(p88, 0x11) != 0)) && state != 9) {
                state = 8;
            } else if (state == 8) {
                state = 9;
            } else if (*(u8*)B(src, 0x31) != 0) {
                state = 6;
            } else if (state == 6) {
                state = 7;
            } else if (*(u8*)B(src, 0x99) != 0) {
                if (mode_slot(mode) == 4) {
                    state = 0x11;
                } else {
                    goto pressure;
                }
            } else {
pressure:
                u8 on = *(u8*)B(self, 0x84);
                if ((on != 0 && *(u8*)B(*(void**)B(self, 0x8D0), 0x450) != 0) ||
                    (on == 0 && *(u8*)B(src, 0x2A) != 0)) {
                    state = 4;
                }
            }
        }
        break;
    }
    }

    if (fn_1_5B798(self_) != 0) {
        *(s32*)B(self, 0xC64) += *(s32*)B(*(void**)B(lbl_1_bss_84C0, 4), 8);
        if (*(s32*)B(self, 0xC64) > *(s32*)B(lbl_1_bss_3ECE4, 0x318)) {
            struct VTable { u8 pad[0x20]; f32 (*fn)(void*, void*, f32); };
            void* obj = B(lbl_1_bss_730, 0x98);
            f32 v = (*(VTable**)*(void**)obj)->fn(obj, lbl_1_bss_730, 1.0f);
            if (v < *(f32*)B(lbl_1_bss_3ECE4, 0x320)) {
                s32 idx = mode_rank(mode);
                state = (idx != 0 && idx != 1) ? 0xA : 0xD;
            }
        } else {
            *(s32*)B(self, 0xC64) =
                *(s32*)B(lbl_1_bss_3ECE4, 0x318) - *(s32*)B(lbl_1_bss_3ECE4, 0x31C);
        }
    } else {
        *(s32*)B(self, 0xC64) = 0;
    }

    s32 ev = *(s32*)B(self, 0xD1C);
    if (ev == 1) {
        state = 0x15;
        *(s32*)B(self, 0xD1C) = 0;
    } else if (ev == 2) {
        state = 0x16;
        *(s32*)B(self, 0xD1C) = 0;
    }

    if ((s8)state != *(s8*)B(w38, 0x1E)) {
        *(s32*)B(self, 0xC9C) = fn_1_4F054((void*)lbl_1_bss_12C5C, (u32)w38, state);
    }
    fn_1_6C0D8(*(void**)B(self, 0x38));
    fn_1_6C4C0(*(void**)B(self, 0x3C));
}

extern "C" void fn_1_5C6FC(void* self_);

extern "C" void fn_1_5CA88(void* self_, f32 amount);

extern "C" void fn_1_5CDEC(void* self_);
