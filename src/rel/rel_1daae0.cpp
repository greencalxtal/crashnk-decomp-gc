// REL unit .text 0x1DAAE0..0x1DAC08 (VV rendering: static initializer).
//
// Sets the header float statics, builds ten 0x40-byte elements and clears five
// static handles, registering a destructor for each. The statics belong to
// the pooled .bss at lbl_1_bss_53298.

typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

extern "C" {
extern int __float_epsilon[];
extern int __float_max[];
extern int __float_min[];
extern char lbl_1_bss_53298[];
void fn_80007024(void* array, void (*ctor)(void), void* dtor, s32 size, s32 count);
void __register_global_object(void* object, void* dtor, void* node);
void fn_1_1DAC08();
void fn_1_1D9E90();
void fn_1_E7E2C();
void fn_1_119E8();
void fn_1_1DAAE0();
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_1DAAE0;
#pragma force_active off

// Retail also holds an unreachable store after each handle clear (a reference
// count bump on a null pointer); it never runs, so it is not reproduced.
static inline void staticHandle(char* base, s32 object, void* dtor, s32 node) {
    *(void**)(base + object) = 0;
    __register_global_object(base + object, dtor, base + node);
}

extern "C" void fn_1_1DAAE0() {
    char* b = lbl_1_bss_53298;
    *(f32*)(b + 0x35C) = *(f32*)__float_epsilon;
    *(f32*)(b + 0x360) = *(f32*)__float_max;
    *(f32*)(b + 0x364) = *(f32*)__float_min;
    fn_80007024(b + 0x3B0, fn_1_1DAC08, 0, 0x40, 10);
    staticHandle(b, 0x660, (void*)fn_1_1D9E90, 0x654);
    staticHandle(b, 0x670, (void*)fn_1_E7E2C, 0x664);
    staticHandle(b, 0x680, (void*)fn_1_119E8, 0x674);
    staticHandle(b, 0x690, (void*)fn_1_119E8, 0x684);
    staticHandle(b, 0x6A0, (void*)fn_1_119E8, 0x694);
}
