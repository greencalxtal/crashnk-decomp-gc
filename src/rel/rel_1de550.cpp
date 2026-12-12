// REL unit .text 0x1DE550..0x1DE5DC (+ .ctors word): static initializer.
// Stores the float limits into the pool at lbl_1_bss_54A38+908..916, chains
// three vtable words at +952 (the last wins), sets the two following words
// to 1 and registers the object with fn_1_4C430 as destructor.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same stores and register
// call in retail order; GC/2.7 schedules the address materialisations
// differently (the equiv-twin sinit class).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

extern "C" {
extern u8 lbl_1_bss_54A38[];
extern char lbl_1_data_C10;
extern char lbl_1_data_BE0;
extern char lbl_1_data_AAC0;
extern int __float_epsilon[];
extern int __float_max[];
extern int __float_min[];
extern void fn_1_4C430(void*);
extern void __register_global_object(void*, void*, void*);
extern void fn_1_1DE550();
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_1DE550;
#pragma force_active off

extern "C" void fn_1_1DE550() {
    u8* pool = lbl_1_bss_54A38;
    *(void**)(pool + 952) = &lbl_1_data_C10;
    *(void**)(pool + 952) = &lbl_1_data_BE0;
    *(float*)(pool + 908) = *(float*)__float_epsilon;
    *(float*)(pool + 912) = *(float*)__float_max;
    *(float*)(pool + 916) = *(float*)__float_min;
    *(void**)(pool + 952) = &lbl_1_data_AAC0;
    *(u32*)(pool + 956) = 1;
    *(u32*)(pool + 960) = 1;
    __register_global_object(pool + 952, (void*)fn_1_4C430, pool + 940);
}
