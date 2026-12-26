// REL unit .text 0xCFD30..0xCFE74 (weapons: item ctor, first function of auto
// unit tu_0cfd30; the rest stays in the auto unit).
//
// fn_1_CFD30 builds an item from a position (r5), a 0x20-byte float block (r6)
// and a Vec4 (r7): fn_1_169C94(self, a2, a6, position, 700.0f, 3.0f,
// position.y, position.x), fn_1_AE7C0 on +0x30, the B2F0 vtable block
// (+0x30 = B2F0+0x10, +0x38 = 0x10), then the 11E3C one (+0x3C = a7, +0x40 =
// fn_1_D5794(lbl_1_bss_36990->0, self, a5)), +0x60 and +0x70..0x7C from the
// r6 block, +0x50..0x5C from the Vec4, and the zero clears.
//
// Names are retail symbols; only offsets and call targets are read from
// build/GCNE7D/main_rel/asm/auto/tu_0cfd30.s.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef float f32;

struct Vec3 {
    f32 x, y, z;
};

struct SelfCFD30 {
    u8 pad0[4];
    void* f4;      // 0x04
    u8 pad8[0x28];
    void* f30;     // 0x30
    u8 pad34[4];
    u32 f38;       // 0x38
    void* f3C;     // 0x3C
    u32 f40;       // 0x40
    u8 pad44[0xC];
    f32 f50, f54, f58, f5C;  // 0x50
    f32 f60;                // 0x60
    u8 pad64[0xC];
    f32 f70, f74, f78, f7C;  // 0x70
    u32 f80, f84, f88;      // 0x80
    u8 b8C;                 // 0x8C
    u8 pad8D[0x37];
    u8 bC4;  // 0xC4
};

extern "C" {

extern char lbl_1_data_B2F0[];
extern char lbl_1_data_11E3C[];
extern void* lbl_1_bss_36990;

#ifdef PORT  // PowerPC passes a struct by address
void fn_1_169C94(void* self, void* a2, void* a3, const Vec3& v, f32 f1, f32 f2, f32 f3, f32 f4);
#else
void fn_1_169C94(void* self, void* a2, void* a3, Vec3 v, f32 f1, f32 f2, f32 f3, f32 f4);
#endif
void fn_1_AE7C0(void* p);
u32 fn_1_D5794(void* global, void* self, f32* a5);

SelfCFD30* fn_1_CFD30(SelfCFD30* self, void* a2, Vec3* pos, f32* a4, f32* a5, void* a6, void* a7) {
    Vec3 t = {pos->x, pos->y, pos->z};

    fn_1_169C94(self, a2, a6, t, 700.0f, 3.0f, t.y, t.x);
    fn_1_AE7C0((u8*)self + 0x30);
    self->f4 = lbl_1_data_B2F0;
    self->f30 = lbl_1_data_B2F0 + 0x10;
    self->f38 = 0x10;
    self->f4 = lbl_1_data_11E3C;
    self->f30 = lbl_1_data_11E3C + 0x10;
    self->f3C = a7;
    self->f40 = 0;
    self->f60 = a4[0];
    self->f70 = a4[4];
    self->f74 = a4[5];
    self->f78 = a4[6];
    self->f7C = a4[7];
    self->f80 = 0;
    self->f84 = 0;
    self->f88 = 0;
    self->b8C = 0;
    self->bC4 = 0;
    self->f40 = fn_1_D5794(*(void**)&lbl_1_bss_36990, self, a5);
    self->f50 = a5[0];
    self->f54 = a5[1];
    self->f58 = a5[2];
    self->f5C = a5[3];
    return self;
}

}  // extern "C"
