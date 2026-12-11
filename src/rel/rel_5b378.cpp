// REL unit .text 0x5B378..0x5B938 (hot census functions, docs/CENSUS.md).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): per-frame steering/lean
// update of the race HUD widget and the "ready to show" predicate. Offsets and
// call arguments from the retail disassembly (tu_05b378.s).

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

extern "C" {
void* fn_1_6C40C(void*, ...);
void* fn_1_6C4B4(void*);
void fn_800A76F8(void*, const f32*);
void fn_800AAE38(void*, const void*, const void*, const void*, f32, f32, f32, f64);
void fn_800AB71C(void*, const void*, const void*);
}

extern void* lbl_1_bss_46584;
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_84C0;

// Constants the retail code passes by address (rodata 0x146xx).
static const f32 kZero = 0.0f;
static const f32 k2Pi = 6.2831855f;
static const f32 kInv2Pi = 0.15915494f;
static const f32 kDeg2Rad = 0.017453292f;
static const f64 kMagic = 4503599627370496.0;

static inline u8* B(void* p, u32 off) { return (u8*)p + off; }

// Widget mode group: 0..4, 4 = the "racing" family.
static s32 mode5(u8 m) {
    switch (m) {
    case 1: case 2: case 3: case 14: return 0;
    case 4: case 5: case 6: case 13: return 1;
    case 10: case 11: case 12: case 15: return 2;
    case 7: case 8: case 9: case 16: return 3;
    case 17: case 18: case 19: case 20: case 21: case 22:
    case 23: case 24: case 25: case 26: return 4;
    default: return 0;
    }
}

static s32 ui_busy() {
    void* g = *(void**)&lbl_1_bss_46584;
    if (*(u8*)B(g, 0xA4) != 0 || *(u8*)B(g, 0xA5) != 0) return 1;
    if (*(s32*)B(g, 4) == 5 && *(u8*)B(g, 0xA6) != 0) return 1;
    return 0;
}

