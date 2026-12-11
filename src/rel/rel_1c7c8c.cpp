// REL unit .text 0x1C7C8C..0x1C7CA0 (inside auto/tu_1c76d4): four-level
// pointer getter.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void* fn_1_1C7C8C(char* self);

void* fn_1_1C7C8C(char* self) {
    char* a = *(char**)(self + 0x20);
    char* b = *(char**)(a + 0x1C);
    char* c = *(char**)(b + 0x10);
    return *(void**)c;
}
