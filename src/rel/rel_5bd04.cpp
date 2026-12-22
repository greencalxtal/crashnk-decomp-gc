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

extern "C" void fn_1_5C6FC(void* self_) {
    u8* self = (u8*)self_;
    u8* src = *(u8**)B(self, 8);
    void* w = *(void**)B(self, 0x40);
    if (w == 0) return;

    if (*(u8*)B(self, 0x960) != 0) {
        fn_1_6C5CC(w, &lbl_1_rodata_146D4, 0.5f);
    }

    u8 mode = *(u8*)B(self, 0xC);
    if (mode_slot(mode) != 4) {
        set_widget(w, *(u8*)B(src, 0x30) != 0 ? 1 : 0, 0);
    } else {
        f32 steer = *(f32*)B(src, 0x4C);
        if (steer > 0.33f) {
            set_widget(w, 4, 0);
        } else if (steer < -0.33f) {
            set_widget(w, 5, 0);
        } else {
            set_widget(w, 3, 0);
        }
    }

    if (*(u8*)B(src, 0x30) != 0) {
        if (mode_slot(mode) != 4) {
            u32 r3 = fn_1_6C3DC(w, 1);
            if (r3 != 0) {
                fn_8012DCE0(r3);
                fn_8012DC28(r3, 0);
            }
        }
    } else {
        if (mode_slot(mode) != 4) {
            u32 r3 = fn_1_6C3DC(w, 1);
            if (r3 != 0) {
                fn_8012DCE0(r3);
                fn_8012DC28(r3, 1);
            }
        }
    }

    if (*(s32*)B(lbl_1_bss_28B0, 0x24C) < 6 && mode_slot(mode) != 4) {
        if (*(u8*)B(src, 0x30) != 0) {
            u8 ok = 0;
            if (*(u8*)B(w, 0x1E) == 1 && *(u8*)B(w, 0x1C) != 0) ok = 1;
            if (ok == 0) {
                *(s32*)B(w, 0x18) = -1;
                set_widget(w, 1, 1);
            }
        } else {
            u8 ok = 0;
            if (*(s8*)B(w, 0x1E) == 0 && *(u8*)B(w, 0x1C) != 0) ok = 1;
            if (ok == 0) {
                *(s32*)B(w, 0x18) = -1;
                set_widget(w, 0, 1);
            }
        }
    }
    fn_1_6C0D8(w);
}

