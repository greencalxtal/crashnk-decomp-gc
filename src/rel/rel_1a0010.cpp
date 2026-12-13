// REL unit .text 0x1A0010..0x1A00F4 (fn_1_1A0010): meta field setup (the
// fields-init class). Registers five fields from the string table at
// lbl_1_data_23188 (+0xD18), sets the -1 pair on field n through
// fn_80048270, bound-vector value through fn_800ADC60 on field n+1 (a
// 3-float vector filled with the rodata float), the 0x10 halfword on
// field n+2, and the rodata float on field n+4 through fn_8003A1D4;
// finally names fields from +0xD70/+0xD84/+0xD98.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, arguments and
// stores; GC/2.7 rematerialises the string-table base (the fields-init
// class) and materialises the vector constant differently (W7 rel-audio).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;
typedef float f32;

extern "C" {
s32 fn_80056B18(void* meta, const char* name);
void fn_800566BC(void* meta, const char* name, int n);
void* fn_80056674(void* meta, s32 idx);
void fn_80048270(void* field, s32 unused, s32 a, s32 b);
void fn_800ADC60(void* obj, f32* vec, f32* bound);
void fn_8003A1D4(void* field, f32 value);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
extern void* lbl_1_bss_4ABB8;
extern char lbl_1_data_23188[];
extern f32 lbl_1_rodata_17084;
}

struct Field {
    u8 pad0[0x14];
    s16 f14;  // 0x14
};

struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
};

extern "C" void fn_1_1A0010() {
    void* meta = lbl_1_bss_4ABB8;
    char* base = lbl_1_data_23188;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0xD18, 5);
    fn_80048270(fn_80056674(meta, idx), 0, -1, -1);
    void* field = fn_80056674(meta, idx + 1);
    Vec3 vec;
    vec.x = lbl_1_rodata_17084;
    vec.y = lbl_1_rodata_17084;
    vec.z = lbl_1_rodata_17084;
    fn_800ADC60(field, &vec.x, &lbl_1_rodata_17084);
    ((Field*)fn_80056674(meta, idx + 2))->f14 = 0x10;
    fn_8003A1D4(fn_80056674(meta, idx + 4), lbl_1_rodata_17084);
    fn_80056738(meta, base + 0xD70, base + 0xD84, base + 0xD98, idx);
}