extern "C" void fn_1_5B378(void* self) {
    u8 mode = *(u8*)B(self, 0xC);
    void* scene = *(void**)B(self, 8);
    if (mode5(mode) == 4) return;
    if (ui_busy()) return;
    if (*(u8*)B(*(void**)&lbl_1_bss_46584, 0xB0) != 0) return;

    if (*(u8*)B(scene, 0x30) != 0 || *(s32*)B(self, 0xCD8) != 2) {
        f32 q[4];
        q[0] = 0.0f;
        q[1] = 0.0f;
        q[2] = 0.0f;
        q[3] = 1.0f;
        fn_800A76F8(B(fn_1_6C40C(*(void**)B(self, 0x40), 0, &kZero, 0.0f), 0x20), q);
        fn_800A76F8(B(fn_1_6C40C(*(void**)B(self, 0x40), 1), 0x20), q);
        return;
    }

    void* st = *(void**)&lbl_1_bss_28B0;
    if (*(s32*)B(st, 0x24C) == 7) {
        if (*(s32*)B(st, 0x180) == 4) return;
        if (*(s32*)B(st, 0x184) == 5) return;
    }

    f32 lean;
    if (*(u8*)B(self, 0x84) != 0) {
        lean = *(f32*)B(*(void**)B(self, 0x8D0), 0x42C);
    } else {
        lean = *(f32*)B(scene, 0x3C);
    }
    if (*(u8*)B(scene, 0x48) == 0) {
        f32 vx = *(f32*)B(scene, 0x60);
        f32 vy = *(f32*)B(scene, 0x64);
        f32 vz = *(f32*)B(scene, 0x68);
        void* xf = fn_1_6C4B4(*(void**)B(self, 0x3C));
        f32 nx = *(f32*)B(xf, 0x10);
        f32 ny = *(f32*)B(xf, 0x14);
        f32 nz = *(f32*)B(xf, 0x18);
        if (nz * vz + (nx * vx + ny * vy) < 0.0f) {
            lean = -lean;
        }
    }

    f32 dt = 0.001f * (f32)*(s32*)B(*(void**)B(lbl_1_bss_84C0, 4), 8);
    if (*(u8*)B(scene, 0x40) == 0) {
        f32 t = *(f32*)B(self, 0x8E8);
        *(f32*)B(self, 0x8E8) = 0.5f * (lean - t) + t;
    } else {
        f32 f = 3.0f * dt;
        f32 m = 1.0f;
        if (1.0f >= f) m = f;
        f32 t = *(f32*)B(self, 0x8E8);
        *(f32*)B(self, 0x8E8) = t - t * m;
    }
    *(f32*)B(self, 0x8EC) = *(f32*)B(self, 0x8EC) - (*(f32*)B(self, 0x8E8) / 0.2f) * dt;
    *(f32*)B(self, 0x8EC) *= 0.15915494f;
    f32 t = *(f32*)B(self, 0x8EC);
    *(f32*)B(self, 0x8EC) = t - (f32)(s32)t;
    *(f32*)B(self, 0x8EC) *= 6.2831855f;

    f32 q[4];
    fn_800AAE38(q, &k2Pi, &kMagic, &kInv2Pi, *(f32*)B(self, 0x8EC), 0.0f, 0.0f, kMagic);
    fn_800A76F8(B(fn_1_6C40C(*(void**)B(self, 0x40), 2), 0x20), q);
    fn_800A76F8(B(fn_1_6C40C(*(void**)B(self, 0x40), 3), 0x20), q);
    f32 q2[4];
    fn_800AAE38(q2, &kDeg2Rad, &kZero, 0, 0.0f, 0.0f,
                 kDeg2Rad * (45.0f * *(f32*)B(scene, 0x4C)), 0.0);
    fn_800AB71C(q, q, q2);
    fn_800A76F8(B(fn_1_6C40C(*(void**)B(self, 0x40), 0), 0x20), q);
    fn_800A76F8(B(fn_1_6C40C(*(void**)B(self, 0x40), 1), 0x20), q);
}

extern "C" u8 fn_1_5B798(void* self) {
    void* scene = *(void**)B(self, 8);
    if (*(u8*)B(scene, 0x32) != 0) return 0;
    f32 steer = *(f32*)B(scene, 0x4C);
    if (steer > 0.33f) return 0;
    if (steer < -0.33f) return 0;
    if (*(u8*)B(scene, 0x34) != 0) return 0;
    if (*(u8*)B(scene, 0x9C) != 0) return 0;
    if (*(u8*)B(scene, 0x9A) != 0) return 0;
    if (*(u8*)B(scene, 0x9B) != 0) return 0;
    if (*(u8*)B(scene, 0x99) != 0) return 0;
    u8 ovr = *(u8*)B(self, 0x84);
    if (ovr != 0 && *(u8*)B(*(void**)B(self, 0x8D0), 0x450) != 0) return 0;
    if (ovr == 0 && *(u8*)B(scene, 0x2A) != 0) return 0;
    if (*(u8*)B(scene, 0x42) != 0) return 0;
    if (*(u8*)B(scene, 0x40) != 0) return 0;
    if (*(f32*)B(scene, 0x84) > 0.0f) return 0;
    void* st = *(void**)&lbl_1_bss_28B0;
    if (*(s32*)B(st, 0x24C) != 6) return 0;
    if (*(f32*)B(scene, 0x6C) > 1.5f) return 0;
    s8 m = *(s8*)B(*(void**)B(self, 0x38), 0x1E);
    if (m != 0 && m != 0xA && m != 0xD) return 0;
    if (ui_busy()) return 0;
    if (*(u8*)B(*(void**)&lbl_1_bss_46584, 0xB0) != 0) return 0;
    return *(u8*)B(self, 0xC6C) == 0;
}
