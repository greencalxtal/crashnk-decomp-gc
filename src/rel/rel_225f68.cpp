// REL unit .text 0x225F68..0x225FCC, .ctors 0x680..0x684: TU static
// initializer. Installs three vtable words into the object at
// lbl_1_bss_5F638, sets +4/+8 to 0x1234 and registers it with
// fn_1_4C430 as destructor and lbl_1_bss_5F62C as node.

extern "C" {
void __register_global_object(void* object, void* dtor, void* node);
void fn_1_4C430();
void fn_1_225F68();
extern char lbl_1_data_C10[];
extern char lbl_1_data_BE0[];
extern char lbl_1_data_AAC0[];
extern char lbl_1_bss_5F638[];
extern char lbl_1_bss_5F62C[];
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_225F68;
#pragma force_active off

extern "C" void fn_1_225F68() {
    char* base = lbl_1_bss_5F638;
    *(void**)base = lbl_1_data_C10;
    *(void**)base = lbl_1_data_BE0;
    *(void**)base = lbl_1_data_AAC0;
    *(unsigned int*)(base + 4) = 0x1234;
    *(unsigned int*)(base + 8) = 0x1234;
    __register_global_object(base, (void*)fn_1_4C430, lbl_1_bss_5F62C);
}
