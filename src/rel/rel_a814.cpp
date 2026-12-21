// REL unit .text 0xA814..0xA828: shifts three words of the object (virtual
// slot at vtable lbl_1_data_1CFC + 0xC; the dtor fn_1_A554 sits at +8).
//
// Names are local placeholders: only offsets and the word moves are verified
// from retail. The words are copied untyped, so no byte order is assumed.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;

extern "C" void fn_1_A814(void* self) {
    u32* w = (u32*)self;
    w[3] = w[1];
    w[1] = w[2];
}
