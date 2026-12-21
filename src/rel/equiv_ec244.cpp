// REL unit .text 0xEC244..0xEC708 (HUD, 4 functions, 1204 bytes). Hand-written
// from the retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_0ec244.s),
// not from the m2c draft: m2c invents extra arguments from leftover registers
// (the 12-argument fn_1_E84B4 call, the 3-argument fn_1_4EDC8 call, the
// argument-less fn_1_59F14 call). Only the GPR and FPR arguments the caller
// actually sets up are passed below.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md):
// - fn_1_EC244: 3-float vector builder (fn_1_59F14 record scaled by 1.5,
//   plus the +0x58..0x60 offset, fn_1_E84B4 transform, minus +0x30..0x38
//   origin, divide by +0x3C/+0x40). Same calls and offsets; the dead stack
//   spills mwcc leaves in the frame are not reproduced.
// - fn_1_EC3D4: active-state test with the +0x158 countdown.
// - fn_1_EC524 / fn_1_EC614: the (state, page) table, written as the
//   range-test ladder that the retail branches implement.
//
// fn_1_EC244 writes to lbl_1_rodata_159CC (0.0f) in both branches; the
// divisor at +0x3C/+0x40 is loaded from the unit's self pointer each time.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))

// engine globals
extern "C" void* lbl_1_bss_12C5C;   // list handle passed to fn_1_4EDC8/4EDD8
extern "C" void* lbl_1_bss_1ED2C;   // engine state; +0x181 flag, +0x198 count
extern "C" u8 lbl_1_bss_3BFC1;      // global flag
extern "C" void* lbl_1_bss_46584;   // +0xB0 flag
extern "C" void* lbl_1_bss_84C0;    // +0x4 -> +0x8 frame delta (ms)
extern "C" f32 lbl_1_data_138BC;    // 1.5f
extern "C" f32 lbl_1_rodata_159CC;  // 0.0f

// callees (retail symbols, other units)
extern "C" void* fn_1_4EDC8(void* list, s32 idx);
extern "C" void* fn_1_4EDD8(void* list, s32 idx);
extern "C" void* fn_1_59F14(void* rec);
// fn_1_E84B4 reads its index in r3 and its vector in r5; r4 is the same
// vector pointer the caller also leaves there, and r6 (a float* to 1.5f) is
// not read by the callee's prologue.
extern "C" void fn_1_E84B4(s32 idx, void* vec_a, void* vec);

extern "C" void fn_1_EC244(void* self, void* out) {
    f32* v = (f32*)out;
    void* hit = fn_1_4EDC8(lbl_1_bss_12C5C, S32(self, 0x1C));
    if (hit != 0) {
        void* rec = fn_1_59F14(hit);
        v[0] = F32(rec, 0x20);
        v[1] = F32(rec, 0x24);
        v[2] = F32(rec, 0x28);
        v[0] = v[0] * lbl_1_data_138BC;
        v[1] = v[1] * lbl_1_data_138BC;
        v[2] = v[2] * lbl_1_data_138BC;
        v[0] = v[0] + F32(hit, 0x58);
        v[1] = v[1] + F32(hit, 0x5C);
        v[2] = v[2] + F32(hit, 0x60);
        fn_1_E84B4(S32(self, 0x1C), out, out);
        v[2] = lbl_1_rodata_159CC;
        v[0] = v[0] - F32(self, 0x30);
        v[1] = v[1] - F32(self, 0x34);
        v[2] = v[2] - F32(self, 0x38);
    } else {
        v[0] = lbl_1_rodata_159CC;
        v[1] = lbl_1_rodata_159CC;
        v[2] = lbl_1_rodata_159CC;
    }
    v[0] = v[0] / F32(self, 0x3C);
    v[1] = v[1] / F32(self, 0x40);
}

extern "C" s32 fn_1_EC3D4(void* self) {
    void* r30 = fn_1_4EDD8(lbl_1_bss_12C5C, S32(self, 0x1C));
    void* r3 = fn_1_4EDC8(lbl_1_bss_12C5C, S32(self, 0x1C));
    if (U8(lbl_1_bss_1ED2C, 0x181) != 0) {
        return 0;
    }
    if ((r30 != 0 && U8(r30, 0x38) != 0) ||
        (r3 != 0 && U8(r3, 0x8CC) != 0) ||
        F32(self, 0x154) > lbl_1_rodata_159CC) {
        return 1;
    }
    if (S32(lbl_1_bss_1ED2C, 0x198) > 0 || lbl_1_bss_3BFC1 != 0) {
        S32(self, 0x158) = 0xFA0;
        return 1;
    }
    s32 left = S32(self, 0x158);
    if (left > 0 && U8(lbl_1_bss_46584, 0xB0) == 0) {
        s32 delta = S32(PTR(lbl_1_bss_84C0, 4), 8);
        S32(self, 0x158) = left - delta;
        if (S32(self, 0x158) <= 0) {
            S32(self, 0x158) = 0;
        }
    }
    return S32(self, 0x158) > 0;
}

// (state a, page b) -> visible, in the retail branch order: a < 5 first
// (a == 1, then a in 2..4 sharing one row, then a == 0, else a < 0), then
// a in 5..12 split at 9. Rows: a == 0 -> b 2; a == 1 -> b 1; a in 2..4 ->
// b 3..5; a in 5..8 -> b 6..9; a in 9..12 -> b 11..14.
extern "C" s32 fn_1_EC524(void* unused, s32 a, s32 b) {
    u8 hit;
    if (a < 5) {
        if (a != 1) {
            if (a < 1) {
                if (a < 0) {
                    return 0;
                }
                return b == 2;
            }
            hit = 1;
            if ((u8)((u32)(b - 3) <= 1U) == 0) {
                hit = 0;
            }
            if (hit == 0 && b != 5) {
                return 0;
            }
            return 1;
        }
        return b == 1;
    }
    if (a < 13) {
        if (a < 9) {
            hit = 0;
            if (b == 6 || b == 8 || b == 7 || b == 9) {
                return 1;
            }
            return hit;
        }
        hit = 0;
        if (b == 11 || b == 13 || b == 12 || b == 14) {
            return 1;
        }
        return hit;
    }
    return 0;
}

extern "C" s32 fn_1_EC614(void* self, s32 b) {
    s32 a = S32(self, 0xE8);
    u8 hit;
    if (a < 5) {
        if (a != 1) {
            if (a < 1) {
                if (a < 0) {
                    return 0;
                }
                return b == 2;
            }
            hit = 1;
            if ((u8)((u32)(b - 3) <= 1U) == 0) {
                hit = 0;
            }
            if (hit == 0 && b != 5) {
                return 0;
            }
            return 1;
        }
        return b == 1;
    }
    if (a < 13) {
        if (a < 9) {
            hit = 0;
            if (b == 6 || b == 8 || b == 7 || b == 9) {
                return 1;
            }
            return hit;
        }
        hit = 0;
        if (b == 11 || b == 13 || b == 12 || b == 14) {
            return 1;
        }
        return hit;
    }
    return 0;
}
