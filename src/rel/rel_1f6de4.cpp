// REL unit .text 0x1F6DE4..0x1F6E48: static initialization of a global object.
// Writes the three base vtable words (the last one wins), sets the two state
// words at +4 and +8 to 1, then registers the object with the runtime
// (object, destructor, registration node). 5 more copies.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

extern u32 lbl_1_bss_59A68[];
extern void* lbl_1_data_C10[];
extern void* lbl_1_data_BE0[];
extern void* lbl_1_data_AAC0[];
extern void* lbl_1_bss_59A5C[];
extern "C" void fn_1_4C430(void*);
extern "C" void __register_global_object(void*, void*, void*);
extern "C" void fn_1_1F6DE4();

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_1F6DE4;
#pragma force_active off

extern "C" void fn_1_1F6DE4() {
    *(void**)lbl_1_bss_59A68 = lbl_1_data_C10;
    *(void**)lbl_1_bss_59A68 = lbl_1_data_BE0;
    *(void**)lbl_1_bss_59A68 = lbl_1_data_AAC0;
    *(u32*)((char*)lbl_1_bss_59A68 + 4) = 1;
    *(u32*)((char*)lbl_1_bss_59A68 + 8) = 1;
    __register_global_object(lbl_1_bss_59A68, fn_1_4C430, lbl_1_bss_59A5C);
}
