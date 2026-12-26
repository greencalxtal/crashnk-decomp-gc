// REL unit .text 0x10FAA4..0x110418 (HUD: speedometer, minimap, loading):
// fn_1_10FAA4 initialises the HUD state block (50 slots of 12 bytes at 0xDC),
// fn_1_10FC20 releases the block and the handles it owns, fn_1_10FD40 builds
// the two HUD sprite lists, fn_1_10FF40 reads the track record and the 50
// per-slot entries from the text table.
// Field offsets, call arguments and data symbols were read from the retail asm.
//
// Wrapper objects returned by fn_1_6EE4 and the 0x0 word of a state block point
// at objects whose vtable pointer sits at +0; the method slot is VPTR(VPTR(o,0),slot).

#include "fake_tgmath.h"

typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define S(p, o) (*(s32*)((u8*)(p) + (o)))
#define F(p, o) (*(f32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define B(p, o) (*(u8*)((u8*)(p) + (o)))
#define H(p, o) (*(u16*)((u8*)(p) + (o)))
#define HREF(o) (*(s32*)((u8*)(o) + 4))
#define REL(o) do { if (o) { HREF(o) -= 1; if (!(HREF(o) & 0x7FFFFF)) fn_800590E4(o); } } while (0)
#define VPTR(o, off) (*(u8**)((u8*)(o) + (off)))
#define METHOD(vt, slot) (*(void**)((u8*)(vt) + (slot)))
#define CALLM2(fp, self_, a) ((void (*)(void*, void*))(fp))((void*)(self_), (void*)(a))
#define CALLM2I(fp, self_, a) ((void (*)(void*, s32))(fp))((void*)(self_), (a))

extern "C" void* lbl_1_bss_16CB0;
extern "C" void* lbl_1_bss_28B0;
extern "C" void* lbl_1_bss_3AEC0;
extern "C" void* lbl_1_bss_730;
extern "C" void* lbl_1_bss_E78;
extern "C" void* lbl_1_bss_B834;
extern "C" char lbl_1_data_166D8[];
extern "C" f32 lbl_1_rodata_15FA8;
extern "C" f32 lbl_1_rodata_15FAC;
extern "C" f32 lbl_1_rodata_15FB0;
extern "C" f32 lbl_1_rodata_15FB4;
extern "C" f32 lbl_1_rodata_15FB8;
extern "C" f32 lbl_1_rodata_15FBC;
extern "C" f32 lbl_1_rodata_15FC0;

extern "C" void fn_800590E4(void* p);
extern "C" void fn_80006E00(void* p);
extern "C" void fn_1_69010(void* pool, void* p);
extern "C" void fn_1_6DD8(void* a, void* b, void* c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);
extern "C" void* fn_1_6EE4(void* g, char* name);
extern "C" void* fn_1_136A10(void* a, s32 b);
extern "C" void* fn_1_392DC(void* base, u32 index);
extern "C" u8 fn_1_59B60(void* a);
extern "C" s32 fn_1_3888(void* a);
extern "C" void fn_1_13A2DC(void* buf, s32 n, const char* fmt, ...);
extern "C" void fn_1_ED0E8(void* a, void* b);
extern "C" void* fn_1_E82DC(void* mgr, s32 team, s32 id);
extern "C" s32 fn_1_1796E8(void* a);
extern "C" u32 fn_1_179734(void* a);
extern "C" s32 fn_1_179780(void* reader, s32 row, s32 col);
extern "C" f32 fn_1_1798B0(void* reader, s32 row, s32 col);
extern "C" void fn_1_179630(void* reader, s32 flags);
extern "C" void fn_1_179B38(void* src, s32 line, s32 column, char* out, s32 size);
extern "C" void fn_1_113268(char* str, void* out);
extern "C" u32 fn_1_110418(void* self, char* buf);
extern "C" void fn_800AD840(void* a, void* b, void* c, f32 d);

// Normalise the 3-float vector at o+off, scaling it to unit length times the constant.
#define NORMALISE_VEC(o, off, k_out)                                               \
    do {                                                                            \
        f32 x_ = F(o, off), y_ = F(o, (off) + 4), z_ = F(o, (off) + 8);             \
        f32 len2_ = z_ * z_ + (x_ * x_ + y_ * y_);                                  \
        f32 len_ = len2_;                                                           \
        if (len2_ > lbl_1_rodata_15FA8) len_ = sqrtf(len2_);                        \
        k_out = lbl_1_rodata_15FB8 / len_;                                          \
    } while (0)

