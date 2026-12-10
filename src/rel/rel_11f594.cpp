// REL unit .text 0x11F594..0x11F59C: returns the object address + 0x28.
// Near variant of the getter twins around fn_1_0; 7 identical copies
// elsewhere in the REL.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void* fn_1_11F594(void* self) {
    return (char*)self + 0x28;
}
