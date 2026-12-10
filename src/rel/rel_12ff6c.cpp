// REL unit .text 0x12FF6C..0x12FF74: returns the object address + 0x2C.
// Near variant of the getter twins around fn_1_0; 3 identical copies
// elsewhere in the REL.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void* fn_1_12FF6C(void* self) {
    return (char*)self + 0x2C;
}
