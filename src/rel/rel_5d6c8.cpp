// REL unit .text 0x5D6C8..0x5F8B8 (hot census function fn_1_5D6C8).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): the per-frame race-HUD
// voice-cue driver. It decays the two +0xC38/+0xC4C widgets with the frame
// delta, enables the state widgets from the racer record (+8), plays the
// mode-id voice cues (fn_1_1035B0) and one-shot sounds (fn_1_1031B8 on the
// lbl_1_data_B318 names) for boost/hit/item transitions, runs the
// fn_1_5F8B8/fn_1_5FB4C speed HUD, tracks lap-progress changes for the
// group-4 racers, and finally scans the other racers for a near-equal lap
// time with a large heading difference to play an overtake cue.
// Offsets, calls and arguments from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_05d6c8.s); the m2c draft drops or
// shifts several fn_1_1031B8/fn_1_1032D0/fn_1_103308 arguments, which were
// restored from the register setup at each call site. Retail also leaves
// &lbl_1_rodata_14690 (the 1.0f constant loaded into f1) sitting in r4 at
// the +0x2A4 vtable call below and the lap float in f1 at the fn_1_E340
// call: both callees take only (this, f32) / (dst, src), so those leftover
// registers are not arguments here.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#define B(p, off) ((u8*)(p) + (off))
#define U8(p, off) (*(u8*)B(p, off))
#define S32(p, off) (*(s32*)B(p, off))
#define U32(p, off) (*(u32*)B(p, off))
#define F32(p, off) (*(f32*)B(p, off))
#define PTR(p, off) (*(void**)B(p, off))

extern void* lbl_1_bss_43CDC; // voice/UI manager, null until created
extern void* lbl_1_bss_84C0;  // timing source object
extern void* lbl_1_bss_12C5C; // entry table for fn_1_4EDD8
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_1ED2C;
extern void* lbl_1_bss_14254; // racer list object for the tail scan
extern u8 lbl_1_data_B318[];  // sound-name table

extern "C" {
void fn_1_106454(void* obj, f32* posA, f32* posB, f32 dt, f32 f);
void fn_1_106270(void* obj, s32 enable, void* posA, void* posB, f32 scale);
s32 fn_1_1031B8(void* mgr, void* name, void* pos, s32 a, s32 b, f32 f1, f32 f2);
void fn_1_1032D0(void* mgr, s32 id, void* pos, s32 a, f32 f1, f32 f2);
void fn_1_103308(void* mgr, s32 id);
s32 fn_1_1035B0(void* mgr, void* pos, s32 voice, s32 cat);
s32 fn_1_103380(void* mgr, s32 id, s32 code);
s32 fn_1_612E0(void* self);
void* fn_1_4EDD8(void* table, s32 idx);
void fn_1_E340(void** dst, void* src);
void fn_1_1F9D8(void** dst, void* src);
void fn_1_5F8B8(void* self, void* mgr, void* posA, void* posB, f32 scale);
void fn_1_5FB4C(void* self, void* mgr, void* posA, void* posB, f32 scale);
}

