// main_rel unit .text 0x6F088-0x71378
//
// fn_1_6F088 (316 bytes): registers the 16 named fields of the table at
// lbl_1_data_E018 through fn_1_184068, in retail order.
//
// fn_1_6F1C4 (8628 bytes): dispatch over the selector byte (r7 + 1, cases 0..16;
// selector -1 returns 1 with no work, anything else returns 0). With flag != 0 a
// case arms its state: it writes +0x1F = -1, calls fn_1_6C3D0 / fn_1_6C198 /
// fn_1_6C1E8 / fn_1_6C054 / fn_1_6C2FC and stores +0x8, +0x10, +0x18. With
// flag == 0 it runs one of the tick loops below. The Entry lookup goes through
// fn_1_AAB9C on the global manager lbl_1_bss_2B3D4.
//
// Register notes: r3 is written (extsb r3, r7) before any read, so the first
// argument of both functions is a dummy. self is r4, flag r5 (u8), b r6 (s8),
// selector r7 (s8).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern "C" int fn_1_184068(void* self, void* name, int arg);
extern "C" void fn_1_6C054(void* self, float v);
extern "C" void fn_1_6C198(void* self, s32 idx, s8 a, s8 b, s32 c);
extern "C" void fn_1_6C1E8(void* self, s32 idx, s8 a, s8 b, s32 c);
extern "C" float fn_1_6C238(void* self);
extern "C" s32 fn_1_6C2FC(void* self, s32 idx);
extern "C" void fn_1_6C3D0(void* self, s32 idx);
extern "C" void* fn_1_AAB9C(void* mgr, void* key);
extern "C" void fn_1_AABDC(void* mgr, s32 id, s32 a, s32 b, s32 c);
extern "C" void fn_1_AB0E8(void* mgr, void* key, u8 flip);

extern "C" char lbl_1_data_E018[];
extern "C" char lbl_1_bss_18EC0[];
extern "C" void* lbl_1_bss_2B3D4;

#define SB(p, o) (*(s8*)((u8*)(p) + (o)))
#define SU(p, o) (*(u8*)((u8*)(p) + (o)))
#define SW(p, o) (*(s32*)((u8*)(p) + (o)))
#define SF(p, o) (*(f32*)((u8*)(p) + (o)))

extern "C" s32 fn_1_6F088(s32 unused, void* selfp) {
    char* base = lbl_1_data_E018;
    fn_1_184068(selfp, base + 0xC, 0);
    fn_1_184068(selfp, base + 0x14, 1);
    fn_1_184068(selfp, base + 0x1C, 2);
    fn_1_184068(selfp, base + 0x24, 3);
    fn_1_184068(selfp, base + 0x2C, 4);
    fn_1_184068(selfp, base + 0x34, 5);
    fn_1_184068(selfp, base + 0x3C, 6);
    fn_1_184068(selfp, base + 0x44, 7);
    fn_1_184068(selfp, base + 0x4C, 8);
    fn_1_184068(selfp, base + 0x54, 9);
    fn_1_184068(selfp, base + 0x5C, 0xA);
    fn_1_184068(selfp, base + 0x64, 0xB);
    fn_1_184068(selfp, base + 0x70, 0xC);
    fn_1_184068(selfp, base + 0x78, 0xD);
    fn_1_184068(selfp, base + 0x80, 0xE);
    fn_1_184068(selfp, base + 0x8C, 0xF);
    return 1;
}

// Starts a 6C198 playback with the object's two parameter bytes.
static inline void play(u8* self, s32 idx) {
    fn_1_6C198(self, idx, SB(self, 0x20), SB(self, 0x21), 1);
}

// Entry of the manager keyed by this object (+0xB8 table index, +0xBC id, ...).
static inline u8* entry(u8* self) {
    return (u8*)fn_1_AAB9C(lbl_1_bss_2B3D4, self);
}

