// REL unit .text 0x53774..0x542BC (hot census functions, front end): the
// per-frame update of the race HUD/screen object fn_1_53D84 and its five
// helpers. fn_1_53D84 pulls the tracked position from the scene camera, drives
// the "new best" / "wrong way" prompts through the race state at
// lbl_1_bss_27C0, decays the six distance counters by the frame delta, runs
// the countdown timer at +0x140, and blends the speed-gauge needle at +0x168
// from the frame delta and the per-kart gauge rate at lbl_1_bss_3ECE4+0x50C.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, field offsets and
// constants as retail; mwcc schedules the float update chain differently.
//
// Every call argument count and every field offset below was read from the
// retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_053774.s).

typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S8(p, off) (*(s8*)((u8*)(p) + (off)))
#define S16(p, off) (*(s16*)((u8*)(p) + (off)))
#define U16(p, off) (*(u16*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define U32(p, off) (*(u32*)((u8*)(p) + (off)))
#define FL(p, off) (*(f32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))

extern "C" void* lbl_1_bss_3ECE4;
extern "C" void* lbl_1_bss_27C0;
extern "C" void* lbl_1_bss_967C;
extern "C" void* lbl_1_bss_36DB4;
extern "C" void* lbl_1_bss_9A2C;
extern "C" void* lbl_1_bss_1E6F0;
extern "C" void* lbl_1_bss_1ED2C;
extern "C" void* lbl_1_bss_84C0;
extern "C" u8 lbl_1_rodata_180[];
extern "C" f32 lbl_1_rodata_14618;
extern "C" f32 lbl_1_rodata_14620;
extern "C" f32 lbl_1_rodata_14624;
extern "C" f32 lbl_1_rodata_14628;
extern "C" f64 lbl_1_rodata_14630;

extern "C" void fn_1_2D79C(void* out, void* obj, s32 a, s32 b);
extern "C" void fn_1_2B4A0(void* out, void* in);
extern "C" void fn_1_2913B0(s32 a, f32* v, void* m);
extern "C" void fn_1_307C4(void* a, void* b, s32 c, s32 d);
extern "C" void fn_1_55F8C(void* self);
extern "C" void fn_1_564B4(void* self, s32 a);
extern "C" void fn_1_566B8(void* self);
extern "C" void fn_1_567B0(void* self);
extern "C" void fn_1_569D8(void* self);
extern "C" u8 fn_1_56EDC(void* self);
extern "C" void fn_1_570C8(void* self);
extern "C" void fn_1_57184(void* self);
extern "C" void fn_1_573D4(void* self, s32 a);
extern "C" void fn_1_579A8(void* self, s32 a);
extern "C" void fn_1_57B2C(void* self, s32 a);
extern "C" void fn_1_8B334(s32 a, f32*, void*);
extern "C" void fn_1_944E4(void* a, s32 b);
extern "C" void fn_1_B52BC(s32 a);
extern "C" void fn_1_C1530(void* a, s32 b, s32 c);
extern "C" u8 fn_1_C15BC(void* a, s32 bit);
extern "C" void fn_1_C16EC(void* a, f32 f1, f32 f2);
extern "C" void fn_1_D8A7C(s32 a);
extern "C" void fn_1_7D494(s32 a);
extern "C" void fn_1_7D4B8(s32 a, void* b);

static s32 max0(s32 x) {
    return x & ~(x >> 31);
}

