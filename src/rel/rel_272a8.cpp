// REL unit .text 0x272A8..0x272CC (inside auto/tu_0272a8): forward the field
// at self+0x3A0 to fn_1_2A288 and return its result.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void* fn_1_2A288(void* arg);

void* fn_1_272A8(char* self);
}

void* fn_1_272A8(char* self) {
    return fn_1_2A288(*(void**)(self + 0x3A0));
}
