// REL unit .text 0x241BE4..0x241C5C (.ctors entry):
// initializes the lbl_1_bss_66468 globals from the float
// limits and registers the object (dtor fn_1_241C5C) with
// __register_global_object.

typedef signed int s32;
typedef float f32;

extern f32 __float_epsilon;
extern f32 __float_max;
extern f32 __float_min;
extern char lbl_1_bss_66468[];

extern "C" {
void fn_1_241BE4();
void fn_1_241C5C();
void __register_global_object(void* object, void* dtor, void* node,
                              void* a, void* b, f32 f1, f32 f2);
}

extern "C" void fn_1_241BE4();

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_241BE4;
#pragma force_active off

extern "C" void fn_1_241BE4() {
    char* temp_r3 = lbl_1_bss_66468 + 0x24;
    *(f32*)(lbl_1_bss_66468 + 4) = __float_max;
    *(f32*)(lbl_1_bss_66468 + 0) = __float_epsilon;
    *(f32*)(lbl_1_bss_66468 + 8) = __float_min;
    *(s32*)(lbl_1_bss_66468 + 0x24) = 0;
    *(s32*)(temp_r3 + 4) = 0;
    *(s32*)(temp_r3 + 8) = 0;
    __register_global_object(temp_r3, (void*)fn_1_241C5C,
                             lbl_1_bss_66468 + 0x18, &__float_epsilon,
                             lbl_1_bss_66468, __float_max, __float_epsilon);
}
