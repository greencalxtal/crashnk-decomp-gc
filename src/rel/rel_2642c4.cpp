// REL unit .text 0x2642C4..0x264300 (inside auto/tu_263778): clear a container
// whose 12-byte elements live at +8 and whose count is at +4 (the element
// destructor loop is empty in retail).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_2642C4(char* self);
}

void fn_1_2642C4(char* self) {
    int count = *(int*)(self + 4);
    char* data = *(char**)(self + 8);
    unsigned int n = (unsigned int)(data + count * 12 - data + 11) / 12;
    for (unsigned int i = 0; i < n; i++) {
    }
    *(int*)(self + 4) = 0;
}
