// REL unit .text 0x2347AC..0x234808 (inside auto/tu_23478c): construct the
// node: base init, vtable, two payload fields and a cleared byte.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_data_33EA0[];
void fn_1_2348C8(char* self);
}

extern "C" char* fn_1_2347AC(char* self, char* arg1, char* arg2) {
    fn_1_2348C8(self);
    *(void**)self = lbl_1_data_33EA0;
    *(char**)(self + 0x24) = arg2;
    *(char**)(self + 0x20) = arg1;
    *(char*)(self + 0x1C) = 0;
    return self;
}
