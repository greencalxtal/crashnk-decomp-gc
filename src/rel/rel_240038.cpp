// REL unit .text 0x240038..0x240040: returns the word at +0xF4 of the object.
// Near variant of the getter twins around fn_1_0; 5 identical copies
// elsewhere in the REL.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void* fn_1_240038(void* self) {
    return *(void**)((char*)self + 0xF4);
}
