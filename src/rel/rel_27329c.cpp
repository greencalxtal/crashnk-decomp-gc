// REL unit .text 0x27329C..0x2732D8 (inside auto/tu_271a40): clear a container
// whose 0x60-byte elements live at +8 and whose count is at +4 (the element
// destructor loop is empty in retail).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_27329C(char* self);
}

void fn_1_27329C(char* self) {
    int count = *(int*)(self + 4);
    char* data = *(char**)(self + 8);
    unsigned int n = (unsigned int)(data + count * 0x60 - data + 11) / 0x60;
    for (unsigned int i = 0; i < n; i++) {
    }
    *(int*)(self + 4) = 0;
}