// Character/mode byte (+0xC) -> voice id (retail jump tables in .data).
static s32 mode_id(u8 m) {
    switch (m) {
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

// Character/mode byte -> group 0..4 (retail jump tables in .data).
static s32 char_group(u8 m) {
    switch (m) {
    case 1:
    case 2:
    case 3:
    case 14:
        return 0;
    case 4:
    case 5:
    case 6:
    case 13:
        return 1;
    case 10:
    case 11:
    case 12:
    case 15:
        return 2;
    case 7:
    case 8:
    case 9:
    case 16:
        return 3;
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
        return 4;
    default:
        return 0;
    }
}

typedef f32 (*FloatFn)(void*, f32);

extern "C" void fn_1_5D6C8(void* self) {
    void* ui = lbl_1_bss_43CDC;
    if (ui == 0) {
        return;
    }
    void* rec = PTR(self, 8); // racer record
    u8* data = lbl_1_data_B318;

    // Frame delta in seconds and the clamped speed factor.
    f32 dt = (f32)U32(PTR(lbl_1_bss_84C0, 4), 8) / 1000.0f;
    f32 raw = (F32(rec, 0x6C) - 0.5f) / 40.0f;
    f32 clamped = 0.0f;
    if (raw >= 0.0f) {
        clamped = raw;
    }
    if (clamped > 1.0f) {
        clamped = 1.0f;
    }

    f32 posA[3];
    f32 posB[3];
    posA[0] = F32(self, 0x58);
    posA[1] = F32(self, 0x5C);
    posA[2] = F32(self, 0x60);
    posB[0] = F32(rec, 0x54);
    posB[1] = F32(rec, 0x58);
    posB[2] = F32(rec, 0x5C);

    if (S32(self, 0xCDC) == 1 && U8(rec, 0x9B) != 0 && U8(self, 0xC38) == 0) {
        U8(self, 0xC38) = 1;
        F32(self, 0xC3C) = 0.0f;
        S32(self, 0xC40) = 0;
    }
    fn_1_106454(B(self, 0xC38), posA, posB, dt, 0.0f);
    if (S32(self, 0xCDC) == 1 && U8(rec, 0x2A) != 0 && U8(self, 0xC4C) == 0) {
        U8(self, 0xC4C) = 1;
        F32(self, 0xC50) = 0.0f;
        S32(self, 0xC54) = 0;
    }
    fn_1_106454(B(self, 0xC4C), posA, posB, dt, 0.0f);

    fn_1_106270(B(self, 0x968), S32(self, 0xCDC) == 1 && U8(rec, 0x30) == 0 &&
                                     (U8(rec, 0x34) == 0 || U8(rec, 0x35) != 0),
                posA, posB, clamped);
    fn_1_106270(B(self, 0x98C), S32(self, 0xCDC) == 1 && U8(rec, 0x30) != 0, posA, posB, clamped);
    fn_1_106270(B(self, 0x9B0), S32(self, 0xCDC) == 1 && U8(rec, 0x30) != 0, posA, posB, clamped);

    void* item = PTR(self, 0x40);
    if (item != 0) {
        s32 en = 0;
        if (S32(PTR(lbl_1_bss_84C0, 0x10), 0xC) != 0 &&
            ((s8)U8(item, 0x1E) == 1 || (s8)U8(item, 0x1E) == 0) && U8(item, 0x1C) == 0) {
            en = 1;
        }
        fn_1_106270(B(self, 0xC14), S32(self, 0xCDC) == 1 && en, posA, 0, 0.0f);
    }

    fn_1_106270(B(self, 0xA40), S32(self, 0xCDC) == 1 && U8(rec, 0x31) != 0 && U8(rec, 0x30) == 0,
                posA, 0, 0.0f);
    fn_1_106270(B(self, 0xA64), S32(self, 0xCDC) == 1 && U8(rec, 0x31) != 0 && U8(rec, 0x30) != 0,
                posA, 0, 0.0f);

    if ((S32(self, 0xA5C) == 2 || S32(self, 0xA80) == 2) && S32(self, 0xCDC) == 1) {
        fn_1_1035B0(ui, B(self, 0x58), mode_id(U8(self, 0xC)), 6);
    }

    // One-shot sound when the +0x40 state byte of the record changes.
    if (S32(self, 0xCDC) == 1) {
        u8 state = U8(self, 0x8E5);
        if (state != U8(rec, 0x40)) {
            u8* icon = 0;
            if (state != 0) {
                if (U8(rec, 0x30) != 0) {
                    icon = B(data, 0xC48);
                } else if (U32(rec, 0x2C) == 0x11) {
                    icon = B(data, 0xC5C);
                } else if (U8(self, 0x8E4) != 0) {
                    icon = B(data, 0xC0);
                } else if (F32(rec, 0x4C) < 0.0f) {
                    icon = B(data, 0xD4);
                } else {
                    icon = B(data, 0xE8);
                }
            } else if (U8(rec, 0x41) != 0) {
                icon = B(data, 0xC70);
            }
            if (icon != 0) {
                fn_1_1031B8(ui, icon, B(self, 0x58), 0, 0, 0.0f, 1.0f);
            }
        }
    }

    // Boost sound (+0x450/+0x2A) with the +0x451/+0x29 fallback widget.
    s32 boostWidget = 0;
    if (S32(self, 0xCDC) == 1 &&
        ((U8(self, 0x84) != 0 && U8(PTR(self, 0x8D0), 0x450) != 0) ||
         (U8(self, 0x84) == 0 && U8(rec, 0x2A) != 0))) {
        fn_1_1031B8(ui, B(data, 0xC80), B(self, 0x58), 0, 0, clamped, 1.0f);
        fn_1_1035B0(ui, B(self, 0x58), mode_id(U8(self, 0xC)), 5);
    } else {
        if ((U8(self, 0x84) != 0 && U8(PTR(self, 0x8D0), 0x451) != 0) ||
            (U8(self, 0x84) == 0 && U8(rec, 0x29) != 0)) {
            boostWidget = 1;
        }
    }
    fn_1_106270(B(self, 0xBF0),
                S32(self, 0xCDC) == 1 && boostWidget && F32(rec, 0x6C) > 1.0f, B(self, 0x58), 0,
                clamped);
    fn_1_106270(B(self, 0x9F8), S32(self, 0xCDC) == 1 && U8(rec, 0x48) != 0 && U8(rec, 0x30) == 0,
                B(self, 0x58), 0, 0.0f);
    fn_1_106270(B(self, 0xA1C), S32(self, 0xCDC) == 1 && U8(rec, 0x48) != 0 && U8(rec, 0x30) != 0,
                B(self, 0x58), 0, 0.0f);

    // Entry-driven sounds for the indexed entry at +0x8B0.
    if (S32(self, 0x8B0) != -1) {
        void* ent = fn_1_4EDD8(lbl_1_bss_12C5C, S32(self, 0x8B0));
        s32 v4 = S32(PTR(ent, 0x40), 4);
        if (S32(self, 0xC68) == 0xB && v4 == 0) {
            fn_1_1031B8(ui, B(data, 0xC90), 0, 0, 0, 0.0f, 1.0f);
        }
        S32(self, 0xC68) = v4;
        u8 b28 = U8(ent, 0x28);
        u8 b29 = U8(ent, 0x29);
        u8 b2A = U8(ent, 0x2A);
        if ((U8(self, 0xCA0) == 0 && b28 != 0) || (U8(self, 0xCA1) == 0 && b29 != 0) ||
            (U8(self, 0xCA2) == 0 && b2A != 0)) {
            fn_1_1031B8(ui, B(data, 0xCB0), 0, 0, 0, 0.0f, 1.0f);
        }
        U8(self, 0xCA0) = b28;
        U8(self, 0xCA1) = b29;
        U8(self, 0xCA2) = b2A;
        if (U8(PTR(ent, 4), 0x458) != 0) {
            fn_1_1031B8(ui, B(data, 0xCC0), B(self, 0x58), 0, 0, clamped, 1.0f);
        }
    }

    fn_1_106270(B(self, 0xBA8), S32(self, 0xCDC) == 1 && U8(rec, 0x34) != 0 && U8(rec, 0x35) == 0,
                B(self, 0x58), 0, 0.0f);
    if (S32(self, 0xCDC) == 1 && S32(self, 0xBC4) == 2) {
        fn_1_1035B0(ui, B(self, 0x58), mode_id(U8(self, 0xC)), 9);
    }
    fn_1_106270(B(self, 0xBCC),
                S32(self, 0xCDC) == 1 && U8(rec, 0x20) != 0 && F32(rec, 0x6C) > F32(self, 0x8F0) &&
                    F32(rec, 0x50) > 0.8f && U8(rec, 0x40) == 0,
                B(self, 0x58), 0, 0.0f);

    fn_1_5F8B8(self, ui, posA, posB, clamped);
    fn_1_5FB4C(self, ui, posA, posB, clamped);

    if (S32(self, 0xCDC) == 1 && U8(rec, 0x42) != 0 && U8(self, 0x8E4) == 0) {
        fn_1_1035B0(ui, B(self, 0x58), mode_id(U8(self, 0xC)), 1);
    }

    // Edge-triggered voice cues on the record bytes copied at the end.
    if (S32(self, 0xCDC) == 1) {
        u8 prev = U8(self, 0xC7D);
        if (prev != U8(rec, 0x9A)) {
            if (prev != 0) {
                fn_1_1031B8(ui, B(data, 0xCD0), B(self, 0x58), 0, 0, 0.0f, 1.0f);
            } else {
                fn_1_1035B0(ui, B(self, 0x58), mode_id(U8(self, 0xC)), 8);
                fn_1_1031B8(ui, B(data, 0xCE4), B(self, 0x58), 0, 0, 0.0f, 1.0f);
            }
        }
    }
    if (S32(self, 0xCDC) == 1 && U8(self, 0xC7E) == 0 && U8(rec, 0x9B) != 0) {
        fn_1_1035B0(ui, B(self, 0x58), mode_id(U8(self, 0xC)), 7);
    }
    if (S32(self, 0xCDC) == 1 && U8(self, 0xC80) == 0 && U8(rec, 0x9D) != 0) {
        fn_1_1035B0(ui, B(self, 0x58), mode_id(U8(self, 0xC)), 0xB);
    }
    if (S32(self, 0xCDC) == 1 && U8(self, 0xC74) == 0 && U8(rec, 0x99) != 0) {
        fn_1_1035B0(ui, B(self, 0x58), mode_id(U8(self, 0xC)), 5);
    }

    if (S32(self, 0x8B0) != -1 && S32(self, 0xCDC) == 1 && U8(self, 0xD04) == 0 &&
        U8(rec, 0x36) != 0) {
        fn_1_103380(ui, fn_1_612E0(self), 0x24);
    }

    // Flag word bit 20 through +0x904 -> +8 -> +4, edge triggered at +0xD05.
    {
        u32 flags = U32(PTR(PTR(self, 0x904), 8), 4);
        u8 bit = (flags >> 20) & 1;
        if (U8(self, 0xD05) == 0 && bit != 0) {
            fn_1_103380(ui, fn_1_612E0(self), 0x51);
        }
        U8(self, 0xD05) = bit;
    }

    if (S32(self, 0xCDC) == 1 && U8(self, 0xC7F) == 0 && U8(rec, 0x9C) != 0) {
        fn_1_1035B0(ui, B(self, 0x58), mode_id(U8(self, 0xC)), 6);
    }

    // Flag bit 9 (same chain) and the record +0xBC float vs 1.0: edge sound
    // at +0xCC8, plus the +0xCA4 widget scaled by 0.25 - +0xBC.
    {
        u32 flags = U32(PTR(PTR(self, 0x904), 8), 4);
        u8 bit9 = (flags >> 9) & 1;
        u8 geOne = F32(rec, 0xBC) >= 1.0f ? 1 : 0;
        if (geOne != 0 && U8(self, 0xCC8) == 0) {
            fn_1_1031B8(ui, B(data, 0xCF8), B(self, 0x58), 0, 0, 0.0f, 1.0f);
        }
        f32 bc = F32(rec, 0xBC);
        fn_1_106270(B(self, 0xCA4), bit9 && bc < 0.25f, B(self, 0x58), 0, 0.25f - bc);
        U8(self, 0xCC8) = geOne;
    }

    // Looping sound at +0xCD4 while the record +0xB2 byte is set.
    if (U8(rec, 0xB2) != 0) {
        if (S32(self, 0xCD4) == -1) {
            u8* icon;
            if (S32(lbl_1_bss_28B0, 0x17C) == 0x14) {
                icon = B(data, 0xD0C);
            } else if (U8(lbl_1_bss_1ED2C, 0x181) != 0) {
                icon = B(data, 0xD24);
            } else {
                icon = B(data, 0xD3C);
            }
            S32(self, 0xCD4) = fn_1_1031B8(ui, icon, B(self, 0x58), 0, 1, 0.0f, 1.0f);
        } else {
            fn_1_1032D0(ui, S32(self, 0xCD4), B(self, 0x58), 0, 0.0f, 1.0f);
        }
    } else if (S32(self, 0xCD4) != -1) {
        fn_1_103308(ui, S32(self, 0xCD4));
        S32(self, 0xCD4) = -1;
    }

    fn_1_106270(B(self, 0xCE0), S32(self, 0xCDC) == 1 && U8(rec, 0x99) != 0, B(self, 0x58), 0,
                0.0f);

    if (S32(self, 0xCCC) < S32(rec, 0xCC) && S32(lbl_1_bss_28B0, 0x180) == 0 &&
        S32(lbl_1_bss_28B0, 0x184) == 4 && char_group(U8(self, 0xC)) == 4) {
        fn_1_103380(ui, mode_id(U8(self, 0xC)), 0x10);
    }

    // Lap-progress cues for group 4 (and the -1 state for the others),
    // timed by the +0x10/+0xC counter of the timing source.
    s32 now = S32(PTR(lbl_1_bss_84C0, 0x10), 0xC);
    if (char_group(U8(self, 0xC)) == 4) {
        if (S32(rec, 0x90) == 1) {
            if (S32(self, 0xCDC) == 1 && now > S32(self, 0xD08)) {
                void* rnd = PTR(ui, 0x2A4);
                f32 rv = ((FloatFn)(*(void***)rnd)[0x20 / 4])(rnd, 1.0f);
                s32 cat;
                if (rv < 0.5f) {
                    cat = 0x12;
                    S32(self, 0xD1C) = 1;
                } else {
                    cat = 0x14;
                    S32(self, 0xD1C) = 2;
                }
                if (fn_1_1035B0(ui, B(self, 0x58), mode_id(U8(self, 0xC)), cat) != 0) {
                    S32(self, 0xD08) = now + 0x4E20;
                } else {
                    S32(self, 0xD1C) = 0;
                }
            }
        } else {
            S32(self, 0xD08) = now + 0x4E20;
        }
        u8 mode = U8(self, 0xC);
        if (!(mode >= 0x16 && mode < 0x1B) && S32(self, 0xD14) == 1 && now > S32(self, 0xD0C) + 0x5DC) {
            if (fn_1_103380(ui, mode_id(mode), 0xF) != 0) {
                S32(self, 0xD14) = 0;
            }
        }
    } else if (S32(self, 0xD14) == -1 && S32(self, 0xCDC) == 1 && now > S32(self, 0xD0C) + 0x640) {
        fn_1_1035B0(ui, B(self, 0x58), mode_id(U8(self, 0xC)), 0xD);
        S32(self, 0xD14) = 0;
    }

    {
        s32 prevLap = S32(self, 0xD10);
        s32 lap = S32(rec, 0x90);
        if (prevLap > 0 && prevLap != lap) {
            S32(self, 0xD14) = lap - prevLap;
            S32(self, 0xD0C) = now;
        }
        S32(self, 0xD10) = lap;
    }

    // Overtake scan: another racer at (almost) the same lap position with a
    // heading difference beyond +-2.1 plays a cue.
    if (S32(self, 0x8B0) != -1 && now > S32(self, 0xD18)) {
        void* list = lbl_1_bss_14254;
        f32 myLapEnd = (f32)U32(rec, 0x8C) + F32(rec, 0x94);
        void* first;
        void* cur;
        void* end;
        fn_1_E340(&first, list);
        cur = first;
        for (;;) {
            fn_1_1F9D8(&end, list);
            if (cur == end) {
                break;
            }
            void* other = PTR(cur, 8);
            s32 played = 0;
            if (other != self && other != 0 && PTR(other, 8) != 0) {
                void* otherRec = PTR(other, 8);
                f32 diff = myLapEnd - ((f32)U32(otherRec, 0x8C) + F32(otherRec, 0x94));
                if (diff < 0.02f && diff > -0.02f) {
                    f32 angle = F32(rec, 0x3C) - F32(otherRec, 0x3C);
                    if (diff > 0.01f) {
                        if (angle < -2.1f) {
                            played = fn_1_1035B0(ui, B(other, 0x58), mode_id(U8(other, 0xC)),
                                                 char_group(U8(other, 0xC)) == 4 ? 0x11 : 0xC);
                        }
                    } else if (diff < -0.01f && angle > 2.1f) {
                        if (char_group(U8(other, 0xC)) == 4) {
                            played = fn_1_1035B0(ui, B(other, 0x58), mode_id(U8(other, 0xC)), 0xE);
                        } else {
                            played = fn_1_1035B0(ui, B(self, 0x58), mode_id(U8(self, 0xC)), 0xC);
                        }
                    }
                }
            }
            if (played != 0) {
                S32(self, 0xD18) = now + 0x2AF8;
                break;
            }
            cur = PTR(cur, 0);
        }
    }

    U8(self, 0xC7C) = U8(rec, 0x98);
    U8(self, 0xC7D) = U8(rec, 0x9A);
    U8(self, 0xC7E) = U8(rec, 0x9B);
    U8(self, 0xC7F) = U8(rec, 0x9C);
    U8(self, 0xC80) = U8(rec, 0x9D);
    U8(self, 0xC81) = U8(rec, 0x34);
    U8(self, 0xC82) = U8(rec, 0x35);
    S32(self, 0xCCC) = S32(rec, 0xCC);
    S32(self, 0xCD0) = S32(rec, 0xC8);
    U8(self, 0xD04) = U8(rec, 0x36);
}
