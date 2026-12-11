// REL unit .text 0xFC08..0xFC8C (inside auto/tu_fb20): constructor: install
// the handle, take a reference and clear the fields up to +0x3C.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_FC8C(char* self);

char* fn_1_FC08(char* self, char* handle);
}

char* fn_1_FC08(char* self, char* handle) {
    *(char**)(self + 0) = handle;
    *(int*)(self + 4) = 0;
    *(int*)(self + 0xC) = 0;
    if (*(char**)(self + 0xC) != 0)
        *(int*)(*(char**)(self + 0xC) + 4) += 1;
    *(int*)(self + 0x10) = 0;
    *(int*)(self + 0x1C) = 0;
    *(int*)(self + 0x20) = 0;
    *(int*)(self + 0x24) = 0;
    *(int*)(self + 0x28) = 0;
    *(unsigned char*)(self + 0x2C) = 0;
    *(unsigned char*)(self + 0x2D) = 0;
    *(unsigned char*)(self + 0x2E) = 0;
    *(int*)(self + 0x3C) = 0;
    fn_1_FC8C(self);
    return self;
}