extern "C" s32 fn_1_6F1C4(s32 unused, void* selfp, u32 flagIn, s32 b6, s32 sel) {
    u8* self = (u8*)selfp;
    u32 flag = (u8)flagIn;
    s8 b = (s8)b6;
    s32 s = (s8)sel;
    u8* bss = (u8*)lbl_1_bss_18EC0;
    u8* e;
    s32 again;

    if ((u32)(s + 1) > 0x11) {
        return 0;
    }
    if (s == -1) {
        return 1;
    }

    switch (s) {
    case 0:
        if (flag) {
            SB(self, 0x1F) = -1;
            fn_1_6C3D0(self, 0);
            play(self, SW(entry(self), 0xB8));
        } else if (SB(self, 0x1F) == -1 && SW(self, 0x18) != -1) {
            play(self, SW(entry(self), 0xB8));
            fn_1_6C054(self, (f32)SW(self, 0x18) / (f32)fn_1_6C2FC(self, 0));
            SW(self, 0x18) = -1;
        }
        return 1;
    case 1:
        if (flag) {
            SB(self, 0x1F) = -1;
            play(self, 1);
            fn_1_6C054(self, 0.0f);
            SW(self, 0x8) = fn_1_6C2FC(self, 1);
            SW(self, 0x10) = 0;
        } else {
            do {
                again = 0;
                s32 st = SB(self, 0x1F);
                if (st == -1) {
                    if (SW(self, 0x8) <= 0) {
                        again = 1;
                        SB(self, 0x1F) = 0;
                    }
                } else if (st == 0) {
                    play(self, 2);
                    if (SW(self, 0x10) != 0) {
                        fn_1_6C054(self, (f32)SW(self, 0x10) / (f32)fn_1_6C2FC(self, 0));
                        SW(self, 0x10) = 0;
                    }
                    SB(self, 0x1C) = 1;
                }
            } while (again);
        }
        return 1;
    case 2:
        if (flag) {
            SB(self, 0x1F) = -1;
            switch (b) {
            case 0:
                SB(self, 0x1F) = 0;
                break;
            case 3:
                if (SB(bss, 0x3F0) == 0) {
                    SB(bss, 0x3F0) = 1;
                    SF(bss, 0x3EC) = 0.5f;
                }
                {
                    f32 v = SF(bss, 0x3EC) - fn_1_6C238(self);
                    if (v < 0.0f) {
                        v += 1.0f;
                    }
                    SW(self, 0x8) = (s32)(v * (f32)fn_1_6C2FC(self, 0));
                }
                SW(self, 0x10) = 0;
                SB(self, 0x1F) = 1;
                break;
            }
        } else {
            do {
                again = 0;
                s32 st = SB(self, 0x1F);
                if (st == 1) {
                    s32 t = SW(self, 0x18);
                    if (t != -1) {
                        if ((s32)(SW(self, 0x8) + t) > fn_1_6C2FC(self, 0)) {
                            SB(self, 0x1F) = 0;
                        }
                        SW(self, 0x18) = -1;
                    }
                    if (SW(self, 0x8) <= 0) {
                        again = 1;
                        SB(self, 0x1F) = 0;
                    }
                } else if (st == 0) {
                    if (SB(bss, 0x3F8) == 0) {
                        SB(bss, 0x3F8) = 1;
                        SF(bss, 0x3F4) = 0.5f;
                    }
                    fn_1_6C054(self, SF(bss, 0x3F4));
                }
            } while (again);
        }
        return 1;
    case 3:
        if (flag) {
            SB(self, 0x1F) = -1;
            fn_1_6C054(self, 0.5f);
        } else if (SB(self, 0x1F) == -1) {
            s32 t = SW(self, 0x18);
            if (t != -1) {
                f32 v = 0.5f + ((f32)t / (f32)fn_1_6C2FC(self, 0));
                if (v > 1.0f) {
                    v -= 1.0f;
                }
                fn_1_6C054(self, v);
                SW(self, 0x18) = -1;
            }
        }
        return 1;
    case 4:
        if (flag) {
            SB(self, 0x1F) = -1;
            switch (b) {
            case 0:
            case 4:
                play(self, 0);
                fn_1_6C054(self, 0.0f);
                SB(self, 0x1F) = 0;
                break;
            case 5:
                play(self, 3);
                fn_1_6C054(self, 0.0f);
                SW(self, 0x8) = fn_1_6C2FC(self, 3);
                SW(self, 0x10) = 0;
                SB(self, 0x1F) = 1;
                break;
            }
        } else {
            do {
                again = 0;
                s32 st = SB(self, 0x1F);
                if (st == 1) {
                    s32 t = SW(self, 0x18);
                    if (t != -1) {
                        fn_1_6C054(self, (f32)t / (f32)fn_1_6C2FC(self, 3));
                        if (SW(self, 0x18) >= SW(self, 0x8)) {
                            SB(self, 0x1F) = 2;
                        } else {
                            SW(self, 0x8) = SW(self, 0x8) - SW(self, 0x18);
                        }
                        SW(self, 0x18) = -1;
                    }
                    if (SW(self, 0x8) <= 0) {
                        again = 1;
                        SB(self, 0x1F) = 2;
                    }
                } else if (st == 2) {
                    play(self, 0);
                    fn_1_6C054(self, (f32)SW(self, 0x10) / (f32)fn_1_6C2FC(self, 0));
                    SB(self, 0x1F) = 0;
                }
            } while (again);
        }
        return 1;
    case 5:
        if (flag) {
            SB(self, 0x1F) = -1;
            switch (b) {
            case 0:
            case 5:
                play(self, 2);
                fn_1_6C054(self, 0.0f);
                SB(self, 0x1F) = 0;
                break;
            case 4:
                play(self, 1);
                fn_1_6C054(self, 0.0f);
                SW(self, 0x8) = fn_1_6C2FC(self, 1);
                SW(self, 0x10) = 0;
                SB(self, 0x1F) = 1;
                break;
            }
        } else {
            do {
                again = 0;
                s32 st = SB(self, 0x1F);
                if (st == 1) {
                    s32 t = SW(self, 0x18);
                    if (t != -1) {
                        fn_1_6C054(self, (f32)t / (f32)fn_1_6C2FC(self, 1));
                        if (SW(self, 0x18) >= SW(self, 0x8)) {
                            SB(self, 0x1F) = 2;
                        } else {
                            SW(self, 0x8) = SW(self, 0x8) - SW(self, 0x18);
                        }
                        SW(self, 0x18) = -1;
                    }
                    if (SW(self, 0x8) <= 0) {
                        again = 1;
                        SB(self, 0x1F) = 2;
                    }
                } else if (st == 2) {
                    play(self, 2);
                    fn_1_6C054(self, (f32)SW(self, 0x10) / (f32)fn_1_6C2FC(self, 2));
                    SB(self, 0x1F) = 0;
                }
            } while (again);
        }
        return 1;
    case 6:
        if (flag) {
            SB(self, 0x1F) = -1;
            switch (b) {
            case 0:
                play(self, 0);
                fn_1_6C054(self, 0.0f);
                SB(self, 0x1F) = 0;
                break;
            case 7:
                play(self, 2);
                fn_1_6C054(self, 0.0f);
                SW(self, 0x8) = fn_1_6C2FC(self, 2);
                SW(self, 0x10) = 0;
                SB(self, 0x1F) = 1;
                break;
            }
        } else {
            do {
                again = 0;
                s32 st = SB(self, 0x1F);
                if (st == 0) {
                    s32 t = SW(self, 0x18);
                    if (t != -1) {
                        fn_1_6C054(self, (f32)t / (f32)fn_1_6C2FC(self, 2));
                        SW(self, 0x18) = -1;
                    }
                } else if (st == 1) {
                    s32 t = SW(self, 0x18);
                    if (t != -1) {
                        fn_1_6C054(self, (f32)t / (f32)fn_1_6C2FC(self, 2));
                        if (t >= SW(self, 0x8)) {
                            SB(self, 0x1F) = 2;
                            SW(self, 0x18) = t - SW(self, 0x8);
                        } else {
                            SW(self, 0x8) = SW(self, 0x8) - t;
                            SW(self, 0x18) = -1;
                        }
                    }
                    if (SW(self, 0x8) <= 0) {
                        again = 1;
                        SB(self, 0x1F) = 2;
                    }
                } else if (st == 2) {
                    play(self, 0);
                    fn_1_6C054(self, (f32)SW(self, 0x10) / (f32)fn_1_6C2FC(self, 0));
                    SB(self, 0x1F) = 0;
                }
            } while (again);
        }
        return 1;
    case 7:
        if (flag) {
            SB(self, 0x1F) = -1;
            switch (b) {
            case 0:
                play(self, 1);
                fn_1_6C054(self, 1.0f);
                SB(self, 0x1F) = 4;
                break;
            case 6: {
                f32 v = -fn_1_6C238(self);
                if (v < 0.0f) {
                    v += 1.0f;
                }
                SW(self, 0x8) = (s32)(v * (f32)fn_1_6C2FC(self, 0));
                SW(self, 0x10) = 0;
                SB(self, 0x1F) = 0;
                break;
            }
            }
        } else {
            do {
                again = 0;
                s32 st = SB(self, 0x1F);
                if (st == 0) {
                    s32 t = SW(self, 0x18);
                    if (t != -1) {
                        if (t >= SW(self, 0x8)) {
                            SB(self, 0x1F) = 1;
                            SW(self, 0x18) = t - SW(self, 0x8);
                        } else {
                            SW(self, 0x8) = SW(self, 0x8) - t;
                            SW(self, 0x18) = -1;
                        }
                    }
                    if (SW(self, 0x8) <= 0) {
                        again = 1;
                        SB(self, 0x1F) = 1;
                    }
                } else if (st == 1) {
                    play(self, 1);
                    fn_1_6C054(self, (f32)SW(self, 0x10) / (f32)fn_1_6C2FC(self, 1));
                    SW(self, 0x8) = fn_1_6C2FC(self, 1) - SW(self, 0x10);
                    SW(self, 0x10) = 0;
                    SB(self, 0x1F) = 2;
                } else if (st == 2) {
                    s32 t = SW(self, 0x18);
                    if (t != -1) {
                        fn_1_6C054(self, (f32)t / (f32)fn_1_6C2FC(self, 1));
                        if (t >= SW(self, 0x8)) {
                            SB(self, 0x1F) = 3;
                        } else {
                            SW(self, 0x8) = SW(self, 0x8) - t;
                        }
                        SW(self, 0x18) = -1;
                    }
                    if (SW(self, 0x8) <= 0) {
                        again = 1;
                        SB(self, 0x1F) = 3;
                    }
                } else if (st == 3) {
                    play(self, 1);
                    fn_1_6C054(self, 1.0f);
                    SB(self, 0x1F) = 4;
                } else if (st == 4) {
                    fn_1_6C054(self, 1.0f);
                }
            } while (again);
        }
        return 1;
    case 8:
        if (flag) {
            SB(self, 0x1F) = -1;
            SB(self, 0x1F) = 0;
            play(self, 1);
            fn_1_6C054(self, 0.0f);
            SW(self, 0x8) = fn_1_6C2FC(self, 1);
            SW(self, 0x10) = 0;
        } else {
            do {
                again = 0;
                s32 st = SB(self, 0x1F);
                if ((u32)st <= 6) {
                    switch (st) {
                    case 0: {
                        s32 t = SW(self, 0x18);
                        if (t != -1) {
                            fn_1_6C054(self, (f32)t / (f32)fn_1_6C2FC(self, 1));
                            if (t >= SW(self, 0x8)) {
                                SB(self, 0x1F) = 1;
                            } else {
                                SW(self, 0x8) = SW(self, 0x8) - t;
                            }
                            SW(self, 0x18) = -1;
                        }
                        if (SW(self, 0x8) <= 0) {
                            again = 1;
                            SB(self, 0x1F) = 1;
                        }
                        break;
                    }
                    case 1:
                        play(self, 0);
                        fn_1_6C054(self, (f32)SW(self, 0x10) / (f32)fn_1_6C2FC(self, 0));
                        SB(self, 0x1F) = 2;
                        fn_1_6C2FC(self, 0);
                        SW(self, 0x8) = -SW(self, 0x10);
                        SW(self, 0x10) = 0;
                        break;
                    case 2:
                        if (SW(self, 0x8) <= 0) {
                            again = 1;
                            SB(self, 0x1F) = 3;
                        }
                        break;
                    case 3:
                        SW(self, 0x8) = 0x5DC - SW(self, 0x10);
                        SW(self, 0x10) = 0;
                        SB(self, 0x1F) = 4;
                        break;
                    case 4:
                        fn_1_6C054(self, 0.0f);
                        if (SW(self, 0x8) <= 0) {
                            again = 1;
                            SB(self, 0x1F) = 5;
                        }
                        break;
                    case 5:
                        SB(self, 0x1F) = 6;
                        fn_1_6C054(self, (f32)SW(self, 0x10) / (f32)fn_1_6C2FC(self, 0));
                        SW(self, 0x8) = (s32)((u32)(f32)fn_1_6C2FC(self, 0) - (u32)SW(self, 0x10));
                        SW(self, 0x10) = 0;
                        break;
                    case 6:
                        if (SW(self, 0x8) <= 0) {
                            again = 1;
                            SB(self, 0x1F) = 1;
                        }
                        break;
                    }
                }
            } while (again);
        }
        return 1;
    case 9:
        if (flag) {
            SB(self, 0x1F) = -1;
            play(self, 0);
            fn_1_6C054(self, 5500.0f / (f32)fn_1_6C2FC(self, 0));
            SW(self, 0x8) = fn_1_6C2FC(self, 0);
            SW(self, 0x10) = 0;
            SB(self, 0x1F) = 0;
        } else {
            do {
                again = 0;
                s32 st = SB(self, 0x1F);
                if (st == 0) {
                    s32 t = SW(self, 0x18);
                    if (t != -1) {
                        f32 v = (f32)(t + 0x157C) / (f32)fn_1_6C2FC(self, 0);
                        if (v > 1.0f) {
                            v -= 1.0f;
                        }
                        fn_1_6C054(self, v);
                        if (SW(self, 0x18) >= SW(self, 0x8)) {
                            SB(self, 0x1F) = 1;
                        } else {
                            SW(self, 0x8) = SW(self, 0x8) - SW(self, 0x18);
                        }
                        SW(self, 0x18) = -1;
                    }
                    if (SW(self, 0x8) <= 0) {
                        again = 1;
                        SB(self, 0x1F) = 1;
                    }
                } else if (st == 1) {
                    fn_1_6C054(self, 5500.0f / (f32)fn_1_6C2FC(self, 0));
                }
            } while (again);
        }
        return 1;
    case 10:
        if (flag) {
            SB(self, 0x1F) = -1;
            switch (b) {
            case 0:
                e = entry(self);
                if (SU(e, 0xAC) != 0) {
                    play(self, SW(e, 0xB0));
                    f32 d = (f32)fn_1_6C2FC(self, SW(e, 0xB0));
                    fn_1_6C054(self, (f32)(u32)SW(e, 0xB4) / d);
                } else {
                    play(self, SW(e, 0xA8));
                    fn_1_6C054(self, 0.0f);
                }
                SB(self, 0x1F) = 0;
                break;
            case 10:
                SB(self, 0x1F) = 0;
                break;
            }
        } else if (SB(self, 0x1F) == 0) {
            e = entry(self);
            if (SU(e, 0xAC) != 0) {
                f32 d = (f32)fn_1_6C2FC(self, SW(e, 0xB0));
                fn_1_6C054(self, (f32)(u32)SW(e, 0xB4) / d);
            } else {
                fn_1_6C054(self, 0.0f);
                fn_1_AB0E8(lbl_1_bss_2B3D4, self, 0);
            }
        }
        return 1;
    case 11:
        if (flag) {
            SB(self, 0x1F) = -1;
            SW(self, 0x10) = 0;
            SB(self, 0x1F) = 0;
            fn_1_6C3D0(self, 2);
        } else {
            do {
                again = 0;
                s32 st = SB(self, 0x1F);
                if ((u32)st <= 0x13) {
                    switch (st) {
                    case 0:
                        play(self, 0xA);
                        fn_1_6C054(self, (f32)SW(self, 0x10) / (f32)fn_1_6C2FC(self, 0xA));
                        SW(self, 0x8) = 0x16A8 - SW(self, 0x10);
                        SW(self, 0x10) = 0;
                        SB(self, 0x1F) = 1;
                        fn_1_AABDC(lbl_1_bss_2B3D4, SW(entry(self), 0xBC), 0xC, 0, -1);
                        if (SW(self, 0x18) != -1) {
                            SW(self, 0x8) = SW(self, 0x8) - SW(self, 0x18);
                            SW(self, 0x18) = -1;
                        }
                        break;
                    case 1:
                        if (SW(self, 0x8) <= 0) {
                            again = 1;
                            SB(self, 0x1F) = 2;
                        } else {
                            fn_1_AB0E8(lbl_1_bss_2B3D4, self, 0);
                        }
                        break;
                    case 2:
                        SW(self, 0x8) = 0x708 - SW(self, 0x10);
                        SW(self, 0x10) = 0;
                        SB(self, 0x1F) = 3;
                        fn_1_AABDC(lbl_1_bss_2B3D4, SW(entry(self), 0xBC), 0xD, 0, -1);
                        break;
                    case 3:
                        if (SW(self, 0x8) <= 0) {
                            again = 1;
                            SB(self, 0x1F) = 4;
                        } else {
                            fn_1_AB0E8(lbl_1_bss_2B3D4, self, 0);
                        }
                        break;
                    case 4:
                        play(self, 0xB);
                        fn_1_6C054(self, (f32)SW(self, 0x10) / (f32)fn_1_6C2FC(self, 0xB));
                        SW(self, 0x8) = fn_1_6C2FC(self, 0xB) - SW(self, 0x10);
                        SW(self, 0x10) = 0;
                        SB(self, 0x1F) = 5;
                        fn_1_AABDC(lbl_1_bss_2B3D4, SW(entry(self), 0xBC), 0xE, 0, -1);
                        break;
                    case 5:
                        if (SW(self, 0x8) <= 0) {
                            again = 1;
                            SB(self, 0x1F) = 6;
                        } else {
                            fn_1_AB0E8(lbl_1_bss_2B3D4, self, 0);
                        }
                        break;
                    case 6:
                        play(self, 0xC);
                        fn_1_6C054(self, (f32)SW(self, 0x10) / (f32)fn_1_6C2FC(self, 0xC));
                        SW(self, 0x8) = 0x5BB - SW(self, 0x10);
                        SW(self, 0x10) = 0;
                        SB(self, 0x1F) = 7;
                        fn_1_AABDC(lbl_1_bss_2B3D4, SW(entry(self), 0xBC), 0xF, 0, -1);
                        fn_1_AB0E8(lbl_1_bss_2B3D4, self, 0);
                        break;
                    case 7:
                        if (SW(self, 0x8) <= 0) {
                            again = 1;
                            SB(self, 0x1F) = 8;
                        } else {
                            fn_1_AB0E8(lbl_1_bss_2B3D4, self, 0);
                        }
                        break;
                    case 8:
                        play(self, 0xD);
                        fn_1_6C054(self, (f32)SW(self, 0x10) / (f32)fn_1_6C2FC(self, 0xD));
                        SW(self, 0x8) = 0x5BB - SW(self, 0x10);
                        SW(self, 0x10) = 0;
                        SB(self, 0x1F) = 9;
                        fn_1_AABDC(lbl_1_bss_2B3D4, SW(entry(self), 0xBC), 0x10, 0, -1);
                        fn_1_AB0E8(lbl_1_bss_2B3D4, self, 0);
                        break;
                    case 9:
                        if (SW(self, 0x8) <= 0) {
                            again = 1;
                            SB(self, 0x1F) = 0xA;
                        } else {
                            fn_1_AB0E8(lbl_1_bss_2B3D4, self, 1);
                        }
                        break;
                    case 10:
                        SW(self, 0x8) = 0x16A8 - SW(self, 0x10);
                        SW(self, 0x10) = 0;
                        SB(self, 0x1F) = 0xB;
                        fn_1_AABDC(lbl_1_bss_2B3D4, SW(entry(self), 0xBC), 0xC, 0, -1);
                        break;
                    case 11:
                        if (SW(self, 0x8) <= 0) {
                            again = 1;
                            SB(self, 0x1F) = 0xC;
                        } else {
                            fn_1_AB0E8(lbl_1_bss_2B3D4, self, 1);
                        }
                        break;
                    case 12:
                        SW(self, 0x8) = 0x708 - SW(self, 0x10);
                        SW(self, 0x10) = 0;
                        SB(self, 0x1F) = 0xD;
                        fn_1_AABDC(lbl_1_bss_2B3D4, SW(entry(self), 0xBC), 0xD, 0, -1);
                        break;
                    case 13:
                        if (SW(self, 0x8) <= 0) {
                            again = 1;
                            SB(self, 0x1F) = 0xE;
                        } else {
                            fn_1_AB0E8(lbl_1_bss_2B3D4, self, 1);
                        }
                        break;
                    case 14:
                        play(self, 0xE);
                        fn_1_6C054(self, (f32)SW(self, 0x10) / (f32)fn_1_6C2FC(self, 0xE));
                        SW(self, 0x8) = fn_1_6C2FC(self, 0xE) - SW(self, 0x10);
                        SW(self, 0x10) = 0;
                        SB(self, 0x1F) = 0xF;
                        fn_1_AABDC(lbl_1_bss_2B3D4, SW(entry(self), 0xBC), 0xE, 0, -1);
                        break;
                    case 15:
                        if (SW(self, 0x8) <= 0) {
                            again = 1;
                            SB(self, 0x1F) = 0x10;
                        } else {
                            fn_1_AB0E8(lbl_1_bss_2B3D4, self, 1);
                        }
                        break;
                    case 16:
                        play(self, 0xF);
                        fn_1_6C054(self, (f32)SW(self, 0x10) / (f32)fn_1_6C2FC(self, 0xF));
                        SW(self, 0x8) = 0x5BB - SW(self, 0x10);
                        SW(self, 0x10) = 0;
                        SB(self, 0x1F) = 0x11;
                        fn_1_AABDC(lbl_1_bss_2B3D4, SW(entry(self), 0xBC), 0xF, 0, -1);
                        fn_1_AB0E8(lbl_1_bss_2B3D4, self, 1);
                        break;
                    case 17:
                        if (SW(self, 0x8) <= 0) {
                            again = 1;
                            SB(self, 0x1F) = 0x12;
                        } else {
                            fn_1_AB0E8(lbl_1_bss_2B3D4, self, 1);
                        }
                        break;
                    case 18:
                        play(self, 0xA);
                        fn_1_6C054(self, (f32)SW(self, 0x10) / (f32)fn_1_6C2FC(self, 0xA));
                        SW(self, 0x8) = 0x5BB - SW(self, 0x10);
                        SW(self, 0x10) = 0;
                        SB(self, 0x1F) = 0x13;
                        fn_1_AABDC(lbl_1_bss_2B3D4, SW(entry(self), 0xBC), 0x10, 0, -1);
                        fn_1_AB0E8(lbl_1_bss_2B3D4, self, 1);
                        break;
                    case 19:
                        if (SW(self, 0x8) <= 0) {
                            again = 1;
                            SB(self, 0x1F) = 0;
                        } else {
                            fn_1_AB0E8(lbl_1_bss_2B3D4, self, 0);
                        }
                        break;
                    }
                }
            } while (again);
        }
        return 1;
    case 12:
        if (flag) {
            SB(self, 0x1F) = -1;
            fn_1_6C3D0(self, 0);
            play(self, 5);
            fn_1_6C054(self, 0.0f);
        }
        return 1;
    case 13:
        if (flag) {
            SB(self, 0x1F) = -1;
            fn_1_6C3D0(self, 2);
            play(self, 6);
            fn_1_6C054(self, 0.0f);
            SB(self, 0x1F) = 0;
        }
        return 1;
    case 14:
        if (flag) {
            SB(self, 0x1F) = -1;
            fn_1_6C3D0(self, 0);
            fn_1_6C1E8(self, 7, SB(self, 0x20), SB(self, 0x21), 1);
            fn_1_6C054(self, 0.0f);
        }
        return 1;
    case 15:
        if (flag) {
            SB(self, 0x1F) = -1;
            fn_1_6C3D0(self, 2);
            fn_1_6C1E8(self, 8, SB(self, 0x20), SB(self, 0x21), 1);
            fn_1_6C054(self, 0.0f);
            SB(self, 0x1F) = 0;
        }
        return 1;
    case 16:
        if (flag) {
            SB(self, 0x1F) = -1;
            fn_1_6C3D0(self, 2);
            play(self, 9);
            fn_1_6C054(self, 0.0f);
            SB(self, 0x1F) = 0;
        }
        return 1;
    }
    return 1;
}
