// REL unit .text 0xC3974..0xC3AEC (weapons: effect emitter, second ctor).
//
// fn_1_C3974 runs fn_1_C28D8(this, a2, a4+0x20, a5+0x20, a6), installs the
// vtable pair at lbl_1_data_11668 (+4) and +0x10 (+0x30), registers the two
// stream callbacks at +0x80 (fn_1_C3970, 0x10, 4) and +0xC0 (fn_1_C396C,
// 0x20, 2), stores a3 at +0x70, seeds +0x74..+0x7C from three rodata floats,
// calls fn_1_C3D10(this, a4, &rodata_153CC, rodata_153C8), then copies the
// 4-float vector at a3+0x10 to +0x10 and the vector at a4 to +0x40/+0x50,
// and the five floats at a4+0x10..+0x1C to +0xD0..+0xDC and +0x50..+0x5C,
// a4+0x20/+0x30..+0x3C to +0xE0/+0xF0..+0xFC.
// Retail also writes two dead copies of a3+0x10..0x18 to the stack.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c3974.s).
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
void fn_1_C3D10(void* self, void* a2, f32* a3, f32 d);
void fn_1_C396C();
void fn_1_C3970();
extern char lbl_1_data_11668[];
extern f32 lbl_1_rodata_153C8;
extern f32 lbl_1_rodata_153CC;
extern f32 lbl_1_rodata_153D0;

void* fn_1_C3974(void* self, void* a2, void* a3, void* a4, void* a5,
                 void* a6, f32 f) {
    f32* v = (f32*)a3;
    f32* m = (f32*)a4;

    fn_1_C28D8(self, a2, (char*)a4 + 0x20, (char*)a5 + 0x20, a6, f);
    *(void**)((char*)self + 0x04) = lbl_1_data_11668;
    *(void**)((char*)self + 0x30) = lbl_1_data_11668 + 0x10;
    fn_80007024((char*)self + 0x80, (void*)&fn_1_C3970, 0, 0x10, 4);
    fn_80007024((char*)self + 0xC0, (void*)&fn_1_C396C, 0, 0x20, 2);
    *(void**)((char*)self + 0x70) = a3;
    *(f32*)((char*)self + 0x74) = lbl_1_rodata_153D0;
    *(f32*)((char*)self + 0x78) = lbl_1_rodata_153C8;
    *(f32*)((char*)self + 0x7C) = lbl_1_rodata_153CC;
    fn_1_C3D10(self, a4, &lbl_1_rodata_153CC, lbl_1_rodata_153C8);

    f32 m0 = m[0];
    *(f32*)((char*)self + 0xC0) = m0;
    f32 m4 = m[4];
    f32 m5 = m[5];
    f32 m6 = m[6];
    f32 m7 = m[7];
    *(f32*)((char*)self + 0xD0) = m4;
    *(f32*)((char*)self + 0xD4) = m5;
    *(f32*)((char*)self + 0xD8) = m6;
    *(f32*)((char*)self + 0xDC) = m7;
    *(f32*)((char*)self + 0xE0) = m[8];
    *(f32*)((char*)self + 0xF0) = m[0xC];
    *(f32*)((char*)self + 0xF4) = m[0xD];
    *(f32*)((char*)self + 0xF8) = m[0xE];
    *(f32*)((char*)self + 0xFC) = m[0xF];

    *(f32*)((char*)self + 0x10) = v[4];
    *(f32*)((char*)self + 0x14) = v[5];
    *(f32*)((char*)self + 0x18) = v[6];
    *(f32*)((char*)self + 0x40) = m0;
    *(f32*)((char*)self + 0x50) = m4;
    *(f32*)((char*)self + 0x54) = m5;
    *(f32*)((char*)self + 0x58) = m6;
    *(f32*)((char*)self + 0x5C) = m7;
    return self;
}
}