// fn_1_10FAA4: state block initialiser. Stores the kind word at +0 and the
// default constants, then clears the 50 slots (12 bytes each from +0xDC).
extern "C" void* fn_1_10FAA4(void* self, void* kind) {
    P(self, 0x0) = kind;
    W(self, 0x4) = 0;
    W(self, 0x8) = 0;
    W(self, 0xc) = 0;
    W(self, 0x10) = 0;
    F(self, 0x14) = lbl_1_rodata_15FA8;
    F(self, 0x18) = lbl_1_rodata_15FAC;
    F(self, 0x1c) = lbl_1_rodata_15FA8;
    F(self, 0x20) = lbl_1_rodata_15FA8;
    F(self, 0x24) = lbl_1_rodata_15FB0;
    F(self, 0x28) = lbl_1_rodata_15FA8;
    F(self, 0x2c) = lbl_1_rodata_15FB4;
    F(self, 0x30) = lbl_1_rodata_15FB8;
    F(self, 0x34) = lbl_1_rodata_15FAC;
    F(self, 0x38) = lbl_1_rodata_15FB0;
    F(self, 0x3c) = lbl_1_rodata_15FA8;
    F(self, 0x40) = lbl_1_rodata_15FA8;
    W(self, 0x44) = 2000;
    W(self, 0x48) = 3000;
    W(self, 0x4c) = 2500;
    W(self, 0x50) = 500;
    F(self, 0x54) = lbl_1_rodata_15FBC;
    F(self, 0x58) = lbl_1_rodata_15FC0;
    W(self, 0x5c) = 0;
    W(self, 0x60) = 26;
    W(self, 0x64) = 0;
    W(self, 0x68) = 0;
    W(self, 0x6c) = 0;
    F(self, 0x70) = lbl_1_rodata_15FA8;
    F(self, 0x74) = lbl_1_rodata_15FA8;
    F(self, 0x78) = lbl_1_rodata_15FA8;
    F(self, 0x7c) = lbl_1_rodata_15FA8;
    F(self, 0x80) = lbl_1_rodata_15FA8;
    F(self, 0x84) = lbl_1_rodata_15FA8;
    F(self, 0x88) = lbl_1_rodata_15FA8;
    F(self, 0x8c) = lbl_1_rodata_15FA8;
    F(self, 0x90) = lbl_1_rodata_15FA8;
    F(self, 0x94) = lbl_1_rodata_15FA8;
    F(self, 0x98) = lbl_1_rodata_15FA8;
    F(self, 0x9c) = lbl_1_rodata_15FA8;
    W(self, 0xa0) = 0;
    B(self, 0xa4) = 0;
    B(self, 0xa5) = 0;
    B(self, 0xa6) = 0;
    W(self, 0xa8) = 0;
    W(self, 0xac) = 0;
    B(self, 0xb0) = 0;
    W(self, 0xd0) = 0;
    B(self, 0xd4) = 1;
    W(self, 0xd8) = 0;
    W(self, 0x334) = 0;
    for (u32 j = 0, o = 0; j < 50; j++, o += 12) {
        B(self, 0xe4 + o) = 0;
        W(self, 0xdc + o) = 0;
        W(self, 0xe0 + o) = 0;
    }
    return self;
}

// fn_1_10FC20: releases the two pools, the refcounted handle at +8 and the
// 50 slot objects (vtable method 0x2C); frees the block when flags > 0.
extern "C" void* fn_1_10FC20(void* self, s32 flags) {
    if (!self) return self;
    if (P(self, 0xc)) fn_1_69010(lbl_1_bss_16CB0, P(self, 0xc));
    if (P(self, 0x10)) fn_1_69010(lbl_1_bss_16CB0, P(self, 0x10));
    if (P(self, 0x8)) REL(P(self, 0x8));
    P(self, 0x8) = 0;
    for (s32 i = 0, off = 0; i < 50; i++, off += 12) {
        if (B(self, off + 0xe4)) {
            void* o = P(self, 0x0);
            CALLM2(METHOD(VPTR(o, 0), 0x2c), o, P(self, off + 0xdc));
        }
    }
    if ((s16)flags > 0) fn_80006E00(self);
    return self;
}

// fn_1_10FD40: builds the two HUD sprite lists when the gate fields at
// 0x180/0x184 of the game state are both zero.
extern "C" void fn_1_10FD40(void* self) {
    void* game = lbl_1_bss_28B0;
    if (S(game, 0x180) || S(game, 0x184)) return;

    void* a = fn_1_136A10(P(lbl_1_bss_730, 0x54), 1);
    fn_1_6DD8(lbl_1_bss_E78, lbl_1_data_166D8 + 0xc0, a, 0, 0, 0, 0, 0, 1);
    void* p = fn_1_392DC(lbl_1_bss_B834, 0);
    if (fn_1_59B60(P(p, 0))) {
        S(self, 0x60) = 0x1b;
    } else {
        S(self, 0x60) = 0x1a;
    }

    s32 r28 = S(lbl_1_bss_730, 0x6c);
    void* a2 = fn_1_136A10(P(lbl_1_bss_730, 0x54), 1);
    fn_1_6DD8(lbl_1_bss_E78, lbl_1_data_166D8 + 0xd8, a2, r28, r28, 0, 0, 0, 0);

    char buf[0x40];
    for (s32 i = 0; i < 0x32; i++) {
        char* fmt = (S(self, 0x60) == 0x1b) ? lbl_1_data_166D8 + 0xec : lbl_1_data_166D8 + 0x108;
        s32 v = fn_1_3888(lbl_1_bss_730);
        fn_1_13A2DC(buf, 0x40, fmt, v, i + 0x25);
        void* a3 = fn_1_136A10(P(lbl_1_bss_730, 0x54), 1);
        fn_1_6DD8(lbl_1_bss_E78, buf, a3, 0, 0, 0, 0, 0, 1);
    }
}

