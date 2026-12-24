// main_rel unit .text 0x2F225C-0x2F22B4: static constructor.

typedef float f32;

extern "C" {
extern int __float_epsilon[];
extern int __float_max[];
extern int __float_min[];
extern f32 lbl_1_bss_68C40[];  // {epsilon, max, min}; 0x10
extern f32 lbl_1_bss_68C50[];  // zero vector
void fn_1_2F225C(void);
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_2F225C;
#pragma force_active off

extern "C" void fn_1_2F225C(void) {
    f32* v = lbl_1_bss_68C50;
    lbl_1_bss_68C40[0] = *(f32*)__float_epsilon;
    lbl_1_bss_68C40[1] = *(f32*)__float_max;
    lbl_1_bss_68C40[2] = *(f32*)__float_min;
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
}
