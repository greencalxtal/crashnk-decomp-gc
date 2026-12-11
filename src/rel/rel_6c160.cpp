// REL unit .text 0x6C160..0x6C198 (inside auto/tu_06bd3c): forward a signed
// char and an argument to fn_1_6C6BC with the object at self+4 and self.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_6C6BC(void* obj, void* self, signed char value, void* arg);

void fn_1_6C160(char* self, int value, void* arg);
}

void fn_1_6C160(char* self, int value, void* arg) {
    fn_1_6C6BC(*(void**)(self + 4), self, (signed char)value, arg);
}
