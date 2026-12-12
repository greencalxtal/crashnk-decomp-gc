// REL unit .text 0x542BC..0x553C4 (hot census function, front end/race
// state): fn_1_542BC, the per-frame replay/ghost serialiser. It packs one
// bit per game-state field into a bit stream (buffer +0x4, capacity +0x8,
// position +0x10; the writer is fn_1_553C4's inline form), then writes wider
// fields with fn_1_360E0/fn_1_AA38/fn_1_55778 and closes with the
// camera-relative vector block, the kart matrix and the per-entity bytes.
// Every field offset, call argument and bit condition below was read from
// the retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_0542bc.s).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same call sequence, field
// offsets, bit conditions and constants; only register allocation and
// instruction scheduling differ.

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define S(p, o) (*(s32*)((u8*)(p) + (o)))
#define F(p, o) (*(f32*)((u8*)(p) + (o)))
#define B(p, o) (*(u8*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))

// the inline bit writer: one bit at a time while the stream has room
#define BITW(bs, cond) do { \
    u32 pos_ = W((bs), 0x10); \
    if (pos_ + 1 <= W((bs), 0x8)) { \
        W((bs), 0x10) = pos_ + 1; \
        if (cond) \
            *(u8*)((u8*)P((bs), 0x4) + (pos_ >> 3)) |= (u8)(1u << (pos_ & 7)); \
        else \
            *(u8*)((u8*)P((bs), 0x4) + (pos_ >> 3)) &= (u8)~(1u << (pos_ & 7)); \
    } \
} while (0)

extern "C" f32 lbl_1_rodata_14620;
extern "C" f32 lbl_1_rodata_14624;
extern "C" f32 lbl_1_rodata_14638;
extern "C" f32 lbl_1_rodata_1463C;
extern "C" f32 lbl_1_rodata_14640;
extern "C" f32 lbl_1_rodata_14644;
extern "C" f32 lbl_1_rodata_14648;
extern "C" f32 lbl_1_rodata_1464C;
extern "C" f32 lbl_1_rodata_14650;
extern "C" f32 lbl_1_rodata_14654;
extern "C" void* lbl_1_bss_27C0;

extern "C" void fn_1_360E0(void* bs, u32 value, s32 bits);
extern "C" void fn_1_AA38(void* bs, u32 value, s32 bits);
extern "C" void fn_1_55778(void* bs, s32 bits, f32 value, f32 min, f32 max);
extern "C" void fn_1_28194(void* bs, f32* v, s32 bits, f32 a, f32 b, f32 c, f32 d);
extern "C" void fn_1_556F4(void* bs, f32* v, s32 bits, f32 a, f32 b, f32 c);
extern "C" void fn_1_553C4(void* bs, s32 bits, const f32* table, f32 a, f32 b, f32 c, f32 d);
extern "C" void fn_1_2EDA4(void* bs, f32* v, s32 bits, f32 a, f32 b);
extern "C" void fn_1_55648(f32* out, f32* in);
extern "C" void fn_1_AE61C(f32* out, void* obj, f32 a, f32 b);
extern "C" void fn_1_2913B0(void* obj, f32* out3, f32* outMat);
extern "C" s32 fn_1_57474(void* o);
extern "C" s32 fn_1_57480(void* o);
extern "C" f32 fn_1_57534(void* o);
extern "C" void fn_1_C0804(void* obj, void* bs);

