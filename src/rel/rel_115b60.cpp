// REL unit .text 0x115B60..0x115B9C (inside auto/tu_1159d4): store a pointer
// and the result of fn_1_115B9C on it.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void* fn_1_115B9C(void* arg);

char* fn_1_115B60(char* self, void* arg);
}

char* fn_1_115B60(char* self, void* arg) {
    *(void**)self = arg;
    *(void**)(self + 4) = fn_1_115B9C(arg);
    return self;
}
