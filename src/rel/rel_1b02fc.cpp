// REL unit .text 0x1B02FC..0x1B03B0 (fn_1_1B02FC): static initialization
// of the object at lbl_1_bss_4C088: the float limits at +0x354/+0x358/
// +0x35C, a zero word at +0x590, then its registration
// (__register_global_object(+0x590, fn_1_E6C80, +0x584)), a
// fn_80007024 registration at +0x5A4 (ctor fn_1_1B03E8, dtor
// fn_1_E6C80, element size 4, count 0x20) and a second registration
// (null, fn_1_1B03B0, +0x598). The .ctors word names this function.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): retail also contains a
// dead conditional store after the +0x590 clear that no C shape
// reproduces; same calls and stores (W7 rel-audio).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef float f32;

extern "C" {
extern f32 __float_epsilon;
extern f32 __float_max;
extern f32 __float_min;
extern char lbl_1_bss_4C088[];
void fn_1_E6C80();
void fn_1_1B03B0();
void fn_1_1B03E8();
void __register_global_object(void* object, void* dtor, void* node);
void fn_80007024(void* ptr, void* ctor, void* dtor, int size, int count);
void fn_1_1B02FC();
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_1B02FC;
#pragma force_active off

struct Obj {
    u8 pad0[0x354];
    f32 f354;  // 0x354
    f32 f358;  // 0x358
    f32 f35C;  // 0x35C
};

extern "C" void fn_1_1B02FC() {
    Obj* o = (Obj*)lbl_1_bss_4C088;
    o->f354 = __float_epsilon;
    o->f358 = __float_max;
    o->f35C = __float_min;
    *(int*)((char*)o + 0x590) = 0;
    __register_global_object((char*)o + 0x590, (void*)fn_1_E6C80, (char*)o + 0x584);
    fn_80007024((char*)o + 0x5A4, (void*)fn_1_1B03E8, (void*)fn_1_E6C80, 4, 0x20);
    __register_global_object(0, (void*)fn_1_1B03B0, (char*)o + 0x598);
}
