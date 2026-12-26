// REL unit .text 0x4C61C..0x4C670 (inside auto/tu_04c5a4): lazily open the
// stream, then grow the buffer when the pending size exceeds the capacity.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_4CB88(void* self);
unsigned fn_1_4CBAC(void* stream);
void fn_1_4CAB0(void* stream);
}

extern "C" void fn_1_4C61C(char* self) {
    if (*(unsigned char*)(self + 0x4) == 0) {
        fn_1_4CB88(self);
    }
    if (fn_1_4CBAC(self) > *(unsigned*)(self + 0x20)) {
        fn_1_4CAB0(self);
    }
}
