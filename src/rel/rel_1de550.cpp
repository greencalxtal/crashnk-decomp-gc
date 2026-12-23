// REL unit .text 0x1DE550..0x1DE5DC: static initializer. Writes the three float
// limits into lbl_1_bss_54A38+0x38C and constructs the object at +0x3B8, whose
// destructor is registered through __register_global_object.

typedef unsigned long u32;

extern "C" {
extern char lbl_1_bss_54A38[];
extern char lbl_1_data_C10[];
extern char lbl_1_data_BE0[];
extern char lbl_1_data_AAC0[];
extern int __float_epsilon[];
extern int __float_max[];
extern int __float_min[];
void fn_1_4C430(void*);
void __register_global_object(void*, void*, void*);
void fn_1_1DE550();
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_1DE550;
#pragma force_active off

extern "C" void fn_1_1DE550() {
    char* b = lbl_1_bss_54A38;
    u32* o = (u32*)(b + 0x3B8);
    o[0] = (u32)lbl_1_data_C10;
    o[0] = (u32)lbl_1_data_BE0;
    *(float*)(b + 0x38C) = *(float*)__float_epsilon;
    *(float*)(b + 0x390) = *(float*)__float_max;
    *(float*)(b + 0x394) = *(float*)__float_min;
    o[0] = (u32)lbl_1_data_AAC0;
    o[1] = 1;
    o[2] = 1;
    __register_global_object(o, (void*)fn_1_4C430, b + 0x3AC);
}
