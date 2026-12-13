// REL unit .text 0x2255A8..0x225748, .ctors 0x67C..0x680: TU static
// initializer. Copies the MSL float limits into the object at
// lbl_1_bss_5F108 (+0x3F4/+0x3F8/+0x3FC), then registers five global
// sub-objects at +0x4BC/+0x4CC/+0x4DC/+0x4EC/+0x4FC.

typedef float f32;

extern "C" {
void __register_global_object(void* object, void* dtor, void* node);
void fn_1_4120C();
void fn_1_41198();
void fn_1_12054();
void fn_1_220BAC();
void fn_1_17DE00();
void fn_1_2255A8();
extern f32 __float_epsilon;
extern f32 __float_max;
extern f32 __float_min;
extern char lbl_1_bss_5F108[];
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_2255A8;
#pragma force_active off

extern "C" void fn_1_2255A8() {
    char* base = lbl_1_bss_5F108;
    *(f32*)(base + 0x3F4) = __float_epsilon;
    *(f32*)(base + 0x3F8) = __float_max;
    *(f32*)(base + 0x3FC) = __float_min;
    *(unsigned int*)(base + 0x4BC) = 0;
    __register_global_object(base + 0x4BC, (void*)fn_1_4120C, base + 0x4B0);
    *(unsigned int*)(base + 0x4CC) = 0;
    __register_global_object(base + 0x4CC, (void*)fn_1_41198, base + 0x4C0);
    *(unsigned int*)(base + 0x4DC) = 0;
    __register_global_object(base + 0x4DC, (void*)fn_1_12054, base + 0x4D0);
    *(unsigned int*)(base + 0x4EC) = 0;
    __register_global_object(base + 0x4EC, (void*)fn_1_220BAC, base + 0x4E0);
    *(unsigned int*)(base + 0x4FC) = 0;
    __register_global_object(base + 0x4FC, (void*)fn_1_17DE00, base + 0x4F0);
}
