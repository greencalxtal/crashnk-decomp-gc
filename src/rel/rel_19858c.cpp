// REL unit .text 0x19858C..0x1985F0: static initialization of a global object.
// Writes the three base vtable words (the last one wins), sets the two state
// words at +4 and +8 to 0x1234, then registers the object with the runtime
// (object, destructor, registration node).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

extern u32 lbl_1_bss_4A280[];
extern void* lbl_1_data_C10[];
extern void* lbl_1_data_BE0[];
extern void* lbl_1_data_AAC0[];
extern void* lbl_1_bss_4A274[];
extern "C" void fn_1_4C430(void*);
extern "C" void __register_global_object(void*, void*, void*);
extern "C" void fn_1_19858C();

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_19858C;
#pragma force_active off

extern "C" void fn_1_19858C() {
    *(void**)lbl_1_bss_4A280 = lbl_1_data_C10;
    *(void**)lbl_1_bss_4A280 = lbl_1_data_BE0;
    *(void**)lbl_1_bss_4A280 = lbl_1_data_AAC0;
    *(u32*)((char*)lbl_1_bss_4A280 + 4) = 0x1234;
    *(u32*)((char*)lbl_1_bss_4A280 + 8) = 0x1234;
    __register_global_object(lbl_1_bss_4A280, fn_1_4C430, lbl_1_bss_4A274);
}
