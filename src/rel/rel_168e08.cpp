// REL unit .text 0x168E08..0x168E6C (inside auto/tu_168c04): finish the
// construction of this object: base init, then a data pointer and two counts.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_data_1E150[];

void fn_1_168B30(char* self, void* allocator);

char* fn_1_168E08(char* self, void* allocator);
}

char* fn_1_168E08(char* self, void* allocator) {
    fn_1_168B30(self, allocator);
    *(char**)(self + 4) = lbl_1_data_1E150;
    *(int*)(self + 0x34) = 0x32;
    *(int*)(self + 0x38) = 0x64;
    return self;
}
