// REL unit .text 0x7D248..0x7D29C: constructor of a render object
// (fn_1_7D248, 0x54 bytes). It stores the owner and the class data table,
// clears the state bytes and the two optional slots, then runs the base
// initialiser.
//
// Carved from auto/tu_07d248.cpp. Reconstructed from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_07d248.s). Names are local placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_data_EA6C[];
void fn_1_7DA04(void* self);
}

extern "C" void* fn_1_7D248(void* self, void* owner) {
    *(void**)((char*)self + 0x00) = owner;
    *(void**)((char*)self + 0x04) = lbl_1_data_EA6C;
    *(char*)((char*)self + 0x08) = 0;
    *(char*)((char*)self + 0x09) = 0;
    *(void**)((char*)self + 0x3C) = 0;
    *(char*)((char*)self + 0x40) = 0;
    fn_1_7DA04(self);
    return self;
}