// 0x53774: nearest-entity count for the HUD, returns 1 if the tracked object
// at +0x158 is inside the squared radius at lbl_1_bss_3ECE4+0x504.
extern "C" s32 fn_1_53774(u8* self) {
    f32 f31 = FL(lbl_1_bss_3ECE4, 0x504) * FL(lbl_1_bss_3ECE4, 0x504);

    if (!(S32(self, 0x38) & 2))
        return 0;
    if (S32(lbl_1_bss_27C0, 0x60) == 0)
        return 0;
    if (S32(lbl_1_bss_27C0, 0x54) == 4)
        return 0;
    {
        void* o = PTR(self, 0x158);
        if (o != 0) {
            f32 dx = FL(self, 0x10) - FL(o, 0x10);
            f32 dy = FL(self, 0x14) - FL(o, 0x14);
            f32 dz = FL(self, 0x18) - FL(o, 0x18);
            if (dx * dx + dy * dy + dz * dz < f31)
                return 1;
        }
    }
    {
        s32 r29 = S32(self, 0xDC);
        s32 count;
        struct {
            void* a;
            void* b;
            u32 c;
            u8 d;
        } it;
        void* cur;
        u32 key;
        u32 tag;
        u32 guard;

        if (r29 == 0 || r29 == 5)
            return 0;
        count = 0;
        fn_1_2D79C(&it, lbl_1_bss_967C, 4, 0xFF);
        cur = it.b;
        key = it.c;
        tag = it.d;
        guard = key + 0x10000;
        for (;;) {
            void* x;
            fn_1_2B4A0(&x, it.a);
            if (x == cur)
                return count;
            {
                void* item = PTR(cur, 8);
                if (item != self && r29 == S32(item, 0xDC)) {
                    f32 dx = FL(self, 0x10) - FL(item, 0x10);
                    f32 dy = FL(self, 0x14) - FL(item, 0x14);
                    f32 dz = FL(self, 0x18) - FL(item, 0x18);
                    if (dx * dx + dy * dy + dz * dz < f31)
                        count++;
                }
            }
            cur = PTR(cur, 0);
            {
                void* y;
                fn_1_2B4A0(&y, it.a);
                while (y != cur) {
                    void* item;
                    if (guard == 0xFFFF)
                        break;
                    item = PTR(cur, 8);
                    if (key & S32(item, 0x38))
                        break;
                    if (tag == U8(item, 8))
                        break;
                    cur = PTR(cur, 0);
                    fn_1_2B4A0(&y, it.a);
                }
            }
        }
    }
}

// 0x53A74: reset the five counter words then rebuild.
extern "C" void fn_1_53A74(void* self) {
    S32(self, 0x94) = 0;
    S32(self, 0x8C) = 0;
    S32(self, 0x90) = 0;
    S32(self, 0x98) = 0;
    S32(self, 0x9C) = 0;
    fn_1_55F8C(self);
}

// 0x53AAC: place the object at a world position and update its option/RNG
// bookkeeping for the current race state.
extern "C" void fn_1_53AAC(u8* self, f32* pos, void* arg2) {
    f32 f2;
    f32 f1;
    f32 f0;

    fn_1_8B334(S32(self, 0x78), pos, arg2);
    f2 = pos[0];
    f1 = pos[1];
    f0 = pos[2];
    FL(self, 0x10) = f2;
    FL(self, 0x14) = f1;
    FL(self, 0x18) = f0;
    if (PTR(self, 0x7C) != 0) {
        FL(PTR(self, 0x7C), 8) = f2;
        FL(PTR(self, 0x7C), 0xC) = f1;
        FL(PTR(self, 0x7C), 0x10) = f0;
    }
    if (lbl_1_rodata_180[S32(lbl_1_bss_27C0, 0x124)] != 0 &&
        S32(lbl_1_bss_27C0, 0x54) == 4 && S32(lbl_1_bss_27C0, 0x74) != 0) {
        s32 idx;
        s32* slot;
        s32 old;
        S32(self, 0xE8) = S32(self, 0xE8) + 1;
        idx = S32(self, 0xD4);
        slot = (s32*)((u8*)self + idx * 4);
        old = S32(slot, 0x10C);
        S32(slot, 0x10C) = old + 1;
        fn_1_307C4(lbl_1_bss_9A2C, self, 0, old);
    }
    fn_1_564B4(self, 3);
    fn_1_573D4(self, 2);
    if (U8(self, 0x151) != 0) {
        fn_1_57B2C(self, 0);
        fn_1_D8A7C((s32)lbl_1_bss_36DB4);
    }
    if (fn_1_56EDC(self))
        fn_1_570C8(self);
}

