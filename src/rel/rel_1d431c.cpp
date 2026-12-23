// REL unit .text 0x1D431C..0x1D4450 + .ctors 0x600..0x604 (from tu_1d431c).
//
// fn_1_1D431C (static initializer, .ctors entry at 0x600): obj =
//   &lbl_1_bss_519F0 (kept in r31); obj+0x37C = __float_epsilon;
//   obj+0x380 = __float_max; obj+0x384 = __float_min; *(u32*)(obj+0x5DC)
//   = 0; __register_global_object(obj+0x5DC, &fn_1_120C8, obj+0x5D0)
//   (exactly three arguments; r6/r7 at the call are leftover lis
//   registers); then float constants from .rodata: obj+0x5E4/+0x5E8 =
//   *172A0 (0.1), +0x5EC = *172A4 (0.13448276), +0x5F0/+0x5F4 = *172A8
//   (58), +0x5F8 = *172AC (78), and the 16-word block at +0x600 from
//   *17260 (0), *17290 (1), *172B0 (320), *172B4 (240), *172B8 (334)
//   in the retail store order. Constants are loaded from the rodata
//   globals (not literals) to match retail relocations.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;
typedef float f32;

extern "C" {
extern char lbl_1_bss_519F0[];
extern f32 __float_epsilon;
extern f32 __float_max;
extern f32 __float_min;
extern f32 lbl_1_rodata_17260;
extern f32 lbl_1_rodata_17290;
extern f32 lbl_1_rodata_172A0;
extern f32 lbl_1_rodata_172A4;
extern f32 lbl_1_rodata_172A8;
extern f32 lbl_1_rodata_172AC;
extern f32 lbl_1_rodata_172B0;
extern f32 lbl_1_rodata_172B4;
extern f32 lbl_1_rodata_172B8;
void fn_1_120C8(void);
void* __register_global_object(void* object, void* destructor, void* regmem);
void fn_1_1D431C(void);
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_1D431C;
#pragma force_active off

extern "C" void fn_1_1D431C(void) {
    char* obj = lbl_1_bss_519F0;
    char* p5E4 = obj + 0x5E4;
    char* p5F0 = obj + 0x5F0;
    char* p600 = obj + 0x600;

    *(f32*)(obj + 0x37C) = __float_epsilon;
    *(f32*)(obj + 0x380) = __float_max;
    *(f32*)(obj + 0x384) = __float_min;
    *(u32*)(obj + 0x5DC) = 0;
    __register_global_object(obj + 0x5DC, (void*)&fn_1_120C8, obj + 0x5D0);
    *(f32*)(obj + 0x5E4) = lbl_1_rodata_172A0;
    *(f32*)(p5E4 + 4) = lbl_1_rodata_172A0;
    *(f32*)(p5E4 + 8) = lbl_1_rodata_172A4;
    *(f32*)(obj + 0x5F0) = lbl_1_rodata_172A8;
    *(f32*)(p5F0 + 4) = lbl_1_rodata_172A8;
    *(f32*)(p5F0 + 8) = lbl_1_rodata_172AC;
    *(f32*)(obj + 0x600) = lbl_1_rodata_17260;
    *(f32*)(p600 + 4) = lbl_1_rodata_17260;
    *(f32*)(p600 + 8) = lbl_1_rodata_17290;
    *(f32*)(p600 + 0xC) = lbl_1_rodata_17260;
    *(f32*)(p600 + 0x10) = lbl_1_rodata_17290;
    *(f32*)(p600 + 0x14) = lbl_1_rodata_17260;
    *(f32*)(p600 + 0x18) = lbl_1_rodata_17260;
    *(f32*)(p600 + 0x1C) = lbl_1_rodata_17260;
    *(f32*)(p600 + 0x20) = lbl_1_rodata_17260;
    *(f32*)(p600 + 0x24) = lbl_1_rodata_17290;
    *(f32*)(p600 + 0x28) = lbl_1_rodata_17260;
    *(f32*)(p600 + 0x2C) = lbl_1_rodata_17260;
    *(f32*)(p600 + 0x30) = lbl_1_rodata_172B0;
    *(f32*)(p600 + 0x34) = lbl_1_rodata_172B4;
    *(f32*)(p600 + 0x38) = lbl_1_rodata_172B8;
    *(f32*)(p600 + 0x3C) = lbl_1_rodata_17290;
}
