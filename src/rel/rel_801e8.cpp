// REL unit .text 0x801E8..0x8020C: forwards the pointer at +0x4 to fn_1_84288.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#pragma force_active on

extern "C" void fn_1_84288(void*);

// const: the load is scheduled before the LR store, as in retail.
extern "C" void fn_1_801E8(const void* self) {
    fn_1_84288(*(void**)((char*)self + 4));
}