// 0x53C18: start the 0x6D6-tick timer at +0x140 once, latch the flag at +0x144
// from the argument.
extern "C" void fn_1_53C18(u8* self, u32 a1) {
    if (S32(self, 0x140) != 0)
        return;
    S32(self, 0x140) = 0x6D6;
    U8(self, 0x144) = (a1 == 0);
}

// 0x53C40: copy the descriptor (5 floats + 8 bytes at +0x14) into +0x5C, and
// when the warning is active blank the gauge and clamp it from the kart state.
extern "C" void fn_1_53C40(u8* self, u8* arg) {
    void* r5 = PTR(self, 0x160);
    s32 r6 = 0;
    f32 f2;
    s32 i;

    if (r5 != 0 && U8(r5, 0xB8) != 0) {
        FL(r5, 0xB0) = FL(arg, 0);
        FL(r5, 0xB4) = FL(arg, 8);
        S32(self, 0x164) = 0x1F4;
        r6 = 1;
    } else if (S32(self, 0x164) > 0) {
        r6 = 1;
    }
    FL(self, 0x5C) = FL(arg, 0);
    FL(self, 0x60) = FL(arg, 4);
    FL(self, 0x64) = FL(arg, 8);
    FL(self, 0x68) = FL(arg, 0xC);
    FL(self, 0x6C) = FL(arg, 0x10);
    for (i = 0; i < 8; i++)
        U8(self, 0x70 + i) = U8(arg, 0x14 + i);
    if (r6 == 0)
        return;
    f2 = lbl_1_rodata_14620;
    FL(self, 0x5C) = f2;
    FL(self, 0x60) = f2;
    FL(self, 0x64) = f2;
    FL(self, 0x68) = f2;
    FL(self, 0x6C) = f2;
    U8(self, 0x70) = 0;
    U8(self, 0x71) = 0;
    U8(self, 0x73) = 0;
    r5 = PTR(self, 0x78);
    if (r5 == 0)
        return;
    if (S32(r5, 0x3E0) == 3) {
        FL(self, 0x64) = lbl_1_rodata_14624;
        return;
    }
    if (FL(r5, 0x42C) > lbl_1_rodata_14628 || FL(r5, 0x4C8) > f2) {
        FL(self, 0x6C) = lbl_1_rodata_14624;
        return;
    }
}