extern "C" void fn_1_542BC(void* st, void* bs) {
    f32 v70[16];   // 0x70: matrix filled by fn_1_2913B0
    f32 v60[4];    // 0x60: quaternion filled by fn_1_2913B0
    f32 v50[3];    // 0x50
    f32 v44[3];    // 0x44
    f32 v38[3];    // 0x38
    f32 v28[3];    // 0x28
    f32 v1C[3];    // 0x1C
    f32 v10[3];    // 0x10
    void* sub = P(st, 0x78);
    void* krt = *(void**)P(sub, 0x2C);

    BITW(bs, (W(st, 0x38) >> 1) & 1);
    BITW(bs, S(sub, 0x3E0) == 9);
    BITW(bs, B(sub, 0x505));
    BITW(bs, S(sub, 0x3E0) == 0xD);
    BITW(bs, B(sub, 0x428));
    BITW(bs, S(sub, 0x3E0) == 7);
    BITW(bs, B(sub, 0x429));
    BITW(bs, F(sub, 0x550) > lbl_1_rodata_14620);
    BITW(bs, F(sub, 0x4C8) > lbl_1_rodata_14620);
    BITW(bs, S(sub, 0x3E0) == 6 || S(sub, 0x3E0) == 5);
    BITW(bs, S(sub, 0x3E0) == 4);
    BITW(bs, S(sub, 0x3E0) == 4 && F(sub, 0x490) > lbl_1_rodata_14620);
    BITW(bs, B(sub, 0x495));
    BITW(bs, S(sub, 0x3E0) == 0xB);
    BITW(bs, S(st, 0x8C) > 0);
    BITW(bs, S(st, 0x90) > 0);
    BITW(bs, S(st, 0xA0) > 0);
    BITW(bs, S(st, 0x94) > 0);
    BITW(bs, S(st, 0x98) > 0);
    BITW(bs, S(st, 0x9C) > 0);
    BITW(bs, S(st, 0x140) > 0);
    BITW(bs, B(st, 0x150));
    BITW(bs, B(st, 0x151));
    BITW(bs, P(st, 0x158) != 0);
    BITW(bs, B(st, 0xBC));
    BITW(bs, B(st, 0xC8));
    BITW(bs, B(sub, 0x402));
    BITW(bs, B(sub, 0x451));
    BITW(bs, B(sub, 0x450));

    fn_1_360E0(bs, 0, 3);
    fn_1_360E0(bs, W(st, 0x154), 4);
    fn_1_360E0(bs, W(st, 0xDC), 4);
    fn_1_360E0(bs, W(sub, 0x420), 8);
    fn_1_55778(bs, 8, F(st, 0x168), lbl_1_rodata_14620, lbl_1_rodata_14638);
    if (P(st, 0x158) != 0)
        fn_1_AA38(bs, B(P(st, 0x158), 0x8), 0x10);
    if (S(sub, 0x3E0) == 4)
        fn_1_55778(bs, 8, F(sub, 0x498), lbl_1_rodata_14620, lbl_1_rodata_1463C);
    fn_1_55778(bs, 8, F(st, 0x5C), lbl_1_rodata_14640, lbl_1_rodata_14624);
    fn_1_55778(bs, 8, F(st, 0x6C), lbl_1_rodata_14620, lbl_1_rodata_14624);

    fn_1_2913B0(P(krt, 0x94), v60, v70);
    v50[0] = v60[0];
    v50[1] = v60[1];
    v50[2] = v60[2];
    v1C[0] = v60[0];
    v1C[1] = v60[1];
    v1C[2] = v60[2];
    fn_1_AE61C(v38, P(lbl_1_bss_27C0, 0x50), v60[1], v60[0]);
    {
        f32 y = v50[1];
        f32 x = v50[0] - v38[0];
        v50[0] = x;
        v50[1] = y - v38[1];
        v50[2] -= v38[2];
        fn_1_28194(bs, v50, 0x18, lbl_1_rodata_14644, lbl_1_rodata_14648, y, x);
    }

    v10[0] = F(krt, 0x40);
    v10[1] = F(krt, 0x44);
    v10[2] = F(krt, 0x48);
    v44[0] = F(krt, 0x40);
    v44[1] = F(krt, 0x44);
    v44[2] = F(krt, 0x48);
    fn_1_556F4(bs, v44, 0x10, lbl_1_rodata_1464C, F(krt, 0x44), F(krt, 0x40));
    fn_1_55648(v28, v70);
    fn_1_2EDA4(bs, v28, 8, lbl_1_rodata_14640, lbl_1_rodata_14624);
    fn_1_553C4(bs, 8, &lbl_1_rodata_14650,
               F(krt, 0x78) * F(krt, 0x28) +
                   (F(krt, 0x70) * F(krt, 0x20) + F(krt, 0x74) * F(krt, 0x24)),
               lbl_1_rodata_14650, F(krt, 0x28), F(krt, 0x78));
    fn_1_55778(bs, 8, F(sub, 0x42C), lbl_1_rodata_14620, lbl_1_rodata_1464C);
    fn_1_55778(bs, 8, F(st, 0x64), lbl_1_rodata_14640, lbl_1_rodata_14624);
    if (B(st, 0xBC)) {
        fn_1_360E0(bs, W(st, 0xB4), 0x10);
        fn_1_55778(bs, 0x10, F(st, 0xB8), lbl_1_rodata_14620, lbl_1_rodata_14654);
    }
    if (B(st, 0xC8))
        fn_1_55778(bs, 0x10, F(st, 0xC4), lbl_1_rodata_14620, lbl_1_rodata_14654);
    fn_1_360E0(bs, fn_1_57480(st), 8);
    fn_1_360E0(bs, fn_1_57474(st), 8);
    fn_1_55778(bs, 8, fn_1_57534(st), lbl_1_rodata_14620, lbl_1_rodata_14624);
    fn_1_AA38(bs, W(st, 0x130), 8);
    fn_1_AA38(bs, W(st, 0x134), 8);
    fn_1_AA38(bs, W(st, 0xE0), 8);
    fn_1_AA38(bs, W(st, 0xE4), 8);
    fn_1_AA38(bs, W(st, 0xE8), 8);
    fn_1_AA38(bs, W(st, 0x12C), 8);
    fn_1_C0804(P(st, 0x88), bs);
}
