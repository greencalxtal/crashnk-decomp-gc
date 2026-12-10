// REL unit .text 0xE340..0xE34C: copies the word at +8 of the source object
// into the destination object. Near variant of the setter twins around
// fn_1_E956C (which stores 0); 12 identical copies elsewhere in the REL.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_E340(void** dst, void* src) {
    *dst = *(void**)((char*)src + 8);
}