extern "C" void fn_1_5CA88(void* self_, f32 amount) {
    u8* self = (u8*)self_;
    u8* src = *(u8**)B(self, 8);
    if (*(u8*)B(src, 0x30) != 0) return;

    u8 active = 0;
    if (*(u8*)B(src, 0xB1) != 0) {
        active = 1;
        *(f32*)B(self, 0x964) = 0.0f;
    }

    u8 lean_on = *(u8*)B(self, 0x84);
    f32 lean = *(f32*)B(self, 0x964);
    if ((lean_on != 0 && *(f32*)B(*(void**)B(self, 0x8D0), 0x550) > 0.0f) ||
        (lean_on == 0 && *(u8*)B(src, 0x37) != 0)) {
        if (lean < 0.785f) {
            f32 speed = (f32)*(s32*)B(*(void**)B(lbl_1_bss_84C0, 4), 8) / 1000.0f;
            lean = (3.3647666f * speed) + lean;
            if (lean > 0.785f) lean = 0.785f;
            *(f32*)B(self, 0x964) = lean;
        }
        active = 1;
    } else if (lean < 0.2f) {
        f32 speed = (f32)*(s32*)B(*(void**)B(lbl_1_bss_84C0, 4), 8) / 1000.0f;
        lean = -((3.3647666f * speed) - lean);
        if (lean < 0.0f) lean = 0.0f;
        *(f32*)B(self, 0x964) = lean;
        if (lean > 0.0f) active = 1;
    }

    if (active == 0) return;

    u8* xf = (u8*)fn_1_6C4B4(*(void**)B(self, 0x3C));
    f32 qx = *(f32*)B(xf, 0x20);
    f32 qy = *(f32*)B(xf, 0x24);
    f32 qz = *(f32*)B(xf, 0x28);
    f32 sp18 = qy, sp14 = qx, sp1C = qz;
    f32 sp44 = qx, sp48 = qy, sp4C = qz;
    f32 sp5C = qx, sp60 = qy, sp64 = qz;

    xf = (u8*)fn_1_6C4B4(*(void**)B(self, 0x3C));
    f32 rx = *(f32*)B(xf, 0x20);
    f32 ry = *(f32*)B(xf, 0x24);
    f32 rz = *(f32*)B(xf, 0x28);

    f32 scale = *(f32*)B(self, 0x8E0);
    f32 sx = rx * scale;
    f32 sy = ry * scale;
    f32 sz = rz * scale;
    f32 px = sx + *(f32*)B(self, 0x58);
    f32 py = sy + *(f32*)B(self, 0x5C);
    f32 pz = sz + *(f32*)B(self, 0x60);
    f32 sp2C = 1.0f, sp30 = 0.0f, sp34 = 0.0f;
    (void)sp2C; (void)sp30; (void)sp34;

    fn_800A7610(fn_1_6C4B4(*(void**)B(self, 0x3C)), &sp2C, *(f32*)B(self, 0x964));

    f32 t = 0.347f * (*(f32*)B(self, 0x964) / 0.785f);
    f32 ox = sp5C * t;
    f32 oy = sp60 * t;
    f32 oz = sp64 * t;
    f32 nx = px + ox;
    f32 ny = py + oy;
    f32 nz = pz + oz;
    f32 vec[3];
    vec[0] = nx;
    vec[1] = ny;
    vec[2] = nz;
    fn_1_6C33C(*(void**)B(self, 0x3C), vec);

    u8* obj = *(u8**)B(self, 0x3C);
    f32 sp20[3];
    fn_800A6EFC(obj + 0x64, sp20);
    f32 w = *(f32*)B(obj, 0x114);
    u8* dst = *(u8**)B(obj, 0x10C);
    *(f32*)B(dst, 8) = sp20[0];
    *(f32*)B(dst, 0xC) = sp20[1];
    *(f32*)B(dst, 0x10) = sp20[2];
    *(f32*)B(dst, 0x14) = w;
    fn_800A211C(*(void**)B(obj, 0x110), *(void**)B(obj, 0x10C), w);
}

