// REL unit .text 0x7FEC0..0x7FEE4: forwards the pointer at +0xC to fn_1_84DA0.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#pragma force_active on

extern "C" int fn_1_84DA0(void*, int, int);

// const: the load is scheduled before the LR store, as in retail.
extern "C" int fn_1_7FEC0(const void* self, int a, int b) {
    return fn_1_84DA0(*(void**)((char*)self + 12), a, b);
}
