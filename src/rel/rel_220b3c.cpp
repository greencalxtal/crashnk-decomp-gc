// REL unit .text 0x220B3C..0x220BAC, .ctors 0x678..0x67C: TU static
// initializer. Copies the MSL float limits into the object at
// lbl_1_bss_5E5A0 (+0x478/+0x47C/+0x480), clears +0x5AC and registers
// it with fn_1_220BAC as destructor and the +0x5A0 node.

typedef float f32;

extern "C" {
void __register_global_object(void* object, void* dtor, void* node);
void fn_1_220BAC();
extern f32 __float_epsilon;
extern f32 __float_max;
extern f32 __float_min;
extern char lbl_1_bss_5E5A0[];
void fn_1_220B3C();
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_220B3C;
#pragma force_active off

extern "C" void fn_1_220B3C() {
    char* base = lbl_1_bss_5E5A0;
    *(f32*)(base + 0x478) = __float_epsilon;
    *(f32*)(base + 0x47C) = __float_max;
    *(f32*)(base + 0x480) = __float_min;
    *(unsigned int*)(base + 0x5AC) = 0;
    __register_global_object(base + 0x5AC, (void*)fn_1_220BAC, base + 0x5A0);
}
