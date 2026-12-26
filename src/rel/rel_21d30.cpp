// REL unit .text 0x21D30..0x21D5C: constructor of a derived class with an
// inlined base constructor. Installs the base vtable, sets the byte flag at
// +4 to 1, installs the derived vtable over it and clears the word at +0x28.
//
// EQUIVALENT, not matching (see the EQUIVALENT registry): same instructions and
// stores in the same order as retail; MWCC picks r5 for the first lis
// (retail r6), so the two vtable-address temporaries differ in register only.
//
// Names are local placeholders: only offsets and vtable symbols are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_data_2738[];
extern char lbl_1_data_2778[];

void* fn_1_21D30(void* self) {
    *(void**)self = lbl_1_data_2738;
    *((unsigned char*)self + 4) = 1;
    *(void**)self = lbl_1_data_2778;
    *(unsigned int*)((char*)self + 0x28) = 0;
    return self;
}
}
