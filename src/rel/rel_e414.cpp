// REL unit .text 0xE414..0xE438: forwards the pointer at +0x8 to fn_1_F664.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#pragma force_active on

extern "C" unsigned char fn_1_F664(void*);

// const: the load is scheduled before the LR store, as in retail.
extern "C" unsigned char fn_1_E414(const void* self) {
    return fn_1_F664(*(void**)((char*)self + 8));
}