// 0x53D84: per-frame HUD update (see the file header).
extern "C" s32 fn_1_53D84(u8* self) {
    f32 v[3];
    f32 m[4];
    f32 f2;
    f32 f1;
    f32 f0;
    s32 delta;

    fn_1_567B0(self);
    fn_1_2913B0(S32(PTR(PTR(PTR(self, 0x78), 0x2C), 0), 0x94), v, m);
    FL(self, 0x10) = v[0];
    FL(self, 0x14) = v[1];
    FL(self, 0x18) = v[2];
    if (U8(self, 0x72) != 0) {
        if (U8(self, 0x84) == 0) {
            U8(self, 0x84) = 1;
            if (S32(PTR(self, 0x78), 0x3E0) != 0xD)
                fn_1_B52BC(S32(self, 0x80));
        }
    } else {
        U8(self, 0x84) = 0;
    }
    if (S32(lbl_1_bss_27C0, 0x54) == 6) {
        if (U8(self, 0x75) != 0) {
            if (U8(self, 0x16C) == 0) {
                U8(self, 0x16C) = 1;
                fn_1_7D494((s32)lbl_1_bss_1E6F0);
            }
        } else {
            U8(self, 0x16C) = 0;
        }
        if (U8(self, 0x76) != 0) {
            if (U8(self, 0x16D) == 0) {
                U8(self, 0x16D) = 1;
                fn_1_7D4B8((s32)lbl_1_bss_1E6F0, self);
            }
        } else {
            U8(self, 0x16D) = 0;
        }
    }
    f2 = FL(self, 0x10);
    f1 = FL(self, 0x14);
    f0 = FL(self, 0x18);
    FL(PTR(self, 0x7C), 8) = f2;
    FL(PTR(self, 0x7C), 0xC) = f1;
    FL(PTR(self, 0x7C), 0x10) = f0;
    fn_1_C16EC(PTR(self, 0x88), f1, f2);
    delta = S32(PTR(lbl_1_bss_84C0, 4), 8);
    S32(self, 0x8C) = max0(S32(self, 0x8C) - delta);
    S32(self, 0x90) = max0(S32(self, 0x90) - delta);
    S32(self, 0xA0) = max0(S32(self, 0xA0) - delta);
    S32(self, 0x94) = max0(S32(self, 0x94) - delta);
    S32(self, 0x9C) = max0(S32(self, 0x9C) - delta);
    {
        s32 old98 = S32(self, 0x98);
        S32(self, 0x98) = max0(old98 - delta);
        if (S32(self, 0x98) > 0)
            fn_1_944E4(PTR(self, 0x78), 1);
        else if (old98 > 0)
            fn_1_944E4(PTR(self, 0x78), 0);
    }
    if (S32(self, 0x140) > 0) {
        S32(self, 0x140) = S32(self, 0x140) - delta;
        if (U8(self, 0x144) != 0) {
            if (S32(self, 0x140) <= 0) {
                S32(self, 0x140) = 0;
                U8(self, 0x144) = 0;
            }
        } else {
            s32 idx = S32(self, 0x148);
            if (U8((u8*)PTR(PTR(lbl_1_bss_1ED2C, 0x34), 8) + idx * 0x2C, 0xC) == 0)
                fn_1_944E4(PTR(self, 0x78), 1);
            if (S32(self, 0x140) <= 0) {
                S32(self, 0x140) = -1;
                fn_1_579A8(self, S32(self, 0x148));
                S32(self, 0x140) = 0;
            }
        }
    }
    if (S32(PTR(self, 0x78), 0x3E0) == 9) {
        S32(self, 0x8C) = 0;
        S32(self, 0x90) = 0;
        S32(self, 0xA0) = 0;
        S32(self, 0x94) = 0;
        S32(self, 0x98) = 0;
        S32(self, 0x9C) = 0;
    }
    fn_1_566B8(self);
    fn_1_569D8(self);
    if (fn_1_56EDC(self) && U8(self, 0x74) != 0 &&
        U8(PTR(lbl_1_bss_1ED2C, 0x28), 0xD) != 0)
        fn_1_57184(self);
    if (lbl_1_rodata_180[S32(lbl_1_bss_27C0, 0x124)] != 0) {
        s32 n = fn_1_53774(self);
        f32 f31 = (f32)S32(PTR(lbl_1_bss_84C0, 4), 8) / lbl_1_rodata_14618;
        if (fn_1_C15BC(PTR(self, 0x88), 9) != 0) {
            FL(self, 0x168) = FL(self, 0x168) - f31 * FL(lbl_1_bss_3ECE4, 0x50C);
            if (!(FL(self, 0x168) > 0.0f))
                FL(self, 0x168) = 0.0f;
        } else if (n > 0) {
            FL(self, 0x168) =
                FL(self, 0x168) + f31 * FL((u8*)lbl_1_bss_3ECE4 + n * 4, 0x50C);
            if (FL(self, 0x168) > 1.0f)
                FL(self, 0x168) = 1.0f;
        } else {
            f32 cur = FL(self, 0x168);
            if (cur > 0.0f && cur != 1.0f) {
                FL(self, 0x168) =
                    cur - f31 * FL(lbl_1_bss_3ECE4, 0x508);
                if (FL(self, 0x168) < 0.0f)
                    FL(self, 0x168) = 0.0f;
            }
        }
        if (FL(self, 0x168) == 1.0f && fn_1_C15BC(PTR(self, 0x88), 9) == 0 &&
            U8(self, 0x77) != 0)
            fn_1_C1530(PTR(self, 0x88), 9, 0);
    }
    return 0;
}
