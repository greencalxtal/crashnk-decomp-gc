// REL unit .text 0x1FEBB4 (+ .ctors word): static initializer for the
// lbl_1_bss_5AA10 pool object: float limits at +0x400..+0x408, vtable
// pointer at +0x41C (stored three times in retail), count words at
// +0x420/+0x424, registered with fn_1_4C430. Verified against the
// retail disassembly; body shape as in rel_1e172c.cpp fn_1_1E1A20.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same stores and call;
// GC/2.7 schedules the address materialisations differently.

typedef unsigned char u8;
typedef unsigned long u32;
typedef float f32;

extern "C" {
void __register_global_object(void* a, void* b, void* c);
void fn_1_4C430();
void fn_1_1FEBB4();
extern u8 lbl_1_bss_5AA10[];
extern void* lbl_1_data_C10[];
extern void* lbl_1_data_BE0[];
extern void* lbl_1_data_AAC0[];
extern int __float_epsilon[];
extern int __float_max[];
extern int __float_min[];
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_1FEBB4;
#pragma force_active off

extern "C" void fn_1_1FEBB4() {
    u8* pool = lbl_1_bss_5AA10;
    *(void**)(pool + 0x41C) = lbl_1_data_C10;
    *(void**)(pool + 0x41C) = lbl_1_data_BE0;
    *(f32*)(pool + 0x400) = *(f32*)__float_epsilon;
    *(f32*)(pool + 0x404) = *(f32*)__float_max;
    *(f32*)(pool + 0x408) = *(f32*)__float_min;
    *(void**)(pool + 0x41C) = lbl_1_data_AAC0;
    *(u32*)(pool + 0x420) = 1;
    *(u32*)(pool + 0x424) = 1;
    __register_global_object(pool + 0x41C, (void*)fn_1_4C430, pool + 0x410);
}
