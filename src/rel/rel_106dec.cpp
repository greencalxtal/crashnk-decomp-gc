// REL unit .text 0x106DEC..0x106E48 (inside auto/tu_106c6c): release the
// object at self[index]+4: clear flag 4, notify, clear flag 2.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_1085DC(char* object);

void fn_1_106DEC(char* self, int index);
}

void fn_1_106DEC(char* self, int index) {
    char* slot = self + index * 4;
    if (*(char**)(slot + 4) != 0) {
        *(unsigned int*)(*(char**)(slot + 4) + 8) &= ~4u;
        fn_1_1085DC(*(char**)(slot + 4));
        *(unsigned int*)(*(char**)(slot + 4) + 8) &= ~2u;
    }
}
