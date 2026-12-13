// REL unit .text 0x1EF44C..0x1EF49C (+ .ctors word): static
// initializer clearing lbl_1_bss_58FD0 and registering it with
// fn_1_1EAD6C as destructor. Verified against the retail
// disassembly.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments verified against the retail disassembly; GC/2.7
// register allocation/scheduling differs (see the fuzzy rows).

typedef unsigned long u32;

extern "C" {
extern u32 lbl_1_bss_58FD0;
extern unsigned char lbl_1_bss_58FC4[];
void fn_1_1EAD6C();
void __register_global_object(void* a, void* b, void* c);
void fn_1_1EF44C();
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_1EF44C;
#pragma force_active off

extern "C" void fn_1_1EF44C() {
    lbl_1_bss_58FD0 = 0;
    __register_global_object(&lbl_1_bss_58FD0, (void*)fn_1_1EAD6C, lbl_1_bss_58FC4);
}
