// REL unit .text 0x10F450..0x10FA20 (HUD: speedometer, minimap, loading):
// fn_1_10F450 places the HUD widget from the camera offset, fn_1_10F4EC is the
// per-frame update of the eight HUD slots, fn_1_10F8A8 parses "x y z" floats,
// fn_1_10F990 forwards a mode to every slot.
// Field offsets, call arguments and data symbols were read from the retail asm.
//
// Objects at +0x24C and in the 0x250 slot table keep their vtable pointer at
// +4 (the wrapper object), so their methods are reached through VPTR(o, 4).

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
#define VPTR(o, off) (*(u8**)((u8*)(o) + (off)))
#define METHOD(vt, slot) (*(void**)((u8*)(vt) + (slot)))
#define CALLM2(fp, self_, a) ((void (*)(void*, void*))(fp))((void*)(self_), (void*)(a))
#define CALLM2I(fp, self_, a) ((void (*)(void*, s32))(fp))((void*)(self_), (a))

extern "C" void* lbl_1_bss_28B0;
extern "C" void* lbl_1_bss_3AEC0;
extern "C" void* lbl_1_bss_84C0;
extern "C" char lbl_1_data_166A0[];
extern "C" f32 lbl_1_rodata_15F88;
extern "C" f32 lbl_1_rodata_15F8C;
extern "C" f32 lbl_1_rodata_15F90;
extern "C" f32 lbl_1_rodata_15FA0;

extern "C" void fn_1_ED0E8(void* a, void* b);
extern "C" void fn_1_EF910(void* a, void* b);
extern "C" void fn_1_10F990(void* self, s32 mode);
extern "C" u8 fn_1_59D80(void* self);
extern "C" void* fn_1_E82DC(void* mgr, s32 team, s32 id);
extern "C" void fn_800AD840(void* a, void* b, void* c, f32 d);
extern "C" int sscanf(const char* str, const char* fmt, ...);

// Slot draw through the record at r30+8: fn_1_E82DC picks the item, method 0x28 takes it.
#define E82_SLOT(obj, r30_)                                                      \
    do {                                                                         \
        void* m_ = P(r30_, 8);                                                   \
        void* res_ = fn_1_E82DC(lbl_1_bss_3AEC0, (s32)H(m_, 8), S(m_, 0x24));    \
        CALLM2(METHOD(VPTR(obj, 4), 0x28), obj, res_);                           \
    } while (0)

extern "C" void fn_1_10F450(void* self) {
    void* x = P(self, 0x24c);
    f32 v[3];
    v[0] = F(self, 0x20) - lbl_1_rodata_15F90 * F(x, 0x5c);
    v[1] = F(self, 0x24) - lbl_1_rodata_15F90 * F(x, 0x60);
    v[2] = F(self, 0x28) - lbl_1_rodata_15F8C;
    fn_1_ED0E8(x, v);
    if (S(lbl_1_bss_28B0, 0x17c) == 0x14) {
        fn_1_10F990(self, 0);
    }
}

// Per-frame HUD slot update: eight slots at 0x250, each filled from the
// interpolated track sample of the 0x2C source, then drawn by the slot method.
extern "C" void fn_1_10F4EC(void* self) {
    if (!P(self, 0x2c)) return;
    void* x = P(self, 0x24c);
    if (!B(x, 0x44)) return;

    void* mgr = lbl_1_bss_3AEC0;
    for (s32 i = 0; i < 8; i++) {
        s32 off = 4 * i;
        void* r30 = P(mgr, 0x4c8 + off);
        void* obj = P(self, 0x250 + off);
        if (!r30) {
            CALLM2I(METHOD(VPTR(obj, 4), 0x2c), obj, 0);
            continue;
        }

        void* src = P(self, 0x2c);
        void* ar = P(src, 0x1c);
        s32 n = S(ar, 8);
        void* d = P(r30, 8);
        f32 prod = F(d, 0x94) * (f32)n;
        s32 i0 = (s32)prod;
        if (!(i0 < n)) i0 = 0;
        s32 i1 = i0 + 1;
        if (!(i1 < n)) i1 = 0;
        u8* base = (u8*)P(ar, 0x10);
        f32 t = prod - (f32)i0;

        f32 out20[3];
        fn_800AD840(out20, base + i0 * 12, base + i1 * 12, t);
        out20[2] = lbl_1_rodata_15F8C;

        if (S(r30, 0x8b0) != -1 && S(r30, 0x8b0) == S(self, 0x1c)) {
            fn_1_EF910(obj, (u8*)self + 0x228);
        } else {
            fn_1_EF910(obj, (u8*)self + 0x220);
        }

        f32 v[6];
        v[0] = F(self, 0x20) + out20[0];
        v[1] = F(self, 0x24) + out20[1];
        v[2] = F(self, 0x28) + out20[2];
        v[3] = v[0] - lbl_1_rodata_15F90 * F(obj, 0x5c);
        v[4] = v[1] - lbl_1_rodata_15F90 * F(obj, 0x60);
        v[5] = v[2] - lbl_1_rodata_15F8C;
        fn_1_ED0E8(obj, &v[3]);

        if (B(r30, 0x960)) {
            u8 flip = fn_1_59D80(r30);
            CALLM2(METHOD(VPTR(obj, 4), 0x28), obj, flip ? (u8*)self + 0x210 : (u8*)self + 0x200);
        } else if ((W(r30, 0x10) & 2) && S(lbl_1_bss_28B0, 0x4c) < 2) {
            if (S(r30, 0x8b0) != -1 && S(r30, 0x8b0) == S(self, 0x1c)) {
                S(self, 0x234) = S(self, 0x234) - S(P(lbl_1_bss_84C0, 4), 8);
                while (S(self, 0x234) < 0) {
                    S(self, 0x234) = S(self, 0x234) + S(self, 0x230);
                    B(self, 0x248) = (B(self, 0x248) == 0);
                }
                if (B(self, 0x248)) {
                    E82_SLOT(obj, r30);
                } else {
                    CALLM2(METHOD(VPTR(obj, 4), 0x28), obj, (u8*)self + 0x238);
                }
            } else {
                E82_SLOT(obj, r30);
            }
        } else {
            E82_SLOT(obj, r30);
        }
        CALLM2I(METHOD(VPTR(obj, 4), 0x2c), obj, 1);
    }
}

// The first argument is unused: the retail code overwrites r3 with the input string.
extern "C" s32 fn_1_10F8A8(void* unused, const char* str, f32* out) {
    s32 a, b, c;
    if (sscanf(str, lbl_1_data_166A0, &a, &b, &c) != 3) {
        return 0;
    }
    out[0] = (f32)a / lbl_1_rodata_15FA0;
    out[1] = (f32)b / lbl_1_rodata_15FA0;
    out[2] = (f32)c / lbl_1_rodata_15FA0;
    out[3] = lbl_1_rodata_15F88;
    return 1;
}

extern "C" void fn_1_10F990(void* self, s32 mode) {
    void* x = P(self, 0x24c);
    CALLM2I(METHOD(VPTR(x, 4), 0x2c), x, mode);
    for (s32 k = 0; k < S(lbl_1_bss_3AEC0, 0x4a4); k++) {
        void* obj = P(self, 0x250 + 4 * k);
        CALLM2I(METHOD(VPTR(obj, 4), 0x2c), obj, mode);
    }
}