extern "C" void fn_1_5CDEC(void* self_) {
    u8* self = (u8*)self_;
    u8* src = *(u8**)B(self, 8);

    fn_1_5CA88(self_, 0.0f);

    u8* w = *(u8**)B(self, 0x3C);
    s8 state = *(s8*)B(w, 0x1E);
    u8 sub = *(u8*)B(w, 0x1C);
    u8 wanted = 0;

    if (*(u8*)B(src, 0x30) == 0) {
        u8 lean_on = *(u8*)B(self, 0x84);
        u8 on = 0;
        if ((lean_on != 0 && *(f32*)B(*(void**)B(self, 0x8D0), 0x550) > 0.0f) ||
            (lean_on == 0 && *(u8*)B(src, 0x37) != 0)) {
            on = 1;
        }
        if (on != 0) wanted = 1;
    }

    if (*(u8*)B(src, 0xB1) == 0 && state == 0xE &&
        *(u8*)B(lbl_1_bss_1ED2C, 0x194) == 0 && *(s32*)B(lbl_1_bss_1ED2C, 0x60) == -1) {
        fn_1_6C43C(0, 0);
    }

    if (*(u8*)B(src, 0xB1) != 0 ||
        (state == 0xE && (*(u8*)B(lbl_1_bss_1ED2C, 0x194) != 0 ||
                          *(s32*)B(lbl_1_bss_1ED2C, 0x60) != -1)) ||
        state == 0x10) {
        if (*(u8*)B(lbl_1_bss_1ED2C, 0x181) != 0 || state == 0x10) {
            set_widget(w, 0x10, 0);
        } else {
            set_widget(w, 0xE, 0);
            if (*(u8*)B(*(void**)B(self, 0x3C), 0x1C) != 0) fn_1_6C43C(*(void**)B(self, 0x3C), 1);
        }
    } else if (*(u8*)B(src, 0x34) != 0) {
        if (*(u8*)B(src, 0x35) == 0) {
            set_widget(w, 6, 0);
        } else {
            set_widget(w, 0, 0);
        }
    } else if ((state == 3 || state == 8 || (u32)(state - 0xB) <= 1 || state == 5) && sub == 0) {
        if (*(s32*)B(lbl_1_bss_28B0, 0x24C) < 6) set_widget(w, 0, 0);
    } else if (*(u8*)B(src, 0x9C) != 0) {
        set_widget(w, 0xC, 0);
    } else if (*(u8*)B(src, 0x9A) != 0) {
        set_widget(w, 4, 0);
    } else if (state == 4) {
        set_widget(w, 5, 0);
    } else if (*(u8*)B(src, 0x98) != 0) {
        set_widget(w, 6, 0);
    } else if (*(u8*)B(src, 0x9B) != 0) {
        set_widget(w, 8, 0);
    } else {
        u8 lean_on = *(u8*)B(self, 0x84);
        if ((lean_on != 0 && *(u8*)B(*(void**)B(self, 0x8D0), 0x450) != 0) ||
            (lean_on == 0 && *(u8*)B(src, 0x2A) != 0)) {
            set_widget(w, 3, 0);
        } else if (wanted == 0 && *(f32*)B(self, 0x964) == 0.2f) {
            *(f32*)B(self, 0x964) = 0.0f;
            set_widget(w, 0xB, 0);
        } else {
            void* p88 = *(void**)B(src, 0x88);
            u32 f = *(u32*)B(p88, 4);
            if (((f & 0x800) || (f & 0x40000) || ((f & 0x200000) && *(u8*)B(p88, 0x11) != 0) ||
                 ((f & 8) && *(u8*)B(p88, 0x10) == 0)) &&
                *(f32*)B(src, 0x3C) > 8.0f) {
                set_widget(w, 0xD, 0);
            } else if (*(u8*)B(src, 0x42) != 0) {
                set_widget(w, 7, 0);
            } else {
                u8 flags = *(u8*)B(src, 0x40);
                if (flags != 0 && *(u8*)B(src, 0x41) != 0) {
                    set_widget(w, 2, 0);
                } else if ((flags == 0 && *(u8*)B(self, 0x8E5) != 0) || (state == 1 && sub == 0)) {
                    set_widget(w, 1, 0);
                } else {
                    u8 r5 = 0;
                    if (*(s32*)B(lbl_1_bss_28B0, 0x24C) < 6 && *(u8*)B(src, 0x38) == 0 &&
                        *(s32*)B(self, 0x8B0) != -1) {
                        u8* e = (u8*)fn_1_4EDD8(&lbl_1_bss_12C5C, 0);
                        f32 frac = *(f32*)B(e, 8) / *(f32*)B(e, 0xC);
                        if (frac == *(f32*)B(e, 0x44) && frac > 0.05f) r5 = 1;
                    }
                    if (r5 != 0) {
                        set_widget(w, 0xF, 0);
                    } else {
                        set_widget(w, 0, 0);
                    }
                }
            }
        }
    }

    if (*(u8*)B(src, 0x30) != 0) {
        if (*(u8*)B(self, 0x914) == 0) {
            set_widget(w, 9, 0);
            *(u8*)B(self, 0x914) = 1;
        }
    } else if (*(u8*)B(self, 0x914) != 0) {
        set_widget(w, 0xA, 0);
        *(u8*)B(self, 0x914) = 0;
    }
    fn_1_6C0D8(w);
}
