// REL unit .text 0x7D48C..0x7D494: returns the word at +0x34 of the object.
// Near variant of the getter twins around fn_1_0; 12 identical copies
// elsewhere in the REL.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void* fn_1_7D48C(void* self) {
    return *(void**)((char*)self + 0x34);
}
