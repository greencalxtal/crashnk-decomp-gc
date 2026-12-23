// main_rel unit .text 0x225F68-0x225FCC
// Static initializer (same shape as rel_19858c): writes three vtable words into
// lbl_1_bss_5F638 (the last one wins), sets +4 and +8 to 0x1234 and registers the
// object with fn_1_4C430 as destructor and lbl_1_bss_5F62C as node.

typedef unsigned long u32;

extern u32 lbl_1_bss_5F638[];
extern void* lbl_1_data_C10[];
extern void* lbl_1_data_BE0[];
extern void* lbl_1_data_AAC0[];
extern void* lbl_1_bss_5F62C[];
extern "C" void fn_1_4C430(void*);
extern "C" void __register_global_object(void*, void*, void*);
extern "C" void fn_1_225F68();

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_225F68;
#pragma force_active off

extern "C" void fn_1_225F68() {
    *(void**)lbl_1_bss_5F638 = lbl_1_data_C10;
    *(void**)lbl_1_bss_5F638 = lbl_1_data_BE0;
    *(void**)lbl_1_bss_5F638 = lbl_1_data_AAC0;
    *(u32*)((char*)lbl_1_bss_5F638 + 4) = 0x1234;
    *(u32*)((char*)lbl_1_bss_5F638 + 8) = 0x1234;
    __register_global_object(lbl_1_bss_5F638, fn_1_4C430, lbl_1_bss_5F62C);
}
