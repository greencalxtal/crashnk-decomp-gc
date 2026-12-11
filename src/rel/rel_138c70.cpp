// REL unit .text 0x138C70..0x138CE8 (inside auto/tu_138c70): release the
// refcounted handle at +4 and optionally free the object.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
void fn_1_138CF0(char* self);
void fn_800590E4(void* block);
void fn_80006E00(void* object);
}

extern "C" char* fn_1_138C70(char* self, short arg) {
    if (self != 0) {
        fn_1_138CF0(self);
        char* ref = *(char**)(self + 0x4);
        *(int*)(ref + 0x4) = *(int*)(ref + 0x4) - 1;
        if ((*(unsigned*)(ref + 0x4) & 0x7FFFFF) == 0) {
            fn_800590E4(ref);
        }
        *(void**)(self + 0x4) = 0;
        if (arg > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
