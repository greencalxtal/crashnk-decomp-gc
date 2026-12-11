// REL unit .text 0x36DD4..0x36E20 (inside auto/tu_03634c): lazily create the
// cursor at +0xC from the container at +0 and bind it to the key at +8.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void* fn_1_9DE7C(void* container);
void fn_1_9DFA0(void* cursor, void* key);
}

extern "C" void fn_1_36DD4(char* self) {
    if (*(void**)(self + 0xC) == 0) {
        *(void**)(self + 0xC) = fn_1_9DE7C(*(void**)self);
        fn_1_9DFA0(*(void**)(self + 0xC), *(void**)(self + 0x8));
    }
}
