// REL unit .text 0x26CA0C..0x26CA54 (inside auto/tu_26a368): clear the node
// header and initialise the embedded 0x24 list.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_27329C(void* list);

extern "C" char* fn_1_26CA0C(char* self) {
    int* list = (int*)(self + 0x24);
    list[0] = 0;
    list[1] = 0;
    list[2] = 0;
    *(int*)(self + 0x20) = 0;
    fn_1_27329C(list);
    return self;
}
