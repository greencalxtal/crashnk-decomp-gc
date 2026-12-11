// REL unit .text 0xCAD14..0xCAEC4 (weapons: effect transform setup, whole auto
// unit tu_0cad14).
//
// fn_1_CAD14 copies self+0x10..0x18 into the output vector (+0xC = 1.0f),
// calls fn_1_CAEC4 for the +0x84 block, builds a basis with fn_800A66FC from
// the result, lazily initialises the three lbl_1_bss_33A80 defaults
// (0.0f/-7.5f/5.0f), combines them with fn_800AAF98 and fn_800A8D9C, and adds
// the result to the output vector.
//
// Names are retail symbols; only offsets and call targets are read from
// build/GCNE7D/main_rel/asm/auto/tu_0cad14.s.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned long u32;
typedef float f32;

struct Vec4 {
    f32 x, y, z, w;
};

struct Vec3 {
    f32 x, y, z;
};

struct Glob33A80 {
    u8 pad0[0x398];
    f32 f398;  // 0x398
    s8 b39C;   // 0x39C
    u8 pad39D[3];
    f32 f3A0;  // 0x3A0
    s8 b3A4;   // 0x3A4
    u8 pad3A5[3];
    f32 f3A8;  // 0x3A8
    s8 b3AC;   // 0x3AC
};

extern "C" {

extern Glob33A80 lbl_1_bss_33A80;

void fn_1_CAEC4(f32* out, f32* a2, void* a3, f32 f1, f32 f2, f32 f3);
void fn_800A66FC(f32* out, f32 a, f32 b, f32 c);
void fn_800AAF98(f32* a, f32* b, f32 f1, f32 f2);
void fn_800A8D9C(f32* a, f32* b, f32* c, u32 d);

void fn_1_CAD14(void* self, Vec4* out) {
    Vec4 q;
    Vec4 s;
    Vec4 t;
    Vec3 g;

    out->x = *(f32*)((u8*)self + 0x10);
    out->y = *(f32*)((u8*)self + 0x14);
    out->z = *(f32*)((u8*)self + 0x18);
    out->w = 1.0f;
    fn_1_CAEC4(&q.x, (f32*)((u8*)self + 0x84), self,
               *(f32*)((u8*)self + 0x18), *(f32*)((u8*)self + 0x14),
               *(f32*)((u8*)self + 0x10));
    s = q;
    fn_800A66FC(&t.x, q.z, q.y, q.x);
    if (lbl_1_bss_33A80.b39C == 0) {
        lbl_1_bss_33A80.b39C = 1;
        lbl_1_bss_33A80.f398 = 0.0f;
    }
    if (lbl_1_bss_33A80.b3A4 == 0) {
        lbl_1_bss_33A80.b3A4 = 1;
        lbl_1_bss_33A80.f3A0 = -7.5f;
    }
    if (lbl_1_bss_33A80.b3AC == 0) {
        lbl_1_bss_33A80.b3AC = 1;
        lbl_1_bss_33A80.f3A8 = 5.0f;
    }
    g.x = lbl_1_bss_33A80.f398;
    g.y = lbl_1_bss_33A80.f3A0;
    g.z = lbl_1_bss_33A80.f3A8;
    fn_800AAF98(&s.x, &t.x, lbl_1_bss_33A80.f3A0, lbl_1_bss_33A80.f398);
    fn_800A8D9C(&t.x, &g.x, &g.x, 1);
    out->x += g.x;
    out->y += g.y;
    out->z += g.z;
}

}  // extern "C"
