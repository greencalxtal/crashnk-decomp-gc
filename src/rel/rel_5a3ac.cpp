// REL unit .text 0x5A3AC..0x5A77C (hot census function, docs/CENSUS.md).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): per-frame update of the race
// HUD widget. Offsets, call order and arguments from the retail disassembly
// (tu_05a3ac.s): the speed readout easing towards the table value, the two
// transform submissions, and the item timer. Scalar float C.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern "C" {
void fn_1_5A77C(void*);
void fn_1_5A830(void*);
void fn_1_5A978(void*);
void fn_1_5AA48(void*);
void fn_1_5B374(void*);
void fn_1_5B378(void*);
void fn_1_5D6C8(void*);
void fn_1_5D5A8(void*);
void fn_1_5FE7C(void*);
void fn_1_60030(void*);
void* fn_1_6C4B4(void*);
void fn_1_C0604(void*);
void fn_800A211C(void*, void*, f32);
void fn_800A6E3C(void*, ...);
void fn_800A6EE0(void*, f32*);
void fn_800A6EFC(void*, f32*);
void fn_800A76F8(void*, void*);
}

extern void* lbl_1_bss_84C0;
extern void* lbl_1_bss_1FE10;
extern u32 lbl_1_bss_14258;
extern signed char lbl_1_bss_1425C;
extern void* lbl_80242144;

static inline u8* B(void* p, u32 off) { return (u8*)p + off; }

// Reads the millisecond delta at *(*lbl_1_bss_84C0 + 4) + 8.
static s32 frame_ms() {
    void* a = *(void**)B(lbl_1_bss_84C0, 4);
    return *(s32*)B(a, 8);
}

extern "C" void fn_1_5A3AC(void* self) {
    void* scene = *(void**)B(self, 8);
    fn_1_5A77C(self);
    fn_1_5A830(self);
    fn_1_5A978(self);
    if (*(u8*)B(scene, 0x20) != 0) {
        *(u32*)B(self, 0x10) |= 2;
    } else {
        *(u32*)B(self, 0x10) &= ~2u;
    }
    fn_1_5AA48(self);
    fn_1_5B374(self);

    void* obj = *(void**)B(self, 8);
    f32* table = (f32*)lbl_1_bss_1FE10;
    s32 idx = *(s32*)B(obj, 0x2C);
    if (*(u8*)B(obj, 0x30) != 0) {
        *(f32*)B(self, 0x8E0) = *(f32*)B(table, idx * 0x2C + 0x2C);
    } else {
        f32 delta = *(f32*)B(table, idx * 0x2C + 0x2C) - *(f32*)B(self, 0x8E0);
        f32 ms = (f32)frame_ms() / 1000.0f;
        f32 lo = (idx == 0x15) ? -0.35f : -0.5f;
        f32 step = delta < ms ? delta : ms;
        f32 lim = lo * ms;
        if (step > lim) {
            lim = delta < ms ? delta : ms;
        }
        *(f32*)B(self, 0x8E0) += lim;
    }

    void* xf = fn_1_6C4B4(*(void**)B(self, 0x3C));
    f32 f4 = *(f32*)B(xf, 0x20);
    f32 f6 = *(f32*)B(xf, 0x24);
    f32 f7 = *(f32*)B(xf, 0x28);
    f32 s = *(f32*)B(self, 0x8E0);
    f32 a = f4 * s;
    f32 b = f6 * s;
    f32 c = f7 * s;
    f32 vec[3];
    vec[0] = a + *(f32*)B(self, 0x58);
    vec[1] = b + *(f32*)B(self, 0x5C);
    vec[2] = c + *(f32*)B(self, 0x60);
    fn_800A6EE0(fn_1_6C4B4(*(void**)B(self, 0x3C)), vec);
    fn_800A76F8(fn_1_6C4B4(*(void**)B(self, 0x3C)), B(self, 0x64));

    void* owner = *(void**)*(void**)B(self, 0x3C);
    f32 q[4];
    fn_800A6EFC(B(owner, 0x64), q);
    f32 f1 = *(f32*)B(owner, 0x114);
    void* dst = *(void**)B(owner, 0x10C);
    *(f32*)B(dst, 8) = q[0];
    *(f32*)B(dst, 0xC) = q[1];
    *(f32*)B(dst, 0x10) = q[2];
    *(f32*)B(dst, 0x14) = f1;
    fn_800A211C(*(void**)B(owner, 0x110), dst, f1);

    if (*(u8*)B(*(void**)B(self, 8), 0x33) != 0) {
        if (*(void**)B(self, 0xC84) != 0) {
            *(u8*)B(self, 0xC8C) = 1;
            *(u32*)B(self, 0xC88) += (u32)frame_ms();
            if (lbl_1_bss_1425C == 0) {
                lbl_1_bss_1425C = 1;
                lbl_1_bss_14258 = 0x96;
            }
            if (*(u32*)B(self, 0xC88) > lbl_1_bss_14258) {
                void* item = *(void**)*(void**)B(self, 0xC84);
                void* base = lbl_80242144;
                f32 v44[16];
                fn_800A6E3C(v44, B(item, *(s32*)B(base, 8)), item);
                f32 v84[16];
                fn_800A6E3C(v84, v44);
                fn_800A6E3C(fn_1_6C4B4(*(void**)B(self, 0x3C)), v84);
                void* own2 = *(void**)*(void**)B(self, 0x3C);
                f32 q2[4];
                fn_800A6EFC(B(own2, 0x64), q2);
                f32 g1 = *(f32*)B(own2, 0x114);
                void* d2 = *(void**)B(own2, 0x10C);
                *(f32*)B(d2, 8) = q2[0];
                *(f32*)B(d2, 0xC) = q2[1];
                *(f32*)B(d2, 0x10) = q2[2];
                *(f32*)B(d2, 0x14) = g1;
                fn_800A211C(*(void**)B(own2, 0x110), d2, g1);
            }
        }
    } else if (*(u8*)B(self, 0xC8C) != 0) {
        *(u8*)B(self, 0xC8C) = 0;
        *(void**)B(self, 0xC84) = 0;
    }

    fn_1_5FE7C(self);
    fn_1_5B378(self);
    fn_1_60030(self);
    fn_1_C0604(*(void**)B(self, 0x904));
    fn_1_5D6C8(self);
    fn_1_5D5A8(self);
    *(u8*)B(self, 0x8E5) = *(f32*)B(*(void**)B(self, 8), 0x44) > 0.2f;
    *(u8*)B(self, 0x8E4) = *(u8*)B(*(void**)B(self, 8), 0x42);
}
