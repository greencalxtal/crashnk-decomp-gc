// REL unit .text 0x69124..0x69170 (inside auto/tu_690a8): initialise the three
// sub-objects.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_69170(char* self, int index);

void fn_1_69124(char* self);
}

void fn_1_69124(char* self) {
    for (int i = 0; i < 3; i++)
        fn_1_69170(self, i);
}
