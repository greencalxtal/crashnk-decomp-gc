// REL unit .text 0x1DAAE0..0x1DAC08 (+ .ctors word): static initializer.
// Stores the float limits into the pool at lbl_1_bss_53298+860..868, calls
// fn_80007024 to build a table at +944, then clears and registers five
// global objects at +1632..+1696 (registration nodes 12 bytes before each).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same stores and calls in
// retail order; GC/2.7 schedules the address materialisations differently
// and drops the dead destructor tails retail leaves between the register
// calls (the equiv-twin sinit class).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

extern "C" {
extern u8 lbl_1_bss_53298[];
extern int __float_epsilon[];
extern int __float_max[];
extern int __float_min[];
extern void fn_80007024(void*, void*, int, int, int);
extern void fn_1_1DAC08();
extern void fn_1_1D9E90(void*);
extern void fn_1_E7E2C(void*);
extern void fn_1_119E8(void*);
extern void __register_global_object(void*, void*, void*);
extern void fn_1_1DAAE0();
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_1DAAE0;
#pragma force_active off

extern "C" void fn_1_1DAAE0() {
    u8* pool = lbl_1_bss_53298;
    *(float*)(pool + 860) = *(float*)__float_epsilon;
    *(float*)(pool + 864) = *(float*)__float_max;
    *(float*)(pool + 868) = *(float*)__float_min;
    fn_80007024(pool + 944, (void*)fn_1_1DAC08, 0, 64, 10);
    *(void**)(pool + 1632) = 0;
    __register_global_object(pool + 1632, (void*)fn_1_1D9E90, pool + 1620);
    *(void**)(pool + 1648) = 0;
    __register_global_object(pool + 1648, (void*)fn_1_E7E2C, pool + 1636);
    *(void**)(pool + 1664) = 0;
    __register_global_object(pool + 1664, (void*)fn_1_119E8, pool + 1652);
    *(void**)(pool + 1680) = 0;
    __register_global_object(pool + 1680, (void*)fn_1_119E8, pool + 1668);
    *(void**)(pool + 1696) = 0;
    __register_global_object(pool + 1696, (void*)fn_1_119E8, pool + 1684);
}
