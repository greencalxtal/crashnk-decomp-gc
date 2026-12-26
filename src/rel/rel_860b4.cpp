// REL unit .text 0x860B4..0x860D8: forwards the pointer at +0x10 to fn_1_840F4.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#pragma force_active on

extern "C" int fn_1_840F4(void*);

// const: the load is scheduled before the LR store, as in retail.
extern "C" int fn_1_860B4(const void* self) {
    return fn_1_840F4(*(void**)((char*)self + 16));
}