// fn_1_10FF40: reads the track record r30 (type 0xB, row 0 check), derives the
// two normalised direction vectors at 0x20 and 0x38, then fills the per-slot
// tables at 0xDC (50 entries of 12 bytes).
extern "C" void fn_1_10FF40(void* self) {
    void* r30 = fn_1_6EE4(lbl_1_bss_E78, lbl_1_data_166D8 + 0xc0);
    if (!r30) return;
    if ((u32)fn_1_1796E8(r30) != 0xb || fn_1_179734(r30) != 1 || fn_1_179780(r30, 0, 0) != 3) {
        fn_1_179630(r30, -1);
        void* o = P(r30, 0);
        CALLM2(METHOD(VPTR(o, 0), 0x2c), o, r30);
        return;
    }

    char b20[0x20];
    fn_1_179B38(r30, 1, 0, b20, 0x1e);
    fn_1_113268(b20, (u8*)self + 0x14);
    fn_1_179B38(r30, 2, 0, b20, 0x1e);
    fn_1_113268(b20, (u8*)self + 0x20);

    f32 k;
    NORMALISE_VEC(self, 0x20, k);
    F(self, 0x20) = F(self, 0x20) * k;
    F(self, 0x24) = F(self, 0x24) * k;
    F(self, 0x28) = F(self, 0x28) * k;
    fn_1_179B38(r30, 3, 0, b20, 0x1e);
    fn_1_113268(b20, (u8*)self + 0x2c);
    fn_1_179B38(r30, 4, 0, b20, 0x1e);
    fn_1_113268(b20, (u8*)self + 0x38);

    NORMALISE_VEC(self, 0x38, k);
    F(self, 0x38) = F(self, 0x38) * k;
    F(self, 0x3c) = F(self, 0x3c) * k;
    F(self, 0x40) = F(self, 0x40) * k;
    S(self, 0x48) = fn_1_179780(r30, 5, 0);
    S(self, 0x4c) = fn_1_179780(r30, 6, 0);
    F(self, 0x54) = fn_1_1798B0(r30, 7, 0);
    F(self, 0x58) = fn_1_1798B0(r30, 8, 0);
    S(self, 0x50) = fn_1_179780(r30, 9, 0);
    S(self, 0x44) = fn_1_179780(r30, 0xa, 0);
    fn_1_179630(r30, -1);
    void* o = P(r30, 0);
    CALLM2(METHOD(VPTR(o, 0), 0x2c), o, r30);

    char b10[0x10];
    char b40[0x40];
    for (s32 j = 0, off = 0; j < 0x32; j++, off += 12) {
        char* fmt = (S(self, 0x60) == 0x1b) ? lbl_1_data_166D8 + 0xec : lbl_1_data_166D8 + 0x108;
        s32 v = fn_1_3888(lbl_1_bss_730);
        fn_1_13A2DC(b40, 0x40, fmt, v, j + 0x25);
        void* r23 = fn_1_6EE4(lbl_1_bss_E78, b40);
        if (!r23) {
            B(self, off + 0xe4) = 0;
            continue;
        }

        s32 cnt = fn_1_1796E8(r23);
        void* base = self;
        void* allocator = P(self, 0x0);
        void* res = ((void* (*)(void*, s32))METHOD(VPTR(allocator, 0), 0x1c))(allocator, cnt << 3);
        P(self, off + 0xdc) = res;
        B(self, off + 0xe4) = 1;
        S(self, off + 0xe0) = cnt;
        for (s32 q = 0, o2 = 0; q < cnt; q++, o2 += 8) {
            S(P(base, off + 0xdc), o2) = fn_1_179780(r23, q, 0);
            fn_1_179B38(r23, q, 1, b10, 0x10);
            S(P(base, off + 0xdc), o2 + 4) = (s32)fn_1_110418(self, b10);
        }
        fn_1_179630(r23, -1);
        void* o3 = P(r23, 0);
        CALLM2(METHOD(VPTR(o3, 0), 0x2c), o3, r23);
    }
}
