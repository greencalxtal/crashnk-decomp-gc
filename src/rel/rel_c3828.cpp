// REL unit .text 0xC3828..0xC396C (weapons: effect emitter constructor).
//
// fn_1_C3828 runs the base constructor with the incoming arguments, installs
// the vtable pair at lbl_1_data_11668 (+4) and lbl_1_data_11668+0x10 (+0x30),
// registers two stream callbacks with fn_80007024 at +0x80 (fn_1_C3970,
// 0x10, 4) and +0xC0 (fn_1_C396C, 0x20, 2), then fills +0x74..+0xFC: the
// vector at arg3 (+0..+0xC) is copied four times to +0x80/+0x90/+0xA0/+0xB0,
// and the five floats read at arg4 (+0, +0x10..+0x1C) are written to
// +0xC0/+0xD0..+0xDC and again to +0xE0/+0xF0..+0xFC.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c3828.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef signed long s32;
typedef float f32;

extern "C" {
void fn_1_C28D8(void* self, void* a2, void* a3, void* a4, void* a5, f32 f);
void fn_80007024(void* self, void* fn, s32 a, s32 b, s32 c);
void fn_1_C396C();
void fn_1_C3970();
extern char lbl_1_data_11668[];
extern f32 lbl_1_rodata_153C8;
extern f32 lbl_1_rodata_153CC;

void* fn_1_C3828(void* self, void* a2, void* a3, void* a4, void* a5, f32 f) {
    f32* v = (f32*)a3;
    f32* m = (f32*)a4;

    fn_1_C28D8(self, a2, a3, a4, a5, f);
    *(void**)((char*)self + 0x04) = lbl_1_data_11668;
    *(void**)((char*)self + 0x30) = lbl_1_data_11668 + 0x10;
    fn_80007024((char*)self + 0x80, (void*)&fn_1_C3970, 0, 0x10, 4);
    fn_80007024((char*)self + 0xC0, (void*)&fn_1_C396C, 0, 0x20, 2);
    *(s32*)((char*)self + 0x70) = 0;
    *(f32*)((char*)self + 0x74) = lbl_1_rodata_153C8;
    *(f32*)((char*)self + 0x78) = lbl_1_rodata_153CC;
    *(f32*)((char*)self + 0x7C) = lbl_1_rodata_153CC;

    f32 v0 = v[0], v1 = v[1], v2 = v[2], v3 = v[3];
    *(f32*)((char*)self + 0x80) = v0;
    *(f32*)((char*)self + 0x84) = v1;
    *(f32*)((char*)self + 0x88) = v2;
    *(f32*)((char*)self + 0x8C) = v3;
    *(f32*)((char*)self + 0x90) = v0;
    *(f32*)((char*)self + 0x94) = v1;
    *(f32*)((char*)self + 0x98) = v2;
    *(f32*)((char*)self + 0x9C) = v3;
    *(f32*)((char*)self + 0xA0) = v0;
    *(f32*)((char*)self + 0xA4) = v1;
    *(f32*)((char*)self + 0xA8) = v2;
    *(f32*)((char*)self + 0xAC) = v3;
    *(f32*)((char*)self + 0xB0) = v0;
    *(f32*)((char*)self + 0xB4) = v1;
    *(f32*)((char*)self + 0xB8) = v2;
    *(f32*)((char*)self + 0xBC) = v3;

    f32 m0 = m[0];
    f32 m1 = m[4];
    f32 m2 = m[5];
    f32 m3 = m[6];
    f32 m4 = m[7];
    *(f32*)((char*)self + 0xC0) = m0;
    *(f32*)((char*)self + 0xD0) = m1;
    *(f32*)((char*)self + 0xD4) = m2;
    *(f32*)((char*)self + 0xD8) = m3;
    *(f32*)((char*)self + 0xDC) = m4;
    *(f32*)((char*)self + 0xE0) = m0;
    *(f32*)((char*)self + 0xF0) = m1;
    *(f32*)((char*)self + 0xF4) = m2;
    *(f32*)((char*)self + 0xF8) = m3;
    *(f32*)((char*)self + 0xFC) = m4;
    return self;
}
}
